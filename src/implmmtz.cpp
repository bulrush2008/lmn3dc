// C++17 translation of lmn3d/src/implmmtz.F90.
#include "lmn3d.hpp"
void implmmtz(FArray<double, 3> impl) {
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
    FArray<double, 3> vf_z_i({{{1, nxl}, {1, nyl}, {0, nzl}}});
    FArray<double, 3> vf_x_i({{{1, (nxl + 1)}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> vf_y_i({{{1, nxl}, {1, (nyl + 1)}, {1, nzl}}});
    // implmmtz.F90:24
    if ((inob == 0)) {
        // implmmtz.F90:27
        for (k = 0; k <= nzl; k += 1) {
            // implmmtz.F90:28
            for (j = 1; j <= nyl; j += 1) {
                // implmmtz.F90:29
                for (i = 1; i <= nxl; i += 1) {
                    // implmmtz.F90:30
                    thx = hxil((2 * i));
                    // implmmtz.F90:31
                    the = hetl((2 * j));
                    // implmmtz.F90:32
                    thz = hzel((2 * k));
                    // implmmtz.F90:33
                    dv = (wz(i, j, (k + 1)) - wz(i, j, k));
                    // implmmtz.F90:35
                    vf_z_i(i, j, k) = (((thx * the) / thz) * dv);
                    // implmmtz.F90:36
                }
                // implmmtz.F90:37
            }
            // implmmtz.F90:38
        }
        // implmmtz.F90:40
        for (k = 1; k <= nzl; k += 1) {
            // implmmtz.F90:41
            for (j = 1; j <= nyl; j += 1) {
                // implmmtz.F90:42
                for (i = 1; i <= (nxl + 1); i += 1) {
                    // implmmtz.F90:43
                    the = hetl((2 * j));
                    // implmmtz.F90:44
                    thz = hzel(((2 * k) - 1));
                    // implmmtz.F90:45
                    thx = hxil(((2 * i) - 1));
                    // implmmtz.F90:46
                    dv = (wz(i, j, k) - wz((i - 1), j, k));
                    // implmmtz.F90:48
                    vf_x_i(i, j, k) = (((the * thz) / thx) * dv);
                    // implmmtz.F90:49
                }
                // implmmtz.F90:50
            }
            // implmmtz.F90:51
        }
        // implmmtz.F90:53
        for (k = 1; k <= nzl; k += 1) {
            // implmmtz.F90:54
            for (j = 1; j <= (nyl + 1); j += 1) {
                // implmmtz.F90:55
                for (i = 1; i <= nxl; i += 1) {
                    // implmmtz.F90:56
                    thz = hzel(((2 * k) - 1));
                    // implmmtz.F90:57
                    thx = hxil((2 * i));
                    // implmmtz.F90:58
                    the = hetl(((2 * j) - 1));
                    // implmmtz.F90:59
                    dv = (wz(i, j, k) - wz(i, (j - 1), k));
                    // implmmtz.F90:61
                    vf_y_i(i, j, k) = (((thz * thx) / the) * dv);
                    // implmmtz.F90:62
                }
                // implmmtz.F90:63
            }
            // implmmtz.F90:64
        }
        // implmmtz.F90:66
        for (k = 1; k <= nzl; k += 1) {
            // implmmtz.F90:67
            for (j = 1; j <= nyl; j += 1) {
                // implmmtz.F90:68
                for (i = 1; i <= nxl; i += 1) {
                    // implmmtz.F90:69
                    impl(i, j, k) = 0.e0;
                    // implmmtz.F90:71
                    dv = (vf_z_i(i, j, k) - vf_z_i(i, j, (k - 1)));
                    // implmmtz.F90:72
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmtz.F90:74
                    dv = (vf_x_i((i + 1), j, k) - vf_x_i(i, j, k));
                    // implmmtz.F90:75
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmtz.F90:77
                    dv = (vf_y_i(i, (j + 1), k) - vf_y_i(i, j, k));
                    // implmmtz.F90:78
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmtz.F90:80
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel(((2 * k) - 1)));
                    // implmmtz.F90:81
                    impl(i, j, k) = ((impl(i, j, k) / jac) / re);
                    // implmmtz.F90:83
                    thz = hzel(((2 * k) - 1));
                    // implmmtz.F90:84
                    impl(i, j, k) = (impl(i, j, k) - (pz(i, j, k) / thz));
                    // implmmtz.F90:85
                }
                // implmmtz.F90:86
            }
            // implmmtz.F90:87
        }
        // implmmtz.F90:89
    } else if ((inob == 1)) {
        // implmmtz.F90:92
        for (k = 0; k <= nzl; k += 1) {
            // implmmtz.F90:93
            for (j = 1; j <= nyl; j += 1) {
                // implmmtz.F90:94
                for (i = 1; i <= nxl; i += 1) {
                    // implmmtz.F90:95
                    tmu = mu(i, j, k);
                    // implmmtz.F90:96
                    thx = hxil((2 * i));
                    // implmmtz.F90:97
                    the = hetl((2 * j));
                    // implmmtz.F90:98
                    thz = hzel((2 * k));
                    // implmmtz.F90:99
                    dv = (wz(i, j, (k + 1)) - wz(i, j, k));
                    // implmmtz.F90:101
                    vf_z_i(i, j, k) = ((((tmu * thx) * the) / thz) * dv);
                    // implmmtz.F90:102
                }
                // implmmtz.F90:103
            }
            // implmmtz.F90:104
        }
        // implmmtz.F90:106
        for (k = 1; k <= nzl; k += 1) {
            // implmmtz.F90:107
            for (j = 1; j <= nyl; j += 1) {
                // implmmtz.F90:108
                for (i = 1; i <= (nxl + 1); i += 1) {
                    // implmmtz.F90:109
                    tmu = (0.25e0 * ((((mu((i - 1), j, (k - 1)) + mu(i, j, (k - 1))) + mu((i - 1), j, k)) + mu(i, j, k))));
                    // implmmtz.F90:110
                    the = hetl((2 * j));
                    // implmmtz.F90:111
                    thz = hzel(((2 * k) - 1));
                    // implmmtz.F90:112
                    thx = hxil(((2 * i) - 1));
                    // implmmtz.F90:113
                    dv = (wz(i, j, k) - wz((i - 1), j, k));
                    // implmmtz.F90:115
                    vf_x_i(i, j, k) = ((((tmu * the) * thz) / thx) * dv);
                    // implmmtz.F90:116
                }
                // implmmtz.F90:117
            }
            // implmmtz.F90:118
        }
        // implmmtz.F90:120
        for (k = 1; k <= nzl; k += 1) {
            // implmmtz.F90:121
            for (j = 1; j <= (nyl + 1); j += 1) {
                // implmmtz.F90:122
                for (i = 1; i <= nxl; i += 1) {
                    // implmmtz.F90:123
                    tmu = (0.25e0 * ((((mu(i, (j - 1), (k - 1)) + mu(i, j, (k - 1))) + mu(i, (j - 1), k)) + mu(i, j, k))));
                    // implmmtz.F90:124
                    thz = hzel(((2 * k) - 1));
                    // implmmtz.F90:125
                    thx = hxil((2 * i));
                    // implmmtz.F90:126
                    the = hetl(((2 * j) - 1));
                    // implmmtz.F90:127
                    dv = (wz(i, j, k) - wz(i, (j - 1), k));
                    // implmmtz.F90:129
                    vf_y_i(i, j, k) = ((((tmu * thz) * thx) / the) * dv);
                    // implmmtz.F90:130
                }
                // implmmtz.F90:131
            }
            // implmmtz.F90:132
        }
        // implmmtz.F90:134
        for (k = 1; k <= nzl; k += 1) {
            // implmmtz.F90:135
            for (j = 1; j <= nyl; j += 1) {
                // implmmtz.F90:136
                for (i = 1; i <= nxl; i += 1) {
                    // implmmtz.F90:137
                    impl(i, j, k) = 0.e0;
                    // implmmtz.F90:139
                    dv = (vf_z_i(i, j, k) - vf_z_i(i, j, (k - 1)));
                    // implmmtz.F90:140
                    impl(i, j, k) = (impl(i, j, k) + (((4.e0 / 3.e0)) * dv));
                    // implmmtz.F90:142
                    dv = (vf_x_i((i + 1), j, k) - vf_x_i(i, j, k));
                    // implmmtz.F90:143
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmtz.F90:145
                    dv = (vf_y_i(i, (j + 1), k) - vf_y_i(i, j, k));
                    // implmmtz.F90:146
                    impl(i, j, k) = (impl(i, j, k) + dv);
                    // implmmtz.F90:148
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel(((2 * k) - 1)));
                    // implmmtz.F90:149
                    impl(i, j, k) = ((impl(i, j, k) / jac) / re);
                    // implmmtz.F90:151
                    thz = hzel(((2 * k) - 1));
                    // implmmtz.F90:152
                    impl(i, j, k) = (impl(i, j, k) - (pz(i, j, k) / thz));
                    // implmmtz.F90:153
                }
                // implmmtz.F90:154
            }
            // implmmtz.F90:155
        }
        // implmmtz.F90:156
    }
    // implmmtz.F90:158
    return ;
}
