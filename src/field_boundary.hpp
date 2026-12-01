#pragma once
#include "lmn3d.hpp"

namespace boundary {
    template <int axis>
    void exchange_faces(const FArray<double, 3> &values, FArray<double, 2> &low_buffer,
        FArray<double, 2> &high_buffer) {
        constexpr int length = axis == 0 ? nxl : axis == 1 ? nyl : nzl;
        constexpr int width = axis == 0 ? nyl : nxl, rows = axis == 2 ? nyl : nzl;
        const int peer[] = {axis == 0 ? my_back
                : axis == 1           ? my_west
                                      : my_south,
            axis == 0       ? my_front
                : axis == 1 ? my_east
                            : my_north};
        if (peer[0] == MPI_PROC_NULL && peer[1] == MPI_PROC_NULL)
            return;
        static std::array<std::array<double, width * rows>, 2> send;
        MPI_Request requests[4];
        int pending = 0;
        for (int side = 0; side < 2; ++side) {
            if (peer[side] == MPI_PROC_NULL)
                continue;
            auto &recv = side ? high_buffer : low_buffer;
            MPI_Irecv(recv.data(), width * rows, MPI_DOUBLE, peer[side], 1 - side, comm3d,
                &requests[pending++]);
            int inside = side ? length : 1;
            for (int r = 0; r < rows; ++r) {
                double *out = send[side].data() + r * width;
                if constexpr (axis == 0) {
                    for (int j = 0; j < width; ++j)
                        out[j] = values(inside, j + 1, r + 1);
                } else if constexpr (axis == 1)
                    std::copy_n(&values(1, inside, r + 1), width, out);
                else
                    std::copy_n(&values(1, r + 1, inside), width, out);
            }
            MPI_Isend(send[side].data(), width * rows, MPI_DOUBLE, peer[side], side, comm3d,
                &requests[pending++]);
        }
        MPI_Waitall(pending, requests, MPI_STATUSES_IGNORE);
    }

    // Face ghosts are ready on entry. First fill the two z-edge lines on each y
    // side. The x-side exchange can then carry its four corners in the same message.
    template <int axis, class Visit> void edge_points(Visit visit) {
        int p = 0;
        if constexpr (axis == 1) {
            for (int k : {0, nzl + 1})
                for (int i = 1; i <= nxl; ++i)
                    visit(p++, i, 0, k);
        } else {
            for (int k : {0, nzl + 1})
                for (int j = 0; j <= nyl + 1; ++j)
                    visit(p++, 0, j, k);
            for (int j : {0, nyl + 1})
                for (int k = 1; k <= nzl; ++k)
                    visit(p++, 0, j, k);
        }
    }

    template <int field, int axis> void exchange_edges(FArray<double, 3> &values) {
        constexpr int length = axis == 1 ? nyl : nxl;
        constexpr int count = axis == 1 ? 2 * nxl : 2 * (nyl + nzl) + 4;
        const int peer[] = {axis == 1 ? my_west : my_back, axis == 1 ? my_east : my_front};
        const auto stride = axis == 0 ? 1 : &values(0, 1, 0) - &values(0, 0, 0);
        std::array<std::array<double, count>, 2> send, recv;
        MPI_Request requests[4];
        int pending = 0;
        for (int side = 0; side < 2; ++side) {
            int inside = side ? length : 1;
            if (peer[side] == MPI_PROC_NULL) {
                const int wall = 2 * axis + side + 1, offset = side ? length + 1 : 0;
                const auto inward = side ? -stride : stride;
                edge_points<axis>([&](int, int i, int j, int k) {
                    double *ghost = &values(i, j, k) + offset * stride;
                    if constexpr (field == 0) {
                        *ghost = ibc(wall, 1) == 1 ? (8. / 3.) * xbc(wall, 1) - 2. * ghost[inward] +
                                (1. / 3.) * ghost[2 * inward]
                                                   : ghost[inward];
                    } else if constexpr (field == axis + 1) {
                        *ghost = side ? 0. : -ghost[2 * inward];
                    } else {
                        *ghost = -2. * ghost[inward] + (1. / 3.) * ghost[2 * inward];
                    }
                });
                continue;
            }
            MPI_Irecv(recv[side].data(), count, MPI_DOUBLE, peer[side], 1 - side, comm3d,
                &requests[pending++]);
            edge_points<axis>([&](int p, int i, int j, int k) {
                send[side][p] = *(&values(i, j, k) + inside * stride);
            });
            MPI_Isend(send[side].data(), count, MPI_DOUBLE, peer[side], side, comm3d,
                &requests[pending++]);
        }
        if (!pending)
            return;
        MPI_Waitall(pending, requests, MPI_STATUSES_IGNORE);
        for (int side = 0; side < 2; ++side) {
            if (peer[side] == MPI_PROC_NULL)
                continue;
            int offset = side ? length + 1 : 0;
            edge_points<axis>([&](int p, int i, int j, int k) {
                *(&values(i, j, k) + offset * stride) = recv[side][p];
            });
        }
    }

    template <int field> void fill_edges(FArray<double, 3> &values) {
        exchange_edges<field, 1>(values);
        exchange_edges<field, 0>(values);
    }
} // namespace boundary
