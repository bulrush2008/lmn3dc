#pragma once
#include "lmn3d.hpp"
#include "shared_grid.hpp"

namespace {
    class AdiWorkspace {
        static constexpr int cells = nxl * nyl * nzl;
        local_mpi::SharedGrid memory;
        std::vector<double> local;
        bool ready{};

        public:
        void prepare() {
            if (ready)
                return;
            memory.prepare(cells);
            if (!memory.active())
                local.resize(2 * cells);
            ready = true;
        }
        bool distributed_lines() const {
            return memory.direct();
        }
        double *data(int rank, int index) {
            return memory.active() ? memory.color(rank, index) : local.data() + index * cells;
        }
        template <std::size_t N> void sync_lines(const std::array<int, N> &ranks) {
            if constexpr (npx * npy * npz > 4)
                memory.sync_with(ranks);
            else
                memory.sync();
        }
        void release() {
            memory.release();
            ready = false;
        }
    };

    inline AdiWorkspace &adi_workspace() {
        static AdiWorkspace ws;
        return ws;
    }

    // Normalized Thomas recurrence. Each line stores one conductance per face.
    // During elimination the lower face slot becomes c-prime and the RHS becomes
    // d-prime. The next face is still intact when the next row is eliminated.
    template <int axis> class VariableSweep {
        static constexpr int ni = axis == 0 ? nyl : nxl, nj = axis == 2 ? nyl : nzl;
        static constexpr int length = axis == 0 ? nxl : axis == 1 ? nyl : nzl;
        static constexpr int parts = axis == 0 ? npx : axis == 1 ? npy : npz;
        static constexpr int lanes = ni % 16 == 0 ? 16 : ni % 8 == 0 ? 8 : ni % 4 == 0 ? 4 : 1;
        static constexpr int blocks = ni * nj / lanes, groups = blocks < 4 ? blocks : 4;
        using Row = std::array<double, lanes>;
        using Block = std::array<Row, length + 1>;
        using Boundary = std::array<Row, 2>;
        std::vector<Block> local;
        local_mpi::SharedGrid memory;
        std::array<int, parts> ranks{};
        std::array<Boundary, blocks> forward_face;
        std::array<Row, blocks> backward_face;
        Block *matrix{};

        static int index(int b, int l, int lane) {
            int slab = b * lanes / ni, m = b * lanes % ni + lane;
            if constexpr (axis == 0)
                return (slab * nyl + m) * nxl + l;
            if constexpr (axis == 1)
                return (slab * nyl + l) * nxl + m;
            return (l * nyl + slab) * nxl + m;
        }
        Block *remote(int rank) const {
            return reinterpret_cast<Block *>(memory.color(rank, 0));
        }

        static Boundary forward(Block &faces, int b, int part, int field, const double *scale,
            double *rhs, const Boundary &before) {
            bool normal = axis == field - 1;
            int low_bc = ibc(2 * axis + 1, field + 1), high_bc = ibc(2 * axis + 2, field + 1);
            Boundary prev = before;
            for (int l = 0; l < length; ++l) {
                bool first = part == 0 && l == 0, second = part * length + l == 1,
                     last = part + 1 == parts && l + 1 == length;
#pragma omp simd
                for (int v = 0; v < lanes; ++v) {
                    int p = index(b, l, v);
                    double s = normal ? scale[p] * (4. / 3.) : scale[p];
                    double lower = -s * faces[l][v], upper = -s * faces[l + 1][v],
                           diag = 1. + s * (faces[l][v] + faces[l + 1][v]);
                    double value = rhs[p];
                    if (first && low_bc == 1) {
                        if (normal) {
                            diag = 1.;
                            upper = 0.;
                            value = 0.;
                        } else {
                            diag -= 2. * lower;
                            upper += lower * (1. / 3.);
                        }
                        lower = 0.;
                    } else if (first && field == 0 && low_bc == 2) {
                        diag += lower;
                        lower = 0.;
                    }
                    if (second && normal && low_bc == 1)
                        lower = 0.;
                    if (last && high_bc == 1) {
                        if (!normal) {
                            diag -= 2. * upper;
                            lower += upper * (1. / 3.);
                        }
                        upper = 0.;
                    } else if (last && field == 0 && high_bc == 2) {
                        diag += upper;
                        upper = 0.;
                    }
                    double inv = 1. / std::fma(-lower, prev[0][v], diag);
                    prev[0][v] = upper * inv;
                    prev[1][v] = std::fma(-lower, prev[1][v], value) * inv;
                    faces[l][v] = prev[0][v];
                    rhs[p] = prev[1][v];
                }
            }
            return prev;
        }

        static Row backward(const Block &f, int b, double *rhs, Row next) {
            for (int l = length - 1; l >= 0; --l)
                for (int v = 0; v < lanes; ++v) {
                    int p = index(b, l, v);
                    next[v] = std::fma(-f[l][v], next[v], rhs[p]);
                    rhs[p] = next[v];
                }
            return next;
        }

        public:
        void prepare_variable() {
            if (matrix)
                return;
            auto &ws = adi_workspace();
            ws.prepare();
            if (ws.distributed_lines() && parts > 1)
                memory.prepare((sizeof(Block) * blocks / sizeof(double) + 1) / 2);
            if (memory.direct()) {
                matrix = remote(myid);
                for (int b = 0; b < blocks; ++b)
                    new (matrix + b) Block;
                int c[] = {ipx, jpy, kpz};
                for (int p = 0; p < parts; ++p) {
                    c[axis] = p;
                    MPI_Cart_rank(comm3d, c, &ranks[p]);
                }
            } else {
                local.resize(blocks);
                matrix = local.data();
            }
        }
        void release() {
            memory.release();
            matrix = nullptr;
        }

        void faces(int j, int k, const double *lower, const double *upper) {
            for (int i = 0; i < nxl; ++i) {
                int l = axis == 0 ? i : axis == 1 ? j - 1 : k - 1;
                int line = axis == 0 ? (k - 1) * nyl + j - 1
                    : axis == 1      ? (k - 1) * nxl + i
                                     : (j - 1) * nxl + i;
                Block &f = matrix[line / lanes];
                f[l][line % lanes] = lower[i];
                if (l + 1 == length)
                    f[length][line % lanes] = upper[i];
            }
        }

        // Complete this set of local x-lines while its RHS and face data are hot.
        void finish_x_rows(int j, int k, int field, double *rhs) {
            static_assert(axis == 0 && parts == 1);
            if (j % lanes)
                return;
            int block = ((k - 1) * nyl + j - lanes) / lanes;
            forward(matrix[block], block, 0, field, adi_workspace().data(myid, 1), rhs, {});
            backward(matrix[block], block, rhs, {});
        }

        void solve(int field, double *rhs) {
            auto &ws = adi_workspace();
            const double *scale = ws.data(myid, 1);
            int part = axis == 0 ? ipx : axis == 1 ? jpy : kpz;
            if constexpr (parts == 1) {
                for (int b = 0; b < blocks; ++b) {
                    forward(matrix[b], b, 0, field, scale, rhs, {});
                    backward(matrix[b], b, rhs, {});
                }
                return;
            }
            if (memory.direct()) {
                // Ranks sharing a node divide complete global lines among themselves.
                // The stage workspace is common to all three coordinate sweeps.
                // Faster cores claim more independent blocks. The counter is
                // private to this pencil and is reset before publishing the stage.
                constexpr int batch = std::max(1, std::min(4, blocks / (8 * parts)));
                if (part == 0)
                    memory.reset_blocks();
                ws.sync_lines(ranks);
                for (int begin = memory.claim_blocks(ranks[0], batch); begin < blocks;
                    begin = memory.claim_blocks(ranks[0], batch)) {
                    for (int b = begin; b < std::min(begin + batch, blocks); ++b) {
                        Boundary pair{};
                        for (int p = 0; p < parts; ++p)
                            pair = forward(remote(ranks[p])[b], b, p, field, ws.data(ranks[p], 1),
                                ws.data(ranks[p], 0), pair);
                        Row next{};
                        for (int p = parts - 1; p >= 0; --p)
                            next = backward(remote(ranks[p])[b], b, ws.data(ranks[p], 0), next);
                    }
                }
                ws.sync_lines(ranks);
                return;
            }
            int low = axis == 0 ? my_back : axis == 1 ? my_west : my_south;
            int high = axis == 0 ? my_front : axis == 1 ? my_east : my_north;
            bool first = low == MPI_PROC_NULL, last = high == MPI_PROC_NULL;
            MPI_Request pending[2][groups], sends[2 * groups];
            int ns = 0;
            for (int g = 0; g < groups; ++g) {
                int begin = g * blocks / groups, n = ((g + 1) * blocks / groups - begin) * lanes;
                if (!first)
                    MPI_Irecv(forward_face[begin][0].data(), 2 * n, MPI_DOUBLE, low, 0, comm3d,
                        &pending[0][g]);
                if (!last)
                    MPI_Irecv(backward_face[begin].data(), n, MPI_DOUBLE, high, 1, comm3d,
                        &pending[1][g]);
            }
            auto finish = [&](int g) {
                int begin = g * blocks / groups, end = (g + 1) * blocks / groups;
                if (!last)
                    MPI_Wait(&pending[1][g], MPI_STATUS_IGNORE);
                for (int b = begin; b < end; ++b)
                    backward_face[b] = backward(matrix[b], b, rhs, last ? Row{} : backward_face[b]);
                if (!first)
                    MPI_Isend(backward_face[begin].data(), (end - begin) * lanes, MPI_DOUBLE, low,
                        1, comm3d, &sends[ns++]);
            };
            for (int g = 0; g < groups; ++g) {
                int begin = g * blocks / groups, end = (g + 1) * blocks / groups;
                if (!first)
                    MPI_Wait(&pending[0][g], MPI_STATUS_IGNORE);
                for (int b = begin; b < end; ++b)
                    forward_face[b] = forward(matrix[b], b, part, field, scale, rhs,
                        first ? Boundary{} : forward_face[b]);
                if (last)
                    finish(g);
                else
                    MPI_Isend(forward_face[begin][0].data(), 2 * (end - begin) * lanes, MPI_DOUBLE,
                        high, 0, comm3d, &sends[ns++]);
            }
            if (!last)
                for (int g = 0; g < groups; ++g)
                    finish(g);
            MPI_Waitall(ns, sends, MPI_STATUSES_IGNORE);
        }
    };

    template <int axis> VariableSweep<axis> &variable_sweep() {
        static VariableSweep<axis> sweep;
        return sweep;
    }
} // namespace
