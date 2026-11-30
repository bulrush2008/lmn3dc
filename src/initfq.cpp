// C++17 translation of lmn3d/src/initfq.F90.
#include "lmn3d.hpp"
void initfq() {
    int i{};
    int j{};
    int k{};
    int nj{};
    int nk{};
    double pi{};
    double am{};
    double db{};
    double yt{};
    double zt{};
    double lmd{};
    double aa{};
    double bb{};
    // initfq.F90:23
    if ((myid == 0)) {
        // initfq.F90:24
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string("> initfq.F90"));
            f_write(uinf, std::string("(a12)"), _vals);
        }
        // initfq.F90:25
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string("  init quiesc stat"));
            f_write(uinf, std::string("(a17)"), _vals);
        }
        // initfq.F90:26
    }
    // initfq.F90:28
    pi = std::acos((-1.e0));
    // initfq.F90:30
    f_assign(ux, [&](std::size_t _i) { return 0.e0; });
    // initfq.F90:31
    f_assign(vy, [&](std::size_t _i) { return 0.e0; });
    // initfq.F90:32
    f_assign(wz, [&](std::size_t _i) { return 0.e0; });
    // initfq.F90:34
    f_assign(tp, [&](std::size_t _i) { return 1.e0; });
    // initfq.F90:36
    f_assign(px, [&](std::size_t _i) { return 0.e0; });
    // initfq.F90:37
    f_assign(py, [&](std::size_t _i) { return 0.e0; });
    // initfq.F90:38
    f_assign(pz, [&](std::size_t _i) { return 0.e0; });
    // initfq.F90:40
    nj = nyl;
    // initfq.F90:41
    nk = nzl;
    // initfq.F90:43
    lmd = (0.025e0 * lz);
    // initfq.F90:45
    for (k = 1; k <= nk; k += 1) {
        // initfq.F90:46
        zt = (0.5e0 * ((zl(k) + zl((k + 1)))));
        // initfq.F90:47
        if ((zt <= lmd)) {
            // initfq.F90:48
            for (j = 1; j <= nj; j += 1) {
                // initfq.F90:49
                aa = ((-((ep + tbz0(j)))) / lmd);
                // initfq.F90:49
                bb = ((1.e0 + ep) + tbz0(j));
                // initfq.F90:50
                f_assign(tp.section(Range(default_bound, default_bound), j, k), [&](std::size_t _i) { return ((aa * zt) + bb); });
                // initfq.F90:51
            }
            // initfq.F90:52
        } else if ((zt >= (lz - lmd))) {
            // initfq.F90:53
            for (j = 1; j <= nj; j += 1) {
                // initfq.F90:54
                aa = ((-((ep - tbz1(j)))) / lmd);
                // initfq.F90:54
                bb = (((1.e0 - ep)) + (((ep - tbz1(j))) / lmd));
                // initfq.F90:55
                f_assign(tp.section(Range(default_bound, default_bound), j, k), [&](std::size_t _i) { return ((aa * zt) + bb); });
                // initfq.F90:56
            }
            // initfq.F90:57
        } else {
            // initfq.F90:58
            f_assign(tp.section(Range(default_bound, default_bound), Range(default_bound, default_bound), k), [&](std::size_t _i) { return 1.e0; });
            // initfq.F90:59
        }
        // initfq.F90:60
    }
    // initfq.F90:62
    if ((inob == 0)) {
        // initfq.F90:63
#ifdef disturb_i
        // initfq.F90:64
        if ((myid == 0)) {
            // initfq.F90:65
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string(" use disturb i."));
                f_write(uinf, std::string("*"), _vals);
            }
            // initfq.F90:66
        }
        // initfq.F90:68
        am = (-1.e-3);
        // initfq.F90:70
        for (k = 1; k <= nzl; k += 1) {
            // initfq.F90:71
            zt = (((zl(k) + zl((k + 1)))) * 0.5e0);
            // initfq.F90:72
            for (j = 1; j <= nyl; j += 1) {
                // initfq.F90:73
                yt = (((yl(j) + yl((j + 1)))) * 0.5e0);
                // initfq.F90:74
                for (i = 1; i <= nxl; i += 1) {
                    // initfq.F90:75
                    db = ((am * std::cos((pi * yt))) * std::sin((pi * zt)));
                    // initfq.F90:77
                    tp(i, j, k) = (tp(i, j, k) + db);
                    // initfq.F90:78
                }
                // initfq.F90:79
            }
            // initfq.F90:80
        }
        // initfq.F90:81
#endif
        // initfq.F90:83
#ifdef disturb_iia
        // initfq.F90:85
        if ((myid == 0)) {
            // initfq.F90:86
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string(" use disturb iia."));
                f_write(uinf, std::string("*"), _vals);
            }
            // initfq.F90:87
        }
        // initfq.F90:89
        am = 1.e-3;
        // initfq.F90:91
        for (k = 1; k <= nzl; k += 1) {
            // initfq.F90:92
            for (j = 1; j <= nyl; j += 1) {
                // initfq.F90:93
                yt = (((yl(j) + yl((j + 1)))) * 0.5e0);
                // initfq.F90:94
                for (i = 1; i <= nxl; i += 1) {
                    // initfq.F90:95
                    xt = (((xl(i) + xl((i + 1)))) * 0.5e0);
                    // initfq.F90:96
                    db = ((((2.e0 * am) * std::sin((pi * xt))) * std::sin((pi * yt))) - am);
                    // initfq.F90:97
                    tp(i, j, k) = (tp(i, j, k) + db);
                    // initfq.F90:98
                }
                // initfq.F90:99
            }
            // initfq.F90:100
        }
        // initfq.F90:101
#endif
        // initfq.F90:103
#ifdef disturb_iib
        // initfq.F90:104
        if ((myid == 0)) {
            // initfq.F90:105
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string(" use disturb iib."));
                f_write(uinf, std::string("*"), _vals);
            }
            // initfq.F90:106
        }
        // initfq.F90:108
        am = (-1.e-3);
        // initfq.F90:110
        for (k = 1; k <= nzl; k += 1) {
            // initfq.F90:111
            for (j = 1; j <= nyl; j += 1) {
                // initfq.F90:112
                yt = (((yl(j) + yl((j + 1)))) * 0.5e0);
                // initfq.F90:113
                for (i = 1; i <= nxl; i += 1) {
                    // initfq.F90:114
                    xt = (((xl(i) + xl((i + 1)))) * 0.5e0);
                    // initfq.F90:115
                    db = ((((2.e0 * am) * std::sin((pi * xt))) * std::sin((pi * yt))) - am);
                    // initfq.F90:116
                    tp(i, j, k) = (tp(i, j, k) + db);
                    // initfq.F90:117
                }
                // initfq.F90:118
            }
            // initfq.F90:119
        }
        // initfq.F90:120
#endif
        // initfq.F90:122
#ifdef disturb_iiia
        // initfq.F90:123
        if ((myid == 0)) {
            // initfq.F90:124
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string(" use disturb iiia."));
                f_write(uinf, std::string("*"), _vals);
            }
            // initfq.F90:125
        }
        // initfq.F90:127
        am = 1.e-3;
        // initfq.F90:129
        for (k = 1; k <= nzl; k += 1) {
            // initfq.F90:130
            for (j = 1; j <= nyl; j += 1) {
                // initfq.F90:131
                yt = (((yl(j) + yl((j + 1)))) * 0.5e0);
                // initfq.F90:132
                for (i = 1; i <= nxl; i += 1) {
                    // initfq.F90:133
                    xt = (((xl(i) + xl((i + 1)))) * 0.5e0);
                    // initfq.F90:134
                    db = (am * std::cos((pi * ((xt - yt)))));
                    // initfq.F90:135
                    tp(i, j, k) = (tp(i, j, k) + db);
                    // initfq.F90:136
                }
                // initfq.F90:137
            }
            // initfq.F90:138
        }
        // initfq.F90:139
#endif
        // initfq.F90:141
#ifdef disturb_iiib
        // initfq.F90:142
        if ((myid == 0)) {
            // initfq.F90:143
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string(" use disturb iiib."));
                f_write(uinf, std::string("*"), _vals);
            }
            // initfq.F90:144
        }
        // initfq.F90:146
        am = (-1.e-3);
        // initfq.F90:148
        for (k = 1; k <= nzl; k += 1) {
            // initfq.F90:149
            for (j = 1; j <= nyl; j += 1) {
                // initfq.F90:150
                yt = (((yl(j) + yl((j + 1)))) * 0.5e0);
                // initfq.F90:151
                for (i = 1; i <= nxl; i += 1) {
                    // initfq.F90:152
                    xt = (((xl(i) + xl((i + 1)))) * 0.5e0);
                    // initfq.F90:153
                    db = (am * std::cos((pi * ((xt - yt)))));
                    // initfq.F90:154
                    tp(i, j, k) = (tp(i, j, k) + db);
                    // initfq.F90:155
                }
                // initfq.F90:156
            }
            // initfq.F90:157
        }
        // initfq.F90:158
#endif
        // initfq.F90:160
#ifdef disturb_iv
        // initfq.F90:161
        if ((myid == 0)) {
            // initfq.F90:162
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string(" use disturb iv."));
                f_write(uinf, std::string("*"), _vals);
            }
            // initfq.F90:163
        }
        // initfq.F90:165
        am = 1.e-3;
        // initfq.F90:167
        for (k = 1; k <= nzl; k += 1) {
            // initfq.F90:168
            for (j = 1; j <= nyl; j += 1) {
                // initfq.F90:169
                yt = (((yl(j) + yl((j + 1)))) * 0.5e0);
                // initfq.F90:170
                for (i = 1; i <= nxl; i += 1) {
                    // initfq.F90:171
                    xt = (((xl(i) + xl((i + 1)))) * 0.5e0);
                    // initfq.F90:172
                    db = (am * (((xt + yt) - 1.e0)));
                    // initfq.F90:173
                    tp(i, j, k) = (tp(i, j, k) + db);
                    // initfq.F90:174
                }
                // initfq.F90:175
            }
            // initfq.F90:176
        }
        // initfq.F90:177
#endif
        // initfq.F90:178
        pt = 1.e0;
        // initfq.F90:179
        f_assign(ro, [&](std::size_t _i) { return 1.e0; });
        // initfq.F90:180
    } else if ((inob == 1)) {
        // initfq.F90:182
        thmp();
        // initfq.F90:183
        f_assign(ro, [&](std::size_t _i) { return (pt / tp.flat(_i)); });
        // initfq.F90:184
    }
    // initfq.F90:186
    return ;
}
