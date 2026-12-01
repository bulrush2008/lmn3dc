#include "pgs.hpp"
#include "coarse_pgs.hpp"
#include "lmn3d.hpp"
#include "mg_halo.hpp"
#include "pressure_faces.hpp"
#include "shared_grid.hpp"

namespace modf_mg {
    namespace {
        // Each color is contiguous along a row. Slot (i+1)/2 is shared by the two
        // opposite colors at i=1,2, then i=3,4, etc. Ghost rows use the same layout.
        class ColorLevel {
            SweepHalo halo;
            local_mpi::SharedGrid shared;
            std::array<double *, 2> field_data{};
            bool zero_solution{}, fresh_rhs{};
            bool replicated{};
            CoarsePgs coarse;
            std::vector<int> gathered_index;
            std::vector<double> local, gathered;
            int nx_{}, ny_{}, nz_{}, origin{}, pitch{}, plane{}, width{};
            std::array<std::vector<double>, 2> sol, rhs, residuals;
            std::array<std::vector<int>, 2> weight_offset;
            std::vector<double> weights;
            // One positive-direction face per cell suffices for the variable operator.
            // The opposite color supplies the corresponding negative-direction face.
            bool compact{};
            std::array<std::array<std::vector<double>, 4>, 2> face_weight;
            // Each rank keeps its usual subdomain for transport and I/O. For a
            // shared pressure sweep, faster ranks can process adjacent owners' rows.
            struct Partition {
                int rank, ix, jy, kz, back, front, west, east, south, north;
            };
            std::vector<Partition> partitions;
            local_mpi::SharedGrid shared_material;
            std::array<std::array<double *, 4>, 2> active_faces{};
            bool balance_checked{}, balanced{};
            int packed_cells{};
            std::uint32_t color_epoch{};
            void prepare_balancing() {
                if (balance_checked || !shared.direct())
                    return;
                balance_checked = true;
                // Small measured differences do not justify remote matrix accesses.
                const auto &speeds = local_mpi::rank_throughputs();
                auto limits = std::minmax_element(speeds.begin(), speeds.end());
                if (*limits.second < 1.12 * *limits.first)
                    return;
                packed_cells = plane * (nz_ + 2);
                shared_material.prepare(5 * packed_cells);
                balanced = shared_material.direct();
                if (!balanced)
                    return;
                for (int distance = 0; distance < nprocs; ++distance) {
                    int rank = (myid + distance) % nprocs;
                    int xyz[3];
                    MPI_Cart_coords(comm3d, rank, 3, xyz);
                    auto neighbor = [&](int dx, int dy, int dz) {
                        int c[] = {xyz[0] + dx, xyz[1] + dy, xyz[2] + dz}, r = MPI_PROC_NULL;
                        if (c[0] >= 0 && c[0] < npx && c[1] >= 0 && c[1] < npy && c[2] >= 0 &&
                            c[2] < npz)
                            MPI_Cart_rank(comm3d, c, &r);
                        return r;
                    };
                    partitions.push_back({rank, xyz[0], xyz[1], xyz[2], neighbor(-1, 0, 0),
                        neighbor(1, 0, 0), neighbor(0, -1, 0), neighbor(0, 1, 0),
                        neighbor(0, 0, -1), neighbor(0, 0, 1)});
                }
            }

            std::array<std::vector<double>, 6> send, recv;

            double *rhs_data(int c) {
                return balanced ? shared_material.color(myid, c) + 4 * packed_cells : rhs[c].data();
            }

            int slot(int i, int j, int k) const {
                return (k + halo.below_z) * plane + (j + halo.below_y) * pitch + (i + 1) / 2;
            }
            int color(int i, int j, int k) const {
                return (origin + i + j + k) & 1;
            }

            int weight_row(int j, int k) const {
                return (k - 1 + halo.below_z) * (ny_ + halo.below_y + halo.above_y) + j - 1 +
                    halo.below_y;
            }

            void exchange_band(std::array<std::vector<double>, 2> &field) {
                halo.exchange(
                    2 * pitch,
                    [&](int j, int k, double *out) {
                        int p = slot(0, j, k);
                        for (int c : {0, 1})
                            std::copy_n(field[c].data() + p, pitch, out + c * pitch);
                    },
                    [&](int j, int k, const double *in) {
                        int p = slot(0, j, k);
                        for (int c : {0, 1})
                            std::copy_n(in + c * pitch, pitch, field[c].data() + p);
                    });
            }

            void sync_neighbors() {
                if constexpr (npx * npy * npz > 4) {
                    std::array<int, 6> faces{
                        my_back, my_front, my_west, my_east, my_south, my_north};
                    shared.sync_with(faces);
                } else
                    shared.sync();
            }

            void exchange(int c) {
                if (shared.active()) {
                    sync_neighbors();
                    return;
                }
                const int ranks[] = {my_back, my_front, my_west, my_east, my_south, my_north};
                const int lengths[] = {ny_ * nz_, pitch * nz_, pitch * ny_};
                MPI_Request requests[12];
                int count = 0;
                for (int d = 0; d < 6; ++d) {
                    if (ranks[d] == MPI_PROC_NULL)
                        continue;
                    double *dest = d < 4 ? recv[d].data()
                                         : sol[c].data() + (d == 4 ? 0 : (nz_ + 1) * plane) + pitch;
                    MPI_Irecv(dest, lengths[d / 2], MPI_DOUBLE, ranks[d], d ^ 1, comm3d,
                        &requests[count++]);
                }
                for (int d = 0; d < 6; ++d) {
                    bool high = d % 2;
                    if (ranks[d] == MPI_PROC_NULL)
                        continue; // physical neighbors are read directly in stencil()
                    if (d < 2) {
                        int i = high ? nx_ : 1;
                        for (int k = 1; k <= nz_; ++k) {
                            for (int j = 1; j <= ny_; ++j) {
                                int from = color(i, j, k);
                                double value = sol[from][slot(i, j, k)];
                                send[d][(k - 1) * ny_ + j - 1] = value;
                            }
                        }
                    } else if (d < 4) {
                        int j = high ? ny_ : 1;
                        for (int k = 1; k <= nz_; ++k)
                            std::copy_n(sol[c].data() + k * plane + j * pitch, pitch,
                                send[d].data() + (k - 1) * pitch);
                    }
                    const double *src =
                        d < 4 ? send[d].data() : sol[c].data() + (high ? nz_ : 1) * plane + pitch;
                    MPI_Isend(
                        src, lengths[d / 2], MPI_DOUBLE, ranks[d], d, comm3d, &requests[count++]);
                }
                MPI_Waitall(count, requests, MPI_STATUSES_IGNORE);
                for (int d = 0; d < 6; ++d) {
                    if (ranks[d] == MPI_PROC_NULL)
                        continue;
                    bool high = d % 2;
                    if (d < 2) {
                        int ghost = high ? nx_ + 1 : 0;
                        for (int k = 1; k <= nz_; ++k)
                            for (int j = 1; j <= ny_; ++j)
                                sol[color(ghost, j, k)][slot(ghost, j, k)] =
                                    recv[d][(k - 1) * ny_ + j - 1];
                    } else if (d < 4) {
                        int j = high ? ny_ + 1 : 0;
                        for (int k = 1; k <= nz_; ++k)
                            std::copy_n(recv[d].data() + (k - 1) * pitch, pitch,
                                sol[c].data() + k * plane + j * pitch);
                    }
                }
            }

            // The update and the residual use the identical seven-point operator.
            template <bool update, bool norm, bool remote = false, bool from_zero = false>
            double stencil_region(int c, double *residual, int begin, int end, int j_begin,
                int j_end, const Partition *partition = nullptr) {
                const bool packed = remote || compact;
                const int rank = remote ? partition->rank : myid;
                const int jy = remote ? partition->jy : jpy, kz = remote ? partition->kz : kpz;
                const int color_origin =
                    remote ? partition->ix * nx_ + jy * ny_ + kz * nz_ : origin;
                const int low_x = remote ? partition->back : my_back,
                          high_x = remote ? partition->front : my_front;
                int west = remote ? partition->west : my_west,
                    east = remote ? partition->east : my_east;
                int south_rank = remote ? partition->south : my_south,
                    north_rank = remote ? partition->north : my_north;
                double *self = remote ? shared.color(rank, c) : field_data[c];
                double *opp = remote ? shared.color(rank, 1 - c) : field_data[1 - c];
                const double *source =
                    remote ? shared_material.color(rank, c) + 4 * packed_cells : rhs_data(c);
                auto a = active_faces[c], back = active_faces[1 - c];
                if constexpr (remote) {
                    for (int d = 0; d < 4; ++d) {
                        a[d] = shared_material.color(rank, c) + d * packed_cells;
                        back[d] = shared_material.color(rank, 1 - c) + d * packed_cells;
                    }
                }
                double largest = 0.;
                for (int k = begin; k <= end; ++k) {
                    for (int j = j_begin; j <= j_end; ++j) {
                        int row = weight_row(j, k);

                        const int first = 1 + (((color_origin + 1 + j + k) & 1) != c);
                        const int n = (nx_ - first + 2) / 2;
                        const int pos = slot(1, j, k);
                        double *__restrict__ v = self + pos;
                        if constexpr (from_zero) {
                            // All six neighbors are zero on the first color of a new correction.
                            const double *inv = a[3] + pos, *b = source + pos;
#pragma omp simd
                            for (int h = 0; h < n; ++h)
                                v[h] = b[h] * inv[h];
                            continue;
                        }
                        double *other = opp + pos;
                        if (first == 1) {
                            if (low_x == MPI_PROC_NULL)
                                other[-1] = v[0];
                            else if constexpr (npx > 1)
                                if (remote || shared.active())
                                    other[-1] = shared.color(low_x, 1 - c)[slot(nx_, j, k)];
                        }
                        if (first + 2 * (n - 1) == nx_) {
                            const int ghost = (nx_ + 2) / 2 - 1;
                            if (high_x == MPI_PROC_NULL)
                                other[ghost] = v[n - 1];
                            else if constexpr (npx > 1)
                                if (remote || shared.active())
                                    other[ghost] = shared.color(high_x, 1 - c)[slot(1, j, k)];
                        }
                        const double *south = j == 1 - jy * ny_ ? v : other - pitch;
                        const double *north = j == (npy - jy) * ny_ ? v : other + pitch;
                        const double *bottom = k == 1 - kz * nz_ ? v : other - plane;
                        const double *top = k == (npz - kz) * nz_ ? v : other + plane;
                        if (remote || shared.active()) {
                            if (j == 1 && west != MPI_PROC_NULL)
                                south = shared.color(west, 1 - c) + slot(1, ny_, k);
                            if (j == ny_ && east != MPI_PROC_NULL)
                                north = shared.color(east, 1 - c) + slot(1, 1, k);
                            if (k == 1 && south_rank != MPI_PROC_NULL)
                                bottom = shared.color(south_rank, 1 - c) + slot(1, j, nz_);
                            if (k == nz_ && north_rank != MPI_PROC_NULL)
                                top = shared.color(north_rank, 1 - c) + slot(1, j, 1);
                        }
                        const double *left = other - (first == 1);
                        const double *xm, *xp, *ym, *yp, *zm, *zp, *diag;
                        if (packed) {
                            xm = back[0] + pos - (first == 1);
                            xp = a[0] + pos;
                            ym = back[1] + pos - pitch;
                            yp = a[1] + pos;
                            zm = back[2] + pos - plane;
                            zp = a[2] + pos;
                            diag = a[3] + pos;
                        } else {
                            xm = weights.data() + weight_offset[c][row];
                            xp = xm + width;
                            ym = xp + width;
                            yp = ym + width;
                            zm = yp + width;
                            zp = zm + width;
                            diag = zp + width;
                        }
                        const double *b = source + pos;
#pragma omp simd reduction(max : largest)
                        for (int h = 0; h < n; ++h) {
                            double sum;
                            if (packed) {
                                sum = std::fma(xm[h], left[h], xp[h] * left[h + 1]) +
                                    std::fma(ym[h], south[h], yp[h] * north[h]) +
                                    std::fma(zm[h], bottom[h], zp[h] * top[h]);
                            } else
                                sum = xm[h] * left[h] + xp[h] * left[h + 1] + ym[h] * south[h] +
                                    yp[h] * north[h] + zm[h] * bottom[h] + zp[h] * top[h];
                            if constexpr (update) {
                                if (packed)
                                    v[h] = (b[h] - sum) * diag[h];
                                else {
                                    double next = (b[h] - sum) / diag[h];
                                    v[h] += next - v[h];
                                }
                            } else {
                                double r =
                                    b[h] - (sum + (packed ? v[h] / diag[h] : diag[h] * v[h]));
                                if (residual)
                                    residual[pos + h] = r;
                                if constexpr (norm)
                                    largest = std::max(largest, std::abs(r));
                            }
                        }
                    }
                }
                return largest;
            }

            template <bool update, bool norm>
            double stencil_planes(int c, double *residual, int band, int begin, int end) {
                return stencil_region<update, norm>(c, residual, begin, end,
                    1 - std::min(band, halo.below_y), ny_ + std::min(band, halo.above_y));
            }

            // Advance all colors in the interior while each plane is in cache. A layer
            // next to each MPI face is retained at the time level needed by its peer.
            void smooth_interior(int loops, bool start_zero) {
                auto advance = [&](int step, int klo, int khi, int jlo, int jhi) {
                    if (step == 0 && start_zero)
                        stencil_region<true, false, false, true>(1, nullptr, klo, khi, jlo, jhi);
                    else
                        stencil_region<true, false>(1 - (step & 1), nullptr, klo, khi, jlo, jhi);
                };
                struct Range {
                    int ylo, yhi, zlo, zhi;
                };
                std::array<Range, 6> range;
                const int steps = 2 * loops;
                for (int t = 0; t < steps; ++t) {
                    int d = t + 1;
                    range[t] = {1 + d * (my_west != MPI_PROC_NULL),
                        ny_ - d * (my_east != MPI_PROC_NULL), 1 + d * (my_south != MPI_PROC_NULL),
                        nz_ - d * (my_north != MPI_PROC_NULL)};
                }
                for (int wave = 1; wave <= nz_ + steps - 1; ++wave) {
                    for (int t = 0; t < steps; ++t) {
                        auto box = range[t];
                        int k = wave - t;
                        if (k >= box.zlo && k <= box.zhi)
                            advance(t, k, k, box.ylo, box.yhi);
                    }
                }
                // Each remaining band takes one color step, then publishes the
                // completed physical partition faces before its neighbor reads them.
                for (int t = 0; t < steps; ++t) {
                    auto box = range[t];
                    advance(t, 1, box.zlo - 1, 1, ny_);
                    advance(t, box.zlo, box.zhi, 1, box.ylo - 1);
                    advance(t, box.zlo, box.zhi, box.yhi + 1, ny_);
                    advance(t, box.zhi + 1, nz_, 1, ny_);
                    sync_neighbors();
                }
            }

            template <bool update, bool norm>
            double stencil(int c, double *residual, int band = 0) {
                return stencil_planes<update, norm>(c, residual, band,
                    1 - std::min(band, halo.below_z), nz_ + std::min(band, halo.above_z));
            }

            void smooth_block(int block) {
                // At substep t the k+1 plane from t-1 is the last dependency.
                // Complete successive colors while their matrix rows are still in cache.
                int steps = 2 * block;
                for (int wave = 1 - std::min(steps, halo.below_z);
                    wave <= nz_ + std::min(steps, halo.above_z) + steps - 1; ++wave) {
                    for (int t = 0; t < steps; ++t) {
                        int k = wave - t, band = steps - t;
                        if (k >= 1 - std::min(band, halo.below_z) &&
                            k <= nz_ + std::min(band, halo.above_z))
                            stencil_planes<true, false>(1 - (t & 1), nullptr, band, k, k);
                    }
                }
            }

            double global_residual() {
                double a = stencil<false, true>(0, nullptr);
                double b = stencil<false, true>(1, nullptr);
                double local = std::max(a, b), global;
                MPI_Allreduce(&local, &global, 1, MPI_DOUBLE, MPI_MAX, comm3d);
                return global;
            }

            public:
            void prepare(int level, const PressureFaces::Level *faces = nullptr) {
                nx_ = nig(level);
                ny_ = njg(level);
                nz_ = nkg(level);
                // On a tiny coarsest grid, gathering once costs less than two exchanges
                // and a global stopping test on every red/black iteration.
                replicated = level == 1 && nlev > 1 && nprocs > 1 &&
                    static_cast<long long>(nx_) * ny_ * nz_ * nprocs <= 4096 &&
                    (nx_ * npx) % 2 == 0 && (ny_ * npy) % 2 == 0 && (nz_ * npz) % 2 == 0;
                origin = ipx * nx_ + jpy * ny_ + kpz * nz_;
                width = (nx_ + 1) / 2;
                pitch = width + 2;
                int radius = 2 * std::min(3, std::max(nud, nuu)) + 1;
                if (level > 1 && (npx == 1 || (inob == 1 && nx_ % 2 == 0)))
                    shared.prepare(static_cast<std::size_t>(pitch) * (ny_ + 2) * (nz_ + 2));
                if (!shared.active() && !halo.depth && level > 1 && npx == 1 && nprocs > 1 &&
                    radius >= 3 && ny_ >= radius && nz_ >= radius)
                    halo.prepare(ny_, nz_, radius);
                plane = pitch * (ny_ + 2 + halo.below_y + halo.above_y);
                const FArray<double, 1> *coeff[] = {
                    &lwx_mg, &upx_mg, &lwy_mg, &upy_mg, &lwz_mg, &upz_mg, &dig_mg};
                std::vector<double> row(7 * nx_);
                auto read_coeff = [&](int j, int k, double *data) {
                    if (faces) {
                        double *dest[7];
                        for (int d = 0; d < 7; ++d)
                            dest[d] = data + d * nx_;
                        faces->row(j, k, dest);
                    } else {
                        int p = (k * (ny_ + 2) + j) * (nx_ + 2) + 1 + pmg(level);
                        for (int d = 0; d < 7; ++d)
                            std::copy_n(coeff[d]->data() + p, nx_, data + d * nx_);
                    }
                };
                int cells = nx_ * ny_ * nz_;
                for (int c = 0; c < 2; ++c) {
                    auto cells =
                        static_cast<std::size_t>(plane) * (nz_ + 2 + halo.below_z + halo.above_z);
                    if (shared.active())
                        field_data[c] = shared.color(myid, c);
                    else {
                        sol[c].resize(cells);
                        field_data[c] = sol[c].data();
                    }
                    rhs[c].resize(plane * (nz_ + 2 + halo.below_z + halo.above_z));
                    residuals[c].resize(plane * (nz_ + 2 + halo.below_z + halo.above_z));
                }
                if (replicated) {
                    bool first = gathered_index.empty();
                    gathered_index.resize(cells * nprocs);
                    if (first)
                        for (int rank = 0; rank < nprocs; ++rank) {
                            int xyz[3];
                            MPI_Cart_coords(comm3d, rank, 3, xyz);
                            for (int k = 0; k < nz_; ++k)
                                for (int j = 0; j < ny_; ++j)
                                    for (int i = 0; i < nx_; ++i) {
                                        int global =
                                            ((xyz[2] * nz_ + k) * (ny_ * npy) + xyz[1] * ny_ + j) *
                                                (nx_ * npx) +
                                            xyz[0] * nx_ + i;
                                        gathered_index[global] =
                                            rank * cells + (k * ny_ + j) * nx_ + i;
                                    }
                        }
                    static std::vector<double> my_coeff, global_coeff;
                    my_coeff.resize(cells * 7);
                    for (int k = 1; k <= nz_; ++k)
                        for (int j = 1; j <= ny_; ++j) {
                            read_coeff(j, k, row.data());
                            int idx = ((k - 1) * ny_ + j - 1) * nx_;
                            for (int i = 0; i < nx_; ++i)
                                for (int d = 0; d < 7; ++d)
                                    my_coeff[7 * (idx + i) + d] = row[d * nx_ + i];
                        }
                    global_coeff.resize(my_coeff.size() * nprocs);
                    MPI_Allgather(my_coeff.data(), 7 * cells, MPI_DOUBLE, global_coeff.data(),
                        7 * cells, MPI_DOUBLE, comm3d);
                    local.resize(cells);
                    gathered.resize(cells * nprocs);
                    coarse.prepare(global_coeff, gathered_index);
                    return;
                }
                compact = shared.active() && inob == 1;
                if (compact) {
                    const int cells = plane * (nz_ + 2);
                    prepare_balancing();
                    for (int c = 0; c < 2; ++c)
                        for (int d = 0; d < 4; ++d) {
                            if (balanced)
                                active_faces[c][d] =
                                    shared_material.color(myid, c) + d * packed_cells;
                            else {
                                face_weight[c][d].resize(cells);
                                active_faces[c][d] = face_weight[c][d].data();
                            }
                        }
                    for (int k = 1; k <= nz_; ++k)
                        for (int j = 1; j <= ny_; ++j) {
                            read_coeff(j, k, row.data());
                            int base = slot(1, j, k);
                            for (int c = 0; c < 2; ++c) {
                                int start = color(1, j, k) != c;
                                auto &a = active_faces[c];
                                auto &back = active_faces[1 - c];
                                for (int d = 0; d < 4; ++d) {
                                    auto *dst = a[d] + base;
                                    const double *from =
                                        row.data() + (d == 3 ? 6 : 2 * d + 1) * nx_ + start;
#pragma omp simd
                                    for (int h = 0; h < (nx_ - start + 1) / 2; ++h)
                                        dst[h] = d == 3 ? 1. / from[2 * h] : from[2 * h];
                                }
                                if (!start)
                                    back[0][base - 1] = row[0];
                                if (j == 1)
                                    for (int h = 0; h < (nx_ - start + 1) / 2; ++h)
                                        back[1][base - pitch + h] = row[2 * nx_ + start + 2 * h];
                                if (k == 1)
                                    for (int h = 0; h < (nx_ - start + 1) / 2; ++h)
                                        back[2][base - plane + h] = row[4 * nx_ + start + 2 * h];
                            }
                        }
                    return;
                }
                std::map<std::vector<double>, int> known;
                if (inob != 1)
                    weights.clear();
                int rows =
                    (ny_ + halo.below_y + halo.above_y) * (nz_ + halo.below_z + halo.above_z);
                for (auto &offsets : weight_offset)
                    offsets.resize(rows);
                if (inob == 1)
                    weights.resize(static_cast<size_t>(rows) * 2 * 7 * width);
                auto pack_variable = [&](int j, int k, const double *const src[7]) {
                    int row = weight_row(j, k), first = color(1, j, k);
                    int off0 = (first * rows + row) * 7 * width,
                        off1 = ((1 - first) * rows + row) * 7 * width;
                    weight_offset[first][row] = off0;
                    weight_offset[1 - first][row] = off1;
                    for (int d = 0; d < 7; ++d) {
                        double *__restrict__ even = weights.data() + off0 + d * width;
                        double *__restrict__ odd = weights.data() + off1 + d * width;
#pragma omp simd
                        for (int i = 0; i < nx_ / 2; ++i) {
                            even[i] = src[d][2 * i];
                            odd[i] = src[d][2 * i + 1];
                        }
                        if (nx_ & 1)
                            even[nx_ / 2] = src[d][nx_ - 1];
                    }
                };
                auto store_coeff = [&](int j, int k, const double *row) {
                    if (inob == 1) {
                        const double *src[7];
                        for (int d = 0; d < 7; ++d)
                            src[d] = row + d * nx_;
                        pack_variable(j, k, src);
                        return;
                    }
                    for (int c : {0, 1}) {
                        int first = 1 + (color(1, j, k) != c);
                        int row_id = weight_row(j, k);
                        std::vector<double> w(7 * width);
                        for (int d = 0; d < 7; ++d)
                            for (int i = first; i <= nx_; i += 2)
                                w[d * width + (i - 1) / 2] = row[d * nx_ + i - 1];
                        auto entry = known.emplace(w, int(weights.size()));
                        if (entry.second)
                            weights.insert(weights.end(), w.begin(), w.end());
                        weight_offset[c][weight_row(j, k)] = entry.first->second;
                    }
                };
                for (int k = 1; k <= nz_; ++k)
                    for (int j = 1; j <= ny_; ++j) {
                        read_coeff(j, k, row.data());
                        store_coeff(j, k, row.data());
                    }
                if (halo.depth)
                    halo.exchange(7 * nx_, read_coeff, store_coeff);
                const int lengths[] = {ny_ * nz_, pitch * nz_, pitch * ny_};
                for (int d = 0; d < 6; ++d) {
                    send[d].resize(lengths[d / 2]);
                    recv[d].resize(lengths[d / 2]);
                }
            }

            double &value(int i, int j, int k) {
                return field_data[color(i, j, k)][slot(i, j, k)];
            }
            double residual(int i, int j, int k) const {
                return residuals[color(i, j, k)][slot(i, j, k)];
            }

            void release() {
                shared_material.release();
                partitions.clear();
                balanced = balance_checked = false;
                shared.release();
                coarse.release();
            }

            void finish_ghosts() {
                if (shared.active()) {
                    // Prolongation and the final pressure update also need both face colors.
                    if constexpr (npx > 1) {
                        for (int k = 1; k <= nz_; ++k)
                            for (int j = 1; j <= ny_; ++j) {
                                if (my_back != MPI_PROC_NULL)
                                    value(0, j, k) =
                                        shared.color(my_back, color(0, j, k))[slot(nx_, j, k)];
                                if (my_front != MPI_PROC_NULL)
                                    value(nx_ + 1, j, k) =
                                        shared.color(my_front, color(nx_ + 1, j, k))[slot(1, j, k)];
                            }
                    }
                    for (int c = 0; c < 2; ++c) {
                        double *v = field_data[c];
                        for (int k = 1; k <= nz_; ++k) {
                            if (my_west != MPI_PROC_NULL)
                                std::copy_n(shared.color(my_west, c) + slot(1, ny_, k), width,
                                    v + slot(1, 0, k));
                            if (my_east != MPI_PROC_NULL)
                                std::copy_n(shared.color(my_east, c) + slot(1, 1, k), width,
                                    v + slot(1, ny_ + 1, k));
                        }
                        for (int j = 1; j <= ny_; ++j) {
                            if (my_south != MPI_PROC_NULL)
                                std::copy_n(shared.color(my_south, c) + slot(1, j, nz_), width,
                                    v + slot(1, j, 0));
                            if (my_north != MPI_PROC_NULL)
                                std::copy_n(shared.color(my_north, c) + slot(1, j, 1), width,
                                    v + slot(1, j, nz_ + 1));
                        }
                    }
                }
                for (int side = 0; side < 2; ++side) {
                    int x = side ? nx_ + 1 : 0, y = side ? ny_ + 1 : 0, z = side ? nz_ + 1 : 0;
                    int inward = side ? -1 : 1;
                    if ((side ? my_front : my_back) == MPI_PROC_NULL)
                        for (int k = 1; k <= nz_; ++k)
                            for (int j = 1; j <= ny_; ++j)
                                value(x, j, k) = value(x + inward, j, k);
                    if ((side ? my_east : my_west) == MPI_PROC_NULL)
                        for (int k = 1; k <= nz_; ++k)
                            for (int i = 1; i <= nx_; ++i)
                                value(i, y, k) = value(i, y + inward, k);
                    if ((side ? my_north : my_south) == MPI_PROC_NULL)
                        for (int j = 1; j <= ny_; ++j)
                            for (int i = 1; i <= nx_; ++i)
                                value(i, j, z) = value(i, j, z + inward);
                }
                for (int a : {0, 1})
                    for (int b : {0, 1}) {
                        int x = a ? nx_ + 1 : 0, y = b ? ny_ + 1 : 0, z = b ? nz_ + 1 : 0;
                        int da = a ? -1 : 1, db = b ? -1 : 1;
                        for (int k = 1; k <= nz_; ++k)
                            value(x, y, k) = (value(x + da, y, k) + value(x, y + db, k)) * 0.5;
                        for (int j = 1; j <= ny_; ++j)
                            value(x, j, z) = (value(x + da, j, z) + value(x, j, z + db)) * 0.5;
                        y = a ? ny_ + 1 : 0;
                        for (int i = 1; i <= nx_; ++i)
                            value(i, y, z) = (value(i, y + da, z) + value(i, y, z + db)) * 0.5;
                    }
                for (int x : {0, nx_ + 1})
                    for (int y : {0, ny_ + 1})
                        for (int z : {0, nz_ + 1})
                            value(x, y, z) =
                                (value(x == 0 ? 1 : nx_, y, z) + value(x, y == 0 ? 1 : ny_, z) +
                                    value(x, y, z == 0 ? 1 : nz_)) /
                                3.;
            }

            void clear_solution() {
                zero_solution = true;
                fresh_rhs = true;
                for (auto *v : field_data)
                    std::fill_n(v,
                        static_cast<std::size_t>(plane) * (nz_ + 2 + halo.below_z + halo.above_z),
                        0.);
            }

            double start(const FArray<double, 3> &source) {
                clear_solution();
                double largest = 0.;
                for (int k = 1; k <= nz_; ++k)
                    for (int j = 1; j <= ny_; ++j)
                        for (int i = 1; i <= nx_; ++i) {
                            double b = source(i, j, k);
                            rhs_data(color(i, j, k))[slot(i, j, k)] = b;
                            largest = std::max(largest, std::abs(b));
                        }
                return largest;
            }

            void store(FArray<double, 3> &dest) {
                finish_ghosts();
                for (int k = 0; k <= nz_ + 1; ++k)
                    for (int j = 0; j <= ny_ + 1; ++j)
                        for (int i = 0; i <= nx_ + 1; ++i)
                            dest(i, j, k) = value(i, j, k);
            }

            double smooth(int loops, bool bottom, bool norm, bool save_residual = true) {
                if (replicated) {
                    for (int k = 1; k <= nz_; ++k)
                        for (int j = 1; j <= ny_; ++j)
                            for (int i = 1; i <= nx_; ++i)
                                local[((k - 1) * ny_ + j - 1) * nx_ + i - 1] =
                                    rhs[color(i, j, k)][slot(i, j, k)];
                    int cells = local.size();
                    MPI_Allgather(local.data(), cells, MPI_DOUBLE, gathered.data(), cells,
                        MPI_DOUBLE, comm3d);
                    coarse.solve(gathered, gathered_index, loops);
                    // Face ghosts across a partition come directly from the replicated solution.
                    for (int k = 0; k <= nz_ + 1; ++k)
                        for (int j = 0; j <= ny_ + 1; ++j)
                            for (int i = 0; i <= nx_ + 1; ++i)
                                value(i, j, k) = coarse.value(
                                    ipx * nx_ + i - 1, jpy * ny_ + j - 1, kpz * nz_ + k - 1);
                    return 0.;
                }
                if (balanced && !bottom) {
                    // Coefficients and RHS correspond to the current RK substep. A
                    // node-wide barrier publishes them before another rank reads them.
                    if (fresh_rhs) {
                        shared.sync();
                        fresh_rhs = false;
                    }
                    for (int sweep = 0; sweep < loops; ++sweep) {
                        for (int c : {1, 0}) {
                            ++color_epoch;
                            const int rows = ny_ * nz_, batch = std::clamp(rows / 24, 4, 64);
                            // Start on rank-local rows. A worker that finishes
                            // can claim unstarted rows from another partition.
                            for (const auto &partition : partitions) {
                                for (int first = shared_material.claim_rows(
                                         partition.rank, color_epoch, batch, rows);
                                    first < rows; first = shared_material.claim_rows(
                                                      partition.rank, color_epoch, batch, rows)) {
                                    const int past = std::min(rows, first + batch);
                                    while (first < past) {
                                        int k = 1 + first / ny_, j = 1 + first % ny_;
                                        int n = std::min(ny_ - j + 1, past - first);
                                        if (zero_solution && sweep == 0 && c == 1)
                                            stencil_region<true, false, true, true>(
                                                c, nullptr, k, k, j, j + n - 1, &partition);
                                        else
                                            stencil_region<true, false, true>(
                                                c, nullptr, k, k, j, j + n - 1, &partition);
                                        first += n;
                                    }
                                }
                            }
                            shared.sync();
                        }
                    }
                    zero_solution = false;
                } else if (halo.depth) {
                    if (fresh_rhs)
                        exchange_band(rhs);
                    for (int done = 0; done < loops || (done == 0 && loops == 0);) {
                        int block = std::min(loops - done, (halo.depth - 1) / 2);
                        if (!zero_solution)
                            exchange_band(sol);
                        // Shrinking the valid region by one cell per color leaves a
                        // complete face layer for the residual at the end of the block.
                        smooth_block(block);
                        zero_solution = false;
                        if (!block)
                            break;
                        done += block;
                    }
                    fresh_rhs = false;
                } else {
                    const bool start_zero = zero_solution;
                    if (shared.active() && start_zero)
                        sync_neighbors();
                    zero_solution = false;
                    double initial = bottom ? global_residual() : 0.;
                    if (npx == 1 && compact && !bottom && loops >= 2 && loops <= 3 &&
                        4 * loops < std::min(ny_, nz_)) {
                        smooth_interior(loops, start_zero);
                        loops = 0;
                    }
                    for (int n = 0; n < loops; ++n) {
                        for (int c : {1, 0}) {
                            if (compact && start_zero && n == 0 && c == 1)
                                stencil_region<true, false, false, true>(
                                    c, nullptr, 1, nz_, 1, ny_);
                            else
                                stencil<true, false>(c, nullptr);
                            exchange(c);
                        }
                        if (bottom && global_residual() / initial <= 0.1)
                            break;
                    }
                }
                if (!save_residual && !norm)
                    return 0.;
                double largest = 0.;
                for (int c = 0; c < 2; ++c) {
                    double *out = save_residual ? residuals[c].data() : nullptr;
                    double r = norm ? stencil<false, true>(c, out) : stencil<false, false>(c, out);
                    largest = std::max(largest, r);
                }
                return largest;
            }

            void restrict_from(const ColorLevel &fine) {
                clear_solution();
                for (int k = 1; k <= nz_; ++k)
                    for (int j = 1; j <= ny_; ++j)
                        for (int i = 1; i <= nx_; ++i) {
                            int x = 2 * i, y = 2 * j, z = 2 * k;
                            double sum = fine.residual(x, y, z) + fine.residual(x - 1, y, z) +
                                fine.residual(x, y - 1, z) + fine.residual(x - 1, y - 1, z) +
                                fine.residual(x, y, z - 1) + fine.residual(x - 1, y, z - 1) +
                                fine.residual(x, y - 1, z - 1) + fine.residual(x - 1, y - 1, z - 1);
                            rhs_data(color(i, j, k))[slot(i, j, k)] = 0.125 * sum;
                        }
            }

            void prolong_into(ColorLevel &fine) {
                finish_ghosts();
                constexpr double c1 = 27. / 64., c2 = 9. / 64., c3 = 3. / 64., c4 = 1. / 64.;
                for (int k = 0; k <= nz_; ++k)
                    for (int j = 0; j <= ny_; ++j)
                        for (int i = 0; i <= nx_; ++i) {
                            int x = 2 * i, y = 2 * j, z = 2 * k;
                            double a = value(i, j, k), b = value(i + 1, j, k),
                                   c = value(i, j + 1, k), d = value(i + 1, j + 1, k);
                            double e = value(i, j, k + 1), f = value(i + 1, j, k + 1),
                                   g = value(i, j + 1, k + 1), h = value(i + 1, j + 1, k + 1);
                            auto add = [&](int dx, int dy, int dz, double primary, double opposite,
                                           double near, double far) {
                                double &v = fine.value(x + dx, y + dy, z + dz);
                                v = v + c1 * primary + c4 * opposite + c2 * near + c3 * far;
                            };
                            add(0, 0, 0, a, h, b + c + e, d + f + g);
                            add(1, 0, 0, b, g, a + d + f, c + e + h);
                            add(0, 1, 0, c, f, a + d + g, b + e + h);
                            add(1, 1, 0, d, e, b + c + h, a + f + g);
                            add(0, 0, 1, e, d, a + f + g, b + c + h);
                            add(1, 0, 1, f, c, b + e + h, a + d + g);
                            add(0, 1, 1, g, b, c + e + h, a + d + f);
                            add(1, 1, 1, h, a, d + f + g, b + c + e);
                        }
                // Red is visited first and only reads black neighbors.
                fine.zero_solution = false;
                if (fine.balanced)
                    fine.shared.sync();
                else if (!fine.halo.depth) {
                    fine.exchange(0);
                    if (nuu == 0)
                        fine.exchange(1);
                }
            }
        };
        std::array<ColorLevel, nlev> levels;
    } // namespace

    void release_pgs() {
        for (auto &level : levels)
            level.release();
    }

    bool use_packed_pgs() {
        return smth == 2 && !ipd(1) && !ipd(2) && !ipd(3);
    }

    void prepare_nob_pgs(const PressureFaces &faces) {
        for (int il = 1; il <= nlev; ++il) {
            auto view = faces.at(il);
            levels[il - 1].prepare(il, &view);
        }
    }

    void prepare_pgs() {
        if (use_packed_pgs())
            for (int il = 1; il <= nlev; ++il)
                levels[il - 1].prepare(il);
    }

    void solve_pgs(const FArray<double, 3> &source) {
        auto &fine = levels.back();
        double initial = fine.start(source);

        for (vlp = 1;; ++vlp) {
            double local = fine.smooth(nud, nlev == 1, nlev == 1);
            for (int il = nlev - 2; il >= 0; --il) {
                levels[il].restrict_from(levels[il + 1]);
                levels[il].smooth(il == 0 ? 500 : nud, il == 0, false);
            }
            for (int il = 0; il < nlev - 1; ++il) {
                levels[il].prolong_into(levels[il + 1]);
                local = levels[il + 1].smooth(nuu, false, il + 2 == nlev, false);
            }
            if (vlp == 1) {
                // The stopping test first needs the initial norm after this V-cycle.
                double local_norms[] = {initial, local}, global_norms[2];
                MPI_Allreduce(local_norms, global_norms, 2, MPI_DOUBLE, MPI_MAX, comm3d);
                rsdi = global_norms[0];
                rsdf = global_norms[1];
            } else
                MPI_Allreduce(&local, &rsdf, 1, MPI_DOUBLE, MPI_MAX, comm3d);
            if (mg_converged(vlp, rsdi, rsdf))
                break;
        }
        fine.store(fi);
    }
} // namespace modf_mg
