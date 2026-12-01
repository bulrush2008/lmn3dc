#pragma once
#include "lmn3d.hpp"

namespace boundary {
    // The following momentum equation only reads the lower tangential faces of
    // an already advanced component. Divergence reads its upper normal face.
    template <int component, int axis> void provisional_face(FArray<double, 3> &q) {
        constexpr bool normal = component == axis;
        constexpr int length = axis == 0 ? nxl : axis == 1 ? nyl : nzl;
        constexpr int width = axis == 0 ? nyl + (component == 1) : nxl;
        constexpr int rows = axis == 2 ? nyl : nzl + (!normal && component == 2);
        const int low = axis == 0 ? my_back : axis == 1 ? my_west : my_south;
        const int high = axis == 0 ? my_front : axis == 1 ? my_east : my_north;
        auto face = [&](int pos, int i, int j) -> double & {
            if constexpr (axis == 0)
                return q(pos, i + 1, j + 1);
            if constexpr (axis == 1)
                return q(i + 1, pos, j + 1);
            return q(i + 1, j + 1, pos);
        };
        if (normal && low == MPI_PROC_NULL)
            for (int j = 0; j < rows; ++j)
                for (int i = 0; i < width; ++i)
                    face(1, i, j) = 0.;
        const int source = normal ? high : low, dest = normal ? low : high;
        static std::vector<double> send, recv;
        if (source != MPI_PROC_NULL)
            recv.resize(width * rows);
        if (dest != MPI_PROC_NULL) {
            send.resize(width * rows);
            for (int j = 0; j < rows; ++j)
                for (int i = 0; i < width; ++i)
                    send[j * width + i] = face(normal ? 1 : length, i, j);
        }
        if (source != MPI_PROC_NULL || dest != MPI_PROC_NULL)
            MPI_Sendrecv(send.data(), send.size(), MPI_DOUBLE, dest, 0, recv.data(), recv.size(),
                MPI_DOUBLE, source, 0, comm3d, MPI_STATUS_IGNORE);
        for (int j = 0; j < rows; ++j)
            for (int i = 0; i < width; ++i) {
                double &ghost = face(normal ? length + 1 : 0, i, j);
                if (source != MPI_PROC_NULL)
                    ghost = recv[j * width + i];
                else if constexpr (normal)
                    ghost = 0.;
                else
                    ghost = -2. * face(1, i, j) + (1. / 3.) * face(2, i, j);
            }
    }

    template <int component> void provisional_velocity(FArray<double, 3> &q) {
        provisional_face<component, component>(q);
        if constexpr (component == 2)
            provisional_face<component, 1>(q);
        if constexpr (component >= 1)
            provisional_face<component, 0>(q);
    }
} // namespace boundary
