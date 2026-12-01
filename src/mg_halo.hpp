#pragma once
#include "lmn3d.hpp"

namespace modf_mg {
    // Rectangular face and edge strips for redundant stencil updates in y and z.
    // Adjacent subdomains exchange the initial stencil data once per group of sweeps.
    class SweepHalo {
        struct Box {
            int rank, sj, sk, rj, rk, nj, nk;
            std::vector<double> send, recv;
        };
        std::vector<Box> boxes;

        public:
        int depth{}, below_y{}, above_y{}, below_z{}, above_z{};
        void prepare(int ny_local, int nz_local, int radius) {
            depth = radius;
            below_y = jpy > 0 ? depth : 0;
            above_y = jpy + 1 < npy ? depth : 0;
            below_z = kpz > 0 ? depth : 0;
            above_z = kpz + 1 < npz ? depth : 0;
            for (int dz = -1; dz <= 1; ++dz)
                for (int dy = -1; dy <= 1; ++dy) {
                    if ((!dy && !dz) || jpy + dy < 0 || jpy + dy >= npy || kpz + dz < 0 ||
                        kpz + dz >= npz)
                        continue;
                    int coord[] = {ipx, jpy + dy, kpz + dz}, rank;
                    MPI_Cart_rank(comm3d, coord, &rank);
                    boxes.push_back(
                        {rank, dy > 0 ? ny_local - depth + 1 : 1, dz > 0 ? nz_local - depth + 1 : 1,
                            dy < 0       ? 1 - depth
                                : dy > 0 ? ny_local + 1
                                         : 1,
                            dz < 0       ? 1 - depth
                                : dz > 0 ? nz_local + 1
                                         : 1,
                            dy ? depth : ny_local, dz ? depth : nz_local, {}, {}});
                }
        }
        template <class Pack, class Unpack> void exchange(int width, Pack pack, Unpack unpack) {
            MPI_Request requests[16];
            int count = 0;
            for (auto &box : boxes) {
                int size = box.nj * box.nk * width;
                box.recv.resize(size);
                MPI_Irecv(
                    box.recv.data(), size, MPI_DOUBLE, box.rank, 0, comm3d, &requests[count++]);
            }
            for (auto &box : boxes) {
                int size = box.nj * box.nk * width;
                box.send.resize(size);
                for (int k = 0; k < box.nk; ++k)
                    for (int j = 0; j < box.nj; ++j)
                        pack(box.sj + j, box.sk + k, box.send.data() + (k * box.nj + j) * width);
                MPI_Isend(
                    box.send.data(), size, MPI_DOUBLE, box.rank, 0, comm3d, &requests[count++]);
            }
            MPI_Waitall(count, requests, MPI_STATUSES_IGNORE);
            for (auto &box : boxes)
                for (int k = 0; k < box.nk; ++k)
                    for (int j = 0; j < box.nj; ++j)
                        unpack(box.rj + j, box.rk + k, box.recv.data() + (k * box.nj + j) * width);
        }
    };
} // namespace modf_mg
