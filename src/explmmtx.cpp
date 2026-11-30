// C++17 translation of lmn3d/src/explmmtx.F90.
#include "lmn3d.hpp"
void explmmtx(FArray<double, 3> expl) {
    expl.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
    int i{};
    int j{};
    int k{};
    double dv{};
    double jac{};
    double tux{};
    double tvy{};
    double twz{};
    double tro{};
    double thx{};
    double the{};
    double thz{};
    double tdv{};
    double tmu{};
    FArray<double, 3> convx({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> viscx({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> rssbx({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> mflux_x({{{0, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> vflux_x({{{0, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> mflux_y({{{1, nxl}, {1, (nyl + 1)}, {1, nzl}}});
    FArray<double, 3> vflux_y({{{1, nxl}, {1, (nyl + 1)}, {1, nzl}}});
    FArray<double, 3> mflux_z({{{1, nxl}, {1, nyl}, {1, (nzl + 1)}}});
    FArray<double, 3> vflux_z({{{1, nxl}, {1, nyl}, {1, (nzl + 1)}}});
    // explmmtx.F90:22
    if ((inob == 0)) {
        // explmmtx.F90:25
        for (k = 1; k <= nzl; k += 1) {
            // explmmtx.F90:26
            for (j = 1; j <= nyl; j += 1) {
                // explmmtx.F90:27
                for (i = 0; i <= nxl; i += 1) {
                    // explmmtx.F90:28
                    tux = (((ux(i, j, k) + ux((i + 1), j, k))) * 0.5e0);
                    // explmmtx.F90:29
                    mflux_x(i, j, k) = tux;
                    // explmmtx.F90:30
                }
                // explmmtx.F90:31
            }
            // explmmtx.F90:32
        }
        // explmmtx.F90:34
        for (k = 1; k <= nzl; k += 1) {
            // explmmtx.F90:35
            for (j = 1; j <= (nyl + 1); j += 1) {
                // explmmtx.F90:36
                for (i = 1; i <= nxl; i += 1) {
                    // explmmtx.F90:37
                    tux = (0.5e0 * ((ux(i, (j - 1), k) + ux(i, j, k))));
                    // explmmtx.F90:38
                    mflux_y(i, j, k) = tux;
                    // explmmtx.F90:39
                }
                // explmmtx.F90:40
            }
            // explmmtx.F90:41
        }
        // explmmtx.F90:43
        for (k = 1; k <= (nzl + 1); k += 1) {
            // explmmtx.F90:44
            for (j = 1; j <= nyl; j += 1) {
                // explmmtx.F90:45
                for (i = 1; i <= nxl; i += 1) {
                    // explmmtx.F90:46
                    tux = (0.5e0 * ((ux(i, j, (k - 1)) + ux(i, j, k))));
                    // explmmtx.F90:47
                    mflux_z(i, j, k) = tux;
                    // explmmtx.F90:48
                }
                // explmmtx.F90:49
            }
            // explmmtx.F90:50
        }
        // explmmtx.F90:52
        for (k = 1; k <= nzl; k += 1) {
            // explmmtx.F90:53
            for (j = 1; j <= nyl; j += 1) {
                // explmmtx.F90:54
                for (i = 1; i <= nxl; i += 1) {
                    // explmmtx.F90:55
                    convx(i, j, k) = 0.e0;
                    // explmmtx.F90:56
                    rssbx(i, j, k) = 0.e0;
                    // explmmtx.F90:58
                    thx = hxil(((2 * i) - 1));
                    // explmmtx.F90:59
                    the = hetl((2 * j));
                    // explmmtx.F90:60
                    thz = hzel((2 * k));
                    // explmmtx.F90:62
                    tux = ux(i, j, k);
                    // explmmtx.F90:63
                    dv = (((((mflux_x(i, j, k) - mflux_x((i - 1), j, k))) * tux) * the) * thz);
                    // explmmtx.F90:64
                    convx(i, j, k) = (convx(i, j, k) + dv);
                    // explmmtx.F90:66
                    tvy = (0.25e0 * ((((vy(i, (j + 1), k) + vy((i - 1), (j + 1), k)) + vy(i, j, k)) + vy((i - 1), j, k))));
                    // explmmtx.F90:67
                    dv = (((((mflux_y(i, (j + 1), k) - mflux_y(i, j, k))) * tvy) * thz) * thx);
                    // explmmtx.F90:68
                    convx(i, j, k) = (convx(i, j, k) + dv);
                    // explmmtx.F90:70
                    twz = (0.25e0 * ((((wz(i, j, (k + 1)) + wz((i - 1), j, (k + 1))) + wz(i, j, k)) + wz((i - 1), j, k))));
                    // explmmtx.F90:71
                    dv = (((((mflux_z(i, j, (k + 1)) - mflux_z(i, j, k))) * twz) * thx) * the);
                    // explmmtx.F90:72
                    convx(i, j, k) = (convx(i, j, k) + dv);
                    // explmmtx.F90:74
                    jac = ((thx * the) * thz);
                    // explmmtx.F90:75
                    expl(i, j, k) = ((-convx(i, j, k)) / jac);
                    // explmmtx.F90:77
                    tvy = (0.25e0 * ((((vy(i, (j + 1), k) + vy((i - 1), (j + 1), k)) + vy(i, j, k)) + vy((i - 1), j, k))));
                    // explmmtx.F90:78
                    rssbx(i, j, k) = (rrn * tvy);
                    // explmmtx.F90:80
                    expl(i, j, k) = (expl(i, j, k) + rssbx(i, j, k));
                    // explmmtx.F90:81
                }
                // explmmtx.F90:82
            }
            // explmmtx.F90:83
        }
        // explmmtx.F90:85
    } else if ((inob == 1)) {
        // explmmtx.F90:88
        for (k = 1; k <= nzl; k += 1) {
            // explmmtx.F90:89
            for (j = 1; j <= nyl; j += 1) {
                // explmmtx.F90:90
                for (i = 0; i <= nxl; i += 1) {
                    // explmmtx.F90:91
                    tux = (((ux(i, j, k) + ux((i + 1), j, k))) * 0.5e0);
                    // explmmtx.F90:92
                    mflux_x(i, j, k) = tux;
                    // explmmtx.F90:94
                    tmu = mu(i, j, k);
                    // explmmtx.F90:95
                    the = hetl((2 * j));
                    // explmmtx.F90:96
                    thz = hzel((2 * k));
                    // explmmtx.F90:98
                    tdv = (vy(i, (j + 1), k) - vy(i, j, k));
                    // explmmtx.F90:99
                    vflux_x(i, j, k) = ((tmu * thz) * tdv);
                    // explmmtx.F90:101
                    tdv = (wz(i, j, (k + 1)) - wz(i, j, k));
                    // explmmtx.F90:102
                    vflux_x(i, j, k) = (vflux_x(i, j, k) + ((tmu * the) * tdv));
                    // explmmtx.F90:103
                }
                // explmmtx.F90:104
            }
            // explmmtx.F90:105
        }
        // explmmtx.F90:107
        for (k = 1; k <= nzl; k += 1) {
            // explmmtx.F90:108
            for (j = 1; j <= (nyl + 1); j += 1) {
                // explmmtx.F90:109
                for (i = 1; i <= nxl; i += 1) {
                    // explmmtx.F90:110
                    tux = (0.5e0 * ((ux(i, (j - 1), k) + ux(i, j, k))));
                    // explmmtx.F90:111
                    mflux_y(i, j, k) = tux;
                    // explmmtx.F90:113
                    tmu = (0.25e0 * ((((mu((i - 1), (j - 1), k) + mu(i, (j - 1), k)) + mu((i - 1), j, k)) + mu(i, j, k))));
                    // explmmtx.F90:114
                    thz = hzel((2 * k));
                    // explmmtx.F90:115
                    tdv = (vy(i, j, k) - vy((i - 1), j, k));
                    // explmmtx.F90:116
                    vflux_y(i, j, k) = ((tmu * thz) * tdv);
                    // explmmtx.F90:117
                }
                // explmmtx.F90:118
            }
            // explmmtx.F90:119
        }
        // explmmtx.F90:121
        for (k = 1; k <= (nzl + 1); k += 1) {
            // explmmtx.F90:122
            for (j = 1; j <= nyl; j += 1) {
                // explmmtx.F90:123
                for (i = 1; i <= nxl; i += 1) {
                    // explmmtx.F90:124
                    tux = (0.5e0 * ((ux(i, j, (k - 1)) + ux(i, j, k))));
                    // explmmtx.F90:125
                    mflux_z(i, j, k) = tux;
                    // explmmtx.F90:127
                    tmu = (0.25e0 * ((((mu((i - 1), j, (k - 1)) + mu(i, j, (k - 1))) + mu((i - 1), j, k)) + mu(i, j, k))));
                    // explmmtx.F90:128
                    the = hetl((2 * j));
                    // explmmtx.F90:129
                    tdv = (wz(i, j, k) - wz((i - 1), j, k));
                    // explmmtx.F90:130
                    vflux_z(i, j, k) = ((tmu * the) * tdv);
                    // explmmtx.F90:131
                }
                // explmmtx.F90:132
            }
            // explmmtx.F90:133
        }
        // explmmtx.F90:135
        for (k = 1; k <= nzl; k += 1) {
            // explmmtx.F90:136
            for (j = 1; j <= nyl; j += 1) {
                // explmmtx.F90:137
                for (i = 1; i <= nxl; i += 1) {
                    // explmmtx.F90:138
                    convx(i, j, k) = 0.e0;
                    // explmmtx.F90:139
                    viscx(i, j, k) = 0.e0;
                    // explmmtx.F90:141
                    thx = hxil(((2 * i) - 1));
                    // explmmtx.F90:142
                    the = hetl((2 * j));
                    // explmmtx.F90:143
                    thz = hzel((2 * k));
                    // explmmtx.F90:146
                    tux = ux(i, j, k);
                    // explmmtx.F90:147
                    dv = (((((mflux_x(i, j, k) - mflux_x((i - 1), j, k))) * tux) * the) * thz);
                    // explmmtx.F90:148
                    convx(i, j, k) = (convx(i, j, k) + dv);
                    // explmmtx.F90:150
                    tvy = (0.25e0 * ((((vy(i, (j + 1), k) + vy((i - 1), (j + 1), k)) + vy(i, j, k)) + vy((i - 1), j, k))));
                    // explmmtx.F90:151
                    dv = (((((mflux_y(i, (j + 1), k) - mflux_y(i, j, k))) * tvy) * thz) * thx);
                    // explmmtx.F90:152
                    convx(i, j, k) = (convx(i, j, k) + dv);
                    // explmmtx.F90:154
                    twz = (0.25e0 * ((((wz(i, j, (k + 1)) + wz((i - 1), j, (k + 1))) + wz(i, j, k)) + wz((i - 1), j, k))));
                    // explmmtx.F90:155
                    dv = (((((mflux_z(i, j, (k + 1)) - mflux_z(i, j, k))) * twz) * thx) * the);
                    // explmmtx.F90:156
                    convx(i, j, k) = (convx(i, j, k) + dv);
                    // explmmtx.F90:158
                    tro = (0.5e0 * ((ro(i, j, k) + ro((i - 1), j, k))));
                    // explmmtx.F90:159
                    convx(i, j, k) = (convx(i, j, k) * tro);
                    // explmmtx.F90:161
                    dv = (vflux_x(i, j, k) - vflux_x((i - 1), j, k));
                    // explmmtx.F90:162
                    viscx(i, j, k) = (viscx(i, j, k) + (dv * (((-2.e0) / 3.e0))));
                    // explmmtx.F90:164
                    dv = (vflux_y(i, (j + 1), k) - vflux_y(i, j, k));
                    // explmmtx.F90:165
                    viscx(i, j, k) = (viscx(i, j, k) + dv);
                    // explmmtx.F90:167
                    dv = (vflux_z(i, j, (k + 1)) - vflux_z(i, j, k));
                    // explmmtx.F90:168
                    viscx(i, j, k) = (viscx(i, j, k) + dv);
                    // explmmtx.F90:170
                    viscx(i, j, k) = (viscx(i, j, k) / re);
                    // explmmtx.F90:172
                    jac = ((thx * the) * thz);
                    // explmmtx.F90:173
                    expl(i, j, k) = ((((-convx(i, j, k)) + viscx(i, j, k))) / jac);
                    // explmmtx.F90:175
                    tro = (0.5e0 * ((ro(i, j, k) + ro((i - 1), j, k))));
                    // explmmtx.F90:176
                    tvy = (0.25e0 * ((((vy(i, (j + 1), k) + vy((i - 1), (j + 1), k)) + vy(i, j, k)) + vy((i - 1), j, k))));
                    // explmmtx.F90:177
                    rssbx(i, j, k) = ((rrn * tvy) * tro);
                    // explmmtx.F90:179
                    expl(i, j, k) = (expl(i, j, k) + rssbx(i, j, k));
                    // explmmtx.F90:180
                }
                // explmmtx.F90:181
            }
            // explmmtx.F90:182
        }
        // explmmtx.F90:183
    }
    // explmmtx.F90:185
    return ;
}
