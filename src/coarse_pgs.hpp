#pragma once
#include "lmn3d.hpp"
#include "shared_grid.hpp"

namespace modf_mg {
    // All ranks hold this small grid. Within one of the eight parity classes
    // the six neighbor arrays have constant offsets, including across row breaks.
    class CoarsePgs {
        static constexpr int factor = 1 << (nlev - 1);
        static constexpr int sx = (nxl / factor) * npx / 2, sy = (nyl / factor) * npy / 2,
                             sz = (nzl / factor) * npz / 2;
        static constexpr int plane = sx * sy, cells = plane * sz;
        struct Octant {
            std::vector<double> padded, rhs, coeff, inverse_diagonal, residual;
            std::vector<unsigned char> boundary;
            double *shared_values{};
            double *values() {
                return shared_values ? shared_values : padded.data() + plane;
            }
        };
        std::array<Octant, 8> octants;
        local_mpi::SharedGrid shared;
        std::array<int, 8> owner{};
        int last_class{}, last_point{};
        static constexpr int workers = std::min(4, npx * npy * npz);
        std::array<int, workers> team{};
        std::array<int, 8> begin{}, end{};
        bool configured{}, participating{};

        template <int parity>
        double neighbors(int p, const double *self, const double *x, const double *y,
            const double *z, const double *w, unsigned char walls) const {
            constexpr int dx = (parity & 1) ? 0 : -1;
            constexpr int dy = (parity & 2) ? 0 : -sx;
            constexpr int dz = (parity & 4) ? 0 : -plane;
            // At a physical wall the normal derivative of the correction is zero.
            double xm = !(parity & 1) && (walls & 1) ? self[p] : x[p + dx];
            double xp = (parity & 1) && (walls & 1) ? self[p] : x[p + dx + 1];
            double ym = !(parity & 2) && (walls & 2) ? self[p] : y[p + dy];
            double yp = (parity & 2) && (walls & 2) ? self[p] : y[p + dy + sx];
            double zm = !(parity & 4) && (walls & 4) ? self[p] : z[p + dz];
            double zp = (parity & 4) && (walls & 4) ? self[p] : z[p + dz + plane];
            return w[p] * xm + w[cells + p] * xp + w[2 * cells + p] * ym + w[3 * cells + p] * yp +
                w[4 * cells + p] * zm + w[5 * cells + p] * zp;
        }

        template <int parity, bool update> void apply(int first = 0, int last = cells) {
            auto &o = octants[parity];
            double *__restrict__ v = o.values();
            const double *x = octants[parity ^ 1].values(), *y = octants[parity ^ 2].values(),
                         *z = octants[parity ^ 4].values();
            const double *w = o.coeff.data();
            if constexpr (update) {
                if (!o.inverse_diagonal.empty()) {
#pragma omp simd
                    for (int p = first; p < last; ++p) {
                        double sum = neighbors<parity>(p, v, x, y, z, w, o.boundary[p]);
                        v[p] = (o.rhs[p] - sum) * o.inverse_diagonal[p];
                    }
                    return;
                }
            }
#pragma omp simd
            for (int p = first; p < last; ++p) {
                double sum = neighbors<parity>(p, v, x, y, z, w, o.boundary[p]);
                if constexpr (update)
                    v[p] += (o.rhs[p] - sum) / w[6 * cells + p] - v[p];
                else
                    o.residual[p] = o.rhs[p] - (sum + w[6 * cells + p] * v[p]);
            }
        }
        template <bool update> void apply_all() {
            apply<0, update>();
            apply<3, update>();
            apply<5, update>();
            apply<6, update>();
            apply<1, update>();
            apply<2, update>();
            apply<4, update>();
            apply<7, update>();
        }

        template <int parity> void update_owned() {
            if (begin[parity] < end[parity])
                apply<parity, true>(begin[parity], end[parity]);
        }

        void assign_work() {
            if (configured)
                return;
            const auto &speed = local_mpi::rank_throughputs();
            std::vector<int> ranks(nprocs);
            for (int r = 0; r < nprocs; ++r)
                ranks[r] = r;
            std::stable_sort(
                ranks.begin(), ranks.end(), [&](int a, int b) { return speed[a] > speed[b]; });
            std::copy_n(ranks.begin(), workers, team.begin());
            std::sort(team.begin(), team.end());
            double total = 0.;
            for (int r : team)
                total += speed[r];
            // Contiguous ranges avoid scattering writes across cache lines. For
            // nearly equal rates, keep complete parity classes on their owners.
            bool uniform = !shared.direct() ||
                (4 % workers == 0 && speed[ranks[0]] < 1.15 * speed[ranks[workers - 1]]);
            int start = 0;
            double prefix = 0.;
            for (int w = 0; w < workers; ++w) {
                prefix += speed[team[w]];
                int finish = w + 1 == workers
                    ? 4 * cells
                    : std::clamp(
                          static_cast<int>(std::round((4 * cells * prefix / total) / 8.)) * 8,
                          start, 4 * cells);
                for (int color = 0; color < 2; ++color) {
                    constexpr int parity[2][4] = {{0, 3, 5, 6}, {1, 2, 4, 7}};
                    for (int q = 0; q < 4; ++q) {
                        int p = parity[color][q];
                        owner[p] = team[q % workers];
                        octants[p].shared_values = shared.color(owner[p], color) +
                            (q / workers) * (cells + 2 * plane) + plane;
                        if (team[w] == myid) {
                            participating = true;
                            begin[p] = uniform ? 0 : std::clamp(start - q * cells, 0, cells);
                            end[p] = uniform ? (owner[p] == myid ? cells : 0)
                                             : std::clamp(finish - q * cells, 0, cells);
                        }
                    }
                }
                start = finish;
            }
            configured = true;
        }
        bool cooperate() const {
            if constexpr (npx * npy * npz > 4)
                return shared.direct();
            else
                return shared.active();
        }
        void sync_workers() {
            if constexpr (npx * npy * npz > 4)
                shared.sync_with(team);
            else
                shared.sync();
        }
        void parallel_sweep() {
            update_owned<0>();
            update_owned<3>();
            update_owned<5>();
            update_owned<6>();
            sync_workers();
            update_owned<1>();
            update_owned<2>();
            update_owned<4>();
            update_owned<7>();
            sync_workers();
        }

        template <int parity> bool fails_at(int p, double initial) {
            auto &o = octants[parity];
            const double *v = o.values(), *w = o.coeff.data();
            double sum = neighbors<parity>(p, v, octants[parity ^ 1].values(),
                octants[parity ^ 2].values(), octants[parity ^ 4].values(), w, o.boundary[p]);
            return std::abs(o.rhs[p] - (sum + w[6 * cells + p] * v[p])) / initial > 0.1;
        }
        bool converged(double initial) {
            bool failed;
            switch (last_class) {
            case 0:
                failed = fails_at<0>(last_point, initial);
                break;
            case 1:
                failed = fails_at<1>(last_point, initial);
                break;
            case 2:
                failed = fails_at<2>(last_point, initial);
                break;
            case 3:
                failed = fails_at<3>(last_point, initial);
                break;
            case 4:
                failed = fails_at<4>(last_point, initial);
                break;
            case 5:
                failed = fails_at<5>(last_point, initial);
                break;
            case 6:
                failed = fails_at<6>(last_point, initial);
                break;
            default:
                failed = fails_at<7>(last_point, initial);
                break;
            }
            if (failed)
                return false;
            apply_all<false>();
            double largest = 0.;
            for (int c = 0; c < 8; ++c) {
                const auto &r = octants[c].residual;
                for (int p = 0; p < cells; ++p) {
                    if (std::abs(r[p]) > largest) {
                        largest = std::abs(r[p]);
                        last_class = c;
                        last_point = p;
                    }
                }
            }
            return largest / initial <= 0.1;
        }

        public:
        void prepare(const std::vector<double> &coeff, const std::vector<int> &index) {
            shared.prepare(((4 + workers - 1) / workers) * (cells + 2 * plane));
            if (cooperate())
                assign_work();
            if constexpr (npx * npy * npz > 4)
                if (cooperate() && !participating)
                    return;
            for (auto &o : octants) {
                if (!cooperate())
                    o.padded.resize(cells + 2 * plane);
                o.rhs.resize(cells);
                o.coeff.resize(7 * cells);
                o.residual.resize(cells);
                o.boundary.resize(cells);
            }
            for (int k = 0; k < 2 * sz; ++k)
                for (int j = 0; j < 2 * sy; ++j)
                    for (int i = 0; i < 2 * sx; ++i) {
                        auto &o = octants[(i & 1) + 2 * (j & 1) + 4 * (k & 1)];
                        int p = (k / 2 * sy + j / 2) * sx + i / 2,
                            q = index[(k * 2 * sy + j) * 2 * sx + i];
                        o.boundary[p] = int(i == 0 || i == 2 * sx - 1) +
                            2 * int(j == 0 || j == 2 * sy - 1) + 4 * int(k == 0 || k == 2 * sz - 1);
                        for (int d = 0; d < 7; ++d)
                            o.coeff[d * cells + p] = coeff[7 * q + d];
                    }
            for (auto &o : octants) {
                o.inverse_diagonal.resize(inob == 1 ? cells : 0);
                if (inob == 1) {
#pragma omp simd
                    for (int p = 0; p < cells; ++p)
                        o.inverse_diagonal[p] = 1. / o.coeff[6 * cells + p];
                }
            }
        }

        void solve(const std::vector<double> &gathered, const std::vector<int> &index, int loops) {
            if constexpr (npx * npy * npz > 4)
                if (cooperate() && !participating) {
                    shared.join();
                    return;
                }
            for (int k = 0; k < 2 * sz; ++k)
                for (int j = 0; j < 2 * sy; ++j)
                    for (int i = 0; i < 2 * sx; ++i) {
                        auto &o = octants[(i & 1) + 2 * (j & 1) + 4 * (k & 1)];
                        int p = (k / 2 * sy + j / 2) * sx + i / 2,
                            q = index[(k * 2 * sy + j) * 2 * sx + i];
                        if (!cooperate() || owner[(i & 1) + 2 * (j & 1) + 4 * (k & 1)] == myid)
                            o.values()[p] = 0.;
                        o.rhs[p] = gathered[q];
                    }
            double initial = 0.;
            for (double r : gathered)
                initial = std::max(initial, std::abs(r));
            if (cooperate())
                sync_workers();
            for (int n = 0; n < loops; ++n) {
                if (cooperate())
                    parallel_sweep();
                else
                    apply_all<true>();
                bool done = converged(initial);
                // Every observer must finish reading the stopping residual before
                // the next red sweep overwrites any of its neighbors.
                if (cooperate())
                    sync_workers();
                if (done)
                    break;
            }
            if constexpr (npx * npy * npz > 4)
                if (cooperate())
                    shared.join();
        }

        void release() {
            shared.release();
            configured = participating = false;
        }

        double value(int x, int y, int z) {
            x = std::clamp(x, 0, 2 * sx - 1);
            y = std::clamp(y, 0, 2 * sy - 1);
            z = std::clamp(z, 0, 2 * sz - 1);
            return octants[(x & 1) + 2 * (y & 1) + 4 * (z & 1)]
                .values()[(z / 2 * sy + y / 2) * sx + x / 2];
        }
    };
} // namespace modf_mg
