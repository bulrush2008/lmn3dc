// C++17 translation of lmn3d/src/initfl.F90.
#include "lmn3d.hpp"
#define rb
#define disturb_i
void initfl() {
    int i{};
    int j{};
    int k{};
    double pi{};
    double yt{};
    double zt{};
    double am{};
    double db{};
    double dtp{};
    // initfl.F90:25
    if ((myid == 0)) {
        // initfl.F90:26
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string("> initfl.F90"));
            f_write(uinf, std::string("(a12)"), _vals);
        }
        // initfl.F90:27
    }
    // initfl.F90:29
    pi = std::acos((-1.e0));
    // initfl.F90:31
    if ((inob != 0)) {
        // initfl.F90:32
        if ((myid == 0)) {
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string(" for OB only"));
                f_write(uinf, std::string("*"), _vals);
            }
        }
        // initfl.F90:34
        ierr = MPI_Finalize();
        // initfl.F90:35
        std::exit(0);
        // initfl.F90:36
    }
    // initfl.F90:38
    f_assign(ux, [&](std::size_t _i) { return 0.e0; });
    // initfl.F90:39
    f_assign(vy, [&](std::size_t _i) { return 0.e0; });
    // initfl.F90:40
    f_assign(wz, [&](std::size_t _i) { return 0.e0; });
    // initfl.F90:42
    f_assign(px, [&](std::size_t _i) { return 0.e0; });
    // initfl.F90:43
    f_assign(py, [&](std::size_t _i) { return 0.e0; });
    // initfl.F90:44
    f_assign(pz, [&](std::size_t _i) { return 0.e0; });
    // initfl.F90:46
#ifdef rb
    // initfl.F90:47
    if ((myid == 0)) {
        // initfl.F90:48
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string(" lnr Tp for RB only"));
            f_write(uinf, std::string("*"), _vals);
        }
        // initfl.F90:49
    }
    // initfl.F90:51
    for (k = 1; k <= nzl; k += 1) {
        // initfl.F90:52
        zt = (((zl(k) + zl((k + 1)))) * 0.5e0);
        // initfl.F90:53
        for (j = 1; j <= nyl; j += 1) {
            // initfl.F90:54
            dtp = (((xbc(6, 1) + tbz1(j))) - ((xbc(5, 1) + tbz0(j))));
            // initfl.F90:56
            f_assign(tp.section(Range(default_bound, default_bound), j, k), [&](std::size_t _i) { return ((xbc(5, 1) + tbz0(j)) + (dtp * ((zt / lz)))); });
            // initfl.F90:57
        }
        // initfl.F90:58
    }
    // initfl.F90:59
#ifdef disturb_i
    // initfl.F90:60
    if ((myid == 0)) {
        // initfl.F90:61
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string(" use disturb i."));
            f_write(uinf, std::string("*"), _vals);
        }
        // initfl.F90:62
    }
    // initfl.F90:64
    am = 1.e-3;
    // initfl.F90:66
    for (k = 1; k <= nzl; k += 1) {
        // initfl.F90:67
        zt = (((zl(k) + zl((k + 1)))) * 0.5e0);
        // initfl.F90:68
        for (j = 1; j <= nyl; j += 1) {
            // initfl.F90:69
            yt = (((yl(j) + yl((j + 1)))) * 0.5e0);
            // initfl.F90:70
            for (i = 1; i <= nxl; i += 1) {
                // initfl.F90:71
                db = (((-am) * std::cos((pi * yt))) * std::sin((pi * zt)));
                // initfl.F90:72
                tp(i, j, k) = (tp(i, j, k) + db);
                // initfl.F90:73
            }
            // initfl.F90:74
        }
        // initfl.F90:75
    }
    // initfl.F90:76
#endif
    // initfl.F90:78
#ifdef disturb_iia
    // initfl.F90:79
    if ((myid == 0)) {
        // initfl.F90:80
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string(" use disturb iia."));
            f_write(uinf, std::string("*"), _vals);
        }
        // initfl.F90:81
    }
    // initfl.F90:83
    am = 1.e-4;
    // initfl.F90:85
    for (k = 1; k <= nzl; k += 1) {
        // initfl.F90:86
        for (j = 1; j <= nyl; j += 1) {
            // initfl.F90:87
            yt = (((yl(j) + yl((j + 1)))) * 0.5e0);
            // initfl.F90:88
            for (i = 1; i <= nxl; i += 1) {
                // initfl.F90:89
                xt = (((xl(i) + xl((i + 1)))) * 0.5e0);
                // initfl.F90:91
                db = ((((2.e0 * am) * std::sin((pi * xt))) * std::sin((pi * yt))) - am);
                // initfl.F90:92
                tp(i, j, k) = (tp(i, j, k) + db);
                // initfl.F90:93
            }
            // initfl.F90:94
        }
        // initfl.F90:95
    }
    // initfl.F90:96
#endif
    // initfl.F90:98
#ifdef disturb_iib
    // initfl.F90:99
    if ((myid == 0)) {
        // initfl.F90:100
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string(" use disturb iib."));
            f_write(uinf, std::string("*"), _vals);
        }
        // initfl.F90:101
    }
    // initfl.F90:103
    am = (-1.e-4);
    // initfl.F90:105
    for (k = 1; k <= nzl; k += 1) {
        // initfl.F90:106
        for (j = 1; j <= nyl; j += 1) {
            // initfl.F90:107
            yt = (((yl(j) + yl((j + 1)))) * 0.5e0);
            // initfl.F90:108
            for (i = 1; i <= nxl; i += 1) {
                // initfl.F90:109
                xt = (((xl(i) + xl((i + 1)))) * 0.5e0);
                // initfl.F90:111
                db = ((((2.e0 * am) * std::sin((pi * xt))) * std::sin((pi * yt))) - am);
                // initfl.F90:112
                tp(i, j, k) = (tp(i, j, k) + db);
                // initfl.F90:113
            }
            // initfl.F90:114
        }
        // initfl.F90:115
    }
    // initfl.F90:116
#endif
    // initfl.F90:118
#ifdef disturb_iiia
    // initfl.F90:119
    if ((myid == 0)) {
        // initfl.F90:120
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string(" use disturb iiia."));
            f_write(uinf, std::string("*"), _vals);
        }
        // initfl.F90:121
    }
    // initfl.F90:123
    am = 1.e-3;
    // initfl.F90:125
    for (k = 1; k <= nzl; k += 1) {
        // initfl.F90:126
        for (j = 1; j <= nyl; j += 1) {
            // initfl.F90:127
            yt = (((yl(j) + yl((j + 1)))) * 0.5e0);
            // initfl.F90:128
            for (i = 1; i <= nxl; i += 1) {
                // initfl.F90:129
                xt = (((xl(i) + xl((i + 1)))) * 0.5e0);
                // initfl.F90:131
                db = (am * std::cos((pi * ((xt - yt)))));
                // initfl.F90:132
                tp(i, j, k) = (tp(i, j, k) + db);
                // initfl.F90:133
            }
            // initfl.F90:134
        }
        // initfl.F90:135
    }
    // initfl.F90:136
#endif
    // initfl.F90:138
#ifdef disturb_iiib
    // initfl.F90:139
    if ((myid == 0)) {
        // initfl.F90:140
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string(" use disturb iiib."));
            f_write(uinf, std::string("*"), _vals);
        }
        // initfl.F90:141
    }
    // initfl.F90:143
    am = (-1.e-3);
    // initfl.F90:145
    for (k = 1; k <= nzl; k += 1) {
        // initfl.F90:146
        for (j = 1; j <= nyl; j += 1) {
            // initfl.F90:147
            yt = (((yl(j) + yl((j + 1)))) * 0.5e0);
            // initfl.F90:148
            for (i = 1; i <= nxl; i += 1) {
                // initfl.F90:149
                xt = (((xl(i) + xl((i + 1)))) * 0.5e0);
                // initfl.F90:151
                db = (am * std::cos((pi * ((xt - yt)))));
                // initfl.F90:152
                tp(i, j, k) = (tp(i, j, k) + db);
                // initfl.F90:153
            }
            // initfl.F90:154
        }
        // initfl.F90:155
    }
    // initfl.F90:156
#endif
    // initfl.F90:158
#ifdef disturb_iv
    // initfl.F90:159
    if ((myid == 0)) {
        // initfl.F90:160
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string(" use disturb iv."));
            f_write(uinf, std::string("*"), _vals);
        }
        // initfl.F90:161
    }
    // initfl.F90:163
    am = 1.e-3;
    // initfl.F90:165
    for (k = 1; k <= nzl; k += 1) {
        // initfl.F90:166
        for (j = 1; j <= nyl; j += 1) {
            // initfl.F90:167
            yt = (((yl(j) + yl((j + 1)))) * 0.5e0);
            // initfl.F90:168
            for (i = 1; i <= nxl; i += 1) {
                // initfl.F90:169
                xt = (((xl(i) + xl((i + 1)))) * 0.5e0);
                // initfl.F90:171
                db = (am * (((xt + yt) - 1.e0)));
                // initfl.F90:172
                tp(i, j, k) = (tp(i, j, k) + db);
                // initfl.F90:173
            }
            // initfl.F90:174
        }
        // initfl.F90:175
    }
    // initfl.F90:176
#endif
    // initfl.F90:178
#else
    // initfl.F90:179
    if ((myid == 0)) {
        // initfl.F90:180
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string(" lnr Tp for DH only."));
            f_write(uinf, std::string("*"), _vals);
        }
        // initfl.F90:181
    }
    // initfl.F90:183
    if ((xbc(3, 1) < xbc(4, 1))) {
        // initfl.F90:184
        if ((myid == 0)) {
            // initfl.F90:185
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string(" y = 0 cold wall."));
                f_write(uinf, std::string("*"), _vals);
            }
            // initfl.F90:186
        }
        // initfl.F90:188
        for (j = 1; j <= nyl; j += 1) {
            // initfl.F90:189
            yt = (((yl(j) + yl((j + 1)))) * 0.5e0);
            // initfl.F90:191
            f_assign(tp.section(Range(1, nxl), j, Range(1, nzl)), [&](std::size_t _i) { return (xbc(3, 1) + ((2.e0 * ep) * ((yt / ly)))); });
            // initfl.F90:192
        }
        // initfl.F90:193
    } else {
        // initfl.F90:194
        if ((myid == 0)) {
            // initfl.F90:195
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string(" y = 0 hot wall."));
                f_write(uinf, std::string("*"), _vals);
            }
            // initfl.F90:196
        }
        // initfl.F90:198
        for (j = 1; j <= nyl; j += 1) {
            // initfl.F90:199
            yt = (((yl(j) + yl((j + 1)))) * 0.5e0);
            // initfl.F90:201
            f_assign(tp.section(Range(1, nxl), j, Range(1, nzl)), [&](std::size_t _i) { return (xbc(3, 1) - ((2.e0 * ep) * ((yt / ly)))); });
            // initfl.F90:202
        }
        // initfl.F90:203
    }
    // initfl.F90:204
#endif
    // initfl.F90:205
    pt = 1.e0;
    // initfl.F90:206
    f_assign(ro, [&](std::size_t _i) { return 1.e0; });
    // initfl.F90:208
    return ;
}
