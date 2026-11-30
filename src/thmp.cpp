// C++17 translation of lmn3d/src/thmp.F90.
#include "lmn3d.hpp"
void thmp() {
    int i{};
    int j{};
    int k{};
    double jac{};
    double ptl{};
    // thmp.F90:16
    pt = 0.e0;
    // thmp.F90:18
    for (k = 1; k <= nzl; k += 1) {
        // thmp.F90:19
        for (j = 1; j <= nyl; j += 1) {
            // thmp.F90:20
            for (i = 1; i <= nxl; i += 1) {
                // thmp.F90:21
                jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel((2 * k)));
                // thmp.F90:22
                ptl = (ptl + (jac / tp(i, j, k)));
                // thmp.F90:23
            }
            // thmp.F90:24
        }
        // thmp.F90:25
    }
    // thmp.F90:27
    ierr = MPI_Allreduce(f_ptr(ptl), f_ptr(pt), 1, MPI_DOUBLE, MPI_SUM, comm3d);
    // thmp.F90:29
    pt = (mass / pt);
    // thmp.F90:31
    return ;
}
