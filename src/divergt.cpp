#include "grid_metrics.hpp"
#include "lmn3d.hpp"

namespace {
    using grid_geometry::CellMetrics;
    constexpr int row_stride = nxl + 4, plane_stride = row_stride * (nyl + 4);

    inline double net_heat(const CellMetrics &m, int i, const double *t, const double *kc_row) {
        auto flux = [&](int stride, double lower, double upper) {
            double right = (kc_row[i] + kc_row[i + stride]) * (t[i + stride] - t[i]);
            double left = (kc_row[i - stride] + kc_row[i]) * (t[i] - t[i - stride]);
            return upper * right - lower * left;
        };
        return 0.5 *
            (flux(1, m.west[i], m.east[i]) + flux(row_stride, m.south[i], m.north[i]) +
                flux(plane_stride, m.bottom[i], m.top[i]));
    }

    double thermal_divergence(FArray<double, 3> &div) {
        const auto &grid = grid_geometry::grid_metrics<0>();
        double local = 0.;
        for (int k = 1; k <= nzl; ++k)
            for (int j = 1; j <= nyl; ++j) {
                const auto &m = grid.row(j, k);
                const double *t = &tp(1, j, k), *conductivity = &kc(1, j, k);
                double *out = &div(1, j, k);
#pragma omp simd reduction(+ : local)
                for (int i = 0; i < nxl; ++i) {
                    const double net = net_heat(m, i, t, conductivity);
                    out[i] = net * m.inv_volume[i];
                    local += net;
                }
            }
        return local;
    }

    // Interior faces enter the global heat balance twice with opposite signs.
    template <int axis, bool upper> double wall_flux() {
        const int low[] = {my_back, my_west, my_south}, high[] = {my_front, my_east, my_north};
        if ((upper ? high[axis] : low[axis]) != MPI_PROC_NULL || ibc(2 * axis + 1 + upper, 1) == 2)
            return 0.;
        constexpr int length = axis == 0 ? nxl : axis == 1 ? nyl : nzl;
        constexpr int cell = upper ? length : 1, ghost = upper ? cell + 1 : 0;
        constexpr int width = axis == 0 ? nyl : nxl, rows = axis == 2 ? nyl : nzl;
        const auto &h = axis == 0 ? hxil : axis == 1 ? hetl : hzel;
        const double inv_gap = 0.5 / h(2 * cell + (upper ? 1 : -1));
        double sum = 0.;
        for (int r = 1; r <= rows; ++r) {
#pragma omp simd reduction(+ : sum)
            for (int s = 1; s <= width; ++s) {
                int i = axis == 0 ? cell : s,
                    j = axis == 0 ? s
                    : axis == 1   ? cell
                                  : r,
                    k = axis == 2 ? cell : r;
                int a = axis == 0 ? ghost : i, b = axis == 1 ? ghost : j, c = axis == 2 ? ghost : k;
                double area;
                if constexpr (axis == 0)
                    area = hetl(2 * j) * hzel(2 * k);
                if constexpr (axis == 1)
                    area = hxil(2 * i) * hzel(2 * k);
                if constexpr (axis == 2)
                    area = hxil(2 * i) * hetl(2 * j);
                sum += area * (kc(a, b, c) + kc(i, j, k)) * (tp(a, b, c) - tp(i, j, k));
            }
        }
        return sum * inv_gap;
    }

    template <bool calculate_heat>
    void project_rhs(FArray<double, 3> &rhs, FArray<double, 3> &thermal, double mean, double dt) {
        const double scale = 1. / ((re * pr) * pt), inv_dt = 1. / dt;
        const auto &grid = grid_geometry::grid_metrics<0>();
        for (int k = 1; k <= nzl; ++k)
            for (int j = 1; j <= nyl; ++j) {
                const auto &m = grid.row(j, k);
                const double *u = &ux(1, j, k), *v = &vy(1, j, k), *vn = &vy(1, j + 1, k);
                const double *w = &wz(1, j, k), *wt = &wz(1, j, k + 1);
                const double *t = &tp(1, j, k), *conductivity = &kc(1, j, k);
                double *heat = &thermal(1, j, k), *out = &rhs(1, j, k);
                const double area_x = m.dy * m.dz;
#pragma omp simd
                for (int i = 0; i < nxl; ++i) {
                    double diff;
                    if constexpr (calculate_heat) {
                        double net = net_heat(m, i, t, conductivity);
                        heat[i] = net * m.inv_volume[i];
                        diff = net - mean * m.volume[i];
                    } else
                        diff = (heat[i] - mean) * m.volume[i];
                    double flow = area_x * (u[i + 1] - u[i]) +
                        m.dx[i] * (m.dz * (vn[i] - v[i]) + m.dy * (wt[i] - w[i]));
                    out[i] = (diff * scale - flow) * inv_dt;
                }
            }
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
    if (inob == 1) {
        bool closed = !ipd(1) && !ipd(2) && !ipd(3);
        double local = closed
            ? wall_flux<0, false>() + wall_flux<0, true>() + wall_flux<1, false>() +
                wall_flux<1, true>() + wall_flux<2, false>() + wall_flux<2, true>()
            : thermal_divergence(thermal);
        double total;
        MPI_Allreduce(&local, &total, 1, MPI_DOUBLE, MPI_SUM, comm3d);
        if (closed)
            project_rhs<true>(rhs, thermal, total / vl, stage_dt);
        else
            project_rhs<false>(rhs, thermal, total / vl, stage_dt);
        return;
    }
    divergv(rhs);
    const auto &grid = grid_geometry::grid_metrics<0>();
    for (int k = 1; k <= nzl; ++k)
        for (int j = 1; j <= nyl; ++j) {
            const auto &m = grid.row(j, k);
            double *out = &rhs(1, j, k);
#pragma omp simd
            for (int i = 0; i < nxl; ++i)
                out[i] = ((0. - out[i]) / stage_dt) * m.volume[i];
        }
}
