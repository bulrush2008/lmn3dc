// C++17 translation of lmn3d/src/advgp.F90.
#include "lmn3d.hpp"
void advgp() {
    int i{};
    int j{};
    int k{};
    int ni{};
    int nj{};
    int nk{};
    FArray<double, 3> fg({{{1, nxl}, {1, nyl}, {1, nzl}}});
    // advgp.F90:16
    ni = nxl;
    // advgp.F90:17
    nj = nyl;
    // advgp.F90:18
    nk = nzl;
    // advgp.F90:20
    for (i = 1; i <= ni; i += 1) {
        // advgp.F90:21
        {
            const int _n0 = (nj) - (1) + 1;
            const int _n1 = (nk) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    fg(i, (1) + _a0, (1) + _a1) = (fi(i, (1) + _a0, (1) + _a1) - fi((i - 1), (1) + _a0, (1) + _a1));
                }
            }
        }
        // advgp.F90:22
    }
    // advgp.F90:24
    {
        const int _n0 = (ni) - (1) + 1;
        const int _n1 = (nj) - (1) + 1;
        const int _n2 = (nk) - (1) + 1;
        for (int _a2 = 0; _a2 < _n2; ++_a2) {
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    px((1) + _a0, (1) + _a1, (1) + _a2) = (px((1) + _a0, (1) + _a1, (1) + _a2) + fg((1) + _a0, (1) + _a1, (1) + _a2));
                }
            }
        }
    }
    // advgp.F90:26
    for (j = 1; j <= nj; j += 1) {
        // advgp.F90:27
        {
            const int _n0 = (ni) - (1) + 1;
            const int _n1 = (nk) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    fg((1) + _a0, j, (1) + _a1) = (fi((1) + _a0, j, (1) + _a1) - fi((1) + _a0, (j - 1), (1) + _a1));
                }
            }
        }
        // advgp.F90:28
    }
    // advgp.F90:30
    {
        const int _n0 = (ni) - (1) + 1;
        const int _n1 = (nj) - (1) + 1;
        const int _n2 = (nk) - (1) + 1;
        for (int _a2 = 0; _a2 < _n2; ++_a2) {
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    py((1) + _a0, (1) + _a1, (1) + _a2) = (py((1) + _a0, (1) + _a1, (1) + _a2) + fg((1) + _a0, (1) + _a1, (1) + _a2));
                }
            }
        }
    }
    // advgp.F90:32
    for (k = 1; k <= nk; k += 1) {
        // advgp.F90:33
        {
            const int _n0 = (ni) - (1) + 1;
            const int _n1 = (nj) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    fg((1) + _a0, (1) + _a1, k) = (fi((1) + _a0, (1) + _a1, k) - fi((1) + _a0, (1) + _a1, (k - 1)));
                }
            }
        }
        // advgp.F90:34
    }
    // advgp.F90:36
    {
        const int _n0 = (ni) - (1) + 1;
        const int _n1 = (nj) - (1) + 1;
        const int _n2 = (nk) - (1) + 1;
        for (int _a2 = 0; _a2 < _n2; ++_a2) {
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    pz((1) + _a0, (1) + _a1, (1) + _a2) = (pz((1) + _a0, (1) + _a1, (1) + _a2) + fg((1) + _a0, (1) + _a1, (1) + _a2));
                }
            }
        }
    }
    // advgp.F90:38
    return ;
}
