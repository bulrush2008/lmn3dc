// C++17 translation of lmn3d/src/kcf.F90.
#include "lmn3d.hpp"
#include "grid_metrics.hpp"
void kcf() {
    int i{};
    int j{};
    int k{};
    double tpc{};
    double tpcc{};
    // kcf.F90:17
    for (k = (-1); k <= (nzl + 2); k += 1) {
        // kcf.F90:18
        for (j = (-1); j <= (nyl + 2); j += 1) {
            // kcf.F90:19
            for (i = (-1); i <= (nxl + 2); i += 1) {
                // kcf.F90:20
                tpc = tp(i, j, k);
                // kcf.F90:21
                tpcc = std::pow(tpc, 1.5e0);
                // kcf.F90:22
                kc(i, j, k) = ((tpcc * ((1.e0 + skc))) / ((tpc + skc)));
                // kcf.F90:23
            }
            // kcf.F90:24
        }
        // kcf.F90:25
    }
    // kcf.F90:27
    return ;
}

void update_thermal_state() {
    const double *__restrict__ temperature = tp.data();
    double *__restrict__ conductivity = kc.data(), *__restrict__ viscosity = mu.data(),
        *__restrict__ density = ro.data();
    const auto count = tp.size();
#pragma omp simd
    for (std::size_t i = 0; i < count; ++i) {
        double t = temperature[i], power = t * std::sqrt(t);
        conductivity[i] = (power * (1. + skc)) / (t + skc);
        viscosity[i] = (power * (1. + smu)) / (t + smu);
        density[i] = 1. / t;
    }
    const auto &metrics = grid_geometry::grid_metrics<0>();
    double local = 0.;
    for (int k = 1; k <= nzl; ++k)
        for (int j = 1; j <= nyl; ++j) {
            const auto &m = metrics.row(j, k);
            const double *inv = &ro(1, j, k);
            for (int i = 0; i < nxl; ++i)
                local += m.volume[i] * inv[i];
        }
    double total;
    MPI_Allreduce(&local, &total, 1, MPI_DOUBLE, MPI_SUM, comm3d);
    pt = mass / total;
#pragma omp simd
    for (std::size_t i = 0; i < count; ++i)
        density[i] *= pt;
}
