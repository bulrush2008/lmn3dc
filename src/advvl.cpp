#include "lmn3d.hpp"
#include "stage_faces.hpp"

namespace {
    template <bool variable, bool gradient> void project(int stage, const StageFaces *faces) {
        const double dt = (alph_rk(stage) + beta_rk(stage)) * ht;
        static const auto inv_dx = [] {
            std::array<double, nxl> inv;
            for (int i = 0; i < nxl; ++i)
                inv[i] = 1. / hxil(2 * i + 1);
            return inv;
        }();
        for (int k = 1; k <= nzl; ++k)
            for (int j = 1; j <= nyl; ++j) {
                const double *p = &fi(1, j, k), *pm_y = &fi(1, j - 1, k), *pm_z = &fi(1, j, k - 1);
                const double *r = &ro(1, j, k), *rm_y = &ro(1, j - 1, k), *rm_z = &ro(1, j, k - 1);
                double *u = &ux(1, j, k), *v = &vy(1, j, k), *w = &wz(1, j, k);
                double *x = &px(1, j, k), *y = &py(1, j, k), *z = &pz(1, j, k);
                const double *rx = nullptr, *ry = nullptr, *rz = nullptr;
                const double hy = hetl(2 * j - 1), hz = hzel(2 * k - 1);
                const double inv_dy = 1. / hy, inv_dz = 1. / hz;
                if constexpr (variable)
                    if (faces) {
                        int row = StageFaces::row(j, k);
                        rx = faces->inverse_density[0].data() + row;
                        ry = faces->inverse_density[1].data() + row;
                        rz = faces->inverse_density[2].data() + row;
                    }
#pragma omp simd
                for (int i = 0; i < nxl; ++i) {
                    double dx = p[i] - p[i - 1], dy = p[i] - pm_y[i], dz = p[i] - pm_z[i];
                    double gx = dt * dx, gy = dt * dy, gz = dt * dz;
                    if constexpr (variable) {
                        if (faces) {
                            gx *= rx[i];
                            gy *= ry[i];
                            gz *= rz[i];
                        } else {
                            gx /= (r[i - 1] + r[i]) * 0.5;
                            gy /= (rm_y[i] + r[i]) * 0.5;
                            gz /= (rm_z[i] + r[i]) * 0.5;
                        }
                    }
                    if constexpr (variable) {
                        u[i] -= gx * inv_dx[i];
                        v[i] -= gy * inv_dy;
                        w[i] -= gz * inv_dz;
                    } else {
                        u[i] -= gx / hxil(2 * i + 1);
                        v[i] -= gy / hy;
                        w[i] -= gz / hz;
                    }
                    if constexpr (gradient) {
                        x[i] += dx;
                        y[i] += dy;
                        z[i] += dz;
                    }
                }
            }
    }
} // namespace

void advvl(int stage, bool gradient, const StageFaces *faces) {
    if (inob == 0) {
        if (gradient)
            project<false, true>(stage, faces);
        else
            project<false, false>(stage, faces);
    } else {
        if (gradient)
            project<true, true>(stage, faces);
        else
            project<true, false>(stage, faces);
    }
}
