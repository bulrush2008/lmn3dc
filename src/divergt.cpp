#include "grid_metrics.hpp"
#include "lmn3d.hpp"

namespace {
    double thermal_divergence(FArray<double, 3> div) {
        div.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
        const auto &grid = grid_geometry::grid_metrics<0>();
        constexpr int y = nxl + 4, z = y * (nyl + 4);
        double local = 0.;
        for (int k = 1; k <= nzl; ++k)
            for (int j = 1; j <= nyl; ++j) {
                const auto &m = grid.row(j, k);
                const double *t = &tp(1, j, k), *kap = &kc(1, j, k);
#pragma omp simd
                for (int i = 0; i < nxl; ++i) {
                    auto flux = [&](int d, double lower, double upper) {
                        double left = lower * (0.5 * (kap[i - d] + kap[i]));
                        double right = upper * (0.5 * (kap[i] + kap[i + d]));
                        return (left * t[i - d] - (left + right) * t[i]) + right * t[i + d];
                    };
                    double dx = flux(1, m.west[i], m.east[i]), dy = flux(y, m.south[i], m.north[i]),
                           dz = flux(z, m.bottom[i], m.top[i]);
                    div(i + 1, j, k) = (((0. + dx) + dy) + dz) / m.volume[i];
                }
                // Keep the original summation order for the global diffusion integral.
                for (int i = 0; i < nxl; ++i)
                    local += div(i + 1, j, k) * m.volume[i];
            }
        return local;
    }
} // namespace

void divergt(FArray<double, 3> div) {
    div.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
    double local = thermal_divergence(div), mean;
    MPI_Allreduce(&local, &mean, 1, MPI_DOUBLE, MPI_SUM, comm3d);
    mean /= vl;
    double scale = 1. / ((re * pr) * pt);
    for (int k = 1; k <= nzl; ++k)
        for (int j = 1; j <= nyl; ++j)
            for (int i = 1; i <= nxl; ++i)
                div(i, j, k) = (div(i, j, k) - mean) * scale;
}

void pressure_rhs(FArray<double, 3> &rhs, FArray<double, 3> &thermal, double stage_dt) {
    const bool variable = inob == 1;
    MPI_Request reduction;
    double local = 0., mean = 0., scale = 0.;
    if (variable) {
        local = thermal_divergence(thermal);
        MPI_Iallreduce(&local, &mean, 1, MPI_DOUBLE, MPI_SUM, comm3d, &reduction);
        scale = 1. / ((re * pr) * pt);
    }
    // The velocity divergence uses local, already exchanged faces during the reduction.
    divergv(rhs);
    if (variable) {
        MPI_Wait(&reduction, MPI_STATUS_IGNORE);
        mean /= vl;
    }
    const auto &grid = grid_geometry::grid_metrics<0>();
    for (int k = 1; k <= nzl; ++k)
        for (int j = 1; j <= nyl; ++j) {
            const auto &m = grid.row(j, k);
            const double *conduction = &thermal(1, j, k);
            double *out = &rhs(1, j, k);
#pragma omp simd
            for (int i = 0; i < nxl; ++i) {
                double target = variable ? (conduction[i] - mean) * scale : 0.;
                out[i] = ((target - out[i]) / stage_dt) * m.volume[i];
            }
        }
}
