// C++17 translation of lmn3d/src/explmmtz.F90.
#include "lmn3d.hpp"
void explmmtz(FArray<double, 3> expl) {
    expl.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
    int i{};
    int j{};
    int k{};
    double dv{};
    double jac{};
    double pi{};
    double tcoef{};
    double tux{};
    double tvy{};
    double twz{};
    double tro{};
    double ttp{};
    double thx{};
    double the{};
    double thz{};
    double tdv{};
    double tmu{};
    FArray<double, 3> convz({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> viscz({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> gravz({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> mflux_z({{{1, nxl}, {1, nyl}, {0, nzl}}});
    FArray<double, 3> vflux_z({{{1, nxl}, {1, nyl}, {0, nzl}}});
    FArray<double, 3> mflux_x({{{1, (nxl + 1)}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> vflux_x({{{1, (nxl + 1)}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> mflux_y({{{1, nxl}, {1, (nyl + 1)}, {1, nzl}}});
    FArray<double, 3> vflux_y({{{1, nxl}, {1, (nyl + 1)}, {1, nzl}}});
    // explmmtz.F90:22
    if ((inob == 0)) {
        // explmmtz.F90:25
        for (k = 0; k <= nzl; k += 1) {
            // explmmtz.F90:26
            for (j = 1; j <= nyl; j += 1) {
                // explmmtz.F90:27
                for (i = 1; i <= nxl; i += 1) {
                    // explmmtz.F90:28
                    twz = (0.5e0 * ((wz(i, j, k) + wz(i, j, (k + 1)))));
                    // explmmtz.F90:29
                    mflux_z(i, j, k) = twz;
                    // explmmtz.F90:30
                }
                // explmmtz.F90:31
            }
            // explmmtz.F90:32
        }
        // explmmtz.F90:34
        for (k = 1; k <= nzl; k += 1) {
            // explmmtz.F90:35
            for (j = 1; j <= nyl; j += 1) {
                // explmmtz.F90:36
                for (i = 1; i <= (nxl + 1); i += 1) {
                    // explmmtz.F90:37
                    twz = (0.5e0 * ((wz((i - 1), j, k) + wz(i, j, k))));
                    // explmmtz.F90:38
                    mflux_x(i, j, k) = twz;
                    // explmmtz.F90:39
                }
                // explmmtz.F90:40
            }
            // explmmtz.F90:41
        }
        // explmmtz.F90:43
        for (k = 1; k <= nzl; k += 1) {
            // explmmtz.F90:44
            for (j = 1; j <= (nyl + 1); j += 1) {
                // explmmtz.F90:45
                for (i = 1; i <= nxl; i += 1) {
                    // explmmtz.F90:46
                    twz = (0.5e0 * ((wz(i, (j - 1), k) + wz(i, j, k))));
                    // explmmtz.F90:47
                    mflux_y(i, j, k) = twz;
                    // explmmtz.F90:48
                }
                // explmmtz.F90:49
            }
            // explmmtz.F90:50
        }
        // explmmtz.F90:52
        for (k = 1; k <= nzl; k += 1) {
            // explmmtz.F90:53
            for (j = 1; j <= nyl; j += 1) {
                // explmmtz.F90:54
                for (i = 1; i <= nxl; i += 1) {
                    // explmmtz.F90:55
                    convz(i, j, k) = 0.e0;
                    // explmmtz.F90:56
                    gravz(i, j, k) = 0.e0;
                    // explmmtz.F90:58
                    thx = hxil((2 * i));
                    // explmmtz.F90:59
                    the = hetl((2 * j));
                    // explmmtz.F90:60
                    thz = hzel(((2 * k) - 1));
                    // explmmtz.F90:63
                    twz = wz(i, j, k);
                    // explmmtz.F90:64
                    dv = (((((mflux_z(i, j, k) - mflux_z(i, j, (k - 1)))) * twz) * thx) * the);
                    // explmmtz.F90:65
                    convz(i, j, k) = (convz(i, j, k) + dv);
                    // explmmtz.F90:67
                    tux = (0.25e0 * ((((ux((i + 1), j, k) + ux(i, j, k)) + ux((i + 1), j, (k - 1))) + ux(i, j, (k - 1)))));
                    // explmmtz.F90:68
                    dv = (((((mflux_x((i + 1), j, k) - mflux_x(i, j, k))) * tux) * the) * thz);
                    // explmmtz.F90:69
                    convz(i, j, k) = (convz(i, j, k) + dv);
                    // explmmtz.F90:71
                    tvy = (0.25e0 * ((((vy(i, (j + 1), k) + vy(i, j, k)) + vy(i, (j + 1), (k - 1))) + vy(i, j, (k - 1)))));
                    // explmmtz.F90:72
                    dv = (((((mflux_y(i, (j + 1), k) - mflux_y(i, j, k))) * tvy) * thz) * thx);
                    // explmmtz.F90:73
                    convz(i, j, k) = (convz(i, j, k) + dv);
                    // explmmtz.F90:75
                    jac = ((thx * the) * thz);
                    // explmmtz.F90:76
                    expl(i, j, k) = ((-convz(i, j, k)) / jac);
                    // explmmtz.F90:78
                    pi = std::acos((-1.e0));
                    // explmmtz.F90:79
                    tcoef = std::cos(((tangl / 180.e0) * pi));
                    // explmmtz.F90:81
                    ttp = (0.5e0 * ((tp(i, j, (k - 1)) + tp(i, j, k))));
                    // explmmtz.F90:82
                    gravz(i, j, k) = ((tcoef * ((ttp - 1.e0))) / fr);
                    // explmmtz.F90:83
                    expl(i, j, k) = (expl(i, j, k) + gravz(i, j, k));
                    // explmmtz.F90:84
                }
                // explmmtz.F90:85
            }
            // explmmtz.F90:86
        }
        // explmmtz.F90:88
    } else if ((inob == 1)) {
        // explmmtz.F90:91
        for (k = 0; k <= nzl; k += 1) {
            // explmmtz.F90:92
            for (j = 1; j <= nyl; j += 1) {
                // explmmtz.F90:93
                for (i = 1; i <= nxl; i += 1) {
                    // explmmtz.F90:94
                    twz = (0.5e0 * ((wz(i, j, k) + wz(i, j, (k + 1)))));
                    // explmmtz.F90:95
                    mflux_z(i, j, k) = twz;
                    // explmmtz.F90:97
                    tmu = mu(i, j, k);
                    // explmmtz.F90:98
                    thx = hxil((2 * i));
                    // explmmtz.F90:99
                    the = hetl((2 * j));
                    // explmmtz.F90:101
                    tdv = (ux((i + 1), j, k) - ux(i, j, k));
                    // explmmtz.F90:102
                    vflux_z(i, j, k) = ((tmu * the) * tdv);
                    // explmmtz.F90:104
                    tdv = (vy(i, (j + 1), k) - vy(i, j, k));
                    // explmmtz.F90:105
                    vflux_z(i, j, k) = (vflux_z(i, j, k) + ((tmu * thx) * tdv));
                    // explmmtz.F90:106
                }
                // explmmtz.F90:107
            }
            // explmmtz.F90:108
        }
        // explmmtz.F90:110
        for (k = 1; k <= nzl; k += 1) {
            // explmmtz.F90:111
            for (j = 1; j <= nyl; j += 1) {
                // explmmtz.F90:112
                for (i = 1; i <= (nxl + 1); i += 1) {
                    // explmmtz.F90:113
                    twz = (0.5e0 * ((wz((i - 1), j, k) + wz(i, j, k))));
                    // explmmtz.F90:114
                    mflux_x(i, j, k) = twz;
                    // explmmtz.F90:116
                    tmu = (0.25e0 * ((((mu((i - 1), j, (k - 1)) + mu(i, j, (k - 1))) + mu((i - 1), j, k)) + mu(i, j, k))));
                    // explmmtz.F90:117
                    the = hetl((2 * j));
                    // explmmtz.F90:118
                    tdv = (ux(i, j, k) - ux(i, j, (k - 1)));
                    // explmmtz.F90:119
                    vflux_x(i, j, k) = ((tmu * the) * tdv);
                    // explmmtz.F90:120
                }
                // explmmtz.F90:121
            }
            // explmmtz.F90:122
        }
        // explmmtz.F90:124
        for (k = 1; k <= nzl; k += 1) {
            // explmmtz.F90:125
            for (j = 1; j <= (nyl + 1); j += 1) {
                // explmmtz.F90:126
                for (i = 1; i <= nxl; i += 1) {
                    // explmmtz.F90:127
                    twz = (0.5e0 * ((wz(i, (j - 1), k) + wz(i, j, k))));
                    // explmmtz.F90:128
                    mflux_y(i, j, k) = twz;
                    // explmmtz.F90:130
                    tmu = (0.25e0 * ((((mu(i, (j - 1), (k - 1)) + mu(i, j, (k - 1))) + mu(i, (j - 1), k)) + mu(i, j, k))));
                    // explmmtz.F90:131
                    thx = hxil((2 * i));
                    // explmmtz.F90:132
                    tdv = (vy(i, j, k) - vy(i, j, (k - 1)));
                    // explmmtz.F90:133
                    vflux_y(i, j, k) = ((tmu * thx) * tdv);
                    // explmmtz.F90:134
                }
                // explmmtz.F90:135
            }
            // explmmtz.F90:136
        }
        // explmmtz.F90:138
        for (k = 1; k <= nzl; k += 1) {
            // explmmtz.F90:139
            for (j = 1; j <= nyl; j += 1) {
                // explmmtz.F90:140
                for (i = 1; i <= nxl; i += 1) {
                    // explmmtz.F90:141
                    convz(i, j, k) = 0.e0;
                    // explmmtz.F90:142
                    viscz(i, j, k) = 0.e0;
                    // explmmtz.F90:143
                    gravz(i, j, k) = 0.e0;
                    // explmmtz.F90:145
                    thx = hxil((2 * i));
                    // explmmtz.F90:146
                    the = hetl((2 * j));
                    // explmmtz.F90:147
                    thz = hzel(((2 * k) - 1));
                    // explmmtz.F90:150
                    twz = wz(i, j, k);
                    // explmmtz.F90:151
                    dv = (((((mflux_z(i, j, k) - mflux_z(i, j, (k - 1)))) * twz) * thx) * the);
                    // explmmtz.F90:152
                    convz(i, j, k) = (convz(i, j, k) + dv);
                    // explmmtz.F90:154
                    tux = (0.25e0 * ((((ux((i + 1), j, k) + ux(i, j, k)) + ux((i + 1), j, (k - 1))) + ux(i, j, (k - 1)))));
                    // explmmtz.F90:155
                    dv = (((((mflux_x((i + 1), j, k) - mflux_x(i, j, k))) * tux) * the) * thz);
                    // explmmtz.F90:156
                    convz(i, j, k) = (convz(i, j, k) + dv);
                    // explmmtz.F90:158
                    tvy = (0.25e0 * ((((vy(i, (j + 1), k) + vy(i, j, k)) + vy(i, (j + 1), (k - 1))) + vy(i, j, (k - 1)))));
                    // explmmtz.F90:159
                    dv = (((((mflux_y(i, (j + 1), k) - mflux_y(i, j, k))) * tvy) * thz) * thx);
                    // explmmtz.F90:160
                    convz(i, j, k) = (convz(i, j, k) + dv);
                    // explmmtz.F90:162
                    tro = (0.5e0 * ((ro(i, j, k) + ro(i, j, (k - 1)))));
                    // explmmtz.F90:163
                    convz(i, j, k) = (convz(i, j, k) * tro);
                    // explmmtz.F90:165
                    dv = (vflux_z(i, j, k) - vflux_z(i, j, (k - 1)));
                    // explmmtz.F90:166
                    viscz(i, j, k) = (viscz(i, j, k) + (dv * (((-2.e0) / 3.e0))));
                    // explmmtz.F90:168
                    dv = (vflux_x((i + 1), j, k) - vflux_x(i, j, k));
                    // explmmtz.F90:169
                    viscz(i, j, k) = (viscz(i, j, k) + dv);
                    // explmmtz.F90:171
                    dv = (vflux_y(i, (j + 1), k) - vflux_y(i, j, k));
                    // explmmtz.F90:172
                    viscz(i, j, k) = (viscz(i, j, k) + dv);
                    // explmmtz.F90:174
                    viscz(i, j, k) = (viscz(i, j, k) / re);
                    // explmmtz.F90:176
                    jac = ((thx * the) * thz);
                    // explmmtz.F90:177
                    expl(i, j, k) = ((((-convz(i, j, k)) + viscz(i, j, k))) / jac);
                    // explmmtz.F90:179
                    pi = std::acos((-1.e0));
                    // explmmtz.F90:180
                    tcoef = std::cos(((tangl / 180.e0) * pi));
                    // explmmtz.F90:182
                    tro = (0.5e0 * ((ro(i, j, (k - 1)) + ro(i, j, k))));
                    // explmmtz.F90:183
                    gravz(i, j, k) = (((tcoef * ((tro - 1.e0))) * ((-1.e0))) / fr);
                    // explmmtz.F90:184
                    expl(i, j, k) = (expl(i, j, k) + gravz(i, j, k));
                    // explmmtz.F90:185
                }
                // explmmtz.F90:186
            }
            // explmmtz.F90:187
        }
        // explmmtz.F90:188
    }
    // explmmtz.F90:190
    return ;
}
