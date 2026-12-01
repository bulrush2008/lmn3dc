#pragma once
#include "lmn3d.hpp"
#include "shared_grid.hpp"
#include "stage_faces.hpp"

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
            if constexpr (npx > 2 || npy > 2 || npz > 2)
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
        static constexpr int lanes = axis != 0 && parts <= 2 && ni % 32 == 0 ? 32
            : ni % 16 == 0                                                   ? 16
            : ni % 8 == 0                                                    ? 8
            : ni % 4 == 0                                                    ? 4
                                                                             : 1;
        static constexpr int blocks = ni * nj / lanes, groups = blocks < 4 ? blocks : 4;
        using Row = std::array<double, lanes>;
        using Block = std::array<Row, length + 1>;
        using Boundary = std::array<Row, 2>;
        std::vector<Block> local;
        local_mpi::SharedGrid memory;
        std::array<int, parts> ranks{};
        std::array<Boundary, blocks> forward_face;
        std::array<Row, blocks> backward_face;
        std::vector<Boundary> peer_face;
        Block *matrix{};
        int edge_bank{};

        struct Geometry {
            std::array<double, length + 1> inv_gap;
            std::array<double, (parts <= 2 ? length : parts * length)> inv_width;
            explicit Geometry(bool normal) {
                const auto &h = axis == 0 ? hxil : axis == 1 ? hetl : hzel;
                for (int l = 0; l <= length; ++l) {
                    int center = 2 * (l + 1) - normal;
                    inv_gap[l] = 1. / h(center - 1);
                    if constexpr (parts <= 2)
                        if (l < length)
                            inv_width[l] = 1. / h(center);
                }
                if constexpr (parts > 2) {
                    const auto &global = axis == 0 ? hxi : axis == 1 ? het : hze;
                    for (int l = 0; l < parts * length; ++l)
                        inv_width[l] = 1. / global(2 * (l + 1) - normal);
                }
            }
        };
        struct Material {
            const double *base;
            const Geometry *geometry;
            int row, plane;
            bool thermal;
        };
        static Material material(int field, const StageFaces *faces) {
            static const Geometry centered(false), staggered(true);
            constexpr int row = nxl + 4, plane = row * (nyl + 4);
            if (field == 0)
                return {&kc(1, 1, 1), &centered, row, plane, true};
            if (field == axis + 1)
                return {&mu(1 - (axis == 0), 1 - (axis == 1), 1 - (axis == 2)), &staggered, row,
                    plane, false};
            return {faces->edge_viscosity[field + axis - 2].data(), &centered, StageFaces::pitch,
                StageFaces::plane, false};
        }

        // A sweep needs only the transverse-area-free conductance. Form the next
        // face in the same vector loop that eliminates its neighboring equation.
        struct LineFaces {
            const double *first;
            int step, lane;
            bool thermal;
            double get(int l, int v) const {
                const double *p = first + l * step + v * lane;
                return thermal ? 0.5 * (p[-step] + p[0]) : p[0];
            }
        };
        static LineFaces line_faces(int b, const Material &m) {
            int slab = b * lanes / ni, first = b * lanes % ni;
            int offset = axis == 0 ? slab * m.plane + first * m.row
                : axis == 1        ? slab * m.plane + first
                                   : slab * m.row + first;
            return {m.base + offset,
                axis == 0       ? 1
                    : axis == 1 ? m.row
                                : m.plane,
                axis == 0 ? m.row : 1, m.thermal};
        }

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

        template <bool reverse = false>
        static Boundary forward(Block &faces, int b, int part, int field, const double *scale,
            double *rhs, const Boundary &before, const Material &m) {
            bool normal = axis == field - 1;
            int low_bc = ibc(2 * axis + 1, field + 1), high_bc = ibc(2 * axis + 2, field + 1);
            Boundary prev = before;
            Row carry;
            LineFaces input{};
            if constexpr (parts <= 2) {
                input = line_faces(b, m);
                constexpr int start = reverse ? length : 0;
#pragma omp simd
                for (int v = 0; v < lanes; ++v)
                    carry[v] = input.get(start, v) * m.geometry->inv_gap[start];
            }
            for (int t = 0; t < length; ++t) {
                int l = reverse ? length - 1 - t : t;
                bool first = part == 0 && l == 0, second = part * length + l == 1,
                     last = part + 1 == parts && l + 1 == length;
#pragma omp simd
                for (int v = 0; v < lanes; ++v) {
                    int p = index(b, l, v);
                    double s = normal ? scale[p] * (4. / 3.) : scale[p];
                    s *= m.geometry->inv_width[(parts <= 2 ? 0 : part * length) + l];
                    double low_face, high_face;
                    if constexpr (parts <= 2) {
                        int next = reverse ? l : l + 1;
                        double incoming = input.get(next, v) * m.geometry->inv_gap[next];
                        low_face = reverse ? incoming : carry[v];
                        high_face = reverse ? carry[v] : incoming;
                        carry[v] = incoming;
                    } else {
                        low_face = faces[l][v];
                        high_face = faces[l + 1][v];
                    }
                    double lower = -s * low_face, upper = -s * high_face,
                           diag = 1. + s * (low_face + high_face);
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
                    if constexpr (reverse)
                        std::swap(lower, upper);
                    double inv = 1. / std::fma(-lower, prev[0][v], diag);
                    prev[0][v] = upper * inv;
                    prev[1][v] = std::fma(-lower, prev[1][v], value) * inv;
                    faces[l + reverse][v] = prev[0][v];
                    rhs[p] = prev[1][v];
                }
            }
            return prev;
        }

        template <bool reverse = false>
        static Row backward(const Block &f, int b, double *rhs, Row next) {
            for (int t = length - 1; t >= 0; --t) {
                int l = reverse ? length - 1 - t : t;
#pragma omp simd
                for (int v = 0; v < lanes; ++v) {
                    int p = index(b, l, v);
                    next[v] = std::fma(-f[l + reverse][v], next[v], rhs[p]);
                    rhs[p] = next[v];
                }
            }
            return next;
        }

        // Eliminate towards the interface on both ranks. Only two numbers per
        // line cross the MPI boundary, and both ranks back-substitute locally.
        template <bool reverse>
        void solve_pair(int field, const double *scale, double *rhs, int peer, const Material &m) {
            for (int b = 0; b < blocks; ++b) {
                forward_face[b] =
                    forward<reverse>(matrix[b], b, reverse ? 1 : 0, field, scale, rhs, {}, m);
            }
            if (memory.direct()) {
                // Alternate buffers so the next sweep can publish while its peer
                // finishes reading this one. This window belongs to a single axis.
                std::memcpy(
                    memory.color(myid, edge_bank), forward_face.data(), sizeof(forward_face));
                memory.sync_with(std::array<int, 1>{peer});
                std::memcpy(peer_face.data(), memory.color(peer, edge_bank), sizeof(forward_face));
                edge_bank ^= 1;
            } else {
                MPI_Sendrecv(forward_face.data(), 2 * blocks * lanes, MPI_DOUBLE, peer, 0,
                    peer_face.data(), 2 * blocks * lanes, MPI_DOUBLE, peer, 0, comm3d,
                    MPI_STATUS_IGNORE);
            }
            for (int b = 0; b < blocks; ++b) {
                const auto &own = forward_face[b], &other = peer_face[b];
                Row next;
#pragma omp simd
                for (int v = 0; v < lanes; ++v) {
                    // x_peer = d_peer - c_peer * x_own and conversely.
                    next[v] = std::fma(-other[0][v], own[1][v], other[1][v]) /
                        std::fma(-other[0][v], own[0][v], 1.);
                }
                backward<reverse>(matrix[b], b, rhs, next);
            }
        }

        public:
        void prepare_variable() {
            if (matrix)
                return;
            auto &ws = adi_workspace();
            ws.prepare();
            if constexpr (parts == 2) {
                peer_face.resize(blocks);
                memory.prepare(2 * blocks * lanes);
            }
            if (ws.distributed_lines() && parts > 2)
                memory.prepare((sizeof(Block) * blocks / sizeof(double) + 1) / 2);
            if (parts > 2 && memory.direct()) {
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
            edge_bank = 0;
        }

        void solve(int field, double *rhs, const StageFaces *faces) {
            prepare_variable();
            auto &ws = adi_workspace();
            const double *scale = ws.data(myid, 1);
            const Material m = material(field, faces);
            if constexpr (parts > 2) {
                // A rank may eliminate another partition's segment of a long line.
                // Publish its face conductances together with its local RHS.
                for (int b = 0; b < blocks; ++b) {
                    const auto input = line_faces(b, m);
                    for (int l = 0; l <= length; ++l) {
#pragma omp simd
                        for (int v = 0; v < lanes; ++v)
                            matrix[b][l][v] = input.get(l, v) * m.geometry->inv_gap[l];
                    }
                }
            }
            int part = axis == 0 ? ipx : axis == 1 ? jpy : kpz;
            int low = axis == 0 ? my_back : axis == 1 ? my_west : my_south;
            int high = axis == 0 ? my_front : axis == 1 ? my_east : my_north;
            if constexpr (parts == 2) {
                if (part == 0)
                    solve_pair<false>(field, scale, rhs, high, m);
                else
                    solve_pair<true>(field, scale, rhs, low, m);
                return;
            }
            if constexpr (parts == 1) {
                for (int b = 0; b < blocks; ++b) {
                    forward(matrix[b], b, 0, field, scale, rhs, {}, m);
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
                                ws.data(ranks[p], 0), pair, m);
                        Row next{};
                        for (int p = parts - 1; p >= 0; --p)
                            next = backward(remote(ranks[p])[b], b, ws.data(ranks[p], 0), next);
                    }
                }
                ws.sync_lines(ranks);
                return;
            }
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
                        first ? Boundary{} : forward_face[b], m);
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
