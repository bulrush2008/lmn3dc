// C++17 translation of lmn3d/src/updtpb.F90.
#include "field_boundary.hpp"
void updtpb() {
    double cb{};
    double c1{};
    double c2{};
    static FArray<double, 2> xrmsgm({{{1, nyl}, {1, nzl}}});
    static FArray<double, 2> xrmsgp({{{1, nyl}, {1, nzl}}});
    static FArray<double, 2> yrmsgm({{{1, nxl}, {1, nzl}}});
    static FArray<double, 2> yrmsgp({{{1, nxl}, {1, nzl}}});
    static FArray<double, 2> zrmsgm({{{1, nxl}, {1, nyl}}});
    static FArray<double, 2> zrmsgp({{{1, nxl}, {1, nyl}}});
    // updtpb.F90:33
    cb = (8.e0 / 3.e0);
    // updtpb.F90:34
    c1 = (-2.e0);
    // updtpb.F90:35
    c2 = (1.e0 / 3.e0);
    // updtpb.F90:37
    boundary::exchange_faces<0>(tp, xrmsgm, xrmsgp);
    // updtpb.F90:75
    if ((my_back == MPI_PROC_NULL)) {
        // updtpb.F90:76
        if ((ibc(1, 1) == 1)) {
            // updtpb.F90:77
            {
                const int _n0 = (nyl) - (1) + 1;
                const int _n1 = (nzl) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        tp(0, (1) + _a0, (1) + _a1) = (((cb * xbc(1, 1)) + (c1 * tp(1, (1) + _a0, (1) + _a1))) + (c2 * tp(2, (1) + _a0, (1) + _a1)));
                    }
                }
            }
            // updtpb.F90:80
        } else if ((ibc(1, 1) == 2)) {
            // updtpb.F90:81
            {
                const int _n0 = (nyl) - (1) + 1;
                const int _n1 = (nzl) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        tp(0, (1) + _a0, (1) + _a1) = tp(1, (1) + _a0, (1) + _a1);
                    }
                }
            }
            // updtpb.F90:82
        }
        // updtpb.F90:83
    } else {
        // updtpb.F90:84
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp(0, (1) + _a0, (1) + _a1) = xrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updtpb.F90:85
    }
    // updtpb.F90:87
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp((-1), (1) + _a0, (1) + _a1) = tp(0, (1) + _a0, (1) + _a1);
            }
        }
    }
    // updtpb.F90:89
    if ((my_front == MPI_PROC_NULL)) {
        // updtpb.F90:90
        if ((ibc(2, 1) == 1)) {
            // updtpb.F90:91
            {
                const int _n0 = (nyl) - (1) + 1;
                const int _n1 = (nzl) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        tp((nxl + 1), (1) + _a0, (1) + _a1) = (((cb * xbc(2, 1)) + (c1 * tp(nxl, (1) + _a0, (1) + _a1))) + (c2 * tp((nxl - 1), (1) + _a0, (1) + _a1)));
                    }
                }
            }
            // updtpb.F90:94
        } else if ((ibc(2, 1) == 2)) {
            // updtpb.F90:95
            {
                const int _n0 = (nyl) - (1) + 1;
                const int _n1 = (nzl) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        tp((nxl + 1), (1) + _a0, (1) + _a1) = tp(nxl, (1) + _a0, (1) + _a1);
                    }
                }
            }
            // updtpb.F90:96
        }
        // updtpb.F90:98
    } else {
        // updtpb.F90:99
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((nxl + 1), (1) + _a0, (1) + _a1) = xrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updtpb.F90:100
    }
    // updtpb.F90:102
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp((nxl + 2), (1) + _a0, (1) + _a1) = tp((nxl + 1), (1) + _a0, (1) + _a1);
            }
        }
    }
    // updtpb.F90:104
    boundary::exchange_faces<1>(tp, yrmsgm, yrmsgp);
    // updtpb.F90:141
    if ((my_west == MPI_PROC_NULL)) {
        // updtpb.F90:142
        if ((ibc(3, 1) == 1)) {
            // updtpb.F90:143
            {
                const int _n0 = (nxl) - (1) + 1;
                const int _n1 = (nzl) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        tp((1) + _a0, 0, (1) + _a1) = (((cb * xbc(3, 1)) + (c1 * tp((1) + _a0, 1, (1) + _a1))) + (c2 * tp((1) + _a0, 2, (1) + _a1)));
                    }
                }
            }
            // updtpb.F90:146
        } else if ((ibc(3, 1) == 2)) {
            // updtpb.F90:147
            {
                const int _n0 = (nxl) - (1) + 1;
                const int _n1 = (nzl) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        tp((1) + _a0, 0, (1) + _a1) = tp((1) + _a0, 1, (1) + _a1);
                    }
                }
            }
            // updtpb.F90:148
        }
        // updtpb.F90:149
    } else {
        // updtpb.F90:150
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((1) + _a0, 0, (1) + _a1) = yrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updtpb.F90:151
    }
    // updtpb.F90:153
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp((1) + _a0, (-1), (1) + _a1) = tp((1) + _a0, 0, (1) + _a1);
            }
        }
    }
    // updtpb.F90:155
    if ((my_east == MPI_PROC_NULL)) {
        // updtpb.F90:156
        if ((ibc(4, 1) == 1)) {
            // updtpb.F90:157
            {
                const int _n0 = (nxl) - (1) + 1;
                const int _n1 = (nzl) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        tp((1) + _a0, (nyl + 1), (1) + _a1) = (((cb * xbc(4, 1)) + (c1 * tp((1) + _a0, nyl, (1) + _a1))) + (c2 * tp((1) + _a0, (nyl - 1), (1) + _a1)));
                    }
                }
            }
            // updtpb.F90:160
        } else if ((ibc(4, 1) == 2)) {
            // updtpb.F90:161
            {
                const int _n0 = (nxl) - (1) + 1;
                const int _n1 = (nzl) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        tp((1) + _a0, (nyl + 1), (1) + _a1) = tp((1) + _a0, nyl, (1) + _a1);
                    }
                }
            }
            // updtpb.F90:162
        }
        // updtpb.F90:163
    } else {
        // updtpb.F90:164
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((1) + _a0, (nyl + 1), (1) + _a1) = yrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updtpb.F90:165
    }
    // updtpb.F90:167
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp((1) + _a0, (nyl + 2), (1) + _a1) = tp((1) + _a0, (nyl + 1), (1) + _a1);
            }
        }
    }
    // updtpb.F90:169
    boundary::exchange_faces<2>(tp, zrmsgm, zrmsgp);
    // updtpb.F90:206
    if ((my_south == MPI_PROC_NULL)) {
        // updtpb.F90:207
        if ((ibc(5, 1) == 1)) {
            // updtpb.F90:209
            for (int j = 1; j <= nyl; j += 1) {
                // updtpb.F90:210
                {
                    const int _n0 = (nxl) - (1) + 1;
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        tp((1) + _a0, j, 0) = (((cb * ((xbc(5, 1) + tbz0(j)))) + (c1 * tp((1) + _a0, j, 1))) + (c2 * tp((1) + _a0, j, 2)));
                    }
                }
                // updtpb.F90:213
            }
            // updtpb.F90:214
        } else if ((ibc(5, 1) == 2)) {
            // updtpb.F90:215
            {
                const int _n0 = (nxl) - (1) + 1;
                const int _n1 = (nyl) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        tp((1) + _a0, (1) + _a1, 0) = tp((1) + _a0, (1) + _a1, 1);
                    }
                }
            }
            // updtpb.F90:216
        }
        // updtpb.F90:217
    } else {
        // updtpb.F90:218
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((1) + _a0, (1) + _a1, 0) = zrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updtpb.F90:219
    }
    // updtpb.F90:221
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp((1) + _a0, (1) + _a1, (-1)) = tp((1) + _a0, (1) + _a1, 0);
            }
        }
    }
    // updtpb.F90:223
    if ((my_north == MPI_PROC_NULL)) {
        // updtpb.F90:224
        if ((ibc(6, 1) == 1)) {
            // updtpb.F90:226
            for (int j = 1; j <= nyl; j += 1) {
                // updtpb.F90:227
                {
                    const int _n0 = (nxl) - (1) + 1;
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        tp((1) + _a0, j, (nzl + 1)) = (((cb * ((xbc(6, 1) + tbz1(j)))) + (c1 * tp((1) + _a0, j, nzl))) + (c2 * tp((1) + _a0, j, (nzl - 1))));
                    }
                }
                // updtpb.F90:230
            }
            // updtpb.F90:231
        } else if ((ibc(6, 1) == 2)) {
            // updtpb.F90:232
            {
                const int _n0 = (nxl) - (1) + 1;
                const int _n1 = (nyl) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        tp((1) + _a0, (1) + _a1, (nzl + 1)) = tp((1) + _a0, (1) + _a1, nzl);
                    }
                }
            }
            // updtpb.F90:233
        }
        // updtpb.F90:234
    } else {
        // updtpb.F90:235
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((1) + _a0, (1) + _a1, (nzl + 1)) = zrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updtpb.F90:236
    }
    // updtpb.F90:238
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp((1) + _a0, (1) + _a1, (nzl + 2)) = tp((1) + _a0, (1) + _a1, (nzl + 1));
            }
        }
    }
    boundary::fill_edges<0>(tp);
}
