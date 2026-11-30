// C++17 translation of lmn3d/src/implmmty.F90.
#include "lmn3d.hpp"
void implmmty(FArray<double, 3> impl) {
    impl.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
    int i{};
    int j{};
    int k{};
    double thx{};
    double the{};
    double thz{};
    double jac{};
    double dv{};
    double tmu{};
    FArray<double, 3> vf_y_i({{{1, nxl}, {0, nyl}, {1, nzl}}});
    FArray<double, 3> vf_z_i({{{1, nxl}, {1, nyl}, {1, (nzl + 1)}}});
    FArray<double, 3> vf_x_i({{{1, (nxl + 1)}, {1, nyl}, {1, nzl}}});
    // implmmty.F90:24
    if ((inob == 0)) {
        // implmmty.F90:27
        for (k = 1; k <= nzl; k += 1) {
            // implmmty.F90:28
            for (j = 0; j <= nyl; j += 1) {
                // implmmty.F90:29
                for (i = 1; i <= nxl; i += 1) {
                    // implmmty.F90:30
                    thz = hzel((2 * k));
                    // implmmty.F90:31
                    thx = hxil((2 * i));
                    // implmmty.F90:32
                    the = hetl((2 * j));
                    // implmmty.F90:33
                    dv = (vy(i, (j + 1), k) - vy(i, j, k));
                    // implmmty.F90:35
                    vf_y_i(i, j, k) = (((thz * thx) / the) * dv);
                    // implmmty.F90:36
                }
                // implmmty.F90:37
            }
            // implmmty.F90:38
        }
        // implmmty.F90:40
        for (k = 1; k <= (nzl + 1); k += 1) {
            // implmmty.F90:41
            for (j = 1; j <= nyl; j += 1) {
                // implmmty.F90:42
                for (i = 1; i <= nxl; i += 1) {
                    // implmmty.F90:43
                    thx = hxil((2 * i));
                    // implmmty.F90:44
                    the = hetl(((2 * j) - 1));
                    // implmmty.F90:45
                    thz = hzel(((2 * k) - 1));
                    // implmmty.F90:46
                    dv = (vy(i, j, k) - vy(i, j, (k - 1)));
                    // implmmty.F90:48
                    vf_z_i(i, j, k) = (((thx * the) / thz) * dv);
                    // implmmty.F90:49
                }
                // implmmty.F90:50
            }
            // implmmty.F90:51
        }
        // implmmty.F90:53
        for (k = 1; k <= nzl; k += 1) {
            // implmmty.F90:54
            for (j = 1; j <= nyl; j += 1) {
                // implmmty.F90:55
                for (i = 1; i <= (nxl + 1); i += 1) {
                    // implmmty.F90:56
                    the = hetl(((2 * j) - 1));
                    // implmmty.F90:57
                    thz = hzel((2 * k));
                    // implmmty.F90:58
                    thx = hxil(((2 * i) - 1));
                    // implmmty.F90:59
                    dv = (vy(i, j, k) - vy((i - 1), j, k));
                    // implmmty.F90:61
                    vf_x_i(i, j, k) = (((the * thz) / thx) * dv);
                    // implmmty.F90:62
                }
                // implmmty.F90:63
            }
            // implmmty.F90:64
        }
        // implmmty.F90:66
        for (k = 1; k <= nzl; k += 1) {
            // implmmty.F90:67
            for (j = 1; j <= nyl; j += 1) {
                // implmmty.F90:68
                for (i = 1; i <= nxl; i += 1) {
                    // implmmty.F90:69
                    impl(i, j, k) = 0.e0;
                    // implmmty.F90:71
                    dv = (vf_y_i(i, j, k) - vf_y_i(i, (j - 1), k));
                    // implmmty.F90:72
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmty.F90:74
                    dv = (vf_z_i(i, j, (k + 1)) - vf_z_i(i, j, k));
                    // implmmty.F90:75
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmty.F90:77
                    dv = (vf_x_i((i + 1), j, k) - vf_x_i(i, j, k));
                    // implmmty.F90:78
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmty.F90:80
                    jac = ((hxil((2 * i)) * hetl(((2 * j) - 1))) * hzel((2 * k)));
                    // implmmty.F90:81
                    impl(i, j, k) = ((impl(i, j, k) / jac) / re);
                    // implmmty.F90:83
                    the = hetl(((2 * j) - 1));
                    // implmmty.F90:84
                    impl(i, j, k) = (impl(i, j, k) - (py(i, j, k) / the));
                    // implmmty.F90:85
                }
                // implmmty.F90:86
            }
            // implmmty.F90:87
        }
        // implmmty.F90:89
    } else if ((inob == 1)) {
        // implmmty.F90:92
        for (k = 1; k <= nzl; k += 1) {
            // implmmty.F90:93
            for (j = 0; j <= nyl; j += 1) {
                // implmmty.F90:94
                for (i = 1; i <= nxl; i += 1) {
                    // implmmty.F90:95
                    tmu = mu(i, j, k);
                    // implmmty.F90:96
                    thz = hzel((2 * k));
                    // implmmty.F90:97
                    thx = hxil((2 * i));
                    // implmmty.F90:98
                    the = hetl((2 * j));
                    // implmmty.F90:99
                    dv = (vy(i, (j + 1), k) - vy(i, j, k));
                    // implmmty.F90:101
                    vf_y_i(i, j, k) = ((((tmu * thz) * thx) / the) * dv);
                    // implmmty.F90:102
                }
                // implmmty.F90:103
            }
            // implmmty.F90:104
        }
        // implmmty.F90:106
        for (k = 1; k <= (nzl + 1); k += 1) {
            // implmmty.F90:107
            for (j = 1; j <= nyl; j += 1) {
                // implmmty.F90:108
                for (i = 1; i <= nxl; i += 1) {
                    // implmmty.F90:109
                    tmu = (0.25e0 * ((((mu(i, (j - 1), (k - 1)) + mu(i, j, (k - 1))) + mu(i, (j - 1), k)) + mu(i, j, k))));
                    // implmmty.F90:110
                    thx = hxil((2 * i));
                    // implmmty.F90:111
                    the = hetl(((2 * j) - 1));
                    // implmmty.F90:112
                    thz = hzel(((2 * k) - 1));
                    // implmmty.F90:113
                    dv = (vy(i, j, k) - vy(i, j, (k - 1)));
                    // implmmty.F90:115
                    vf_z_i(i, j, k) = ((((tmu * thx) * the) / thz) * dv);
                    // implmmty.F90:116
                }
                // implmmty.F90:117
            }
            // implmmty.F90:118
        }
        // implmmty.F90:120
        for (k = 1; k <= nzl; k += 1) {
            // implmmty.F90:121
            for (j = 1; j <= nyl; j += 1) {
                // implmmty.F90:122
                for (i = 1; i <= (nxl + 1); i += 1) {
                    // implmmty.F90:123
                    tmu = (0.25e0 * ((((mu((i - 1), (j - 1), k) + mu(i, (j - 1), k)) + mu((i - 1), j, k)) + mu(i, j, k))));
                    // implmmty.F90:124
                    the = hetl(((2 * j) - 1));
                    // implmmty.F90:125
                    thz = hzel((2 * k));
                    // implmmty.F90:126
                    thx = hxil(((2 * i) - 1));
                    // implmmty.F90:127
                    dv = (vy(i, j, k) - vy((i - 1), j, k));
                    // implmmty.F90:129
                    vf_x_i(i, j, k) = ((((tmu * the) * thz) / thx) * dv);
                    // implmmty.F90:130
                }
                // implmmty.F90:131
            }
            // implmmty.F90:132
        }
        // implmmty.F90:134
        for (k = 1; k <= nzl; k += 1) {
            // implmmty.F90:135
            for (j = 1; j <= nyl; j += 1) {
                // implmmty.F90:136
                for (i = 1; i <= nxl; i += 1) {
                    // implmmty.F90:137
                    impl(i, j, k) = 0.e0;
                    // implmmty.F90:139
                    dv = (vf_y_i(i, j, k) - vf_y_i(i, (j - 1), k));
                    // implmmty.F90:140
                    impl(i, j, k) = (impl(i, j, k) + (((4.e0 / 3.e0)) * dv));
                    // implmmty.F90:142
                    dv = (vf_z_i(i, j, (k + 1)) - vf_z_i(i, j, k));
                    // implmmty.F90:143
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmty.F90:145
                    dv = (vf_x_i((i + 1), j, k) - vf_x_i(i, j, k));
                    // implmmty.F90:146
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmty.F90:148
                    jac = ((hxil((2 * i)) * hetl(((2 * j) - 1))) * hzel((2 * k)));
                    // implmmty.F90:149
                    impl(i, j, k) = ((impl(i, j, k) / jac) / re);
                    // implmmty.F90:151
                    the = hetl(((2 * j) - 1));
                    // implmmty.F90:152
                    impl(i, j, k) = (impl(i, j, k) - (py(i, j, k) / the));
                    // implmmty.F90:153
                }
                // implmmty.F90:154
            }
            // implmmty.F90:155
        }
        // implmmty.F90:156
    }
    // implmmty.F90:158
    return ;
}
