// C++17 translation of lmn3d/src/lnrener.F90.
#include "lmn3d.hpp"
void lnrener(FArray<double, 3> ltv) {
    ltv.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
    int i{};
    int j{};
    int k{};
    double jac{};
    double tkc{};
    double thx{};
    double the{};
    double thz{};
    double dv{};
    FArray<double, 3> kf_x_i({{{1, (nxl + 1)}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> kf_y_i({{{1, nxl}, {1, (nyl + 1)}, {1, nzl}}});
    FArray<double, 3> kf_z_i({{{1, nxl}, {1, nyl}, {1, (nz + 1)}}});
    // lnrener.F90:20
    if ((inob == 0)) {
        // lnrener.F90:23
        for (k = 1; k <= nzl; k += 1) {
            // lnrener.F90:24
            for (j = 1; j <= nyl; j += 1) {
                // lnrener.F90:25
                for (i = 1; i <= (nxl + 1); i += 1) {
                    // lnrener.F90:26
                    the = hetl((2 * j));
                    // lnrener.F90:27
                    thz = hzel((2 * k));
                    // lnrener.F90:28
                    thx = hxil(((2 * i) - 1));
                    // lnrener.F90:29
                    dv = (tp(i, j, k) - tp((i - 1), j, k));
                    // lnrener.F90:31
                    kf_x_i(i, j, k) = (((the * thz) / thx) * dv);
                    // lnrener.F90:32
                }
                // lnrener.F90:33
            }
            // lnrener.F90:34
        }
        // lnrener.F90:36
        for (k = 1; k <= nzl; k += 1) {
            // lnrener.F90:37
            for (j = 1; j <= (nyl + 1); j += 1) {
                // lnrener.F90:38
                for (i = 1; i <= nxl; i += 1) {
                    // lnrener.F90:39
                    thz = hzel((2 * k));
                    // lnrener.F90:40
                    thx = hxil((2 * i));
                    // lnrener.F90:41
                    the = hetl(((2 * j) - 1));
                    // lnrener.F90:42
                    dv = (tp(i, j, k) - tp(i, (j - 1), k));
                    // lnrener.F90:44
                    kf_y_i(i, j, k) = (((thz * thx) / the) * dv);
                    // lnrener.F90:45
                }
                // lnrener.F90:46
            }
            // lnrener.F90:47
        }
        // lnrener.F90:49
        for (k = 1; k <= (nzl + 1); k += 1) {
            // lnrener.F90:50
            for (j = 1; j <= nyl; j += 1) {
                // lnrener.F90:51
                for (i = 1; i <= nxl; i += 1) {
                    // lnrener.F90:52
                    thx = hxil((2 * i));
                    // lnrener.F90:53
                    the = hetl((2 * j));
                    // lnrener.F90:54
                    thz = hzel(((2 * k) - 1));
                    // lnrener.F90:55
                    dv = (tp(i, j, k) - tp(i, j, (k - 1)));
                    // lnrener.F90:57
                    kf_z_i(i, j, k) = (((thx * the) / thz) * dv);
                    // lnrener.F90:58
                }
                // lnrener.F90:59
            }
            // lnrener.F90:60
        }
        // lnrener.F90:62
        for (k = 1; k <= nzl; k += 1) {
            // lnrener.F90:63
            for (j = 1; j <= nyl; j += 1) {
                // lnrener.F90:64
                for (i = 1; i <= nxl; i += 1) {
                    // lnrener.F90:65
                    ltv(i, j, k) = 0.e0;
                    // lnrener.F90:67
                    dv = (kf_x_i((i + 1), j, k) - kf_x_i(i, j, k));
                    // lnrener.F90:68
                    ltv(i, j, k) = (ltv(i, j, k) + dv);
                    // lnrener.F90:70
                    dv = (kf_y_i(i, (j + 1), k) - kf_y_i(i, j, k));
                    // lnrener.F90:71
                    ltv(i, j, k) = (ltv(i, j, k) + dv);
                    // lnrener.F90:73
                    dv = (kf_z_i(i, j, (k + 1)) - kf_z_i(i, j, k));
                    // lnrener.F90:74
                    ltv(i, j, k) = (ltv(i, j, k) + dv);
                    // lnrener.F90:76
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel((2 * k)));
                    // lnrener.F90:77
                    ltv(i, j, k) = ((ltv(i, j, k) / jac) / ((re * pr)));
                    // lnrener.F90:78
                }
                // lnrener.F90:79
            }
            // lnrener.F90:80
        }
        // lnrener.F90:81
    } else if ((inob == 1)) {
        // lnrener.F90:84
        for (k = 1; k <= nzl; k += 1) {
            // lnrener.F90:85
            for (j = 1; j <= nyl; j += 1) {
                // lnrener.F90:86
                for (i = 1; i <= (nxl + 1); i += 1) {
                    // lnrener.F90:87
                    tkc = (0.5e0 * ((kc((i - 1), j, k) + kc(i, j, k))));
                    // lnrener.F90:88
                    the = hetl((2 * j));
                    // lnrener.F90:89
                    thz = hzel((2 * k));
                    // lnrener.F90:90
                    thx = hxil(((2 * i) - 1));
                    // lnrener.F90:91
                    dv = (tp(i, j, k) - tp((i - 1), j, k));
                    // lnrener.F90:93
                    kf_x_i(i, j, k) = ((((tkc * the) * thz) / thx) * dv);
                    // lnrener.F90:94
                }
                // lnrener.F90:95
            }
            // lnrener.F90:96
        }
        // lnrener.F90:98
        for (k = 1; k <= nzl; k += 1) {
            // lnrener.F90:99
            for (j = 1; j <= (nyl + 1); j += 1) {
                // lnrener.F90:100
                for (i = 1; i <= nxl; i += 1) {
                    // lnrener.F90:101
                    tkc = (0.5e0 * ((kc(i, (j - 1), k) + kc(i, j, k))));
                    // lnrener.F90:102
                    thz = hzel((2 * k));
                    // lnrener.F90:103
                    thx = hxil((2 * i));
                    // lnrener.F90:104
                    the = hetl(((2 * j) - 1));
                    // lnrener.F90:105
                    dv = (tp(i, j, k) - tp(i, (j - 1), k));
                    // lnrener.F90:107
                    kf_y_i(i, j, k) = ((((tkc * thz) * thx) / the) * dv);
                    // lnrener.F90:108
                }
                // lnrener.F90:109
            }
            // lnrener.F90:110
        }
        // lnrener.F90:112
        for (k = 1; k <= (nzl + 1); k += 1) {
            // lnrener.F90:113
            for (j = 1; j <= nyl; j += 1) {
                // lnrener.F90:114
                for (i = 1; i <= nxl; i += 1) {
                    // lnrener.F90:115
                    tkc = (0.5e0 * ((kc(i, j, (k - 1)) + kc(i, j, k))));
                    // lnrener.F90:116
                    thx = hxil((2 * i));
                    // lnrener.F90:117
                    the = hetl((2 * j));
                    // lnrener.F90:118
                    thz = hzel(((2 * k) - 1));
                    // lnrener.F90:119
                    dv = (tp(i, j, k) - tp(i, j, (k - 1)));
                    // lnrener.F90:121
                    kf_z_i(i, j, k) = ((((tkc * thx) * the) / thz) * dv);
                    // lnrener.F90:122
                }
                // lnrener.F90:123
            }
            // lnrener.F90:124
        }
        // lnrener.F90:126
        for (k = 1; k <= nzl; k += 1) {
            // lnrener.F90:127
            for (j = 1; j <= nyl; j += 1) {
                // lnrener.F90:128
                for (i = 1; i <= nxl; i += 1) {
                    // lnrener.F90:129
                    ltv(i, j, k) = 0.e0;
                    // lnrener.F90:131
                    dv = (kf_x_i((i + 1), j, k) - kf_x_i(i, j, k));
                    // lnrener.F90:132
                    ltv(i, j, k) = (ltv(i, j, k) + dv);
                    // lnrener.F90:134
                    dv = (kf_y_i(i, (j + 1), k) - kf_y_i(i, j, k));
                    // lnrener.F90:135
                    ltv(i, j, k) = (ltv(i, j, k) + dv);
                    // lnrener.F90:137
                    dv = (kf_z_i(i, j, (k + 1)) - kf_z_i(i, j, k));
                    // lnrener.F90:138
                    ltv(i, j, k) = (ltv(i, j, k) + dv);
                    // lnrener.F90:140
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel((2 * k)));
                    // lnrener.F90:141
                    ltv(i, j, k) = ((ltv(i, j, k) / jac) / ((re * pr)));
                    // lnrener.F90:142
                }
                // lnrener.F90:143
            }
            // lnrener.F90:144
        }
        // lnrener.F90:145
    }
    // lnrener.F90:147
    return ;
}
