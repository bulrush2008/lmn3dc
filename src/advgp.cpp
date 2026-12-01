#include "lmn3d.hpp"

void advgp() {
    for (int k = 1; k <= nzl; ++k)
        for (int j = 1; j <= nyl; ++j)
            for (int i = 1; i <= nxl; ++i) {
                double p = fi(i, j, k);
                px(i, j, k) += p - fi(i - 1, j, k);
                py(i, j, k) += p - fi(i, j - 1, k);
                pz(i, j, k) += p - fi(i, j, k - 1);
            }
}
