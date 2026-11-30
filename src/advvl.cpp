// C++17 translation of lmn3d/src/advvl.F90.
#include "lmn3d.hpp"
void advvl(int ks) {
    double rhoin{};
    double figra{};
    double hm{};
    double beta_ht{};
    int i{};
    int j{};
    int k{};
    FArray<double, 3> fi_x({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> fi_y({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> fi_z({{{1, nxl}, {1, nyl}, {1, nzl}}});
    // advvl.F90:20
    beta_ht = (((alph_rk(ks) + beta_rk(ks))) * ht);
    // advvl.F90:23
    for (k = 1; k <= nzl; k += 1) {
        // advvl.F90:24
        for (j = 1; j <= nyl; j += 1) {
            // advvl.F90:25
            for (i = 1; i <= nxl; i += 1) {
                // advvl.F90:26
                fi_x(i, j, k) = (fi(i, j, k) - fi((i - 1), j, k));
                // advvl.F90:27
            }
            // advvl.F90:28
        }
        // advvl.F90:29
    }
    // advvl.F90:31
    for (k = 1; k <= nzl; k += 1) {
        // advvl.F90:32
        for (j = 1; j <= nyl; j += 1) {
            // advvl.F90:33
            for (i = 1; i <= nxl; i += 1) {
                // advvl.F90:34
                fi_y(i, j, k) = (fi(i, j, k) - fi(i, (j - 1), k));
                // advvl.F90:35
            }
            // advvl.F90:36
        }
        // advvl.F90:37
    }
    // advvl.F90:39
    for (k = 1; k <= nzl; k += 1) {
        // advvl.F90:40
        for (j = 1; j <= nyl; j += 1) {
            // advvl.F90:41
            for (i = 1; i <= nxl; i += 1) {
                // advvl.F90:42
                fi_z(i, j, k) = (fi(i, j, k) - fi(i, j, (k - 1)));
                // advvl.F90:43
            }
            // advvl.F90:44
        }
        // advvl.F90:45
    }
    // advvl.F90:47
    if ((inob == 0)) {
        // advvl.F90:49
        for (i = 1; i <= nxl; i += 1) {
            // advvl.F90:50
            hm = hxil(((2 * i) - 1));
            // advvl.F90:51
            for (j = 1; j <= nyl; j += 1) {
                // advvl.F90:52
                for (k = 1; k <= nzl; k += 1) {
                    // advvl.F90:53
                    figra = fi_x(i, j, k);
                    // advvl.F90:55
                    ux(i, j, k) = (ux(i, j, k) - ((beta_ht * figra) / hm));
                    // advvl.F90:56
                }
                // advvl.F90:57
            }
            // advvl.F90:58
        }
        // advvl.F90:60
        for (j = 1; j <= nyl; j += 1) {
            // advvl.F90:61
            hm = hetl(((2 * j) - 1));
            // advvl.F90:62
            for (k = 1; k <= nzl; k += 1) {
                // advvl.F90:63
                for (i = 1; i <= nxl; i += 1) {
                    // advvl.F90:64
                    figra = fi_y(i, j, k);
                    // advvl.F90:66
                    vy(i, j, k) = (vy(i, j, k) - ((beta_ht * figra) / hm));
                    // advvl.F90:67
                }
                // advvl.F90:68
            }
            // advvl.F90:69
        }
        // advvl.F90:71
        for (k = 1; k <= nzl; k += 1) {
            // advvl.F90:72
            hm = hzel(((2 * k) - 1));
            // advvl.F90:73
            for (j = 1; j <= nyl; j += 1) {
                // advvl.F90:74
                for (i = 1; i <= nxl; i += 1) {
                    // advvl.F90:75
                    figra = fi_z(i, j, k);
                    // advvl.F90:77
                    wz(i, j, k) = (wz(i, j, k) - ((beta_ht * figra) / hm));
                    // advvl.F90:78
                }
                // advvl.F90:79
            }
            // advvl.F90:80
        }
        // advvl.F90:81
    } else {
        // advvl.F90:83
        for (i = 1; i <= nxl; i += 1) {
            // advvl.F90:84
            hm = hxil(((2 * i) - 1));
            // advvl.F90:85
            for (j = 1; j <= nyl; j += 1) {
                // advvl.F90:86
                for (k = 1; k <= nzl; k += 1) {
                    // advvl.F90:87
                    rhoin = (((ro((i - 1), j, k) + ro(i, j, k))) * 0.5e0);
                    // advvl.F90:88
                    figra = fi_x(i, j, k);
                    // advvl.F90:90
                    ux(i, j, k) = (ux(i, j, k) - (((beta_ht * figra) / rhoin) / hm));
                    // advvl.F90:91
                }
                // advvl.F90:92
            }
            // advvl.F90:93
        }
        // advvl.F90:95
        for (j = 1; j <= nyl; j += 1) {
            // advvl.F90:96
            hm = hetl(((2 * j) - 1));
            // advvl.F90:97
            for (k = 1; k <= nzl; k += 1) {
                // advvl.F90:98
                for (i = 1; i <= nxl; i += 1) {
                    // advvl.F90:99
                    rhoin = (((ro(i, (j - 1), k) + ro(i, j, k))) * 0.5e0);
                    // advvl.F90:100
                    figra = fi_y(i, j, k);
                    // advvl.F90:102
                    vy(i, j, k) = (vy(i, j, k) - (((beta_ht * figra) / rhoin) / hm));
                    // advvl.F90:103
                }
                // advvl.F90:104
            }
            // advvl.F90:105
        }
        // advvl.F90:107
        for (k = 1; k <= nzl; k += 1) {
            // advvl.F90:108
            hm = hzel(((2 * k) - 1));
            // advvl.F90:109
            for (j = 1; j <= nyl; j += 1) {
                // advvl.F90:110
                for (i = 1; i <= nxl; i += 1) {
                    // advvl.F90:111
                    rhoin = (((ro(i, j, (k - 1)) + ro(i, j, k))) * 0.5e0);
                    // advvl.F90:112
                    figra = fi_z(i, j, k);
                    // advvl.F90:114
                    wz(i, j, k) = (wz(i, j, k) - (((beta_ht * figra) / rhoin) / hm));
                    // advvl.F90:115
                }
                // advvl.F90:116
            }
            // advvl.F90:117
        }
        // advvl.F90:118
    }
    // advvl.F90:120
    return ;
}
