// C++17 translation of lmn3d/src/muf.F90.
#include "lmn3d.hpp"
void muf() {
    double tpc{};
    double tpcc{};
    int i{};
    int j{};
    int k{};
    // muf.F90:15
    for (k = (-1); k <= (nzl + 2); k += 1) {
        // muf.F90:16
        for (j = (-1); j <= (nyl + 2); j += 1) {
            // muf.F90:17
            for (i = (-1); i <= (nxl + 2); i += 1) {
                // muf.F90:18
                tpc = tp(i, j, k);
                // muf.F90:19
                tpcc = std::pow(tpc, 1.5e0);
                // muf.F90:20
                mu(i, j, k) = ((tpcc * ((1.e0 + smu))) / ((tpc + smu)));
                // muf.F90:21
            }
            // muf.F90:22
        }
        // muf.F90:23
    }
    // muf.F90:25
    return ;
}
