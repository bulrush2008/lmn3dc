#pragma once
#include "lmn3d.hpp"

// Material data on the staggered faces and edges for one RK stage.
struct StageFaces {
    static constexpr int pitch = nxl + 1, plane = pitch * (nyl + 1), cells = plane * (nzl + 1);
    std::array<std::vector<double>, 3> inverse_density, edge_viscosity;
    static int row(int j, int k) {
        return (k - 1) * plane + (j - 1) * pitch;
    }
    void refresh() {
        for (auto &r : inverse_density)
            r.resize(cells);
        for (auto &m : edge_viscosity)
            m.resize(cells);
        constexpr int y = nxl + 4, z = y * (nyl + 4);
        for (int k = 1; k <= nzl + 1; ++k)
            for (int j = 1; j <= nyl + 1; ++j) {
                const double *r = &ro(1, j, k), *m = &mu(1, j, k);
                int p = row(j, k);
#pragma omp simd
                for (int i = 0; i <= nxl; ++i) {
                    inverse_density[0][p + i] = 2. / (r[i - 1] + r[i]);
                    inverse_density[1][p + i] = 2. / (r[i - y] + r[i]);
                    inverse_density[2][p + i] = 2. / (r[i - z] + r[i]);
                    edge_viscosity[0][p + i] = 0.25 * (m[i - 1 - y] + m[i - y] + m[i - 1] + m[i]);
                    edge_viscosity[1][p + i] = 0.25 * (m[i - 1 - z] + m[i - z] + m[i - 1] + m[i]);
                    edge_viscosity[2][p + i] = 0.25 * (m[i - y - z] + m[i - z] + m[i - y] + m[i]);
                }
            }
    }
};
