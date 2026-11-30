// C++17 translation of lmn3d/src/upduxb.F90.
#include "lmn3d.hpp"
void upduxb() {
    int nreq{};
    int len_of_msg{};
    int ni{};
    int nj{};
    int nk{};
    FArray<MPI_Request, 1> req({{{1, 4}}});
    FArray<int, 1> tag({{{1, 4}}});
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
    // upduxb.F90:28
    c1 = (-2.e0);
    // upduxb.F90:29
    c2 = (1.e0 / 3.e0);
    // upduxb.F90:31
    len_of_msg = (nyl * nzl);
    // upduxb.F90:33
    nreq = 0;
    // upduxb.F90:34
    nreq = (nreq + 1);
    // upduxb.F90:36
    tag(nreq) = 0;
    // upduxb.F90:38
    ierr = MPI_Irecv(f_ptr(xrmsgm), len_of_msg, MPI_DOUBLE, my_back, tag(nreq), comm3d, &req(nreq));
    // upduxb.F90:41
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                xsmsgm((1) + _a0, (1) + _a1) = ux(1, (1) + _a0, (1) + _a1);
            }
        }
    }
    // upduxb.F90:43
    nreq = (nreq + 1);
    // upduxb.F90:45
    tag(nreq) = 1;
    // upduxb.F90:47
    ierr = MPI_Isend(f_ptr(xsmsgm), len_of_msg, MPI_DOUBLE, my_back, tag(nreq), comm3d, &req(nreq));
    // upduxb.F90:50
    nreq = (nreq + 1);
    // upduxb.F90:52
    tag(nreq) = 1;
    // upduxb.F90:54
    ierr = MPI_Irecv(f_ptr(xrmsgp), len_of_msg, MPI_DOUBLE, my_front, tag(nreq), comm3d, &req(nreq));
    // upduxb.F90:57
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                xsmsgp((1) + _a0, (1) + _a1) = ux(nxl, (1) + _a0, (1) + _a1);
            }
        }
    }
    // upduxb.F90:59
    nreq = (nreq + 1);
    // upduxb.F90:60
    tag(nreq) = 0;
    // upduxb.F90:62
    ierr = MPI_Isend(f_ptr(xsmsgp), len_of_msg, MPI_DOUBLE, my_front, tag(nreq), comm3d, &req(nreq));
    // upduxb.F90:65
    ierr = MPI_Waitall(nreq, f_ptr(req), f_ptr(stat));
    // upduxb.F90:67
    if ((my_back == MPI_PROC_NULL)) {
        // upduxb.F90:69
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux(1, (1) + _a0, (1) + _a1) = 0.e0;
                }
            }
        }
        // upduxb.F90:70
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux(0, (1) + _a0, (1) + _a1) = (-ux(2, (1) + _a0, (1) + _a1));
                }
            }
        }
        // upduxb.F90:71
    } else {
        // upduxb.F90:72
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux(0, (1) + _a0, (1) + _a1) = xrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // upduxb.F90:73
    }
    // upduxb.F90:75
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((-1), (1) + _a0, (1) + _a1) = 0.e0;
            }
        }
    }
    // upduxb.F90:77
    if ((my_front == MPI_PROC_NULL)) {
        // upduxb.F90:78
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((nxl + 1), (1) + _a0, (1) + _a1) = 0.e0;
                }
            }
        }
        // upduxb.F90:79
    } else {
        // upduxb.F90:80
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((nxl + 1), (1) + _a0, (1) + _a1) = xrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // upduxb.F90:81
    }
    // upduxb.F90:83
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((nxl + 2), (1) + _a0, (1) + _a1) = 0.e0;
            }
        }
    }
    // upduxb.F90:84
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((nxl + 3), (1) + _a0, (1) + _a1) = 0.e0;
            }
        }
    }
    // upduxb.F90:86
    len_of_msg = (nxl * nzl);
    // upduxb.F90:88
    nreq = 0;
    // upduxb.F90:89
    nreq = (nreq + 1);
    // upduxb.F90:91
    tag(nreq) = 0;
    // upduxb.F90:93
    ierr = MPI_Irecv(f_ptr(yrmsgm), len_of_msg, MPI_DOUBLE, my_west, tag(nreq), comm3d, &req(nreq));
    // upduxb.F90:96
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ysmsgm((1) + _a0, (1) + _a1) = ux((1) + _a0, 1, (1) + _a1);
            }
        }
    }
    // upduxb.F90:98
    nreq = (nreq + 1);
    // upduxb.F90:100
    tag(nreq) = 1;
    // upduxb.F90:102
    ierr = MPI_Isend(f_ptr(ysmsgm), len_of_msg, MPI_DOUBLE, my_west, tag(nreq), comm3d, &req(nreq));
    // upduxb.F90:105
    nreq = (nreq + 1);
    // upduxb.F90:107
    tag(nreq) = 1;
    // upduxb.F90:109
    ierr = MPI_Irecv(f_ptr(yrmsgp), len_of_msg, MPI_DOUBLE, my_east, tag(nreq), comm3d, &req(nreq));
    // upduxb.F90:112
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ysmsgp((1) + _a0, (1) + _a1) = ux((1) + _a0, nyl, (1) + _a1);
            }
        }
    }
    // upduxb.F90:114
    nreq = (nreq + 1);
    // upduxb.F90:115
    tag(nreq) = 0;
    // upduxb.F90:117
    ierr = MPI_Isend(f_ptr(ysmsgp), len_of_msg, MPI_DOUBLE, my_east, tag(nreq), comm3d, &req(nreq));
    // upduxb.F90:120
    ierr = MPI_Waitall(nreq, f_ptr(req), f_ptr(stat));
    // upduxb.F90:123
    if ((my_west == MPI_PROC_NULL)) {
        // upduxb.F90:124
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, 0, (1) + _a1) = ((c1 * ux((1) + _a0, 1, (1) + _a1)) + (c2 * ux((1) + _a0, 2, (1) + _a1)));
                }
            }
        }
        // upduxb.F90:126
    } else {
        // upduxb.F90:127
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, 0, (1) + _a1) = yrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // upduxb.F90:128
    }
    // upduxb.F90:130
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, (-1), (1) + _a1) = ux((1) + _a0, 0, (1) + _a1);
            }
        }
    }
    // upduxb.F90:133
    if ((my_east == MPI_PROC_NULL)) {
        // upduxb.F90:134
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, (nyl + 1), (1) + _a1) = ((c1 * ux((1) + _a0, nyl, (1) + _a1)) + (c2 * ux((1) + _a0, (nyl - 1), (1) + _a1)));
                }
            }
        }
        // upduxb.F90:135
    } else {
        // upduxb.F90:136
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, (nyl + 1), (1) + _a1) = yrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // upduxb.F90:137
    }
    // upduxb.F90:139
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, (nyl + 2), (1) + _a1) = ux((1) + _a0, (nyl + 1), (1) + _a1);
            }
        }
    }
    // upduxb.F90:141
    len_of_msg = (nxl * nyl);
    // upduxb.F90:143
    nreq = 0;
    // upduxb.F90:145
    nreq = (nreq + 1);
    // upduxb.F90:147
    tag(nreq) = 0;
    // upduxb.F90:149
    ierr = MPI_Irecv(f_ptr(zrmsgm), len_of_msg, MPI_DOUBLE, my_south, tag(nreq), comm3d, &req(nreq));
    // upduxb.F90:152
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                zsmsgm((1) + _a0, (1) + _a1) = ux((1) + _a0, (1) + _a1, 1);
            }
        }
    }
    // upduxb.F90:154
    nreq = (nreq + 1);
    // upduxb.F90:156
    tag(nreq) = 1;
    // upduxb.F90:158
    ierr = MPI_Isend(f_ptr(zsmsgm), len_of_msg, MPI_DOUBLE, my_south, tag(nreq), comm3d, &req(nreq));
    // upduxb.F90:161
    nreq = (nreq + 1);
    // upduxb.F90:163
    tag(nreq) = 1;
    // upduxb.F90:165
    ierr = MPI_Irecv(f_ptr(zrmsgp), len_of_msg, MPI_DOUBLE, my_north, tag(nreq), comm3d, &req(nreq));
    // upduxb.F90:168
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                zsmsgp((1) + _a0, (1) + _a1) = ux((1) + _a0, (1) + _a1, nzl);
            }
        }
    }
    // upduxb.F90:170
    nreq = (nreq + 1);
    // upduxb.F90:171
    tag(nreq) = 0;
    // upduxb.F90:173
    ierr = MPI_Isend(f_ptr(zsmsgp), len_of_msg, MPI_DOUBLE, my_north, tag(nreq), comm3d, &req(nreq));
    // upduxb.F90:176
    ierr = MPI_Waitall(nreq, f_ptr(req), f_ptr(stat));
    // upduxb.F90:179
    if ((my_south == MPI_PROC_NULL)) {
        // upduxb.F90:180
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, (1) + _a1, 0) = ((c1 * ux((1) + _a0, (1) + _a1, 1)) + (c2 * ux((1) + _a0, (1) + _a1, 2)));
                }
            }
        }
        // upduxb.F90:181
    } else {
        // upduxb.F90:182
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, (1) + _a1, 0) = zrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // upduxb.F90:183
    }
    // upduxb.F90:185
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, (1) + _a1, (-1)) = ux((1) + _a0, (1) + _a1, 0);
            }
        }
    }
    // upduxb.F90:188
    if ((my_north == MPI_PROC_NULL)) {
        // upduxb.F90:189
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, (1) + _a1, (nzl + 1)) = ((c1 * ux((1) + _a0, (1) + _a1, nzl)) + (c2 * ux((1) + _a0, (1) + _a1, (nzl - 1))));
                }
            }
        }
        // upduxb.F90:190
    } else {
        // upduxb.F90:191
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, (1) + _a1, (nzl + 1)) = zrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // upduxb.F90:192
    }
    // upduxb.F90:194
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, (1) + _a1, (nzl + 2)) = ux((1) + _a0, (1) + _a1, (nzl + 1));
            }
        }
    }
    // upduxb.F90:199
    ni = nxl;
    // upduxb.F90:200
    nj = nyl;
    // upduxb.F90:201
    nk = nzl;
    // upduxb.F90:203
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_back, 0, comm3d, &req(1));
    // upduxb.F90:205
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = ux(ni, (1) + _a0, (nk + 1));
        }
    }
    // upduxb.F90:206
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_front, 0, comm3d, &req(2));
    // upduxb.F90:208
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // upduxb.F90:210
    if ((my_back == MPI_PROC_NULL)) {
        // upduxb.F90:211
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux(0, (1) + _a0, (nk + 1)) = (-ux(2, (1) + _a0, (nk + 1)));
            }
        }
        // upduxb.F90:212
    } else {
        // upduxb.F90:213
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux(0, (1) + _a0, (nk + 1)) = rmj((1) + _a0);
            }
        }
        // upduxb.F90:214
    }
    // upduxb.F90:216
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_back, 1, comm3d, &req(1));
    // upduxb.F90:218
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = ux(ni, (1) + _a0, 0);
        }
    }
    // upduxb.F90:219
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_front, 1, comm3d, &req(2));
    // upduxb.F90:221
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // upduxb.F90:223
    if ((my_back == MPI_PROC_NULL)) {
        // upduxb.F90:224
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux(0, (1) + _a0, 0) = (-ux(2, (1) + _a0, 0));
            }
        }
        // upduxb.F90:225
    } else {
        // upduxb.F90:226
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux(0, (1) + _a0, 0) = rmj((1) + _a0);
            }
        }
        // upduxb.F90:227
    }
    // upduxb.F90:229
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_front, 2, comm3d, &req(1));
    // upduxb.F90:231
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = ux(1, (1) + _a0, 0);
        }
    }
    // upduxb.F90:232
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_back, 2, comm3d, &req(2));
    // upduxb.F90:234
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // upduxb.F90:236
    if ((my_front == MPI_PROC_NULL)) {
        // upduxb.F90:237
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((ni + 1), (1) + _a0, 0) = 0.e0;
            }
        }
        // upduxb.F90:238
    } else {
        // upduxb.F90:239
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((ni + 1), (1) + _a0, 0) = rmj((1) + _a0);
            }
        }
        // upduxb.F90:240
    }
    // upduxb.F90:242
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_back, 3, comm3d, &req(1));
    // upduxb.F90:244
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = ux(ni, (nj + 1), (1) + _a0);
        }
    }
    // upduxb.F90:245
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_front, 3, comm3d, &req(2));
    // upduxb.F90:247
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // upduxb.F90:249
    if ((my_back == MPI_PROC_NULL)) {
        // upduxb.F90:250
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux(0, (nj + 1), (1) + _a0) = (-ux(2, (nj + 1), (1) + _a0));
            }
        }
        // upduxb.F90:251
    } else {
        // upduxb.F90:252
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux(0, (nj + 1), (1) + _a0) = rmk((1) + _a0);
            }
        }
        // upduxb.F90:253
    }
    // upduxb.F90:255
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_back, 4, comm3d, &req(1));
    // upduxb.F90:257
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = ux(ni, 0, (1) + _a0);
        }
    }
    // upduxb.F90:258
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_front, 4, comm3d, &req(2));
    // upduxb.F90:260
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // upduxb.F90:262
    if ((my_back == MPI_PROC_NULL)) {
        // upduxb.F90:263
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux(0, 0, (1) + _a0) = (-ux(2, 0, (1) + _a0));
            }
        }
        // upduxb.F90:264
    } else {
        // upduxb.F90:265
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux(0, 0, (1) + _a0) = rmk((1) + _a0);
            }
        }
        // upduxb.F90:266
    }
    // upduxb.F90:268
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_front, 5, comm3d, &req(1));
    // upduxb.F90:270
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = ux(1, 0, (1) + _a0);
        }
    }
    // upduxb.F90:271
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_back, 5, comm3d, &req(2));
    // upduxb.F90:273
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // upduxb.F90:275
    if ((my_front == MPI_PROC_NULL)) {
        // upduxb.F90:276
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((ni + 1), 0, (1) + _a0) = 0.e0;
            }
        }
        // upduxb.F90:277
    } else {
        // upduxb.F90:278
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((ni + 1), 0, (1) + _a0) = rmk((1) + _a0);
            }
        }
        // upduxb.F90:279
    }
    // upduxb.F90:281
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_west, 6, comm3d, &req(1));
    // upduxb.F90:283
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = ux((1) + _a0, nj, (nk + 1));
        }
    }
    // upduxb.F90:284
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_east, 6, comm3d, &req(2));
    // upduxb.F90:286
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // upduxb.F90:288
    if ((my_west == MPI_PROC_NULL)) {
        // upduxb.F90:289
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, 0, (nk + 1)) = ((c1 * ux((1) + _a0, 1, (nk + 1))) + (c2 * ux((1) + _a0, 2, (nk + 1))));
            }
        }
        // upduxb.F90:290
    } else {
        // upduxb.F90:291
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, 0, (nk + 1)) = rmi((1) + _a0);
            }
        }
        // upduxb.F90:292
    }
    // upduxb.F90:294
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_west, 7, comm3d, &req(1));
    // upduxb.F90:296
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = ux((1) + _a0, nj, 0);
        }
    }
    // upduxb.F90:297
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_east, 7, comm3d, &req(2));
    // upduxb.F90:299
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // upduxb.F90:301
    if ((my_west == MPI_PROC_NULL)) {
        // upduxb.F90:302
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, 0, 0) = ((c1 * ux((1) + _a0, 1, 0)) + (c2 * ux((1) + _a0, 2, 0)));
            }
        }
        // upduxb.F90:303
    } else {
        // upduxb.F90:304
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, 0, 0) = rmi((1) + _a0);
            }
        }
        // upduxb.F90:305
    }
    // upduxb.F90:307
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_east, 8, comm3d, &req(1));
    // upduxb.F90:309
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = ux((1) + _a0, 1, 0);
        }
    }
    // upduxb.F90:310
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_west, 8, comm3d, &req(2));
    // upduxb.F90:312
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // upduxb.F90:314
    if ((my_east == MPI_PROC_NULL)) {
        // upduxb.F90:315
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, (nj + 1), 0) = ((c1 * ux((1) + _a0, nj, 0)) + (c2 * ux((1) + _a0, (nj - 1), 0)));
            }
        }
        // upduxb.F90:316
    } else {
        // upduxb.F90:317
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, (nj + 1), 0) = rmi((1) + _a0);
            }
        }
        // upduxb.F90:318
    }
    // upduxb.F90:320
    ierr = MPI_Irecv(f_ptr(rmi), ni, MPI_DOUBLE, my_east, 9, comm3d, &req(1));
    // upduxb.F90:322
    {
        const int _n0 = (ni) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smi((1) + _a0) = ux((1) + _a0, 1, (nk + 1));
        }
    }
    // upduxb.F90:323
    ierr = MPI_Isend(f_ptr(smi), ni, MPI_DOUBLE, my_west, 9, comm3d, &req(2));
    // upduxb.F90:325
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // upduxb.F90:327
    if ((my_east == MPI_PROC_NULL)) {
        // upduxb.F90:328
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, (nj + 1), (nk + 1)) = ((c1 * ux((1) + _a0, nj, (nk + 1))) + (c2 * ux((1) + _a0, (nj - 1), (nk + 1))));
            }
        }
        // upduxb.F90:329
    } else {
        // upduxb.F90:330
        {
            const int _n0 = (ni) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, (nj + 1), (nk + 1)) = rmi((1) + _a0);
            }
        }
        // upduxb.F90:331
    }
    // upduxb.F90:333
    ierr = MPI_Irecv(f_ptr(rmj), nj, MPI_DOUBLE, my_front, 10, comm3d, &req(1));
    // upduxb.F90:335
    {
        const int _n0 = (nj) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smj((1) + _a0) = ux(1, (1) + _a0, (nk + 1));
        }
    }
    // upduxb.F90:336
    ierr = MPI_Isend(f_ptr(smj), nj, MPI_DOUBLE, my_back, 10, comm3d, &req(2));
    // upduxb.F90:338
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // upduxb.F90:340
    if ((my_front == MPI_PROC_NULL)) {
        // upduxb.F90:341
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((ni + 1), (1) + _a0, (nk + 1)) = 0.e0;
            }
        }
        // upduxb.F90:342
    } else {
        // upduxb.F90:343
        {
            const int _n0 = (nj) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((ni + 1), (1) + _a0, (nk + 1)) = rmj((1) + _a0);
            }
        }
        // upduxb.F90:344
    }
    // upduxb.F90:346
    ierr = MPI_Irecv(f_ptr(rmk), nk, MPI_DOUBLE, my_front, 11, comm3d, &req(1));
    // upduxb.F90:348
    {
        const int _n0 = (nk) - (1) + 1;
        for (int _a0 = 0; _a0 < _n0; ++_a0) {
            smk((1) + _a0) = ux(1, (nj + 1), (1) + _a0);
        }
    }
    // upduxb.F90:349
    ierr = MPI_Isend(f_ptr(smk), nk, MPI_DOUBLE, my_back, 11, comm3d, &req(2));
    // upduxb.F90:351
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // upduxb.F90:353
    if ((my_front == MPI_PROC_NULL)) {
        // upduxb.F90:354
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((ni + 1), (nj + 1), (1) + _a0) = 0.e0;
            }
        }
        // upduxb.F90:355
    } else {
        // upduxb.F90:356
        {
            const int _n0 = (nk) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((ni + 1), (nj + 1), (1) + _a0) = rmk((1) + _a0);
            }
        }
        // upduxb.F90:357
    }
    // upduxb.F90:360
    ierr = MPI_Irecv(f_ptr(rmv), 4, MPI_DOUBLE, my_back, 0, comm3d, &req(1));
    // upduxb.F90:362
    smv(1) = ux(ni, 0, 0);
    // upduxb.F90:363
    smv(2) = ux(ni, (nj + 1), 0);
    // upduxb.F90:364
    smv(3) = ux(ni, 0, (nk + 1));
    // upduxb.F90:365
    smv(4) = ux(ni, (nj + 1), (nk + 1));
    // upduxb.F90:367
    ierr = MPI_Isend(f_ptr(smv), 4, MPI_DOUBLE, my_front, 0, comm3d, &req(2));
    // upduxb.F90:368
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // upduxb.F90:370
    if ((my_back == MPI_PROC_NULL)) {
        // upduxb.F90:371
        ux(0, 0, 0) = (-ux(2, 0, 0));
        // upduxb.F90:372
        ux(0, (nj + 1), 0) = (-ux(2, (nj + 1), 0));
        // upduxb.F90:373
        ux(0, 0, (nk + 1)) = (-ux(2, 0, (nk + 1)));
        // upduxb.F90:374
        ux(0, (nj + 1), (nk + 1)) = (-ux(2, (nj + 1), (nk + 1)));
        // upduxb.F90:375
    } else {
        // upduxb.F90:376
        ux(0, 0, 0) = rmv(1);
        // upduxb.F90:377
        ux(0, (nj + 1), 0) = rmv(2);
        // upduxb.F90:378
        ux(0, 0, (nk + 1)) = rmv(3);
        // upduxb.F90:379
        ux(0, (nj + 1), (nk + 1)) = rmv(4);
        // upduxb.F90:380
    }
    // upduxb.F90:382
    ierr = MPI_Irecv(f_ptr(rmv), 4, MPI_DOUBLE, my_front, 1, comm3d, &req(1));
    // upduxb.F90:384
    smv(1) = ux(1, 0, 0);
    // upduxb.F90:385
    smv(2) = ux(1, (nj + 1), 0);
    // upduxb.F90:386
    smv(3) = ux(1, 0, (nk + 1));
    // upduxb.F90:387
    smv(4) = ux(1, (nj + 1), (nk + 1));
    // upduxb.F90:389
    ierr = MPI_Isend(f_ptr(smv), 4, MPI_DOUBLE, my_back, 1, comm3d, &req(2));
    // upduxb.F90:390
    ierr = MPI_Waitall(2, f_ptr(req.section(Range(1, 2))), f_ptr(stat.section(Range(1, 2))));
    // upduxb.F90:392
    if ((my_front == MPI_PROC_NULL)) {
        // upduxb.F90:393
        ux((ni + 1), 0, 0) = 0.e0;
        // upduxb.F90:394
        ux((ni + 1), (nj + 1), 0) = 0.e0;
        // upduxb.F90:395
        ux((ni + 1), 0, (nk + 1)) = 0.e0;
        // upduxb.F90:396
        ux((ni + 1), (nj + 1), (nk + 1)) = 0.e0;
        // upduxb.F90:397
    } else {
        // upduxb.F90:398
        ux((ni + 1), 0, 0) = rmv(1);
        // upduxb.F90:399
        ux((ni + 1), (nj + 1), 0) = rmv(2);
        // upduxb.F90:400
        ux((ni + 1), 0, (nk + 1)) = rmv(3);
        // upduxb.F90:401
        ux((ni + 1), (nj + 1), (nk + 1)) = rmv(4);
        // upduxb.F90:402
    }
    // upduxb.F90:404
    return ;
}
