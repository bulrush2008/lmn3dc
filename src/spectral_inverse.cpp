#include "spectral_inverse.hpp"
#include "lmn3d.hpp"
#include "stage_faces.hpp"

extern "C" void dstev_(
    const char *, const int *, double *, double *, double *, const int *, double *, int *);

namespace modf_mg {
    namespace {
        constexpr int sizes[] = {nx, ny, nz}, local_sizes[] = {nxl, nyl, nzl};
        constexpr int cell_count = nxl * nyl * nzl;
        const FArray<double, 1> &metric(int axis) {
            return axis == 0 ? hxi : axis == 1 ? het : hze;
        }

        template <class Input, class Output>
        void transpose(const Input *src, Output *dst, int rows, int cols) {
            for (int first = 0; first < cols; first += 32)
                for (int r = 0; r < rows; ++r)
                    for (int c = first; c < std::min(first + 32, cols); ++c)
                        dst[c * rows + r] = static_cast<Output>(src[r * cols + c]);
        }

        // Accumulate four spectral modes across 16 independent lines at a time.
        void multiply(const float *input, const float *weights, float *output, int width, int modes,
            int leading) {
            const int full_columns = modes - modes % 4;
            const int full_width = width - width % 16;
            for (int j = 0; j < full_columns; j += 4)
                for (int i = 0; i < full_width; i += 16) {
                    float tile[4][16]{};
                    for (int k = 0; k < modes; ++k)
                        for (int c = 0; c < 4; ++c) {
                            const float w = weights[(j + c) * leading + k];
#pragma omp simd
                            for (int l = 0; l < 16; ++l)
                                tile[c][l] += input[k * width + i + l] * w;
                        }
                    for (int c = 0; c < 4; ++c)
                        std::copy_n(tile[c], 16, output + (j + c) * width + i);
                }
            for (int j = 0; j < modes; ++j)
                for (int i = j < full_columns ? full_width : 0; i < width; ++i) {
                    float sum = 0.;
                    for (int k = 0; k < modes; ++k)
                        sum += input[k * width + i] * weights[j * leading + k];
                    output[j * width + i] = sum;
                }
        }
    } // namespace

    PressureBasis::PressureBasis(int axis)
        : local(local_sizes[axis]), parts(sizes[axis] / local), coordinate(axis == 0 ? ipx
                                                                        : axis == 1  ? jpy
                                                                                     : kpz),
          forward(local * sizes[axis]), backward(local * sizes[axis]), eigenvalues(sizes[axis]) {
        const int n = sizes[axis];
        int keep[3]{};
        keep[axis] = 1;
        MPI_Cart_sub(comm3d, keep, &comm);
        const auto &h = metric(axis);
        std::vector<double> diag(n), edge(n);
        double left = 0., asymmetry = 0., min_width = h(2);
        for (int i = 0; i < n; ++i) {
            double right = i + 1 < n ? 1. / h(2 * i + 3) : 0.;
            diag[i] = (left + right) / h(2 * i + 2);
            if (i + 1 < n)
                edge[i] = -right / std::sqrt(h(2 * i + 2) * h(2 * i + 4));
            left = right;
            // Include the face spacings as well as the cell widths when folding the grid.
            for (int t = 2 * i + 2; t <= std::min(2 * i + 3, 2 * n); ++t) {
                asymmetry = std::max(asymmetry, std::abs(h(t) - h(2 * n + 2 - t)));
                min_width = std::min(min_width, h(t));
            }
        }
        symmetric =
            n % 2 == 0 && parts <= 2 && asymmetry <= std::min(1.e-7, rerp * 1.e-4) * min_width;
        const int m = symmetric ? n / 2 : n;
        const int first_parity = symmetric && parts == 2 ? coordinate : 0;
        const int last_parity = symmetric && parts == 1 ? 1 : first_parity;
        std::vector<double> vec(m * m), work(std::max(1, 2 * m - 2));
        for (int parity = first_parity; parity <= last_parity; ++parity) {
            auto values = diag, off = edge;
            if (symmetric)
                values[m - 1] += (1 - 2 * parity) * edge[m - 1];
            int info = 0;
            dstev_("V", &m, values.data(), off.data(), vec.data(), &m, work.data(), &info);
            if (info) {
                if (myid == 0)
                    f_write(uinf, "(a,i6)",
                        {std::string("pressure eigensystem failed, INFO = "), info});
                MPI_Abort(comm3d, 1);
            }
            for (int j = 0; j < m; ++j)
                for (int i = 0; i < m; ++i)
                    vec[i + j * m] /= std::sqrt((symmetric ? 2. : 1.) * h(2 * i + 2));
            if (symmetric) {
                const int start = parts == 1 ? parity * m : 0;
                for (int j = 0; j < m; ++j) {
                    eigenvalues[parts == 1 ? j + start : 2 * j + coordinate] = values[j];
                    for (int i = 0; i < m; ++i) {
                        forward[i + local * (j + start)] = vec[i + m * j];
                        backward[i + local * (j + start)] = vec[j + m * i];
                    }
                }
            } else {
                eigenvalues = values;
                for (int j = 0; j < n; ++j)
                    for (int i = 0; i < local; ++i) {
                        int g = i + coordinate * local;
                        forward[i + local * j] = vec[g + n * j];
                        backward[i + local * j] = vec[j + n * g];
                    }
            }
        }
        eigenvalues[0] = 0.;
    }

    PressureBasis::~PressureBasis() {
        int finalized;
        MPI_Finalized(&finalized);
        if (!finalized)
            MPI_Comm_free(&comm);
    }

    double PressureBasis::eigenvalue(int i) const {
        return eigenvalues[symmetric && parts == 2 ? 2 * i + coordinate : i + coordinate * local];
    }

    void PressureBasis::apply(const float *input, float *output, int width, int blocks,
        bool to_modes, float *scratch) const {
        const float *weights = (to_modes ? forward : backward).data();
        const int block = width * local, size = block * blocks;
        if (!symmetric) {
            for (int peer = 0; peer < parts; ++peer) {
                float *dest = parts == 1 ? output : scratch + peer * size;
                for (int k = 0; k < blocks; ++k)
                    multiply(input + k * block, weights + peer * local * local, dest + k * block,
                        width, local, local);
            }
            if (parts > 1)
                MPI_Reduce_scatter_block(scratch, output, size, MPI_FLOAT, MPI_SUM, comm);
            return;
        }
        const int m = parts == 1 ? local / 2 : local;
        if (to_modes) {
            if (parts == 2)
                MPI_Sendrecv(input, size, MPI_FLOAT, 1 - coordinate, 0, scratch, size, MPI_FLOAT,
                    1 - coordinate, 0, comm, MPI_STATUS_IGNORE);
            for (int k = 0; k < blocks; ++k) {
                const float *self = input + k * block;
                const float *peer = parts == 1 ? self : scratch + k * block;
                float *folded = scratch + (parts == 1 ? 0 : size) + k * block;
                for (int j = 0; j < m; ++j)
                    for (int i = 0; i < width; ++i) {
                        int lo = j * width + i, hi = (local - 1 - j) * width + i;
                        folded[lo] = coordinate == 0 ? self[lo] + peer[hi] : peer[lo] - self[hi];
                        if (parts == 1)
                            folded[m * width + lo] = self[lo] - self[hi];
                    }
                for (int start = 0; start < local; start += m)
                    multiply(folded + start * width, weights + start * local,
                        output + k * block + start * width, width, m, local);
            }
        } else {
            for (int k = 0; k < blocks; ++k)
                for (int start = 0; start < local; start += m)
                    multiply(input + k * block + start * width, weights + start * local,
                        scratch + k * block + start * width, width, m, local);
            if (parts == 2)
                MPI_Sendrecv(scratch, size, MPI_FLOAT, 1 - coordinate, 0, scratch + size, size,
                    MPI_FLOAT, 1 - coordinate, 0, comm, MPI_STATUS_IGNORE);
            for (int k = 0; k < blocks; ++k) {
                const float *self = scratch + k * block;
                const float *other = parts == 1 ? self + m * width : self + size;
                float *dest = output + k * block;
                for (int j = 0; j < m; ++j)
                    for (int i = 0; i < width; ++i) {
                        int lo = j * width + i, hi = (local - 1 - j) * width + i;
                        if (coordinate == 0)
                            dest[lo] = self[lo] + other[lo];
                        if (parts == 1)
                            dest[hi] = self[lo] - other[lo];
                        else if (coordinate == 1)
                            dest[hi] = other[lo] - self[lo];
                    }
            }
        }
    }

    PressureInverse::PressureInverse(bool variable_density)
        : variable(variable_density), first(variable ? 0 : 1), second(variable ? 1 : 2),
          length(variable ? nzl : nxl), planes(cell_count / length),
          offset((variable ? kpz : ipx) * length), parts(variable ? npz : npx),
          lower_rank(variable ? my_south : my_back), upper_rank(variable ? my_north : my_front),
          has_zero_mode(variable ? ipx == 0 && jpy == 0 : jpy == 0 && kpz == 0), shift(planes),
          last_profile(2 * length * parts), multiplier(planes * length * parts),
          diagonal(multiplier.size()), upper(length * parts), a(cell_count), b(cell_count),
          values(cell_count),
          scratch(cell_count * std::max({2, variable ? npx : npy, variable ? npy : npz})),
          send(planes), receive(planes) {
        const int nfirst = variable ? nxl : nyl;
        for (int p = 0; p < planes; ++p)
            shift[p] = first.eigenvalue(p % nfirst) + second.eigenvalue(p / nfirst);
        if (!variable)
            factor(std::vector<double>(2 * length * parts, 1.));
    }

    void PressureInverse::update(const StageFaces &faces) {
        std::vector<double> local(2 * nz), profile(2 * nz);
        const double invpt = 1. / pt;
        for (int k = 1; k <= nzl; ++k) {
            double cell = 0., face = 0.;
            for (int j = 1; j <= nyl; ++j) {
                const double *mobility =
                    faces.inverse_density[2].data() + StageFaces::row(j, k + 1);
#pragma omp simd reduction(+ : cell, face)
                for (int i = 0; i < nxl; ++i) {
                    double area = hxil(2 * i + 2) * hetl(2 * j);
                    cell += area * tp(i + 1, j, k) * invpt;
                    face += area * mobility[i];
                }
            }
            int g = 2 * (offset + k - 1);
            local[g] = cell;
            local[g + 1] = face;
        }
        MPI_Allreduce(local.data(), profile.data(), 2 * nz, MPI_DOUBLE, MPI_SUM, comm3d);
        bool changed = false;
        for (std::size_t p = 0; p < profile.size(); ++p) {
            profile[p] /= lx * ly;
            changed |= std::abs(profile[p] - last_profile[p]) > .02 * profile[p];
        }
        if (changed) {
            factor(profile);
            last_profile = std::move(profile);
        }
    }

    void PressureInverse::factor(const std::vector<double> &profile) {
        const auto &h = metric(variable ? 2 : 0);
        const int n = length * parts;
        std::vector<double> previous(planes, 0.);
        double lower = 0.;
        for (int k = 0; k < n; ++k) {
            const double up = k + 1 < n ? -profile[2 * k + 1] / h(2 * k + 3) : 0.;
            upper[k] = static_cast<float>(up);
            double volume = h(2 * k + 2) * profile[2 * k];
            for (int p = 0; p < planes; ++p) {
                double elimination = lower * previous[p];
                double pivot = -lower - up + volume * shift[p] - elimination * lower;
                // Pin the arbitrary constant in the Neumann zero mode.
                if (has_zero_mode && p == 0) {
                    if (k == 0)
                        pivot = 1.;
                    if (k == 1) {
                        elimination = 0.;
                        pivot = -lower - up;
                    }
                }
                previous[p] = 1. / pivot;
                multiplier[k * planes + p] = static_cast<float>(elimination);
                diagonal[k * planes + p] = static_cast<float>(previous[p]);
            }
            lower = up;
        }
        if (!variable || parts != 2)
            return;
        // Response of the upper half to the last forward value of the lower half.
        response.resize(cell_count);
        bridge.resize(planes);
        for (int p = 0; p < planes; ++p)
            response[p] = -multiplier[cell_count + p];
        for (int k = 1; k < length; ++k)
            for (int p = k * planes; p < (k + 1) * planes; ++p)
                response[p] = -multiplier[cell_count + p] * response[p - planes];
        for (int p = cell_count - planes; p < cell_count; ++p)
            response[p] *= diagonal[cell_count + p];
        for (int k = length - 2; k >= 0; --k)
            for (int p = k * planes; p < (k + 1) * planes; ++p)
                response[p] = (response[p] - upper[length + k] * response[p + planes]) *
                    diagonal[cell_count + p];
        std::copy_n(response.data(), planes, bridge.data());
        if (offset == 0) {
            for (int p = cell_count - planes; p < cell_count; ++p)
                response[p] = -upper[length - 1] * diagonal[p];
            for (int k = length - 2; k >= 0; --k)
                for (int p = k * planes; p < (k + 1) * planes; ++p)
                    response[p] = -upper[k] * diagonal[p] * response[p + planes];
        }
    }

    void PressureInverse::solve_lines() {
        const int base = offset * planes, last = cell_count - planes;
        const bool pair = variable && parts == 2;
        if (!pair && lower_rank != MPI_PROC_NULL) {
            MPI_Recv(receive.data(), planes, MPI_FLOAT, lower_rank, 0, comm3d, MPI_STATUS_IGNORE);
            for (int p = 0; p < planes; ++p)
                values[p] -= multiplier[base + p] * receive[p];
        }
        if (offset == 0 && has_zero_mode)
            values[0] = 0.f;
        for (int k = 1; k < length; ++k)
            for (int p = k * planes; p < (k + 1) * planes; ++p)
                values[p] -= multiplier[base + p] * values[p - planes];
        if (pair && offset == 0)
            std::copy_n(values.data() + last, planes, send.data());
        if (!pair && upper_rank != MPI_PROC_NULL) {
            MPI_Send(values.data() + last, planes, MPI_FLOAT, upper_rank, 0, comm3d);
            MPI_Recv(receive.data(), planes, MPI_FLOAT, upper_rank, 1, comm3d, MPI_STATUS_IGNORE);
            for (int p = 0; p < planes; ++p)
                values[last + p] -= upper[offset + length - 1] * receive[p];
        }
        for (int p = last; p < cell_count; ++p)
            values[p] *= diagonal[base + p];
        for (int k = length - 2; k >= 0; --k)
            for (int p = k * planes; p < (k + 1) * planes; ++p)
                values[p] =
                    (values[p] - upper[offset + k] * values[p + planes]) * diagonal[base + p];
        if (pair) {
            const int peer = offset == 0 ? upper_rank : lower_rank;
            if (offset != 0)
                std::copy_n(values.data(), planes, send.data());
            MPI_Sendrecv(send.data(), planes, MPI_FLOAT, peer, 0, receive.data(), planes, MPI_FLOAT,
                peer, 0, comm3d, MPI_STATUS_IGNORE);
            if (offset == 0)
                for (int p = 0; p < planes; ++p)
                    receive[p] += bridge[p] * send[p];
            for (int k = 0; k < length; ++k)
                for (int p = 0; p < planes; ++p)
                    values[k * planes + p] += response[k * planes + p] * receive[p];
        } else if (lower_rank != MPI_PROC_NULL) {
            MPI_Send(values.data(), planes, MPI_FLOAT, lower_rank, 1, comm3d);
        }
        if (offset == 0 && has_zero_mode)
            values[0] = 0.f;
    }

    void PressureInverse::apply(const double *input, double *output) {
        const int nfirst = variable ? nxl : nyl, nsecond = planes / nfirst;
        // The line axis is contiguous during both basis transforms.
        if (variable)
            transpose(input, a.data(), length, planes);
        else
            std::copy_n(input, cell_count, a.data());
        first.apply(a.data(), b.data(), length, nsecond, true, scratch.data());
        second.apply(b.data(), a.data(), length * nfirst, 1, true, scratch.data());
        transpose(a.data(), values.data(), planes, length);
        solve_lines();
        transpose(values.data(), a.data(), length, planes);
        second.apply(a.data(), b.data(), length * nfirst, 1, false, scratch.data());
        first.apply(b.data(), a.data(), length, nsecond, false, scratch.data());
        if (variable)
            transpose(a.data(), output, planes, length);
        else
            std::copy_n(a.data(), cell_count, output);
    }
} // namespace modf_mg
