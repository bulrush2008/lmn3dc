// C++17 translation of lmn3d/src/kcf.F90.
#include "lmn3d.hpp"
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
