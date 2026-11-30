// C++17 translation of lmn3d/src/updtpb.F90.
#include "lmn3d.hpp"
void updtpb() {
    int nreq{};
    int len_of_msg{};
    int ni{};
    int nj{};
    int nk{};
    int j{};
    FArray<MPI_Request, 1> req({{{1, 4}}});
    FArray<int, 1> tag({{{1, 4}}});
    double cb{};
    double c1{};
    double c2{};
    FArray<double, 1> rmi({{{1, nxl}}});
    FArray<double, 1> smi({{{1, nxl}}});
    FArray<double, 1> rmj({{{1, nyl}}});
    FArray<double, 1> smj({{{1, nyl}}});
    FArray<double, 1> rmk({{{1, nzl}}});
    FArray<double, 1> smk({{{1, nzl}}});
    FArray<double, 1> rmv({{{1, 4}}});
    FArray<double, 1> smv({{{1, 4}}});
    FArray<double, 2> xrmsgm({{{1, nyl}, {1, nzl}}});
    FArray<double, 2> xsmsgm({{{1, nyl}, {1, nzl}}});
    FArray<double, 2> xrmsgp({{{1, nyl}, {1, nzl}}});
    FArray<double, 2> xsmsgp({{{1, nyl}, {1, nzl}}});
    FArray<double, 2> yrmsgm({{{1, nxl}, {1, nzl}}});
    FArray<double, 2> ysmsgm({{{1, nxl}, {1, nzl}}});
    FArray<double, 2> yrmsgp({{{1, nxl}, {1, nzl}}});
    FArray<double, 2> ysmsgp({{{1, nxl}, {1, nzl}}});
    FArray<double, 2> zrmsgm({{{1, nxl}, {1, nyl}}});
    FArray<double, 2> zsmsgm({{{1, nxl}, {1, nyl}}});
    FArray<double, 2> zrmsgp({{{1, nxl}, {1, nyl}}});
    FArray<double, 2> zsmsgp({{{1, nxl}, {1, nyl}}});
    FArray<MPI_Status, 1> stat({{{1, 4}}});
    // updtpb.F90:33
    cb = (8.e0 / 3.e0);
    // updtpb.F90:34
    c1 = (-2.e0);
    // updtpb.F90:35
    c2 = (1.e0 / 3.e0);
    // updtpb.F90:37
    len_of_msg = (nyl * nzl);
    // updtpb.F90:39
    nreq = 0;
    // updtpb.F90:42
    nreq = (nreq + 1);
    // updtpb.F90:44
    tag(nreq) = 0;
    // updtpb.F90:46
    ierr = MPI_Irecv(f_ptr(xrmsgm), len_of_msg, MPI_DOUBLE, my_back, tag(nreq), comm3d, &req(nreq));
    // updtpb.F90:49
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                xsmsgm((1) + _a0, (1) + _a1) = tp(1, (1) + _a0, (1) + _a1);
            }
        }
    }
    // updtpb.F90:51
    nreq = (nreq + 1);
    // updtpb.F90:53
    tag(nreq) = 1;
    // updtpb.F90:55
    ierr = MPI_Isend(f_ptr(xsmsgm), len_of_msg, MPI_DOUBLE, my_back, tag(nreq), comm3d, &req(nreq));
    // updtpb.F90:58
    nreq = (nreq + 1);
    // updtpb.F90:59
    tag(nreq) = 1;
    // updtpb.F90:61
    ierr = MPI_Irecv(f_ptr(xrmsgp), len_of_msg, MPI_DOUBLE, my_front, tag(nreq), comm3d, &req(nreq));
    // updtpb.F90:64
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                xsmsgp((1) + _a0, (1) + _a1) = tp(nxl, (1) + _a0, (1) + _a1);
            }
        }
    }
    // updtpb.F90:66
    nreq = (nreq + 1);
    // updtpb.F90:68
    tag(nreq) = 0;
    // updtpb.F90:70
    ierr = MPI_Isend(f_ptr(xsmsgp), len_of_msg, MPI_DOUBLE, my_front, tag(nreq), comm3d, &req(nreq));
    // updtpb.F90:73
    ierr = MPI_Waitall(nreq, f_ptr(req), f_ptr(stat));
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
    len_of_msg = (nxl * nzl);
    // updtpb.F90:106
    nreq = 0;
    // updtpb.F90:108
    nreq = (nreq + 1);
    // updtpb.F90:110
    tag(nreq) = 0;
    // updtpb.F90:112
    ierr = MPI_Irecv(f_ptr(yrmsgm), len_of_msg, MPI_DOUBLE, my_west, tag(nreq), comm3d, &req(nreq));
    // updtpb.F90:115
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ysmsgm((1) + _a0, (1) + _a1) = tp((1) + _a0, 1, (1) + _a1);
            }
        }
    }
    // updtpb.F90:117
    nreq = (nreq + 1);
    // updtpb.F90:119
    tag(nreq) = 1;
    // updtpb.F90:121
    ierr = MPI_Isend(f_ptr(ysmsgm), len_of_msg, MPI_DOUBLE, my_west, tag(nreq), comm3d, &req(nreq));
    // updtpb.F90:124
    nreq = (nreq + 1);
    // updtpb.F90:125
    tag(nreq) = 1;
    // updtpb.F90:127
    ierr = MPI_Irecv(f_ptr(yrmsgp), len_of_msg, MPI_DOUBLE, my_east, tag(nreq), comm3d, &req(nreq));
    // updtpb.F90:130
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ysmsgp((1) + _a0, (1) + _a1) = tp((1) + _a0, nyl, (1) + _a1);
            }
        }
    }
    // updtpb.F90:132
    nreq = (nreq + 1);
    // updtpb.F90:134
    tag(nreq) = 0;
    // updtpb.F90:136
    ierr = MPI_Isend(f_ptr(ysmsgp), len_of_msg, MPI_DOUBLE, my_east, tag(nreq), comm3d, &req(nreq));
    // updtpb.F90:139
    ierr = MPI_Waitall(nreq, f_ptr(req), f_ptr(stat));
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
    len_of_msg = (nxl * nyl);
    // updtpb.F90:171
    nreq = 0;
    // updtpb.F90:173
    nreq = (nreq + 1);
    // updtpb.F90:175
    tag(nreq) = 0;
    // updtpb.F90:177
    ierr = MPI_Irecv(f_ptr(zrmsgm), len_of_msg, MPI_DOUBLE, my_south, tag(nreq), comm3d, &req(nreq));
    // updtpb.F90:180
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                zsmsgm((1) + _a0, (1) + _a1) = tp((1) + _a0, (1) + _a1, 1);
            }
        }
    }
    // updtpb.F90:182
    nreq = (nreq + 1);
    // updtpb.F90:184
    tag(nreq) = 1;
    // updtpb.F90:186
    ierr = MPI_Isend(f_ptr(zsmsgm), len_of_msg, MPI_DOUBLE, my_south, tag(nreq), comm3d, &req(nreq));
    // updtpb.F90:189
    nreq = (nreq + 1);
    // updtpb.F90:190
    tag(nreq) = 1;
    // updtpb.F90:192
    ierr = MPI_Irecv(f_ptr(zrmsgp), len_of_msg, MPI_DOUBLE, my_north, tag(nreq), comm3d, &req(nreq));
    // updtpb.F90:195
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                zsmsgp((1) + _a0, (1) + _a1) = tp((1) + _a0, (1) + _a1, nzl);
            }
        }
    }
    // updtpb.F90:197
    nreq = (nreq + 1);
    // updtpb.F90:199
    tag(nreq) = 0;
    // updtpb.F90:201
    ierr = MPI_Isend(f_ptr(zsmsgp), len_of_msg, MPI_DOUBLE, my_north, tag(nreq), comm3d, &req(nreq));
    // updtpb.F90:204
    ierr = MPI_Waitall(nreq, f_ptr(req), f_ptr(stat));
    // updtpb.F90:206
    if ((my_south == MPI_PROC_NULL)) {
        // updtpb.F90:207
        if ((ibc(5, 1) == 1)) {
            // updtpb.F90:209
            for (j = 1; j <= nyl; j += 1) {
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
            for (j = 1; j <= nyl; j += 1) {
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
    // updtpb.F90:250
    ni = nxl;
    // updtpb.F90:251
    nj = nyl;
    // updtpb.F90:252
    nk = nzl;
    // updtpb.F90:254
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_back, 0, comm3d, &req(1));
    // updtpb.F90:256
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = tp(ni, (1) + _a0, (nk + 1));
        }
    }
    // updtpb.F90:257
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_front, 0, comm3d, &req(2));
    // updtpb.F90:259
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updtpb.F90:261
    if ((my_back == MPI_PROC_NULL)) {
        // updtpb.F90:262
        if ((ibc(1, 1) == 1)) {
            // updtpb.F90:263
            {
                const int _n0 = (nj) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp(0, (1) + _a0, (nk + 1)) = (((cb * xbc(1, 1)) + (c1 * tp(1, (1) + _a0, (nk + 1)))) + (c2 * tp(2, (1) + _a0, (nk + 1))));
                }
            }
            // updtpb.F90:264
        } else {
            // updtpb.F90:265
            {
                const int _n0 = (nj) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp(0, (1) + _a0, (nk + 1)) = tp(1, (1) + _a0, (nk + 1));
                }
            }
            // updtpb.F90:266
        }
        // updtpb.F90:267
    } else {
        // updtpb.F90:268
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp(0, (1) + _a0, (nk + 1)) = rmj((1) + _a0);
            }
        }
        // updtpb.F90:269
    }
    // updtpb.F90:271
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_back, 1, comm3d, &req(1));
    // updtpb.F90:273
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = tp(ni, (1) + _a0, 0);
        }
    }
    // updtpb.F90:274
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_front, 1, comm3d, &req(2));
    // updtpb.F90:276
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updtpb.F90:278
    if ((my_back == MPI_PROC_NULL)) {
        // updtpb.F90:279
        if ((ibc(1, 1) == 1)) {
            // updtpb.F90:280
            {
                const int _n0 = (nj) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp(0, (1) + _a0, 0) = (((cb * xbc(1, 1)) + (c1 * tp(1, (1) + _a0, 0))) + (c2 * tp(2, (1) + _a0, 0)));
                }
            }
            // updtpb.F90:281
        } else {
            // updtpb.F90:282
            {
                const int _n0 = (nj) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp(0, (1) + _a0, 0) = tp(1, (1) + _a0, 0);
                }
            }
            // updtpb.F90:283
        }
        // updtpb.F90:284
    } else {
        // updtpb.F90:285
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp(0, (1) + _a0, 0) = rmj((1) + _a0);
            }
        }
        // updtpb.F90:286
    }
    // updtpb.F90:288
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_front, 2, comm3d, &req(1));
    // updtpb.F90:290
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = tp(1, (1) + _a0, 0);
        }
    }
    // updtpb.F90:291
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_back, 2, comm3d, &req(2));
    // updtpb.F90:293
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updtpb.F90:295
    if ((my_front == MPI_PROC_NULL)) {
        // updtpb.F90:296
        if ((ibc(2, 1) == 1)) {
            // updtpb.F90:297
            {
                const int _n0 = (nj) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((ni + 1), (1) + _a0, 0) = (((cb * xbc(2, 1)) + (c1 * tp(ni, (1) + _a0, 0))) + (c2 * tp((ni - 1), (1) + _a0, 0)));
                }
            }
            // updtpb.F90:298
        } else {
            // updtpb.F90:299
            {
                const int _n0 = (nj) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((ni + 1), (1) + _a0, 0) = tp(ni, (1) + _a0, 0);
                }
            }
            // updtpb.F90:300
        }
        // updtpb.F90:301
    } else {
        // updtpb.F90:302
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp((ni + 1), (1) + _a0, 0) = rmj((1) + _a0);
            }
        }
        // updtpb.F90:303
    }
    // updtpb.F90:305
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_back, 3, comm3d, &req(1));
    // updtpb.F90:307
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = tp(ni, (nj + 1), (1) + _a0);
        }
    }
    // updtpb.F90:308
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_front, 3, comm3d, &req(2));
    // updtpb.F90:310
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updtpb.F90:312
    if ((my_back == MPI_PROC_NULL)) {
        // updtpb.F90:313
        if ((ibc(1, 1) == 1)) {
            // updtpb.F90:314
            {
                const int _n0 = (nk) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp(0, (nj + 1), (1) + _a0) = (((cb * xbc(1, 1)) + (c1 * tp(1, (nj + 1), (1) + _a0))) + (c2 * tp(2, (nj + 1), (1) + _a0)));
                }
            }
            // updtpb.F90:315
        } else {
            // updtpb.F90:316
            {
                const int _n0 = (nk) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp(0, (nj + 1), (1) + _a0) = tp(1, (nj + 1), (1) + _a0);
                }
            }
            // updtpb.F90:317
        }
        // updtpb.F90:318
    } else {
        // updtpb.F90:319
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp(0, (nj + 1), (1) + _a0) = rmk((1) + _a0);
            }
        }
        // updtpb.F90:320
    }
    // updtpb.F90:322
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_back, 4, comm3d, &req(1));
    // updtpb.F90:324
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = tp(ni, 0, (1) + _a0);
        }
    }
    // updtpb.F90:325
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_front, 4, comm3d, &req(2));
    // updtpb.F90:327
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updtpb.F90:329
    if ((my_back == MPI_PROC_NULL)) {
        // updtpb.F90:330
        if ((ibc(1, 1) == 1)) {
            // updtpb.F90:331
            {
                const int _n0 = (nk) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp(0, 0, (1) + _a0) = (((cb * xbc(1, 1)) + (c1 * tp(1, 0, (1) + _a0))) + (c2 * tp(2, 0, (1) + _a0)));
                }
            }
            // updtpb.F90:332
        } else {
            // updtpb.F90:333
            {
                const int _n0 = (nk) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp(0, 0, (1) + _a0) = tp(1, 0, (1) + _a0);
                }
            }
            // updtpb.F90:334
        }
        // updtpb.F90:335
    } else {
        // updtpb.F90:336
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp(0, 0, (1) + _a0) = rmk((1) + _a0);
            }
        }
        // updtpb.F90:337
    }
    // updtpb.F90:339
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_front, 5, comm3d, &req(1));
    // updtpb.F90:341
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = tp(1, 0, (1) + _a0);
        }
    }
    // updtpb.F90:342
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_back, 5, comm3d, &req(2));
    // updtpb.F90:344
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updtpb.F90:346
    if ((my_front == MPI_PROC_NULL)) {
        // updtpb.F90:347
        if ((ibc(2, 1) == 1)) {
            // updtpb.F90:348
            {
                const int _n0 = (nk) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((ni + 1), 0, (1) + _a0) = (((cb * xbc(2, 1)) + (c1 * tp(ni, 0, (1) + _a0))) + (c2 * tp((ni - 1), 0, (1) + _a0)));
                }
            }
            // updtpb.F90:349
        } else {
            // updtpb.F90:350
            {
                const int _n0 = (nk) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((ni + 1), 0, (1) + _a0) = tp(ni, 0, (1) + _a0);
                }
            }
            // updtpb.F90:351
        }
        // updtpb.F90:352
    } else {
        // updtpb.F90:353
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp((ni + 1), 0, (1) + _a0) = rmk((1) + _a0);
            }
        }
        // updtpb.F90:354
    }
    // updtpb.F90:356
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_west, 6, comm3d, &req(1));
    // updtpb.F90:358
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = tp((1) + _a0, nj, (nk + 1));
        }
    }
    // updtpb.F90:359
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_east, 6, comm3d, &req(2));
    // updtpb.F90:361
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updtpb.F90:363
    if ((my_west == MPI_PROC_NULL)) {
        // updtpb.F90:364
        if ((ibc(3, 1) == 1)) {
            // updtpb.F90:365
            {
                const int _n0 = (ni) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((1) + _a0, 0, (nk + 1)) = (((cb * xbc(3, 1)) + (c1 * tp((1) + _a0, 1, (nk + 1)))) + (c2 * tp((1) + _a0, 2, (nk + 1))));
                }
            }
            // updtpb.F90:366
        } else {
            // updtpb.F90:367
            {
                const int _n0 = (ni) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((1) + _a0, 0, (nk + 1)) = tp((1) + _a0, 1, (nk + 1));
                }
            }
            // updtpb.F90:368
        }
        // updtpb.F90:369
    } else {
        // updtpb.F90:370
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp((1) + _a0, 0, (nk + 1)) = rmi((1) + _a0);
            }
        }
        // updtpb.F90:371
    }
    // updtpb.F90:373
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_west, 7, comm3d, &req(1));
    // updtpb.F90:375
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = tp((1) + _a0, nj, 0);
        }
    }
    // updtpb.F90:376
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_east, 7, comm3d, &req(2));
    // updtpb.F90:378
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updtpb.F90:380
    if ((my_west == MPI_PROC_NULL)) {
        // updtpb.F90:381
        if ((ibc(3, 1) == 1)) {
            // updtpb.F90:382
            {
                const int _n0 = (ni) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((1) + _a0, 0, 0) = (((cb * xbc(3, 1)) + (c1 * tp((1) + _a0, 1, 0))) + (c2 * tp((1) + _a0, 2, 0)));
                }
            }
            // updtpb.F90:383
        } else {
            // updtpb.F90:384
            {
                const int _n0 = (ni) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((1) + _a0, 0, 0) = tp((1) + _a0, 1, 0);
                }
            }
            // updtpb.F90:385
        }
        // updtpb.F90:386
    } else {
        // updtpb.F90:387
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp((1) + _a0, 0, 0) = rmi((1) + _a0);
            }
        }
        // updtpb.F90:388
    }
    // updtpb.F90:390
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_east, 8, comm3d, &req(1));
    // updtpb.F90:392
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = tp((1) + _a0, 1, 0);
        }
    }
    // updtpb.F90:393
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_west, 8, comm3d, &req(2));
    // updtpb.F90:395
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updtpb.F90:397
    if ((my_east == MPI_PROC_NULL)) {
        // updtpb.F90:398
        if ((ibc(4, 1) == 1)) {
            // updtpb.F90:399
            {
                const int _n0 = (ni) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((1) + _a0, (nj + 1), 0) = (((cb * xbc(4, 1)) + (c1 * tp((1) + _a0, nj, 0))) + (c2 * tp((1) + _a0, (nj - 1), 0)));
                }
            }
            // updtpb.F90:400
        } else {
            // updtpb.F90:401
            {
                const int _n0 = (ni) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((1) + _a0, (nj + 1), 0) = tp((1) + _a0, nj, 0);
                }
            }
            // updtpb.F90:402
        }
        // updtpb.F90:403
    } else {
        // updtpb.F90:404
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp((1) + _a0, (nj + 1), 0) = rmi((1) + _a0);
            }
        }
        // updtpb.F90:405
    }
    // updtpb.F90:414
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_east, 9, comm3d, &req(1));
    // updtpb.F90:416
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = tp((1) + _a0, 1, (nk + 1));
        }
    }
    // updtpb.F90:417
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_west, 9, comm3d, &req(2));
    // updtpb.F90:419
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updtpb.F90:421
    if ((my_east == MPI_PROC_NULL)) {
        // updtpb.F90:422
        if ((ibc(4, 1) == 1)) {
            // updtpb.F90:423
            {
                const int _n0 = (ni) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((1) + _a0, (nj + 1), (nk + 1)) = (((cb * xbc(4, 1)) + (c1 * tp((1) + _a0, nj, (nk + 1)))) + (c2 * tp((1) + _a0, (nj - 1), (nk + 1))));
                }
            }
            // updtpb.F90:424
        } else {
            // updtpb.F90:425
            {
                const int _n0 = (ni) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((1) + _a0, (nj + 1), (nk + 1)) = tp((1) + _a0, nj, (nk + 1));
                }
            }
            // updtpb.F90:426
        }
        // updtpb.F90:427
    } else {
        // updtpb.F90:428
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp((1) + _a0, (nj + 1), (nk + 1)) = rmi((1) + _a0);
            }
        }
        // updtpb.F90:429
    }
    // updtpb.F90:431
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_front, 10, comm3d, &req(1));
    // updtpb.F90:433
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = tp(1, (1) + _a0, (nk + 1));
        }
    }
    // updtpb.F90:434
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_back, 10, comm3d, &req(2));
    // updtpb.F90:436
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updtpb.F90:438
    if ((my_front == MPI_PROC_NULL)) {
        // updtpb.F90:439
        if ((ibc(2, 1) == 1)) {
            // updtpb.F90:440
            {
                const int _n0 = (nj) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((ni + 1), (1) + _a0, (nk + 1)) = (((cb * xbc(2, 1)) + (c1 * tp(ni, (1) + _a0, (nk + 1)))) + (c2 * tp((ni - 1), (1) + _a0, (nk + 1))));
                }
            }
            // updtpb.F90:441
        } else {
            // updtpb.F90:442
            {
                const int _n0 = (nj) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((ni + 1), (1) + _a0, (nk + 1)) = tp(ni, (1) + _a0, (nk + 1));
                }
            }
            // updtpb.F90:443
        }
        // updtpb.F90:444
    } else {
        // updtpb.F90:445
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp((ni + 1), (1) + _a0, (nk + 1)) = rmj((1) + _a0);
            }
        }
        // updtpb.F90:446
    }
    // updtpb.F90:448
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_front, 11, comm3d, &req(1));
    // updtpb.F90:450
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = tp(1, (nj + 1), (1) + _a0);
        }
    }
    // updtpb.F90:451
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_back, 11, comm3d, &req(2));
    // updtpb.F90:453
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updtpb.F90:455
    if ((my_front == MPI_PROC_NULL)) {
        // updtpb.F90:456
        if ((ibc(2, 1) == 1)) {
            // updtpb.F90:457
            {
                const int _n0 = (nk) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((ni + 1), (nj + 1), (1) + _a0) = (((cb * xbc(2, 1)) + (c1 * tp(ni, (nj + 1), (1) + _a0))) + (c2 * tp((ni - 1), (nj + 1), (1) + _a0)));
                }
            }
            // updtpb.F90:458
        } else {
            // updtpb.F90:459
            {
                const int _n0 = (nk) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((ni + 1), (nj + 1), (1) + _a0) = tp(ni, (nj + 1), (1) + _a0);
                }
            }
            // updtpb.F90:460
        }
        // updtpb.F90:461
    } else {
        // updtpb.F90:462
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                tp((ni + 1), (nj + 1), (1) + _a0) = rmk((1) + _a0);
            }
        }
        // updtpb.F90:463
    }
    // updtpb.F90:466
    ierr = MPI_Irecv(f_ptr(rmv), 4, MPI_DOUBLE, my_back, 0, comm3d, &req(1));
    // updtpb.F90:467
    smv(1) = tp(ni, 0, 0);
    // updtpb.F90:468
    smv(2) = tp(ni, (nj + 1), 0);
    // updtpb.F90:469
    smv(3) = tp(ni, 0, (nk + 1));
    // updtpb.F90:470
    smv(4) = tp(ni, (nj + 1), (nk + 1));
    // updtpb.F90:472
    ierr = MPI_Isend(f_ptr(smv), 4, MPI_DOUBLE, my_front, 0, comm3d, &req(2));
    // updtpb.F90:473
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updtpb.F90:475
    if ((my_back == MPI_PROC_NULL)) {
        // updtpb.F90:476
        if ((ibc(1, 1) == 1)) {
            // updtpb.F90:477
            tp(0, 0, 0) = (((cb * xbc(1, 1)) + (c1 * tp(1, 0, 0))) + (c2 * tp(2, 0, 0)));
            // updtpb.F90:478
            tp(0, (nj + 1), 0) = (((cb * xbc(1, 1)) + (c1 * tp(1, (nj + 1), 0))) + (c2 * tp(2, (nj + 1), 0)));
            // updtpb.F90:479
            tp(0, 0, (nk + 1)) = (((cb * xbc(1, 1)) + (c1 * tp(1, 0, (nk + 1)))) + (c2 * tp(2, 0, (nk + 1))));
            // updtpb.F90:480
            tp(0, (nj + 1), (nk + 1)) = (((cb * xbc(1, 1)) + (c1 * tp(1, (nj + 1), (nk + 1)))) + (c2 * tp(2, (nj + 1), (nk + 1))));
            // updtpb.F90:481
        } else {
            // updtpb.F90:482
            tp(0, 0, 0) = tp(1, 0, 0);
            // updtpb.F90:483
            tp(0, (nj + 1), 0) = tp(1, (nj + 1), 0);
            // updtpb.F90:484
            tp(0, 0, (nk + 1)) = tp(1, 0, (nk + 1));
            // updtpb.F90:485
            tp(0, (nj + 1), (nk + 1)) = tp(1, (nj + 1), (nk + 1));
            // updtpb.F90:486
        }
        // updtpb.F90:487
    } else {
        // updtpb.F90:488
        tp(0, 0, 0) = rmv(1);
        // updtpb.F90:489
        tp(0, (nj + 1), 0) = rmv(2);
        // updtpb.F90:490
        tp(0, 0, (nk + 1)) = rmv(3);
        // updtpb.F90:491
        tp(0, (nj + 1), (nk + 1)) = rmv(4);
        // updtpb.F90:492
    }
    // updtpb.F90:494
    ierr = MPI_Irecv(f_ptr(rmv), 4, MPI_DOUBLE, my_front, 1, comm3d, &req(1));
    // updtpb.F90:496
    smv(1) = tp(1, 0, 0);
    // updtpb.F90:497
    smv(2) = tp(1, (nj + 1), 0);
    // updtpb.F90:498
    smv(3) = tp(1, 0, (nk + 1));
    // updtpb.F90:499
    smv(4) = tp(1, (nj + 1), (nk + 1));
    // updtpb.F90:501
    ierr = MPI_Isend(f_ptr(smv), 4, MPI_DOUBLE, my_back, 1, comm3d, &req(2));
    // updtpb.F90:502
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updtpb.F90:504
    if ((my_front == MPI_PROC_NULL)) {
        // updtpb.F90:505
        if ((ibc(2, 1) == 1)) {
            // updtpb.F90:506
            tp((ni + 1), 0, 0) = (((cb * xbc(2, 1)) + (c1 * tp(ni, 0, 0))) + (c2 * tp((ni - 1), 0, 0)));
            // updtpb.F90:507
            tp((ni + 1), (nj + 1), 0) = (((cb * xbc(2, 1)) + (c1 * tp(ni, (nj + 1), 0))) + (c2 * tp((ni - 1), (nj + 1), 0)));
            // updtpb.F90:508
            tp((ni + 1), 0, (nk + 1)) = (((cb * xbc(2, 1)) + (c1 * tp(ni, 0, (nk + 1)))) + (c2 * tp((ni - 1), 0, (nk + 1))));
            // updtpb.F90:509
            tp((ni + 1), (nj + 1), (nk + 1)) = (((cb * xbc(2, 1)) + (c1 * tp(ni, (nj + 1), (nk + 1)))) + (c2 * tp((ni - 1), (nj + 1), (nk + 1))));
            // updtpb.F90:510
        } else {
            // updtpb.F90:511
            tp((ni + 1), 0, 0) = tp(ni, 0, 0);
            // updtpb.F90:512
            tp((ni + 1), (nj + 1), 0) = tp(ni, (nj + 1), 0);
            // updtpb.F90:513
            tp((ni + 1), 0, (nk + 1)) = tp(ni, 0, (nk + 1));
            // updtpb.F90:514
            tp((ni + 1), (nj + 1), (nk + 1)) = tp(ni, (nj + 1), (nk + 1));
            // updtpb.F90:515
        }
        // updtpb.F90:516
    } else {
        // updtpb.F90:517
        tp((ni + 1), 0, 0) = rmv(1);
        // updtpb.F90:518
        tp((ni + 1), (nj + 1), 0) = rmv(2);
        // updtpb.F90:519
        tp((ni + 1), 0, (nk + 1)) = rmv(3);
        // updtpb.F90:520
        tp((ni + 1), (nj + 1), (nk + 1)) = rmv(4);
        // updtpb.F90:521
    }
    // updtpb.F90:523
    return ;
}
