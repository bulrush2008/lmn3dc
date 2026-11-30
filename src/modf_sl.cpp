// C++17 translation of lmn3d/src/modf_sl.F90.
#include "lmn3d.hpp"
namespace modf_sl {
    void btdma_fw(int n1, int n2, FArray<double, 2> a, FArray<double, 2> b, FArray<double, 2> c, FArray<double, 2> f, int my_lower, int my_upper) {
        a.rebase({{{1, n1}, {1, n2}}});
        b.rebase({{{1, n1}, {1, n2}}});
        c.rebase({{{1, n1}, {1, n2}}});
        f.rebase({{{1, n1}, {1, n2}}});
        int l{};
        MPI_Request req{};
        int len_msg{};
        MPI_Status stat{};
        FArray<double, 1> m({{{1, n2}}});
        FArray<double, 1> al({{{1, n2}}});
        FArray<double, 1> cl({{{1, n2}}});
        FArray<double, 1> fl({{{1, n2}}});
        FArray<double, 1> rmsgf({{{1, (3 * n2)}}});
        FArray<double, 1> smsgf({{{1, (3 * n2)}}});
        // modf_sl.F90:39
        if ((my_lower != MPI_PROC_NULL)) {
            // modf_sl.F90:40
            len_msg = (3 * n2);
            // modf_sl.F90:42
            ierr = MPI_Irecv(f_ptr(rmsgf), len_msg, MPI_DOUBLE, my_lower, 0, comm3d, &req);
            // modf_sl.F90:43
            ierr = MPI_Wait(&req, &stat);
            // modf_sl.F90:45
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    al((1) + _a0) = rmsgf((1) + _a0);
                }
            }
            // modf_sl.F90:46
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    cl((1) + _a0) = rmsgf(((n2 + 1)) + _a0);
                }
            }
            // modf_sl.F90:47
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    fl((1) + _a0) = rmsgf((((n2 * 2) + 1)) + _a0);
                }
            }
            // modf_sl.F90:49
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    m((1) + _a0) = (b(1, (1) + _a0) / al((1) + _a0));
                }
            }
            // modf_sl.F90:50
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    a(1, (1) + _a0) = (a(1, (1) + _a0) - (m((1) + _a0) * cl((1) + _a0)));
                }
            }
            // modf_sl.F90:51
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    f(1, (1) + _a0) = (f(1, (1) + _a0) - (m((1) + _a0) * fl((1) + _a0)));
                }
            }
            // modf_sl.F90:52
        }
        // modf_sl.F90:54
        for (l = 2; l <= n1; l += 1) {
            // modf_sl.F90:55
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    m((1) + _a0) = (b(l, (1) + _a0) / a((l - 1), (1) + _a0));
                }
            }
            // modf_sl.F90:56
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    a(l, (1) + _a0) = (a(l, (1) + _a0) - (m((1) + _a0) * c((l - 1), (1) + _a0)));
                }
            }
            // modf_sl.F90:57
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    f(l, (1) + _a0) = (f(l, (1) + _a0) - (m((1) + _a0) * f((l - 1), (1) + _a0)));
                }
            }
            // modf_sl.F90:58
        }
        // modf_sl.F90:60
        if ((my_upper != MPI_PROC_NULL)) {
            // modf_sl.F90:61
            len_msg = (3 * n2);
            // modf_sl.F90:63
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    smsgf((1) + _a0) = a(n1, (1) + _a0);
                }
            }
            // modf_sl.F90:64
            {
                const int _n0 = ((2 * n2)) - ((n2 + 1)) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    smsgf(((n2 + 1)) + _a0) = c(n1, (1) + _a0);
                }
            }
            // modf_sl.F90:65
            {
                const int _n0 = ((3 * n2)) - (((n2 * 2) + 1)) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    smsgf((((n2 * 2) + 1)) + _a0) = f(n1, (1) + _a0);
                }
            }
            // modf_sl.F90:67
            ierr = MPI_Isend(f_ptr(smsgf), len_msg, MPI_DOUBLE, my_upper, 0, comm3d, &req);
            // modf_sl.F90:68
            ierr = MPI_Wait(&req, &stat);
            // modf_sl.F90:69
        }
        // modf_sl.F90:71
        return ;
    }
    void btdma_bw(int n1, int n2, FArray<double, 2> a, FArray<double, 2> c, FArray<double, 2> f, FArray<double, 2> q, int my_lower, int my_upper) {
        a.rebase({{{1, n1}, {1, n2}}});
        c.rebase({{{1, n1}, {1, n2}}});
        f.rebase({{{1, n1}, {1, n2}}});
        q.rebase({{{1, n1}, {1, n2}}});
        int l{};
        MPI_Request req{};
        int len_msg{};
        MPI_Status stat{};
        FArray<double, 1> qr({{{1, n2}}});
        FArray<double, 1> rmsgb({{{1, n2}}});
        FArray<double, 1> smsgb({{{1, n2}}});
        // modf_sl.F90:106
        if ((my_upper != MPI_PROC_NULL)) {
            // modf_sl.F90:107
            len_msg = n2;
            // modf_sl.F90:109
            ierr = MPI_Irecv(f_ptr(rmsgb), len_msg, MPI_DOUBLE, my_upper, 1, comm3d, &req);
            // modf_sl.F90:110
            ierr = MPI_Wait(&req, &stat);
            // modf_sl.F90:112
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    qr((1) + _a0) = rmsgb((1) + _a0);
                }
            }
            // modf_sl.F90:113
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    f(n1, (1) + _a0) = (f(n1, (1) + _a0) - (c(n1, (1) + _a0) * qr((1) + _a0)));
                }
            }
            // modf_sl.F90:114
        }
        // modf_sl.F90:116
        {
            const int _n0 = (n2) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                q(n1, (1) + _a0) = (f(n1, (1) + _a0) / a(n1, (1) + _a0));
            }
        }
        // modf_sl.F90:117
        for (l = (n1 - 1); l >= 1; l += (-1)) {
            // modf_sl.F90:118
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    q(l, (1) + _a0) = (((f(l, (1) + _a0) - (c(l, (1) + _a0) * q((l + 1), (1) + _a0)))) / a(l, (1) + _a0));
                }
            }
            // modf_sl.F90:119
        }
        // modf_sl.F90:121
        if ((my_lower != MPI_PROC_NULL)) {
            // modf_sl.F90:122
            len_msg = n2;
            // modf_sl.F90:123
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    smsgb((1) + _a0) = q(1, (1) + _a0);
                }
            }
            // modf_sl.F90:125
            ierr = MPI_Isend(f_ptr(smsgb), len_msg, MPI_DOUBLE, my_lower, 1, comm3d, &req);
            // modf_sl.F90:126
            ierr = MPI_Wait(&req, &stat);
            // modf_sl.F90:127
        }
        // modf_sl.F90:129
        return ;
    }
    void btdma_fw_p(int n1, int n2, FArray<double, 2> a, FArray<double, 2> b, FArray<double, 2> c, FArray<double, 2> f1, FArray<double, 2> f2, int my_lower, int my_upper) {
        a.rebase({{{1, n1}, {1, n2}}});
        b.rebase({{{1, n1}, {1, n2}}});
        c.rebase({{{1, n1}, {1, n2}}});
        f1.rebase({{{1, n1}, {1, n2}}});
        f2.rebase({{{1, n1}, {1, n2}}});
        int l{};
        MPI_Request req{};
        int len_msg{};
        MPI_Status stat{};
        FArray<double, 1> m({{{1, n2}}});
        FArray<double, 1> al({{{1, n2}}});
        FArray<double, 1> cl({{{1, n2}}});
        FArray<double, 1> f1l({{{1, n2}}});
        FArray<double, 1> f2l({{{1, n2}}});
        FArray<double, 1> rmsgf({{{1, (4 * n2)}}});
        FArray<double, 1> smsgf({{{1, (4 * n2)}}});
        // modf_sl.F90:166
        if ((my_lower < myid)) {
            // modf_sl.F90:167
            len_msg = (4 * n2);
            // modf_sl.F90:169
            ierr = MPI_Irecv(f_ptr(rmsgf), len_msg, MPI_DOUBLE, my_lower, 0, comm3d, &req);
            // modf_sl.F90:170
            ierr = MPI_Wait(&req, &stat);
            // modf_sl.F90:172
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    al((1) + _a0) = rmsgf((1) + _a0);
                }
            }
            // modf_sl.F90:173
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    cl((1) + _a0) = rmsgf(((n2 + 1)) + _a0);
                }
            }
            // modf_sl.F90:174
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    f1l((1) + _a0) = rmsgf((((n2 * 2) + 1)) + _a0);
                }
            }
            // modf_sl.F90:175
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    f2l((1) + _a0) = rmsgf((((n2 * 3) + 1)) + _a0);
                }
            }
            // modf_sl.F90:177
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    m((1) + _a0) = (b(1, (1) + _a0) / al((1) + _a0));
                }
            }
            // modf_sl.F90:178
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    a(1, (1) + _a0) = (a(1, (1) + _a0) - (m((1) + _a0) * cl((1) + _a0)));
                }
            }
            // modf_sl.F90:179
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    f1(1, (1) + _a0) = (f1(1, (1) + _a0) - (m((1) + _a0) * f1l((1) + _a0)));
                }
            }
            // modf_sl.F90:180
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    f2(1, (1) + _a0) = (f2(1, (1) + _a0) - (m((1) + _a0) * f2l((1) + _a0)));
                }
            }
            // modf_sl.F90:181
        }
        // modf_sl.F90:183
        for (l = 2; l <= n1; l += 1) {
            // modf_sl.F90:184
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    m((1) + _a0) = (b(l, (1) + _a0) / a((l - 1), (1) + _a0));
                }
            }
            // modf_sl.F90:185
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    a(l, (1) + _a0) = (a(l, (1) + _a0) - (m((1) + _a0) * c((l - 1), (1) + _a0)));
                }
            }
            // modf_sl.F90:187
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    f1(l, (1) + _a0) = (f1(l, (1) + _a0) - (m((1) + _a0) * f1((l - 1), (1) + _a0)));
                }
            }
            // modf_sl.F90:188
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    f2(l, (1) + _a0) = (f2(l, (1) + _a0) - (m((1) + _a0) * f2((l - 1), (1) + _a0)));
                }
            }
            // modf_sl.F90:189
        }
        // modf_sl.F90:191
        if ((my_upper > myid)) {
            // modf_sl.F90:192
            len_msg = (4 * n2);
            // modf_sl.F90:194
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    smsgf((1) + _a0) = a(n1, (1) + _a0);
                }
            }
            // modf_sl.F90:195
            {
                const int _n0 = ((n2 * 2)) - ((n2 + 1)) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    smsgf(((n2 + 1)) + _a0) = c(n1, (1) + _a0);
                }
            }
            // modf_sl.F90:196
            {
                const int _n0 = ((n2 * 3)) - (((n2 * 2) + 1)) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    smsgf((((n2 * 2) + 1)) + _a0) = f1(n1, (1) + _a0);
                }
            }
            // modf_sl.F90:197
            {
                const int _n0 = ((n2 * 4)) - (((n2 * 3) + 1)) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    smsgf((((n2 * 3) + 1)) + _a0) = f2(n1, (1) + _a0);
                }
            }
            // modf_sl.F90:199
            ierr = MPI_Isend(f_ptr(smsgf), len_msg, MPI_DOUBLE, my_upper, 0, comm3d, &req);
            // modf_sl.F90:200
            ierr = MPI_Wait(&req, &stat);
            // modf_sl.F90:201
        }
        // modf_sl.F90:203
        return ;
    }
    void btdma_bw_p(int n1, int n2, FArray<double, 2> a, FArray<double, 2> c, FArray<double, 2> f1, FArray<double, 2> f2, FArray<double, 2> q1, FArray<double, 2> q2, int my_lower, int my_upper) {
        a.rebase({{{1, n1}, {1, n2}}});
        c.rebase({{{1, n1}, {1, n2}}});
        f1.rebase({{{1, n1}, {1, n2}}});
        f2.rebase({{{1, n1}, {1, n2}}});
        q1.rebase({{{1, n1}, {1, n2}}});
        q2.rebase({{{1, n1}, {1, n2}}});
        int l{};
        MPI_Request req{};
        int len_msg{};
        MPI_Status stat{};
        FArray<double, 1> qr({{{1, (n2 * 2)}}});
        FArray<double, 1> rmsgb({{{1, (n2 * 2)}}});
        FArray<double, 1> smsgb({{{1, (n2 * 2)}}});
        // modf_sl.F90:241
        if ((my_upper > myid)) {
            // modf_sl.F90:242
            len_msg = (2 * n2);
            // modf_sl.F90:244
            ierr = MPI_Irecv(f_ptr(rmsgb), len_msg, MPI_DOUBLE, my_upper, 1, comm3d, &req);
            // modf_sl.F90:245
            ierr = MPI_Wait(&req, &stat);
            // modf_sl.F90:247
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    qr((1) + _a0) = rmsgb((1) + _a0);
                }
            }
            // modf_sl.F90:248
            {
                const int _n0 = ((n2 * 2)) - ((n2 + 1)) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    qr(((n2 + 1)) + _a0) = rmsgb(((n2 + 1)) + _a0);
                }
            }
            // modf_sl.F90:250
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    f1(n1, (1) + _a0) = (f1(n1, (1) + _a0) - (c(n1, (1) + _a0) * qr((1) + _a0)));
                }
            }
            // modf_sl.F90:251
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    f2(n1, (1) + _a0) = (f2(n1, (1) + _a0) - (c(n1, (1) + _a0) * qr(((n2 + 1)) + _a0)));
                }
            }
            // modf_sl.F90:252
        }
        // modf_sl.F90:254
        {
            const int _n0 = (n2) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                q1(n1, (1) + _a0) = (f1(n1, (1) + _a0) / a(n1, (1) + _a0));
            }
        }
        // modf_sl.F90:255
        {
            const int _n0 = (n2) - (1) + 1;
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                q2(n1, (1) + _a0) = (f2(n1, (1) + _a0) / a(n1, (1) + _a0));
            }
        }
        // modf_sl.F90:256
        for (l = (n1 - 1); l >= 1; l += (-1)) {
            // modf_sl.F90:257
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    q1(l, (1) + _a0) = (((f1(l, (1) + _a0) - (c(l, (1) + _a0) * q1((l + 1), (1) + _a0)))) / a(l, (1) + _a0));
                }
            }
            // modf_sl.F90:258
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    q2(l, (1) + _a0) = (((f2(l, (1) + _a0) - (c(l, (1) + _a0) * q2((l + 1), (1) + _a0)))) / a(l, (1) + _a0));
                }
            }
            // modf_sl.F90:259
        }
        // modf_sl.F90:261
        if ((my_lower < myid)) {
            // modf_sl.F90:262
            len_msg = (n2 * 2);
            // modf_sl.F90:263
            {
                const int _n0 = (n2) - (1) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    smsgb((1) + _a0) = q1(1, (1) + _a0);
                }
            }
            // modf_sl.F90:264
            {
                const int _n0 = ((n2 * 2)) - ((n2 + 1)) + 1;
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    smsgb(((n2 + 1)) + _a0) = q2(1, (1) + _a0);
                }
            }
            // modf_sl.F90:266
            ierr = MPI_Isend(f_ptr(smsgb), len_msg, MPI_DOUBLE, my_lower, 1, comm3d, &req);
            // modf_sl.F90:267
            ierr = MPI_Wait(&req, &stat);
            // modf_sl.F90:268
        }
        // modf_sl.F90:270
        return ;
    }
}
