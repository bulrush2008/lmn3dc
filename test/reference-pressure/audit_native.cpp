// Test-only replacement for rk3.o. Recompute the finite-volume pressure
// residual after every RK stage using fresh face exchanges and the density
// field.
#include "field_boundary.hpp"
#include "spectral_pressure.hpp"

namespace {
using Grid = FArray<double, 3>;
using Face = FArray<double, 2>;

void checked_stage_pressure(const Grid &rhs, const StageFaces &faces,
                            int stage) {
  modf_mg::solve_stage_pressure(rhs, faces, stage);
  static Face xl({{{1, nyl}, {1, nzl}}}), xr({{{1, nyl}, {1, nzl}}});
  static Face yl({{{1, nxl}, {1, nzl}}}), yr({{{1, nxl}, {1, nzl}}});
  static Face zl({{{1, nxl}, {1, nyl}}}), zr({{{1, nxl}, {1, nyl}}});
  boundary::exchange_faces<0>(fi, xl, xr);
  boundary::exchange_faces<1>(fi, yl, yr);
  boundary::exchange_faces<2>(fi, zl, zr);
  double norms[2]{};
  for (int k = 1; k <= nzl; ++k)
    for (int j = 1; j <= nyl; ++j)
      for (int i = 1; i <= nxl; ++i) {
        const double center = fi(i, j, k), dx = hxil(2 * i), dy = hetl(2 * j),
                     dz = hzel(2 * k);
        auto flux = [&](int ii, int jj, int kk, double neighbor,
                        double distance) {
          const double density =
              inob == 1 ? .5 * (ro(i, j, k) + ro(ii, jj, kk)) : 1.;
          return (center - neighbor) / distance / density;
        };
        double ax = 0., ay = 0., az = 0.;
        if (i > 1 || my_back != MPI_PROC_NULL)
          ax += flux(i - 1, j, k, i > 1 ? fi(i - 1, j, k) : xl(j, k),
                     hxil(2 * i - 1));
        if (i < nxl || my_front != MPI_PROC_NULL)
          ax += flux(i + 1, j, k, i < nxl ? fi(i + 1, j, k) : xr(j, k),
                     hxil(2 * i + 1));
        if (j > 1 || my_west != MPI_PROC_NULL)
          ay += flux(i, j - 1, k, j > 1 ? fi(i, j - 1, k) : yl(i, k),
                     hetl(2 * j - 1));
        if (j < nyl || my_east != MPI_PROC_NULL)
          ay += flux(i, j + 1, k, j < nyl ? fi(i, j + 1, k) : yr(i, k),
                     hetl(2 * j + 1));
        if (k > 1 || my_south != MPI_PROC_NULL)
          az += flux(i, j, k - 1, k > 1 ? fi(i, j, k - 1) : zl(i, j),
                     hzel(2 * k - 1));
        if (k < nzl || my_north != MPI_PROC_NULL)
          az += flux(i, j, k + 1, k < nzl ? fi(i, j, k + 1) : zr(i, j),
                     hzel(2 * k + 1));
        double residual =
            rhs(i, j, k) - (ax * dy * dz + ay * dx * dz + az * dx * dy);
        if (!std::isfinite(residual))
          MPI_Abort(comm3d, 1);
        norms[0] = std::max(norms[0], std::abs(rhs(i, j, k)));
        norms[1] = std::max(norms[1], std::abs(residual));
      }
  MPI_Allreduce(MPI_IN_PLACE, norms, 2, MPI_DOUBLE, MPI_MAX, comm3d);
  if (myid == 0) {
    static std::ofstream out("pressure-audit.tsv");
    out << std::setprecision(17) << stage << '\t' << norms[0] << '\t'
        << norms[1] << '\t' << rsdi << '\t' << rsdf << '\t' << vlp << '\n';
  }
}
} // namespace

#define solve_stage_pressure checked_stage_pressure
#include "rk3.cpp"
