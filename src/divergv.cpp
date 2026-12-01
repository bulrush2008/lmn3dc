#include "grid_metrics.hpp"
#include "lmn3d.hpp"

void divergv(FArray<double, 3> div) {
    div.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
    const auto &grid = grid_geometry::grid_metrics<0>();
    for (int k = 1; k <= nzl; ++k)
        for (int j = 1; j <= nyl; ++j) {
            const auto &m = grid.row(j, k);
            const double *u = &ux(1, j, k), *v = &vy(1, j, k), *vn = &vy(1, j + 1, k);
            const double *w = &wz(1, j, k), *wt = &wz(1, j, k + 1);
#pragma omp simd
            for (int i = 0; i < nxl; ++i) {
                double x = (u[i + 1] * m.dy) * m.dz - (u[i] * m.dy) * m.dz;
                double y = (vn[i] * m.dz) * m.dx[i] - (v[i] * m.dz) * m.dx[i];
                double z = (wt[i] * m.dx[i]) * m.dy - (w[i] * m.dx[i]) * m.dy;
                div(i + 1, j, k) = (((0. + x) + y) + z) / m.volume[i];
            }
        }
}
