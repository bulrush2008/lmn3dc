#include "spectral_pressure.hpp"
#include "lmn3d.hpp"
#include "spectral_inverse.hpp"
#include "stage_faces.hpp"

extern "C" void dposv_(
    const char *, const int *, const int *, double *, const int *, double *, const int *, int *);

namespace modf_mg {
    namespace {
        using Grid = FArray<double, 3>;
        using Values = std::vector<double>;
        constexpr int cells = nxl * nyl * nzl;
        constexpr int y_stride = nxl + 4, z_stride = y_stride * (nyl + 4);

        class PressureHalo {
            std::array<Values, 6> send, receive;
            template <int axis, bool unpack>
            void faces(Grid &field, MPI_Request *requests, int &pending) {
                constexpr int n = axis == 0 ? nxl : axis == 1 ? nyl : nzl;
                constexpr int width = axis == 0 ? nyl : nxl, rows = axis == 2 ? nyl : nzl;
                constexpr int normal = axis == 0 ? 1 : axis == 1 ? y_stride : z_stride;
                constexpr int along = axis == 0 ? y_stride : 1,
                              across = axis == 2 ? y_stride : z_stride;
                const int peers[] = {axis == 0 ? my_back
                        : axis == 1            ? my_west
                                               : my_south,
                    axis == 0       ? my_front
                        : axis == 1 ? my_east
                                    : my_north};
                for (int side = 0; side < 2; ++side) {
                    const int peer = peers[side], idx = 2 * axis + side;
                    double *inside = &field(1, 1, 1) + (side ? (n - 1) * normal : 0);
                    double *ghost = inside + (side ? normal : -normal);
                    if (peer == MPI_PROC_NULL) {
                        if constexpr (!unpack)
                            for (int j = 0; j < rows; ++j)
                                for (int i = 0; i < width; ++i)
                                    ghost[j * across + i * along] = inside[j * across + i * along];
                    } else if constexpr (unpack) {
                        for (int j = 0; j < rows; ++j)
                            for (int i = 0; i < width; ++i)
                                ghost[j * across + i * along] = receive[idx][j * width + i];
                    } else {
                        send[idx].resize(width * rows);
                        receive[idx].resize(width * rows);
                        MPI_Irecv(receive[idx].data(), width * rows, MPI_DOUBLE, peer, 1 - side,
                            comm3d, &requests[pending++]);
                        for (int j = 0; j < rows; ++j)
                            for (int i = 0; i < width; ++i)
                                send[idx][j * width + i] = inside[j * across + i * along];
                        MPI_Isend(send[idx].data(), width * rows, MPI_DOUBLE, peer, side, comm3d,
                            &requests[pending++]);
                    }
                }
            }

            public:
            void exchange(Grid &field) {
                MPI_Request requests[12];
                int pending = 0;
                faces<0, false>(field, requests, pending);
                faces<1, false>(field, requests, pending);
                faces<2, false>(field, requests, pending);
                MPI_Waitall(pending, requests, MPI_STATUSES_IGNORE);
                faces<0, true>(field, requests, pending);
                faces<1, true>(field, requests, pending);
                faces<2, true>(field, requests, pending);
            }
        };

        // Current finite-volume operator in double precision, including physical Neumann walls.
        class PressureStencil {
            std::array<Values, 3> conductance;
            std::array<double, nxl + 1> dx;
            std::array<double, nyl + 1> dy;
            std::array<double, nzl + 1> dz;

            template <int axis> void fill_faces(const double *mobility) {
                constexpr int ni = nxl + (axis == 0), nj = nyl + (axis == 1),
                              nk = nzl + (axis == 2);
                for (int k = 1; k <= nk; ++k)
                    for (int j = 1; j <= nj; ++j) {
                        const int row = StageFaces::row(j, k);
                        double transverse;
                        if constexpr (axis == 0)
                            transverse = hetl(2 * j) * hzel(2 * k);
                        if constexpr (axis == 1)
                            transverse = hzel(2 * k) * dy[j - 1];
                        if constexpr (axis == 2)
                            transverse = hetl(2 * j) * dz[k - 1];
                        double *dest = conductance[axis].data() + row;
#pragma omp simd
                        for (int i = 0; i < ni; ++i) {
                            const double weight = mobility ? mobility[row + i] : 1.;
                            if constexpr (axis == 0)
                                dest[i] = weight * transverse * dx[i];
                            else
                                dest[i] = weight * transverse * hxil(2 * i + 2);
                        }
                    }
            }

            public:
            PressureStencil() {
                for (int i = 0; i <= nxl; ++i)
                    dx[i] = 1. / hxil(2 * i + 1);
                for (int j = 0; j <= nyl; ++j)
                    dy[j] = 1. / hetl(2 * j + 1);
                for (int k = 0; k <= nzl; ++k)
                    dz[k] = 1. / hzel(2 * k + 1);
                if (my_back == MPI_PROC_NULL)
                    dx.front() = 0.;
                if (my_front == MPI_PROC_NULL)
                    dx.back() = 0.;
                if (my_west == MPI_PROC_NULL)
                    dy.front() = 0.;
                if (my_east == MPI_PROC_NULL)
                    dy.back() = 0.;
                if (my_south == MPI_PROC_NULL)
                    dz.front() = 0.;
                if (my_north == MPI_PROC_NULL)
                    dz.back() = 0.;
                for (auto &c : conductance)
                    c.resize(StageFaces::cells);
                if (inob == 0) {
                    fill_faces<0>(nullptr);
                    fill_faces<1>(nullptr);
                    fill_faces<2>(nullptr);
                }
            }
            void update(const StageFaces &faces) {
                fill_faces<0>(faces.inverse_density[0].data());
                fill_faces<1>(faces.inverse_density[1].data());
                fill_faces<2>(faces.inverse_density[2].data());
            }
            template <bool defect>
            void apply(const Grid &field, const double *rhs, Values &out) const {
                double initial = 0., final = 0.;
                for (int k = 1; k <= nzl; ++k)
                    for (int j = 1; j <= nyl; ++j) {
                        const int f = StageFaces::row(j, k), row = ((k - 1) * nyl + j - 1) * nxl;
                        const double *x = conductance[0].data() + f, *y = conductance[1].data() + f,
                                     *z = conductance[2].data() + f, *v = &field(1, j, k);
#pragma omp simd reduction(max : initial, final)
                        for (int i = 0; i < nxl; ++i) {
                            double center = v[i];
                            double av = x[i] * (center - v[i - 1]) +
                                x[i + 1] * (center - v[i + 1]) + y[i] * (center - v[i - y_stride]) +
                                y[i + StageFaces::pitch] * (center - v[i + y_stride]) +
                                z[i] * (center - v[i - z_stride]) +
                                z[i + StageFaces::plane] * (center - v[i + z_stride]);
                            if constexpr (defect) {
                                double r = rhs[row + i] - av;
                                out[row + i] = r;
                                initial = std::max(initial, std::abs(rhs[row + i]));
                                final = std::max(final, std::abs(r));
                            } else
                                out[row + i] = av;
                        }
                    }
                if constexpr (defect) {
                    double norms[] = {initial, final};
                    MPI_Allreduce(MPI_IN_PLACE, norms, 2, MPI_DOUBLE, MPI_MAX, comm3d);
                    rsdi = norms[0];
                    rsdf = norms[1];
                }
            }
        };

        using Weights = std::array<double, 4>;
        class StageHistory {
            int newest = -1, used = 0;
            std::array<Values, 4> snapshot, action;
            std::array<double, 4> stamp{};
            std::array<double, 16> gram{};

            Weights dots(const double *x) const {
                double a = 0., b = 0., c = 0., d = 0.;
#pragma omp simd reduction(+ : a, b, c, d)
                for (int p = 0; p < cells; ++p) {
                    a += x[p] * action[0][p];
                    b += x[p] * action[1][p];
                    c += x[p] * action[2][p];
                    d += x[p] * action[3][p];
                }
                return {a, b, c, d};
            }
            void fit(const double *rhs, Weights &weight) const {
                // Stored operator images only predict a guess. The current stencil tests it.
                std::array<double, 20> data;
                std::copy(gram.begin(), gram.end(), data.begin());
                auto cross = dots(rhs);
                std::copy(cross.begin(), cross.end(), data.begin() + 16);
                MPI_Allreduce(MPI_IN_PLACE, data.data(), 20, MPI_DOUBLE, MPI_SUM, comm3d);
                Weights norm, base, column;
                for (int j = 0; j < 4; ++j) {
                    norm[j] = std::sqrt(data[5 * j]);
                    if (!std::isfinite(norm[j]) || norm[j] <= std::numeric_limits<double>::min())
                        return;
                    base[j] = norm[j] * weight[j];
                }
                for (int j = 0; j < 4; ++j)
                    for (int i = 0; i < 4; ++i)
                        data[4 * j + i] = (data[4 * j + i] / norm[i]) / norm[j];
                for (int i = 0; i < 4; ++i) {
                    double product = 0.;
                    for (int j = 0; j < 4; ++j)
                        product += data[4 * j + i] * base[j];
                    column[i] = data[16 + i] / norm[i] - product;
                }
                for (int i = 0; i < 4; ++i)
                    data[5 * i] += 1.e-12;
                const int n = 4, nrhs = 1;
                int info = 0;
                dposv_("U", &n, &nrhs, data.data(), &n, column.data(), &n, &info);
                if (info)
                    return;
                for (int i = 0; i < 4; ++i) {
                    column[i] = weight[i] + column[i] / norm[i];
                    if (!std::isfinite(column[i]))
                        return;
                }
                weight = column;
            }

            public:
            bool predict(const double *rhs, bool recycle) const {
                const int capacity = recycle ? 4 : 3;
                if (used != capacity)
                    return false;
                const int prev = (newest + capacity - 1) % capacity,
                          old = (newest + capacity - 2) % capacity;
                const double factor = (tot_time - stamp[prev]) / (stamp[newest] - stamp[old]);
                const double a =
                    (tot_time - stamp[newest]) * (1. + factor) / (stamp[newest] - stamp[prev]);
                const double b = -(tot_time - stamp[newest]) * factor / (stamp[prev] - stamp[old]);
                if (recycle) {
                    Weights w{};
                    w[newest] = 1. + a;
                    w[prev] = b - a;
                    w[old] = -b;
                    fit(rhs, w);
                    for (std::size_t p = 0; p < fi.size(); ++p)
                        fi.data()[p] = w[0] * snapshot[0][p] + w[1] * snapshot[1][p] +
                            w[2] * snapshot[2][p] + w[3] * snapshot[3][p];
                } else {
                    for (std::size_t p = 0; p < fi.size(); ++p) {
                        double recent = snapshot[newest][p], previous = snapshot[prev][p];
                        fi.data()[p] =
                            recent + a * (recent - previous) + b * (previous - snapshot[old][p]);
                    }
                }
                return true;
            }
            void save(const double *rhs, const Values &residual, bool recycle) {
                const int capacity = recycle ? 4 : 3;
                newest = (newest + 1) % capacity;
                snapshot[newest].assign(fi.data(), fi.data() + fi.size());
                stamp[newest] = tot_time;
                if (recycle) {
                    if (used == 0)
                        for (auto &image : action)
                            image.resize(cells);
                    auto &image = action[newest];
                    for (int p = 0; p < cells; ++p)
                        image[p] = rhs[p] - residual[p];
                    auto products = dots(image.data());
                    for (int i = 0; i < 4; ++i)
                        gram[4 * newest + i] = gram[4 * i + newest] = products[i];
                }
                used = std::min(capacity, used + 1);
            }
        };

        class SpectralProjection {
            PressureInverse inverse{inob == 1};
            PressureStencil stencil;
            PressureHalo halo;
            std::array<StageHistory, 3> history;
            Values residual = Values(cells), preconditioned = Values(cells),
                   product = Values(cells);
            Grid direction{{{{-1, nxl + 2}, {-1, nyl + 2}, {-1, nzl + 2}}}};

            bool pcg(const double *rhs, const StageFaces &faces, double target) {
                vlp = 0;
                if (rsdf <= target)
                    return true;
                inverse.update(faces);
                double previous_rz = 1.;
                for (int it = 1; it <= maxv; ++it) {
                    inverse.apply(residual.data(), preconditioned.data());
                    double rz = 0.;
#pragma omp simd reduction(+ : rz)
                    for (int p = 0; p < cells; ++p)
                        rz += residual[p] * preconditioned[p];
                    if (it > 1) {
                        MPI_Allreduce(MPI_IN_PLACE, &rz, 1, MPI_DOUBLE, MPI_SUM, comm3d);
                        if (!(rz > 0.))
                            return false;
                    }
                    const double beta = rz / previous_rz;
                    for (int k = 1; k <= nzl; ++k)
                        for (int j = 1; j <= nyl; ++j) {
                            double *d = &direction(1, j, k);
                            const double *z = preconditioned.data() + ((k - 1) * nyl + j - 1) * nxl;
                            if (it == 1)
                                std::copy_n(z, nxl, d);
                            else
                                for (int i = 0; i < nxl; ++i)
                                    d[i] = z[i] + beta * d[i];
                        }
                    halo.exchange(direction);
                    stencil.apply<false>(direction, nullptr, product);
                    double denominator = 0.;
                    for (int k = 1; k <= nzl; ++k)
                        for (int j = 1; j <= nyl; ++j) {
                            const double *d = &direction(1, j, k);
                            const double *ad = product.data() + ((k - 1) * nyl + j - 1) * nxl;
#pragma omp simd reduction(+ : denominator)
                            for (int i = 0; i < nxl; ++i)
                                denominator += d[i] * ad[i];
                        }
                    if (it == 1) {
                        double dots[] = {rz, denominator};
                        MPI_Allreduce(MPI_IN_PLACE, dots, 2, MPI_DOUBLE, MPI_SUM, comm3d);
                        rz = dots[0];
                        denominator = dots[1];
                        if (!(rz > 0.))
                            return false;
                    } else
                        MPI_Allreduce(MPI_IN_PLACE, &denominator, 1, MPI_DOUBLE, MPI_SUM, comm3d);
                    if (!(denominator > 0.))
                        return false;
                    const double step = rz / denominator;
                    for (std::size_t p = 0; p < fi.size(); ++p)
                        fi.data()[p] += step * direction.data()[p];
                    stencil.apply<true>(fi, rhs, residual);
                    vlp = it;
                    if (rsdf <= target)
                        return true;
                    previous_rz = rz;
                }
                return false;
            }

            bool constant_solve(const double *rhs) {
                // Refine the single-precision separable inverse with double-precision defects.
                for (vlp = 1; vlp <= 4; ++vlp) {
                    inverse.apply(vlp == 1 ? rhs : residual.data(), preconditioned.data());
                    for (int k = 1; k <= nzl; ++k)
                        for (int j = 1; j <= nyl; ++j) {
                            double *out = &fi(1, j, k);
                            const double *value =
                                preconditioned.data() + ((k - 1) * nyl + j - 1) * nxl;
                            if (vlp == 1)
                                std::copy_n(value, nxl, out);
                            else
                                for (int i = 0; i < nxl; ++i)
                                    out[i] += value[i];
                        }
                    halo.exchange(fi);
                    stencil.apply<true>(fi, rhs, residual);
                    if (rsdf <= rerp * rsdi)
                        return true;
                }
                return false;
            }

            public:
            bool solve(const double *rhs, const StageFaces &faces, int stage) {
                const bool recycle = inob == 1 && smth == 6;
                const double tolerance = recycle ? .25 * rerp : rerp;
                if (inob == 1)
                    stencil.update(faces);
                auto &past = history[stage - 1];
                bool predicted = past.predict(rhs, recycle);
                if (predicted) {
                    stencil.apply<true>(fi, rhs, residual);
                    if (rsdf <= tolerance * rsdi) {
                        vlp = 0;
                        return true;
                    }
                }
                if (inob == 1) {
                    if (!predicted || rsdf > rsdi) {
                        fi.fill(0.);
                        std::copy_n(rhs, cells, residual.data());
                        double largest = 0.;
#pragma omp simd reduction(max : largest)
                        for (int p = 0; p < cells; ++p)
                            largest = std::max(largest, std::abs(rhs[p]));
                        MPI_Allreduce(&largest, &rsdi, 1, MPI_DOUBLE, MPI_MAX, comm3d);
                        rsdf = rsdi;
                    }
                    double target = (predicted ? tolerance : std::min(tolerance, 1.e-5)) * rsdi;
                    if (!pcg(rhs, faces, target))
                        return false;
                } else if (!constant_solve(rhs))
                    return false;
                past.save(rhs, residual, recycle);
                return true;
            }
        };

        std::unique_ptr<SpectralProjection> projection;
    } // namespace

    void solve_stage_pressure(const Grid &rhs, const StageFaces &faces, int stage) {
        const int requested = smth;
        if (spectral_pressure(requested)) {
            if (!projection)
                projection = std::make_unique<SpectralProjection>();
            if (projection->solve(rhs.data(), faces, stage))
                return;
            // Match the reference solver: retry this projection from zero with PGS.
            if (myid == 0)
                f_write(uinf, "(a)", {std::string("  spectral pressure fallback to PGS")});
            smth = 2;
        }
        if (inob == 1)
            coef_nob_mg(ncmgif(1), ncmgif(2), ncmgif(3), &faces);
        mgs(rhs, true);
        smth = requested;
    }

    void release_spectral_pressure() {
        projection.reset();
    }
} // namespace modf_mg
