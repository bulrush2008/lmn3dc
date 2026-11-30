// C++17 translation of lmn3d/src/updwzb.F90.
#include "lmn3d.hpp"
void updwzb() {
    int nreq{};
    int len_of_msg{};
    int ni{};
    int nj{};
    int nk{};
    FArray<MPI_Request, 1> req({{{1, 4}}});
    FArray<int, 1> tag({{{1, 4}}});
    double c1{};
    double c2{};
    FArray<double, 2> zrmsgm({{{1, nxl}, {1, nyl}}});
    FArray<double, 2> zsmsgm({{{1, nxl}, {1, nyl}}});
    FArray<double, 2> zrmsgp({{{1, nxl}, {1, nyl}}});
    FArray<double, 2> zsmsgp({{{1, nxl}, {1, nyl}}});
    FArray<double, 2> xrmsgm({{{1, nyl}, {1, nzl}}});
    FArray<double, 2> xsmsgm({{{1, nyl}, {1, nzl}}});
    FArray<double, 2> xrmsgp({{{1, nyl}, {1, nzl}}});
    FArray<double, 2> xsmsgp({{{1, nyl}, {1, nzl}}});
    FArray<double, 2> yrmsgm({{{1, nxl}, {1, nzl}}});
    FArray<double, 2> ysmsgm({{{1, nxl}, {1, nzl}}});
    FArray<double, 2> yrmsgp({{{1, nxl}, {1, nzl}}});
    FArray<double, 2> ysmsgp({{{1, nxl}, {1, nzl}}});
    FArray<double, 1> rmi({{{1, nxl}}});
    FArray<double, 1> smi({{{1, nxl}}});
    FArray<double, 1> rmj({{{1, nyl}}});
    FArray<double, 1> smj({{{1, nyl}}});
    FArray<double, 1> rmk({{{1, nzl}}});
    FArray<double, 1> smk({{{1, nzl}}});
    FArray<double, 1> rmv({{{1, 4}}});
    FArray<double, 1> smv({{{1, 4}}});
    FArray<MPI_Status, 1> stat({{{1, 4}}});
    // updwzb.F90:27
    c1 = (-2.e0);
    // updwzb.F90:28
    c2 = (1.e0 / 3.e0);
    // updwzb.F90:30
    len_of_msg = (nxl * nyl);
    // updwzb.F90:32
    nreq = 0;
    // updwzb.F90:33
    nreq = (nreq + 1);
    // updwzb.F90:35
    tag(nreq) = 0;
    // updwzb.F90:37
    ierr = MPI_Irecv(f_ptr(zrmsgm), len_of_msg, MPI_DOUBLE, my_south, tag(nreq), comm3d, &req(nreq));
    // updwzb.F90:40
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                zsmsgm((1) + _a0, (1) + _a1) = wz((1) + _a0, (1) + _a1, 1);
            }
        }
    }
    // updwzb.F90:42
    nreq = (nreq + 1);
    // updwzb.F90:43
    tag(nreq) = 1;
    // updwzb.F90:45
    ierr = MPI_Isend(f_ptr(zsmsgm), len_of_msg, MPI_DOUBLE, my_south, tag(nreq), comm3d, &req(nreq));
    // updwzb.F90:48
    nreq = (nreq + 1);
    // updwzb.F90:49
    tag(nreq) = 1;
    // updwzb.F90:51
    ierr = MPI_Irecv(f_ptr(zrmsgp), len_of_msg, MPI_DOUBLE, my_north, tag(nreq), comm3d, &req(nreq));
    // updwzb.F90:54
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                zsmsgp((1) + _a0, (1) + _a1) = wz((1) + _a0, (1) + _a1, nzl);
            }
        }
    }
    // updwzb.F90:56
    nreq = (nreq + 1);
    // updwzb.F90:57
    tag(nreq) = 0;
    // updwzb.F90:59
    ierr = MPI_Isend(f_ptr(zsmsgp), len_of_msg, MPI_DOUBLE, my_north, tag(nreq), comm3d, &req(nreq));
    // updwzb.F90:62
    ierr = MPI_Waitall(nreq, f_ptr(req), f_ptr(stat));
    // updwzb.F90:64
    if ((my_south == MPI_PROC_NULL)) {
        // updwzb.F90:66
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (1) + _a1, 1) = 0.e0;
                }
            }
        }
        // updwzb.F90:67
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (1) + _a1, 0) = (-wz((1) + _a0, (1) + _a1, 2));
                }
            }
        }
        // updwzb.F90:68
    } else {
        // updwzb.F90:69
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (1) + _a1, 0) = zrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updwzb.F90:70
    }
    // updwzb.F90:72
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, (1) + _a1, (-1)) = 0.e0;
            }
        }
    }
    // updwzb.F90:74
    if ((my_north == MPI_PROC_NULL)) {
        // updwzb.F90:75
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (1) + _a1, (nzl + 1)) = 0.e0;
                }
            }
        }
        // updwzb.F90:76
    } else {
        // updwzb.F90:77
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (1) + _a1, (nzl + 1)) = zrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updwzb.F90:78
    }
    // updwzb.F90:80
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, (1) + _a1, (nzl + 2)) = 0.e0;
            }
        }
    }
    // updwzb.F90:81
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, (1) + _a1, (nzl + 3)) = 0.e0;
            }
        }
    }
    // updwzb.F90:83
    len_of_msg = (nyl * nzl);
    // updwzb.F90:84
    nreq = 0;
    // updwzb.F90:85
    nreq = (nreq + 1);
    // updwzb.F90:86
    tag(nreq) = 0;
    // updwzb.F90:88
    ierr = MPI_Irecv(f_ptr(xrmsgm), len_of_msg, MPI_DOUBLE, my_back, tag(nreq), comm3d, &req(nreq));
    // updwzb.F90:91
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                xsmsgm((1) + _a0, (1) + _a1) = wz(1, (1) + _a0, (1) + _a1);
            }
        }
    }
    // updwzb.F90:93
    nreq = (nreq + 1);
    // updwzb.F90:94
    tag(nreq) = 1;
    // updwzb.F90:96
    ierr = MPI_Isend(f_ptr(xsmsgm), len_of_msg, MPI_DOUBLE, my_back, tag(nreq), comm3d, &req(nreq));
    // updwzb.F90:99
    nreq = (nreq + 1);
    // updwzb.F90:100
    tag(nreq) = 1;
    // updwzb.F90:102
    ierr = MPI_Irecv(f_ptr(xrmsgp), len_of_msg, MPI_DOUBLE, my_front, tag(nreq), comm3d, &req(nreq));
    // updwzb.F90:105
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                xsmsgp((1) + _a0, (1) + _a1) = wz(nxl, (1) + _a0, (1) + _a1);
            }
        }
    }
    // updwzb.F90:107
    nreq = (nreq + 1);
    // updwzb.F90:108
    tag(nreq) = 0;
    // updwzb.F90:110
    ierr = MPI_Isend(f_ptr(xsmsgp), len_of_msg, MPI_DOUBLE, my_front, tag(nreq), comm3d, &req(nreq));
    // updwzb.F90:113
    ierr = MPI_Waitall(nreq, f_ptr(req), f_ptr(stat));
    // updwzb.F90:115
    if ((my_back == MPI_PROC_NULL)) {
        // updwzb.F90:116
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz(0, (1) + _a0, (1) + _a1) = ((c1 * wz(1, (1) + _a0, (1) + _a1)) + (c2 * wz(2, (1) + _a0, (1) + _a1)));
                }
            }
        }
        // updwzb.F90:117
    } else {
        // updwzb.F90:118
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz(0, (1) + _a0, (1) + _a1) = xrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updwzb.F90:119
    }
    // updwzb.F90:121
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((-1), (1) + _a0, (1) + _a1) = 0.e0;
            }
        }
    }
    // updwzb.F90:123
    if ((my_front == MPI_PROC_NULL)) {
        // updwzb.F90:124
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((nxl + 1), (1) + _a0, (1) + _a1) = ((c1 * wz(nxl, (1) + _a0, (1) + _a1)) + (c2 * wz((nxl - 1), (1) + _a0, (1) + _a1)));
                }
            }
        }
        // updwzb.F90:125
    } else {
        // updwzb.F90:126
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((nxl + 1), (1) + _a0, (1) + _a1) = xrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updwzb.F90:127
    }
    // updwzb.F90:129
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((nxl + 2), (1) + _a0, (1) + _a1) = 0.e0;
            }
        }
    }
    // updwzb.F90:132
    len_of_msg = (nxl * nzl);
    // updwzb.F90:133
    nreq = 0;
    // updwzb.F90:134
    nreq = (nreq + 1);
    // updwzb.F90:135
    tag(nreq) = 0;
    // updwzb.F90:137
    ierr = MPI_Irecv(f_ptr(yrmsgm), len_of_msg, MPI_DOUBLE, my_west, tag(nreq), comm3d, &req(nreq));
    // updwzb.F90:140
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ysmsgm((1) + _a0, (1) + _a1) = wz((1) + _a0, 1, (1) + _a1);
            }
        }
    }
    // updwzb.F90:142
    nreq = (nreq + 1);
    // updwzb.F90:144
    tag(nreq) = 1;
    // updwzb.F90:146
    ierr = MPI_Isend(f_ptr(ysmsgm), len_of_msg, MPI_DOUBLE, my_west, tag(nreq), comm3d, &req(nreq));
    // updwzb.F90:149
    nreq = (nreq + 1);
    // updwzb.F90:150
    tag(nreq) = 1;
    // updwzb.F90:152
    ierr = MPI_Irecv(f_ptr(yrmsgp), len_of_msg, MPI_DOUBLE, my_east, tag(nreq), comm3d, &req(nreq));
    // updwzb.F90:155
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ysmsgp((1) + _a0, (1) + _a1) = wz((1) + _a0, nyl, (1) + _a1);
            }
        }
    }
    // updwzb.F90:157
    nreq = (nreq + 1);
    // updwzb.F90:158
    tag(nreq) = 0;
    // updwzb.F90:160
    ierr = MPI_Isend(f_ptr(ysmsgp), len_of_msg, MPI_DOUBLE, my_east, tag(nreq), comm3d, &req(nreq));
    // updwzb.F90:163
    ierr = MPI_Waitall(nreq, f_ptr(req), f_ptr(stat));
    // updwzb.F90:165
    if ((my_west == MPI_PROC_NULL)) {
        // updwzb.F90:166
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, 0, (1) + _a1) = ((c1 * wz((1) + _a0, 1, (1) + _a1)) + (c2 * wz((1) + _a0, 2, (1) + _a1)));
                }
            }
        }
        // updwzb.F90:167
    } else {
        // updwzb.F90:168
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, 0, (1) + _a1) = yrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updwzb.F90:169
    }
    // updwzb.F90:171
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, (-1), (1) + _a1) = 0.e0;
            }
        }
    }
    // updwzb.F90:173
    if ((my_east == MPI_PROC_NULL)) {
        // updwzb.F90:174
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (nyl + 1), (1) + _a1) = ((c1 * wz((1) + _a0, nyl, (1) + _a1)) + (c2 * wz((1) + _a0, (nyl - 1), (1) + _a1)));
                }
            }
        }
        // updwzb.F90:175
    } else {
        // updwzb.F90:176
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (nyl + 1), (1) + _a1) = yrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updwzb.F90:177
    }
    // updwzb.F90:179
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, (nyl + 2), (1) + _a1) = 0.e0;
            }
        }
    }
    // updwzb.F90:184
    ni = nxl;
    // updwzb.F90:185
    nj = nyl;
    // updwzb.F90:186
    nk = nzl;
    // updwzb.F90:188
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_back, 0, comm3d, &req(1));
    // updwzb.F90:190
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = wz(ni, (1) + _a0, (nk + 1));
        }
    }
    // updwzb.F90:191
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_front, 0, comm3d, &req(2));
    // updwzb.F90:193
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updwzb.F90:195
    if ((my_back == MPI_PROC_NULL)) {
        // updwzb.F90:196
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz(0, (1) + _a0, (nk + 1)) = ((c1 * wz(1, (1) + _a0, (nk + 1))) + (c2 * wz(2, (1) + _a0, (nk + 1))));
            }
        }
        // updwzb.F90:197
    } else {
        // updwzb.F90:198
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz(0, (1) + _a0, (nk + 1)) = rmj((1) + _a0);
            }
        }
        // updwzb.F90:199
    }
    // updwzb.F90:201
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_back, 1, comm3d, &req(1));
    // updwzb.F90:203
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = wz(ni, (1) + _a0, 0);
        }
    }
    // updwzb.F90:204
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_front, 1, comm3d, &req(2));
    // updwzb.F90:206
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updwzb.F90:208
    if ((my_back == MPI_PROC_NULL)) {
        // updwzb.F90:209
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz(0, (1) + _a0, 0) = ((c1 * wz(1, (1) + _a0, 0)) + (c2 * wz(2, (1) + _a0, 0)));
            }
        }
        // updwzb.F90:210
    } else {
        // updwzb.F90:211
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz(0, (1) + _a0, 0) = rmj((1) + _a0);
            }
        }
        // updwzb.F90:212
    }
    // updwzb.F90:214
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_front, 2, comm3d, &req(1));
    // updwzb.F90:216
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = wz(1, (1) + _a0, 0);
        }
    }
    // updwzb.F90:217
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_back, 2, comm3d, &req(2));
    // updwzb.F90:219
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updwzb.F90:221
    if ((my_front == MPI_PROC_NULL)) {
        // updwzb.F90:222
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((ni + 1), (1) + _a0, 0) = ((c1 * wz(ni, (1) + _a0, 0)) + (c2 * wz((ni - 1), (1) + _a0, 0)));
            }
        }
        // updwzb.F90:223
    } else {
        // updwzb.F90:224
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((ni + 1), (1) + _a0, 0) = rmj((1) + _a0);
            }
        }
        // updwzb.F90:225
    }
    // updwzb.F90:227
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_back, 3, comm3d, &req(1));
    // updwzb.F90:229
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = wz(ni, (nj + 1), (1) + _a0);
        }
    }
    // updwzb.F90:230
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_front, 3, comm3d, &req(2));
    // updwzb.F90:232
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updwzb.F90:234
    if ((my_back == MPI_PROC_NULL)) {
        // updwzb.F90:235
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz(0, (nj + 1), (1) + _a0) = ((c1 * wz(1, (nj + 1), (1) + _a0)) + (c2 * wz(2, (nj + 1), (1) + _a0)));
            }
        }
        // updwzb.F90:236
    } else {
        // updwzb.F90:237
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz(0, (nj + 1), (1) + _a0) = rmk((1) + _a0);
            }
        }
        // updwzb.F90:238
    }
    // updwzb.F90:240
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_back, 4, comm3d, &req(1));
    // updwzb.F90:242
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = wz(ni, 0, (1) + _a0);
        }
    }
    // updwzb.F90:243
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_front, 4, comm3d, &req(2));
    // updwzb.F90:245
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updwzb.F90:247
    if ((my_back == MPI_PROC_NULL)) {
        // updwzb.F90:248
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz(0, 0, (1) + _a0) = ((c1 * wz(1, 0, (1) + _a0)) + (c2 * wz(2, 0, (1) + _a0)));
            }
        }
        // updwzb.F90:249
    } else {
        // updwzb.F90:250
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz(0, 0, (1) + _a0) = rmk((1) + _a0);
            }
        }
        // updwzb.F90:251
    }
    // updwzb.F90:253
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_front, 5, comm3d, &req(1));
    // updwzb.F90:255
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = wz(1, 0, (1) + _a0);
        }
    }
    // updwzb.F90:256
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_back, 5, comm3d, &req(2));
    // updwzb.F90:258
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updwzb.F90:260
    if ((my_front == MPI_PROC_NULL)) {
        // updwzb.F90:261
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((ni + 1), 0, (1) + _a0) = ((c1 * wz(ni, 0, (1) + _a0)) + (c2 * wz((ni - 1), 0, (1) + _a0)));
            }
        }
        // updwzb.F90:262
    } else {
        // updwzb.F90:263
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((ni + 1), 0, (1) + _a0) = rmk((1) + _a0);
            }
        }
        // updwzb.F90:264
    }
    // updwzb.F90:266
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_west, 6, comm3d, &req(1));
    // updwzb.F90:268
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = wz((1) + _a0, nj, (nk + 1));
        }
    }
    // updwzb.F90:269
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_east, 6, comm3d, &req(2));
    // updwzb.F90:271
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updwzb.F90:273
    if ((my_west == MPI_PROC_NULL)) {
        // updwzb.F90:274
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, 0, (nk + 1)) = ((c1 * wz((1) + _a0, 1, (nk + 1))) + (c2 * wz((1) + _a0, 2, (nk + 1))));
            }
        }
        // updwzb.F90:275
    } else {
        // updwzb.F90:276
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, 0, (nk + 1)) = rmi((1) + _a0);
            }
        }
        // updwzb.F90:277
    }
    // updwzb.F90:279
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_west, 7, comm3d, &req(1));
    // updwzb.F90:281
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = wz((1) + _a0, nj, 0);
        }
    }
    // updwzb.F90:282
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_east, 7, comm3d, &req(2));
    // updwzb.F90:284
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updwzb.F90:286
    if ((my_west == MPI_PROC_NULL)) {
        // updwzb.F90:287
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, 0, 0) = ((c1 * wz((1) + _a0, 1, 0)) + (c2 * wz((1) + _a0, 2, 0)));
            }
        }
        // updwzb.F90:288
    } else {
        // updwzb.F90:289
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, 0, 0) = rmi((1) + _a0);
            }
        }
        // updwzb.F90:290
    }
    // updwzb.F90:292
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_east, 8, comm3d, &req(1));
    // updwzb.F90:294
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = wz((1) + _a0, 1, 0);
        }
    }
    // updwzb.F90:295
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_west, 8, comm3d, &req(2));
    // updwzb.F90:297
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updwzb.F90:299
    if ((my_east == MPI_PROC_NULL)) {
        // updwzb.F90:300
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, (nj + 1), 0) = ((c1 * wz((1) + _a0, nj, 0)) + (c2 * wz((1) + _a0, (nj - 1), 0)));
            }
        }
        // updwzb.F90:301
    } else {
        // updwzb.F90:302
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, (nj + 1), 0) = rmi((1) + _a0);
            }
        }
        // updwzb.F90:303
    }
    // updwzb.F90:305
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_east, 9, comm3d, &req(1));
    // updwzb.F90:307
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = wz((1) + _a0, 1, (nk + 1));
        }
    }
    // updwzb.F90:308
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_west, 9, comm3d, &req(2));
    // updwzb.F90:310
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updwzb.F90:312
    if ((my_east == MPI_PROC_NULL)) {
        // updwzb.F90:313
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, (nj + 1), (nk + 1)) = ((c1 * wz((1) + _a0, nj, (nk + 1))) + (c2 * wz((1) + _a0, (nj - 1), (nk + 1))));
            }
        }
        // updwzb.F90:314
    } else {
        // updwzb.F90:315
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, (nj + 1), (nk + 1)) = rmi((1) + _a0);
            }
        }
        // updwzb.F90:316
    }
    // updwzb.F90:318
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_front, 10, comm3d, &req(1));
    // updwzb.F90:320
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = wz(1, (1) + _a0, (nk + 1));
        }
    }
    // updwzb.F90:321
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_back, 10, comm3d, &req(2));
    // updwzb.F90:323
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updwzb.F90:325
    if ((my_front == MPI_PROC_NULL)) {
        // updwzb.F90:326
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((ni + 1), (1) + _a0, (nk + 1)) = ((c1 * wz(ni, (1) + _a0, (nk + 1))) + (c2 * wz((ni - 1), (1) + _a0, (nk + 1))));
            }
        }
        // updwzb.F90:327
    } else {
        // updwzb.F90:328
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((ni + 1), (1) + _a0, (nk + 1)) = rmj((1) + _a0);
            }
        }
        // updwzb.F90:329
    }
    // updwzb.F90:331
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_front, 11, comm3d, &req(1));
    // updwzb.F90:333
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = wz(1, (nj + 1), (1) + _a0);
        }
    }
    // updwzb.F90:334
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_back, 11, comm3d, &req(2));
    // updwzb.F90:336
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updwzb.F90:338
    if ((my_front == MPI_PROC_NULL)) {
        // updwzb.F90:339
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((ni + 1), (nj + 1), (1) + _a0) = ((c1 * wz(ni, (nj + 1), (1) + _a0)) + (c2 * wz((ni - 1), (nj + 1), (1) + _a0)));
            }
        }
        // updwzb.F90:340
    } else {
        // updwzb.F90:341
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((ni + 1), (nj + 1), (1) + _a0) = rmk((1) + _a0);
            }
        }
        // updwzb.F90:342
    }
    // updwzb.F90:345
    ierr = MPI_Irecv(f_ptr(rmv), 4, MPI_DOUBLE, my_back, 0, comm3d, &req(1));
    // updwzb.F90:347
    smv(1) = wz(ni, 0, 0);
    // updwzb.F90:348
    smv(2) = wz(ni, (nj + 1), 0);
    // updwzb.F90:349
    smv(3) = wz(ni, 0, (nk + 1));
    // updwzb.F90:350
    smv(4) = wz(ni, (nj + 1), (nk + 1));
    // updwzb.F90:352
    ierr = MPI_Isend(f_ptr(smv), 4, MPI_DOUBLE, my_front, 0, comm3d, &req(2));
    // updwzb.F90:353
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updwzb.F90:355
    if ((my_back == MPI_PROC_NULL)) {
        // updwzb.F90:356
        wz(0, 0, 0) = ((c1 * wz(1, 0, 0)) + (c2 * wz(2, 0, 0)));
        // updwzb.F90:357
        wz(0, (nj + 1), 0) = ((c1 * wz(1, (nj + 1), 0)) + (c2 * wz(2, (nj + 1), 0)));
        // updwzb.F90:358
        wz(0, 0, (nk + 1)) = ((c1 * wz(1, 0, (nk + 1))) + (c2 * wz(2, 0, (nk + 1))));
        // updwzb.F90:359
        wz(0, (nj + 1), (nk + 1)) = ((c1 * wz(1, (nj + 1), (nk + 1))) + (c2 * wz(2, (nj + 1), (nk + 1))));
        // updwzb.F90:360
    } else {
        // updwzb.F90:361
        wz(0, 0, 0) = rmv(1);
        // updwzb.F90:362
        wz(0, (nj + 1), 0) = rmv(2);
        // updwzb.F90:363
        wz(0, 0, (nk + 1)) = rmv(3);
        // updwzb.F90:364
        wz(0, (nj + 1), (nk + 1)) = rmv(4);
        // updwzb.F90:365
    }
    // updwzb.F90:367
    ierr = MPI_Irecv(f_ptr(rmv), 4, MPI_DOUBLE, my_front, 1, comm3d, &req(1));
    // updwzb.F90:369
    smv(1) = wz(1, 0, 0);
    // updwzb.F90:370
    smv(2) = wz(1, (nj + 1), 0);
    // updwzb.F90:371
    smv(3) = wz(1, 0, (nk + 1));
    // updwzb.F90:372
    smv(4) = wz(1, (nj + 1), (nk + 1));
    // updwzb.F90:374
    ierr = MPI_Isend(f_ptr(smv), 4, MPI_DOUBLE, my_back, 1, comm3d, &req(2));
    // updwzb.F90:375
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // updwzb.F90:377
    if ((my_front == MPI_PROC_NULL)) {
        // updwzb.F90:378
        wz((ni + 1), 0, 0) = ((c1 * wz(ni, 0, 0)) + (c2 * wz((ni - 1), 0, 0)));
        // updwzb.F90:379
        wz((ni + 1), (nj + 1), 0) = ((c1 * wz(ni, (nj + 1), 0)) + (c2 * wz((ni - 1), (nj + 1), 0)));
        // updwzb.F90:380
        wz((ni + 1), 0, (nk + 1)) = ((c1 * wz(ni, 0, (nk + 1))) + (c2 * wz((ni - 1), 0, (nk + 1))));
        // updwzb.F90:381
        wz((ni + 1), (nj + 1), (nk + 1)) = ((c1 * wz(ni, (nj + 1), (nk + 1))) + (c2 * wz((ni - 1), (nj + 1), (nk + 1))));
        // updwzb.F90:382
    } else {
        // updwzb.F90:383
        wz((ni + 1), 0, 0) = rmv(1);
        // updwzb.F90:384
        wz((ni + 1), (nj + 1), 0) = rmv(2);
        // updwzb.F90:385
        wz((ni + 1), 0, (nk + 1)) = rmv(3);
        // updwzb.F90:386
        wz((ni + 1), (nj + 1), (nk + 1)) = rmv(4);
        // updwzb.F90:387
    }
    // updwzb.F90:389
    return ;
}
