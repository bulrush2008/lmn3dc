// C++17 translation of lmn3d/src/updvyb.F90.
#include "lmn3d.hpp"
void updvyb() {
    int nreq{};
    int len_of_msg{};
    int ni{};
    int nj{};
    int nk{};
    FArray<MPI_Request, 1> req({{{1, 4}}});
    FArray<int, 1> tag({{{1, 4}}});
    double c1{};
    double c2{};
    FArray<double, 2> yrmsgm({{{1, nxl}, {1, nzl}}});
    FArray<double, 2> ysmsgm({{{1, nxl}, {1, nzl}}});
    FArray<double, 2> yrmsgp({{{1, nxl}, {1, nzl}}});
    FArray<double, 2> ysmsgp({{{1, nxl}, {1, nzl}}});
    FArray<double, 2> zrmsgm({{{1, nxl}, {1, nyl}}});
    FArray<double, 2> zsmsgm({{{1, nxl}, {1, nyl}}});
    FArray<double, 2> zrmsgp({{{1, nxl}, {1, nyl}}});
    FArray<double, 2> zsmsgp({{{1, nxl}, {1, nyl}}});
    FArray<double, 2> xrmsgm({{{1, nyl}, {1, nzl}}});
    FArray<double, 2> xsmsgm({{{1, nyl}, {1, nzl}}});
    FArray<double, 2> xrmsgp({{{1, nyl}, {1, nzl}}});
    FArray<double, 2> xsmsgp({{{1, nyl}, {1, nzl}}});
    FArray<double, 1> rmi({{{1, nxl}}});
    FArray<double, 1> smi({{{1, nxl}}});
    FArray<double, 1> rmj({{{1, nyl}}});
    FArray<double, 1> smj({{{1, nyl}}});
    FArray<double, 1> rmk({{{1, nzl}}});
    FArray<double, 1> smk({{{1, nzl}}});
    FArray<double, 1> rmv({{{1, 4}}});
    FArray<double, 1> smv({{{1, 4}}});
    FArray<MPI_Status, 1> stat({{{1, 4}}});
    // updvyb.F90:27
    c1 = (-2.e0);
    // updvyb.F90:28
    c2 = (1.e0 / 3.e0);
    // updvyb.F90:30
    len_of_msg = (nxl * nzl);
    // updvyb.F90:32
    nreq = 0;
    // updvyb.F90:34
    nreq = (nreq + 1);
    // updvyb.F90:36
    tag(nreq) = 0;
    // updvyb.F90:38
    ierr = MPI_Irecv(f_ptr(yrmsgm), len_of_msg, MPI_DOUBLE, my_west, tag(nreq), comm3d, &req(nreq));
    // updvyb.F90:41
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ysmsgm((1) + _a0, (1) + _a1) = vy((1) + _a0, 1, (1) + _a1);
            }
        }
    }
    // updvyb.F90:43
    nreq = (nreq + 1);
    // updvyb.F90:45
    tag(nreq) = 1;
    // updvyb.F90:47
    ierr = MPI_Isend(f_ptr(ysmsgm), len_of_msg, MPI_DOUBLE, my_west, tag(nreq), comm3d, &req(nreq));
    // updvyb.F90:50
    nreq = (nreq + 1);
    // updvyb.F90:52
    tag(nreq) = 1;
    // updvyb.F90:54
    ierr = MPI_Irecv(f_ptr(yrmsgp), len_of_msg, MPI_DOUBLE, my_east, tag(nreq), comm3d, &req(nreq));
    // updvyb.F90:57
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ysmsgp((1) + _a0, (1) + _a1) = vy((1) + _a0, nyl, (1) + _a1);
            }
        }
    }
    // updvyb.F90:59
    nreq = (nreq + 1);
    // updvyb.F90:60
    tag(nreq) = 0;
    // updvyb.F90:62
    ierr = MPI_Isend(f_ptr(ysmsgp), len_of_msg, MPI_DOUBLE, my_east, tag(nreq), comm3d, &req(nreq));
    // updvyb.F90:65
    ierr = MPI_Waitall(nreq, f_ptr(req), f_ptr(stat));
    // updvyb.F90:68
    if ((my_west == MPI_PROC_NULL)) {
        // updvyb.F90:70
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, 1, (1) + _a1) = 0.e0;
                }
            }
        }
        // updvyb.F90:71
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, 0, (1) + _a1) = (-vy((1) + _a0, 2, (1) + _a1));
                }
            }
        }
        // updvyb.F90:72
    } else {
        // updvyb.F90:73
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, 0, (1) + _a1) = yrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updvyb.F90:74
    }
    // updvyb.F90:76
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, (-1), (1) + _a1) = 0.e0;
            }
        }
    }
    // updvyb.F90:79
    if ((my_east == MPI_PROC_NULL)) {
        // updvyb.F90:80
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, (nyl + 1), (1) + _a1) = 0.e0;
                }
            }
        }
        // updvyb.F90:81
    } else {
        // updvyb.F90:82
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, (nyl + 1), (1) + _a1) = yrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updvyb.F90:83
    }
    // updvyb.F90:85
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, (nyl + 2), (1) + _a1) = 0.e0;
            }
        }
    }
    // updvyb.F90:86
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, (nyl + 3), (1) + _a1) = 0.e0;
            }
        }
    }
    // updvyb.F90:88
    len_of_msg = (nxl * nyl);
    // updvyb.F90:90
    nreq = 0;
    // updvyb.F90:92
    nreq = (nreq + 1);
    // updvyb.F90:94
    tag(nreq) = 0;
    // updvyb.F90:96
    ierr = MPI_Irecv(f_ptr(zrmsgm), len_of_msg, MPI_DOUBLE, my_south, tag(nreq), comm3d, &req(nreq));
    // updvyb.F90:99
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                zsmsgm((1) + _a0, (1) + _a1) = vy((1) + _a0, (1) + _a1, 1);
            }
        }
    }
    // updvyb.F90:101
    nreq = (nreq + 1);
    // updvyb.F90:103
    tag(nreq) = 1;
    // updvyb.F90:105
    ierr = MPI_Isend(f_ptr(zsmsgm), len_of_msg, MPI_DOUBLE, my_south, tag(nreq), comm3d, &req(nreq));
    // updvyb.F90:108
    nreq = (nreq + 1);
    // updvyb.F90:110
    tag(nreq) = 1;
    // updvyb.F90:112
    ierr = MPI_Irecv(f_ptr(zrmsgp), len_of_msg, MPI_DOUBLE, my_north, tag(nreq), comm3d, &req(nreq));
    // updvyb.F90:115
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                zsmsgp((1) + _a0, (1) + _a1) = vy((1) + _a0, (1) + _a1, nzl);
            }
        }
    }
    // updvyb.F90:117
    nreq = (nreq + 1);
    // updvyb.F90:118
    tag(nreq) = 0;
    // updvyb.F90:120
    ierr = MPI_Isend(f_ptr(zsmsgp), len_of_msg, MPI_DOUBLE, my_north, tag(nreq), comm3d, &req(nreq));
    // updvyb.F90:123
    ierr = MPI_Waitall(nreq, f_ptr(req), f_ptr(stat));
    // updvyb.F90:126
    if ((my_south == MPI_PROC_NULL)) {
        // updvyb.F90:127
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, (1) + _a1, 0) = ((c1 * vy((1) + _a0, (1) + _a1, 1)) + (c2 * vy((1) + _a0, (1) + _a1, 2)));
                }
            }
        }
        // updvyb.F90:128
    } else {
        // updvyb.F90:129
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, (1) + _a1, 0) = zrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updvyb.F90:130
    }
    // updvyb.F90:132
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, (1) + _a1, (-1)) = 0.e0;
            }
        }
    }
    // updvyb.F90:135
    if ((my_north == MPI_PROC_NULL)) {
        // updvyb.F90:136
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, (1) + _a1, (nzl + 1)) = ((c1 * vy((1) + _a0, (1) + _a1, nzl)) + (c2 * vy((1) + _a0, (1) + _a1, (nzl - 1))));
                }
            }
        }
        // updvyb.F90:137
    } else {
        // updvyb.F90:138
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, (1) + _a1, (nzl + 1)) = zrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updvyb.F90:139
    }
    // updvyb.F90:141
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, (1) + _a1, (nzl + 2)) = 0.e0;
            }
        }
    }
    // updvyb.F90:143
    len_of_msg = (nyl * nzl);
    // updvyb.F90:145
    nreq = 0;
    // updvyb.F90:147
    nreq = (nreq + 1);
    // updvyb.F90:149
    tag(nreq) = 0;
    // updvyb.F90:151
    ierr = MPI_Irecv(f_ptr(xrmsgm), len_of_msg, MPI_DOUBLE, my_back, tag(nreq), comm3d, &req(nreq));
    // updvyb.F90:154
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                xsmsgm((1) + _a0, (1) + _a1) = vy(1, (1) + _a0, (1) + _a1);
            }
        }
    }
    // updvyb.F90:156
    nreq = (nreq + 1);
    // updvyb.F90:158
    tag(nreq) = 1;
    // updvyb.F90:160
    ierr = MPI_Isend(f_ptr(xsmsgm), len_of_msg, MPI_DOUBLE, my_back, tag(nreq), comm3d, &req(nreq));
    // updvyb.F90:163
    nreq = (nreq + 1);
    // updvyb.F90:165
    tag(nreq) = 1;
    // updvyb.F90:167
    ierr = MPI_Irecv(f_ptr(xrmsgp), len_of_msg, MPI_DOUBLE, my_front, tag(nreq), comm3d, &req(nreq));
    // updvyb.F90:170
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                xsmsgp((1) + _a0, (1) + _a1) = vy(nxl, (1) + _a0, (1) + _a1);
            }
        }
    }
    // updvyb.F90:172
    nreq = (nreq + 1);
    // updvyb.F90:173
    tag(nreq) = 0;
    // updvyb.F90:175
    ierr = MPI_Isend(f_ptr(xsmsgp), len_of_msg, MPI_DOUBLE, my_front, tag(nreq), comm3d, &req(nreq));
    // updvyb.F90:178
    ierr = MPI_Waitall(nreq, f_ptr(req), f_ptr(stat));
    // updvyb.F90:181
    if ((my_back == MPI_PROC_NULL)) {
        // updvyb.F90:182
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy(0, (1) + _a0, (1) + _a1) = ((c1 * vy(1, (1) + _a0, (1) + _a1)) + (c2 * vy(2, (1) + _a0, (1) + _a1)));
                }
            }
        }
        // updvyb.F90:183
    } else {
        // updvyb.F90:184
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy(0, (1) + _a0, (1) + _a1) = xrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updvyb.F90:185
    }
    // updvyb.F90:187
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((-1), (1) + _a0, (1) + _a1) = 0.e0;
            }
        }
    }
    // updvyb.F90:190
    if ((my_front == MPI_PROC_NULL)) {
        // updvyb.F90:191
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((nxl + 1), (1) + _a0, (1) + _a1) = ((c1 * vy(nxl, (1) + _a0, (1) + _a1)) + (c2 * vy((nxl - 1), (1) + _a0, (1) + _a1)));
                }
            }
        }
        // updvyb.F90:192
    } else {
        // updvyb.F90:193
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((nxl + 1), (1) + _a0, (1) + _a1) = xrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updvyb.F90:194
    }
    // updvyb.F90:196
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((nxl + 2), (1) + _a0, (1) + _a1) = 0.e0;
            }
        }
    }
    // updvyb.F90:201
    ni = nxl;
    // updvyb.F90:202
    nj = nyl;
    // updvyb.F90:203
    nk = nzl;
    // updvyb.F90:205
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_back, 0, comm3d, &req(1));
    // updvyb.F90:207
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = vy(ni, (1) + _a0, (nk + 1));
        }
    }
    // updvyb.F90:208
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_front, 0, comm3d, &req(2));
    // updvyb.F90:210
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updvyb.F90:212
    if ((my_back == MPI_PROC_NULL)) {
        // updvyb.F90:213
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy(0, (1) + _a0, (nk + 1)) = ((c1 * vy(1, (1) + _a0, (nk + 1))) + (c2 * vy(2, (1) + _a0, (nk + 1))));
            }
        }
        // updvyb.F90:214
    } else {
        // updvyb.F90:215
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy(0, (1) + _a0, (nk + 1)) = rmj((1) + _a0);
            }
        }
        // updvyb.F90:216
    }
    // updvyb.F90:218
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_back, 1, comm3d, &req(1));
    // updvyb.F90:220
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = vy(ni, (1) + _a0, 0);
        }
    }
    // updvyb.F90:221
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_front, 1, comm3d, &req(2));
    // updvyb.F90:223
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updvyb.F90:225
    if ((my_back == MPI_PROC_NULL)) {
        // updvyb.F90:226
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy(0, (1) + _a0, 0) = ((c1 * vy(1, (1) + _a0, 0)) + (c2 * vy(2, (1) + _a0, 0)));
            }
        }
        // updvyb.F90:227
    } else {
        // updvyb.F90:228
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy(0, (1) + _a0, 0) = rmj((1) + _a0);
            }
        }
        // updvyb.F90:229
    }
    // updvyb.F90:231
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_front, 2, comm3d, &req(1));
    // updvyb.F90:233
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = vy(1, (1) + _a0, 0);
        }
    }
    // updvyb.F90:234
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_back, 2, comm3d, &req(2));
    // updvyb.F90:236
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updvyb.F90:238
    if ((my_front == MPI_PROC_NULL)) {
        // updvyb.F90:239
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((ni + 1), (1) + _a0, 0) = ((c1 * vy(ni, (1) + _a0, 0)) + (c2 * vy((ni - 1), (1) + _a0, 0)));
            }
        }
        // updvyb.F90:240
    } else {
        // updvyb.F90:241
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((ni + 1), (1) + _a0, 0) = rmj((1) + _a0);
            }
        }
        // updvyb.F90:242
    }
    // updvyb.F90:244
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_back, 3, comm3d, &req(1));
    // updvyb.F90:246
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = vy(ni, (nj + 1), (1) + _a0);
        }
    }
    // updvyb.F90:247
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_front, 3, comm3d, &req(2));
    // updvyb.F90:249
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updvyb.F90:251
    if ((my_back == MPI_PROC_NULL)) {
        // updvyb.F90:252
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy(0, (nj + 1), (1) + _a0) = ((c1 * vy(1, (nj + 1), (1) + _a0)) + (c2 * vy(2, (nj + 1), (1) + _a0)));
            }
        }
        // updvyb.F90:253
    } else {
        // updvyb.F90:254
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy(0, (nj + 1), (1) + _a0) = rmk((1) + _a0);
            }
        }
        // updvyb.F90:255
    }
    // updvyb.F90:257
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_back, 4, comm3d, &req(1));
    // updvyb.F90:259
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = vy(ni, 0, (1) + _a0);
        }
    }
    // updvyb.F90:260
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_front, 4, comm3d, &req(2));
    // updvyb.F90:262
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updvyb.F90:264
    if ((my_back == MPI_PROC_NULL)) {
        // updvyb.F90:265
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy(0, 0, (1) + _a0) = ((c1 * vy(1, 0, (1) + _a0)) + (c2 * vy(2, 0, (1) + _a0)));
            }
        }
        // updvyb.F90:266
    } else {
        // updvyb.F90:267
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy(0, 0, (1) + _a0) = rmk((1) + _a0);
            }
        }
        // updvyb.F90:268
    }
    // updvyb.F90:270
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_front, 5, comm3d, &req(1));
    // updvyb.F90:272
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = vy(1, 0, (1) + _a0);
        }
    }
    // updvyb.F90:273
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_back, 5, comm3d, &req(2));
    // updvyb.F90:275
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updvyb.F90:277
    if ((my_front == MPI_PROC_NULL)) {
        // updvyb.F90:278
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((ni + 1), 0, (1) + _a0) = ((c1 * vy(ni, 0, (1) + _a0)) + (c2 * vy((ni - 1), 0, (1) + _a0)));
            }
        }
        // updvyb.F90:279
    } else {
        // updvyb.F90:280
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((ni + 1), 0, (1) + _a0) = rmk((1) + _a0);
            }
        }
        // updvyb.F90:281
    }
    // updvyb.F90:283
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_west, 6, comm3d, &req(1));
    // updvyb.F90:285
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = vy((1) + _a0, nj, (nk + 1));
        }
    }
    // updvyb.F90:286
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_east, 6, comm3d, &req(2));
    // updvyb.F90:288
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updvyb.F90:290
    if ((my_west == MPI_PROC_NULL)) {
        // updvyb.F90:291
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, 0, (nk + 1)) = (-vy((1) + _a0, 2, (nk + 1)));
            }
        }
        // updvyb.F90:292
    } else {
        // updvyb.F90:293
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, 0, (nk + 1)) = rmi((1) + _a0);
            }
        }
        // updvyb.F90:294
    }
    // updvyb.F90:296
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_west, 7, comm3d, &req(1));
    // updvyb.F90:298
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = vy((1) + _a0, nj, 0);
        }
    }
    // updvyb.F90:299
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_east, 7, comm3d, &req(2));
    // updvyb.F90:301
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updvyb.F90:303
    if ((my_west == MPI_PROC_NULL)) {
        // updvyb.F90:304
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, 0, 0) = (-vy((1) + _a0, 2, 0));
            }
        }
        // updvyb.F90:305
    } else {
        // updvyb.F90:306
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, 0, 0) = rmi((1) + _a0);
            }
        }
        // updvyb.F90:307
    }
    // updvyb.F90:309
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_east, 8, comm3d, &req(1));
    // updvyb.F90:311
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = vy((1) + _a0, 1, 0);
        }
    }
    // updvyb.F90:312
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_west, 8, comm3d, &req(2));
    // updvyb.F90:314
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updvyb.F90:316
    if ((my_east == MPI_PROC_NULL)) {
        // updvyb.F90:317
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, (nj + 1), 0) = 0.e0;
            }
        }
        // updvyb.F90:318
    } else {
        // updvyb.F90:319
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, (nj + 1), 0) = rmi((1) + _a0);
            }
        }
        // updvyb.F90:320
    }
    // updvyb.F90:322
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_east, 9, comm3d, &req(1));
    // updvyb.F90:324
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = vy((1) + _a0, 1, (nk + 1));
        }
    }
    // updvyb.F90:325
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_west, 9, comm3d, &req(2));
    // updvyb.F90:327
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updvyb.F90:329
    if ((my_east == MPI_PROC_NULL)) {
        // updvyb.F90:330
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, (nj + 1), (nk + 1)) = 0.e0;
            }
        }
        // updvyb.F90:331
    } else {
        // updvyb.F90:332
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, (nj + 1), (nk + 1)) = rmi((1) + _a0);
            }
        }
        // updvyb.F90:333
    }
    // updvyb.F90:335
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_front, 10, comm3d, &req(1));
    // updvyb.F90:337
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = vy(1, (1) + _a0, (nk + 1));
        }
    }
    // updvyb.F90:338
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_back, 10, comm3d, &req(2));
    // updvyb.F90:340
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updvyb.F90:342
    if ((my_front == MPI_PROC_NULL)) {
        // updvyb.F90:343
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((ni + 1), (1) + _a0, (nk + 1)) = ((c1 * vy(ni, (1) + _a0, (nk + 1))) + (c2 * vy((ni - 1), (1) + _a0, (nk + 1))));
            }
        }
        // updvyb.F90:344
    } else {
        // updvyb.F90:345
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((ni + 1), (1) + _a0, (nk + 1)) = rmj((1) + _a0);
            }
        }
        // updvyb.F90:346
    }
    // updvyb.F90:348
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_front, 11, comm3d, &req(1));
    // updvyb.F90:350
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = vy(1, (nj + 1), (1) + _a0);
        }
    }
    // updvyb.F90:351
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_back, 11, comm3d, &req(2));
    // updvyb.F90:353
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updvyb.F90:355
    if ((my_front == MPI_PROC_NULL)) {
        // updvyb.F90:356
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((ni + 1), (nj + 1), (1) + _a0) = ((c1 * vy(ni, (nj + 1), (1) + _a0)) + (c2 * vy((ni - 1), (nj + 1), (1) + _a0)));
            }
        }
        // updvyb.F90:357
    } else {
        // updvyb.F90:358
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((ni + 1), (nj + 1), (1) + _a0) = rmk((1) + _a0);
            }
        }
        // updvyb.F90:359
    }
    // updvyb.F90:362
    ierr = MPI_Irecv(f_ptr(rmv), 4, MPI_DOUBLE, my_back, 0, comm3d, &req(1));
    // updvyb.F90:364
    smv(1) = vy(ni, 0, 0);
    // updvyb.F90:365
    smv(2) = vy(ni, (nj + 1), 0);
    // updvyb.F90:366
    smv(3) = vy(ni, 0, (nk + 1));
    // updvyb.F90:367
    smv(4) = vy(ni, (nj + 1), (nk + 1));
    // updvyb.F90:369
    ierr = MPI_Isend(f_ptr(smv), 4, MPI_DOUBLE, my_front, 0, comm3d, &req(2));
    // updvyb.F90:370
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updvyb.F90:372
    if ((my_back == MPI_PROC_NULL)) {
        // updvyb.F90:373
        vy(0, 0, 0) = ((c1 * vy(1, 0, 0)) + (c2 * vy(2, 0, 0)));
        // updvyb.F90:374
        vy(0, (nj + 1), 0) = ((c1 * vy(1, (nj + 1), 0)) + (c2 * vy(2, (nj + 1), 0)));
        // updvyb.F90:375
        vy(0, 0, (nk + 1)) = ((c1 * vy(1, 0, (nk + 1))) + (c2 * vy(2, 0, (nk + 1))));
        // updvyb.F90:376
        vy(0, (nj + 1), (nk + 1)) = ((c1 * vy(1, (nj + 1), (nk + 1))) + (c2 * vy(2, (nj + 1), (nk + 1))));
        // updvyb.F90:377
    } else {
        // updvyb.F90:378
        vy(0, 0, 0) = rmv(1);
        // updvyb.F90:379
        vy(0, (nj + 1), 0) = rmv(2);
        // updvyb.F90:380
        vy(0, 0, (nk + 1)) = rmv(3);
        // updvyb.F90:381
        vy(0, (nj + 1), (nk + 1)) = rmv(4);
        // updvyb.F90:382
    }
    // updvyb.F90:384
    ierr = MPI_Irecv(f_ptr(rmv), 4, MPI_DOUBLE, my_front, 1, comm3d, &req(1));
    // updvyb.F90:386
    smv(1) = vy(1, 0, 0);
    // updvyb.F90:387
    smv(2) = vy(1, (nj + 1), 0);
    // updvyb.F90:388
    smv(3) = vy(1, 0, (nk + 1));
    // updvyb.F90:389
    smv(4) = vy(1, (nj + 1), (nk + 1));
    // updvyb.F90:391
    ierr = MPI_Isend(f_ptr(smv), 4, MPI_DOUBLE, my_back, 1, comm3d, &req(2));
    // updvyb.F90:392
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updvyb.F90:394
    if ((my_front == MPI_PROC_NULL)) {
        // updvyb.F90:395
        vy((ni + 1), 0, 0) = ((c1 * vy(ni, 0, 0)) + (c2 * vy((ni - 1), 0, 0)));
        // updvyb.F90:396
        vy((ni + 1), (nj + 1), 0) = ((c1 * vy(ni, (nj + 1), 0)) + (c2 * vy((ni - 1), (nj + 1), 0)));
        // updvyb.F90:397
        vy((ni + 1), 0, (nk + 1)) = ((c1 * vy(ni, 0, (nk + 1))) + (c2 * vy((ni - 1), 0, (nk + 1))));
        // updvyb.F90:398
        vy((ni + 1), (nj + 1), (nk + 1)) = ((c1 * vy(ni, (nj + 1), (nk + 1))) + (c2 * vy((ni - 1), (nj + 1), (nk + 1))));
        // updvyb.F90:399
    } else {
        // updvyb.F90:400
        vy((ni + 1), 0, 0) = rmv(1);
        // updvyb.F90:401
        vy((ni + 1), (nj + 1), 0) = rmv(2);
        // updvyb.F90:402
        vy((ni + 1), 0, (nk + 1)) = rmv(3);
        // updvyb.F90:403
        vy((ni + 1), (nj + 1), (nk + 1)) = rmv(4);
        // updvyb.F90:404
    }
    // updvyb.F90:406
    return ;
}
