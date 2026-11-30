// C++17 translation of lmn3d/src/implmmtx.F90.
#include "lmn3d.hpp"
void implmmtx(FArray<double, 3> impl) {
    impl.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
    int i{};
    int j{};
    int k{};
    double thx{};
    double the{};
    double thz{};
    double tmu{};
    double jac{};
    double dv{};
    FArray<double, 3> vf_x_i({{{0, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> vf_y_i({{{1, nxl}, {1, (nyl + 1)}, {1, nzl}}});
    FArray<double, 3> vf_z_i({{{1, nxl}, {1, nyl}, {1, (nzl + 1)}}});
    // implmmtx.F90:24
    if ((inob == 0)) {
        // implmmtx.F90:27
        for (k = 1; k <= nzl; k += 1) {
            // implmmtx.F90:28
            for (j = 1; j <= nyl; j += 1) {
                // implmmtx.F90:29
                for (i = 0; i <= nxl; i += 1) {
                    // implmmtx.F90:30
                    the = hetl((2 * j));
                    // implmmtx.F90:31
                    thz = hzel((2 * k));
                    // implmmtx.F90:32
                    thx = hxil((2 * i));
                    // implmmtx.F90:33
                    dv = (ux((i + 1), j, k) - ux(i, j, k));
                    // implmmtx.F90:35
                    vf_x_i(i, j, k) = (((the * thz) / thx) * dv);
                    // implmmtx.F90:36
                }
                // implmmtx.F90:37
            }
            // implmmtx.F90:38
        }
        // implmmtx.F90:40
        for (k = 1; k <= nzl; k += 1) {
            // implmmtx.F90:41
            for (j = 1; j <= (nyl + 1); j += 1) {
                // implmmtx.F90:42
                for (i = 1; i <= nxl; i += 1) {
                    // implmmtx.F90:43
                    thz = hzel((2 * k));
                    // implmmtx.F90:44
                    thx = hxil(((2 * i) - 1));
                    // implmmtx.F90:45
                    the = hetl(((2 * j) - 1));
                    // implmmtx.F90:46
                    dv = (ux(i, j, k) - ux(i, (j - 1), k));
                    // implmmtx.F90:48
                    vf_y_i(i, j, k) = (((thz * thx) / the) * dv);
                    // implmmtx.F90:49
                }
                // implmmtx.F90:50
            }
            // implmmtx.F90:51
        }
        // implmmtx.F90:53
        for (k = 1; k <= (nzl + 1); k += 1) {
            // implmmtx.F90:54
            for (j = 1; j <= nyl; j += 1) {
                // implmmtx.F90:55
                for (i = 1; i <= nxl; i += 1) {
                    // implmmtx.F90:56
                    thx = hxil(((2 * i) - 1));
                    // implmmtx.F90:57
                    the = hetl((2 * j));
                    // implmmtx.F90:58
                    thz = hzel(((2 * k) - 1));
                    // implmmtx.F90:59
                    dv = (ux(i, j, k) - ux(i, j, (k - 1)));
                    // implmmtx.F90:61
                    vf_z_i(i, j, k) = (((thx * the) / thz) * dv);
                    // implmmtx.F90:62
                }
                // implmmtx.F90:63
            }
            // implmmtx.F90:64
        }
        // implmmtx.F90:66
        for (k = 1; k <= nzl; k += 1) {
            // implmmtx.F90:67
            for (j = 1; j <= nyl; j += 1) {
                // implmmtx.F90:68
                for (i = 1; i <= nxl; i += 1) {
                    // implmmtx.F90:69
                    impl(i, j, k) = 0.e0;
                    // implmmtx.F90:71
                    dv = (vf_x_i(i, j, k) - vf_x_i((i - 1), j, k));
                    // implmmtx.F90:72
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmtx.F90:74
                    dv = (vf_y_i(i, (j + 1), k) - vf_y_i(i, j, k));
                    // implmmtx.F90:75
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmtx.F90:77
                    dv = (vf_z_i(i, j, (k + 1)) - vf_z_i(i, j, k));
                    // implmmtx.F90:78
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmtx.F90:80
                    jac = ((hxil(((2 * i) - 1)) * hetl((2 * j))) * hzel((2 * k)));
                    // implmmtx.F90:81
                    impl(i, j, k) = ((impl(i, j, k) / jac) / re);
                    // implmmtx.F90:83
                    thx = hxil(((2 * i) - 1));
                    // implmmtx.F90:84
                    impl(i, j, k) = (impl(i, j, k) - (px(i, j, k) / thx));
                    // implmmtx.F90:85
                }
                // implmmtx.F90:86
            }
            // implmmtx.F90:87
        }
        // implmmtx.F90:89
    } else if ((inob == 1)) {
        // implmmtx.F90:92
        for (k = 1; k <= nzl; k += 1) {
            // implmmtx.F90:93
            for (j = 1; j <= nyl; j += 1) {
                // implmmtx.F90:94
                for (i = 0; i <= nxl; i += 1) {
                    // implmmtx.F90:95
                    tmu = mu(i, j, k);
                    // implmmtx.F90:96
                    the = hetl((2 * j));
                    // implmmtx.F90:97
                    thz = hzel((2 * k));
                    // implmmtx.F90:98
                    thx = hxil((2 * i));
                    // implmmtx.F90:99
                    dv = (ux((i + 1), j, k) - ux(i, j, k));
                    // implmmtx.F90:101
                    vf_x_i(i, j, k) = ((((tmu * the) * thz) / thx) * dv);
                    // implmmtx.F90:102
                }
                // implmmtx.F90:103
            }
            // implmmtx.F90:104
        }
        // implmmtx.F90:106
        for (k = 1; k <= nzl; k += 1) {
            // implmmtx.F90:107
            for (j = 1; j <= (nyl + 1); j += 1) {
                // implmmtx.F90:108
                for (i = 1; i <= nxl; i += 1) {
                    // implmmtx.F90:109
                    tmu = (0.25e0 * ((((mu((i - 1), (j - 1), k) + mu(i, (j - 1), k)) + mu((i - 1), j, k)) + mu(i, j, k))));
                    // implmmtx.F90:110
                    thz = hzel((2 * k));
                    // implmmtx.F90:111
                    thx = hxil(((2 * i) - 1));
                    // implmmtx.F90:112
                    the = hetl(((2 * j) - 1));
                    // implmmtx.F90:113
                    dv = (ux(i, j, k) - ux(i, (j - 1), k));
                    // implmmtx.F90:115
                    vf_y_i(i, j, k) = ((((tmu * thz) * thx) / the) * dv);
                    // implmmtx.F90:116
                }
                // implmmtx.F90:117
            }
            // implmmtx.F90:118
        }
        // implmmtx.F90:120
        for (k = 1; k <= (nzl + 1); k += 1) {
            // implmmtx.F90:121
            for (j = 1; j <= nyl; j += 1) {
                // implmmtx.F90:122
                for (i = 1; i <= nxl; i += 1) {
                    // implmmtx.F90:123
                    tmu = (0.25e0 * ((((mu((i - 1), j, (k - 1)) + mu(i, j, (k - 1))) + mu((i - 1), j, k)) + mu(i, j, k))));
                    // implmmtx.F90:124
                    thx = hxil(((2 * i) - 1));
                    // implmmtx.F90:125
                    the = hetl((2 * j));
                    // implmmtx.F90:126
                    thz = hzel(((2 * k) - 1));
                    // implmmtx.F90:127
                    dv = (ux(i, j, k) - ux(i, j, (k - 1)));
                    // implmmtx.F90:129
                    vf_z_i(i, j, k) = ((((tmu * thx) * the) / thz) * dv);
                    // implmmtx.F90:130
                }
                // implmmtx.F90:131
            }
            // implmmtx.F90:132
        }
        // implmmtx.F90:134
        for (k = 1; k <= nzl; k += 1) {
            // implmmtx.F90:135
            for (j = 1; j <= nyl; j += 1) {
                // implmmtx.F90:136
                for (i = 1; i <= nxl; i += 1) {
                    // implmmtx.F90:137
                    impl(i, j, k) = 0.e0;
                    // implmmtx.F90:139
                    dv = (vf_x_i(i, j, k) - vf_x_i((i - 1), j, k));
                    // implmmtx.F90:140
                    impl(i, j, k) = (impl(i, j, k) + (((4.e0 / 3.e0)) * dv));
                    // implmmtx.F90:142
                    dv = (vf_y_i(i, (j + 1), k) - vf_y_i(i, j, k));
                    // implmmtx.F90:143
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmtx.F90:145
                    dv = (vf_z_i(i, j, (k + 1)) - vf_z_i(i, j, k));
                    // implmmtx.F90:146
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmtx.F90:148
                    jac = ((hxil(((2 * i) - 1)) * hetl((2 * j))) * hzel((2 * k)));
                    // implmmtx.F90:149
                    impl(i, j, k) = ((impl(i, j, k) / jac) / re);
                    // implmmtx.F90:152
                    thx = hxil(((2 * i) - 1));
                    // implmmtx.F90:153
                    impl(i, j, k) = (impl(i, j, k) - (px(i, j, k) / thx));
                    // implmmtx.F90:154
                }
                // implmmtx.F90:155
            }
            // implmmtx.F90:156
        }
        // implmmtx.F90:157
    }
    // implmmtx.F90:159
    return ;
}
