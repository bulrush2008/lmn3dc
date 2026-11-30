// C++17 translation of lmn3d/src/explmmty.F90.
#include "lmn3d.hpp"
void explmmty(FArray<double, 3> expl) {
    expl.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
    int i{};
    int j{};
    int k{};
    double dv{};
    double jac{};
    double pi{};
    double tcoef{};
    double ttp{};
    double tux{};
    double tvy{};
    double twz{};
    double tro{};
    double thx{};
    double the{};
    double thz{};
    double tdv{};
    double tmu{};
    FArray<double, 3> convy({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> viscy({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> gravy({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> rssby({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> mflux_y({{{1, nxl}, {0, nyl}, {1, nzl}}});
    FArray<double, 3> vflux_y({{{1, nxl}, {0, nyl}, {1, nzl}}});
    FArray<double, 3> mflux_z({{{1, nxl}, {1, nyl}, {1, (nzl + 1)}}});
    FArray<double, 3> vflux_z({{{1, nxl}, {1, nyl}, {1, (nzl + 1)}}});
    FArray<double, 3> mflux_x({{{1, (nxl + 1)}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> vflux_x({{{1, (nxl + 1)}, {1, nyl}, {1, nzl}}});
    // explmmty.F90:21
    if ((inob == 0)) {
        // explmmty.F90:25
        for (k = 1; k <= nzl; k += 1) {
            // explmmty.F90:26
            for (j = 0; j <= nyl; j += 1) {
                // explmmty.F90:27
                for (i = 1; i <= nxl; i += 1) {
                    // explmmty.F90:28
                    tvy = (((vy(i, j, k) + vy(i, (j + 1), k))) * 0.5e0);
                    // explmmty.F90:29
                    mflux_y(i, j, k) = tvy;
                    // explmmty.F90:30
                }
                // explmmty.F90:31
            }
            // explmmty.F90:32
        }
        // explmmty.F90:34
        for (k = 1; k <= (nzl + 1); k += 1) {
            // explmmty.F90:35
            for (j = 1; j <= nyl; j += 1) {
                // explmmty.F90:36
                for (i = 1; i <= nxl; i += 1) {
                    // explmmty.F90:37
                    tvy = (0.5e0 * ((vy(i, j, (k - 1)) + vy(i, j, k))));
                    // explmmty.F90:38
                    mflux_z(i, j, k) = tvy;
                    // explmmty.F90:39
                }
                // explmmty.F90:40
            }
            // explmmty.F90:41
        }
        // explmmty.F90:43
        for (k = 1; k <= nzl; k += 1) {
            // explmmty.F90:44
            for (j = 1; j <= nyl; j += 1) {
                // explmmty.F90:45
                for (i = 1; i <= (nxl + 1); i += 1) {
                    // explmmty.F90:46
                    tvy = (0.5e0 * ((vy((i - 1), j, k) + vy(i, j, k))));
                    // explmmty.F90:47
                    mflux_x(i, j, k) = tvy;
                    // explmmty.F90:48
                }
                // explmmty.F90:49
            }
            // explmmty.F90:50
        }
        // explmmty.F90:52
        for (k = 1; k <= nzl; k += 1) {
            // explmmty.F90:53
            for (j = 1; j <= nyl; j += 1) {
                // explmmty.F90:54
                for (i = 1; i <= nxl; i += 1) {
                    // explmmty.F90:55
                    convy(i, j, k) = 0.e0;
                    // explmmty.F90:56
                    gravy(i, j, k) = 0.e0;
                    // explmmty.F90:58
                    rssby(i, j, k) = 0.e0;
                    // explmmty.F90:60
                    thx = hxil((2 * i));
                    // explmmty.F90:61
                    the = hetl(((2 * j) - 1));
                    // explmmty.F90:62
                    thz = hzel((2 * k));
                    // explmmty.F90:65
                    tvy = vy(i, j, k);
                    // explmmty.F90:66
                    dv = (((((mflux_y(i, j, k) - mflux_y(i, (j - 1), k))) * tvy) * thz) * thx);
                    // explmmty.F90:67
                    convy(i, j, k) = (convy(i, j, k) + dv);
                    // explmmty.F90:69
                    twz = (0.25e0 * ((((wz(i, j, (k + 1)) + wz(i, (j - 1), (k + 1))) + wz(i, j, k)) + wz(i, (j - 1), k))));
                    // explmmty.F90:70
                    dv = (((((mflux_z(i, j, (k + 1)) - mflux_z(i, j, k))) * twz) * thx) * the);
                    // explmmty.F90:71
                    convy(i, j, k) = (convy(i, j, k) + dv);
                    // explmmty.F90:73
                    tux = (0.25e0 * ((((ux((i + 1), j, k) + ux(i, j, k)) + ux((i + 1), (j - 1), k)) + ux(i, (j - 1), k))));
                    // explmmty.F90:74
                    dv = (((((mflux_x((i + 1), j, k) - mflux_x(i, j, k))) * tux) * the) * thz);
                    // explmmty.F90:75
                    convy(i, j, k) = (convy(i, j, k) + dv);
                    // explmmty.F90:77
                    jac = ((thx * the) * thz);
                    // explmmty.F90:78
                    expl(i, j, k) = ((-convy(i, j, k)) / jac);
                    // explmmty.F90:80
                    pi = std::acos((-1.e0));
                    // explmmty.F90:81
                    tcoef = std::sin(((tangl / 180.e0) * pi));
                    // explmmty.F90:83
                    ttp = (0.5e0 * ((tp(i, (j - 1), k) + tp(i, j, k))));
                    // explmmty.F90:84
                    gravy(i, j, k) = ((tcoef * ((ttp - 1.e0))) / fr);
                    // explmmty.F90:86
                    tux = (0.25e0 * ((((ux((i + 1), j, k) + ux(i, j, k)) + ux((i + 1), (j - 1), k)) + ux(i, (j - 1), k))));
                    // explmmty.F90:87
                    rssby(i, j, k) = ((rrn * tux) * ((-1.e0)));
                    // explmmty.F90:89
                    expl(i, j, k) = ((expl(i, j, k) + gravy(i, j, k)) + rssby(i, j, k));
                    // explmmty.F90:90
                }
                // explmmty.F90:91
            }
            // explmmty.F90:92
        }
        // explmmty.F90:94
    } else if ((inob == 1)) {
        // explmmty.F90:97
        for (k = 1; k <= nzl; k += 1) {
            // explmmty.F90:98
            for (j = 0; j <= nyl; j += 1) {
                // explmmty.F90:99
                for (i = 1; i <= nxl; i += 1) {
                    // explmmty.F90:100
                    tvy = (((vy(i, j, k) + vy(i, (j + 1), k))) * 0.5e0);
                    // explmmty.F90:101
                    mflux_y(i, j, k) = tvy;
                    // explmmty.F90:103
                    tmu = mu(i, j, k);
                    // explmmty.F90:104
                    thz = hzel((2 * k));
                    // explmmty.F90:105
                    thx = hxil((2 * i));
                    // explmmty.F90:107
                    tdv = (ux((i + 1), j, k) - ux(i, j, k));
                    // explmmty.F90:108
                    vflux_y(i, j, k) = ((tmu * thz) * tdv);
                    // explmmty.F90:110
                    tdv = (wz(i, j, (k + 1)) - wz(i, j, k));
                    // explmmty.F90:111
                    vflux_y(i, j, k) = (vflux_y(i, j, k) + ((tmu * thx) * tdv));
                    // explmmty.F90:112
                }
                // explmmty.F90:113
            }
            // explmmty.F90:114
        }
        // explmmty.F90:116
        for (k = 1; k <= (nzl + 1); k += 1) {
            // explmmty.F90:117
            for (j = 1; j <= nyl; j += 1) {
                // explmmty.F90:118
                for (i = 1; i <= nxl; i += 1) {
                    // explmmty.F90:119
                    tvy = (0.5e0 * ((vy(i, j, (k - 1)) + vy(i, j, k))));
                    // explmmty.F90:120
                    mflux_z(i, j, k) = tvy;
                    // explmmty.F90:122
                    tmu = (0.25e0 * ((((mu(i, (j - 1), (k - 1)) + mu(i, j, (k - 1))) + mu(i, (j - 1), k)) + mu(i, j, k))));
                    // explmmty.F90:123
                    thx = hxil((2 * i));
                    // explmmty.F90:124
                    tdv = (wz(i, j, k) - wz(i, (j - 1), k));
                    // explmmty.F90:125
                    vflux_z(i, j, k) = ((tmu * thx) * tdv);
                    // explmmty.F90:126
                }
                // explmmty.F90:127
            }
            // explmmty.F90:128
        }
        // explmmty.F90:130
        for (k = 1; k <= nzl; k += 1) {
            // explmmty.F90:131
            for (j = 1; j <= nyl; j += 1) {
                // explmmty.F90:132
                for (i = 1; i <= (nxl + 1); i += 1) {
                    // explmmty.F90:133
                    tvy = (0.5e0 * ((vy((i - 1), j, k) + vy(i, j, k))));
                    // explmmty.F90:134
                    mflux_x(i, j, k) = tvy;
                    // explmmty.F90:136
                    tmu = (0.25e0 * ((((mu((i - 1), (j - 1), k) + mu(i, (j - 1), k)) + mu((i - 1), j, k)) + mu(i, j, k))));
                    // explmmty.F90:137
                    thz = hzel((2 * k));
                    // explmmty.F90:138
                    tdv = (ux(i, j, k) - ux(i, (j - 1), k));
                    // explmmty.F90:139
                    vflux_x(i, j, k) = ((tmu * thz) * tdv);
                    // explmmty.F90:140
                }
                // explmmty.F90:141
            }
            // explmmty.F90:142
        }
        // explmmty.F90:144
        for (k = 1; k <= nzl; k += 1) {
            // explmmty.F90:145
            for (j = 1; j <= nyl; j += 1) {
                // explmmty.F90:146
                for (i = 1; i <= nxl; i += 1) {
                    // explmmty.F90:147
                    convy(i, j, k) = 0.e0;
                    // explmmty.F90:148
                    viscy(i, j, k) = 0.e0;
                    // explmmty.F90:149
                    gravy(i, j, k) = 0.e0;
                    // explmmty.F90:151
                    thx = hxil((2 * i));
                    // explmmty.F90:152
                    the = hetl(((2 * j) - 1));
                    // explmmty.F90:153
                    thz = hzel((2 * k));
                    // explmmty.F90:156
                    tvy = vy(i, j, k);
                    // explmmty.F90:157
                    dv = (((((mflux_y(i, j, k) - mflux_y(i, (j - 1), k))) * tvy) * thz) * thx);
                    // explmmty.F90:158
                    convy(i, j, k) = (convy(i, j, k) + dv);
                    // explmmty.F90:160
                    twz = (0.25e0 * ((((wz(i, j, (k + 1)) + wz(i, (j - 1), (k + 1))) + wz(i, j, k)) + wz(i, (j - 1), k))));
                    // explmmty.F90:161
                    dv = (((((mflux_z(i, j, (k + 1)) - mflux_z(i, j, k))) * twz) * thx) * the);
                    // explmmty.F90:162
                    convy(i, j, k) = (convy(i, j, k) + dv);
                    // explmmty.F90:164
                    tux = (0.25e0 * ((((ux((i + 1), j, k) + ux(i, j, k)) + ux((i + 1), (j - 1), k)) + ux(i, (j - 1), k))));
                    // explmmty.F90:165
                    dv = (((((mflux_x((i + 1), j, k) - mflux_x(i, j, k))) * tux) * the) * thz);
                    // explmmty.F90:166
                    convy(i, j, k) = (convy(i, j, k) + dv);
                    // explmmty.F90:168
                    tro = (0.5e0 * ((ro(i, j, k) + ro(i, (j - 1), k))));
                    // explmmty.F90:169
                    convy(i, j, k) = (convy(i, j, k) * tro);
                    // explmmty.F90:171
                    dv = (vflux_y(i, j, k) - vflux_y(i, (j - 1), k));
                    // explmmty.F90:172
                    viscy(i, j, k) = (viscy(i, j, k) + (dv * (((-2.e0) / 3.e0))));
                    // explmmty.F90:174
                    dv = (vflux_z(i, j, (k + 1)) - vflux_z(i, j, k));
                    // explmmty.F90:175
                    viscy(i, j, k) = (viscy(i, j, k) + dv);
                    // explmmty.F90:177
                    dv = (vflux_x((i + 1), j, k) - vflux_x(i, j, k));
                    // explmmty.F90:178
                    viscy(i, j, k) = (viscy(i, j, k) + dv);
                    // explmmty.F90:180
                    viscy(i, j, k) = (viscy(i, j, k) / re);
                    // explmmty.F90:182
                    jac = ((thx * the) * thz);
                    // explmmty.F90:183
                    expl(i, j, k) = ((((-convy(i, j, k)) + viscy(i, j, k))) / jac);
                    // explmmty.F90:185
                    pi = std::acos((-1.e0));
                    // explmmty.F90:186
                    tcoef = std::sin(((tangl / 180.e0) * pi));
                    // explmmty.F90:188
                    tro = (0.5e0 * ((ro(i, (j - 1), k) + ro(i, j, k))));
                    // explmmty.F90:189
                    gravy(i, j, k) = (((tcoef * ((tro - 1.e0))) * ((-1.e0))) / fr);
                    // explmmty.F90:191
                    tro = (0.5e0 * ((ro(i, (j - 1), k) + ro(i, j, k))));
                    // explmmty.F90:192
                    tux = (0.25e0 * ((((ux((i + 1), j, k) + ux(i, j, k)) + ux((i + 1), (j - 1), k)) + ux(i, (j - 1), k))));
                    // explmmty.F90:193
                    rssby(i, j, k) = (((rrn * tux) * ((-1.e0))) * tro);
                    // explmmty.F90:195
                    expl(i, j, k) = ((expl(i, j, k) + gravy(i, j, k)) + rssby(i, j, k));
                    // explmmty.F90:196
                }
                // explmmty.F90:197
            }
            // explmmty.F90:198
        }
        // explmmty.F90:199
    }
    // explmmty.F90:201
    return ;
}
