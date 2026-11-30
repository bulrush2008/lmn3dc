// C++17 translation of lmn3d/src/advtp.F90.
#include "lmn3d.hpp"
void advtp(int ni, int nj, int nk, int ndi, int ndj, int ndk, int ks, double dpdt0, double dpdt, FArray<double, 3> diff, FArray<double, 3> scal0, FArray<double, 3> scal) {
    diff.rebase({{{1, ni}, {1, nj}, {1, nk}}});
    scal0.rebase({{{1, ni}, {1, nj}, {1, nk}}});
    scal.rebase({{{1, ni}, {1, nj}, {1, nk}}});
    int i{};
    int j{};
    int k{};
    int idto{};
    int idfr{};
    int itag{};
    int len_msg{};
    MPI_Status stat{};
    double bgam{};
    double kl{};
    double kr{};
    double bdt{};
    double lmd{};
    double jac{};
    double cf1{};
    double cf2{};
    double cf3{};
    double c1{};
    double c2{};
    FArray<double, 2> xlw2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xmd2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xup2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xsl2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xrh2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xsp2({{{1, ndi}, {1, nj}}});
    FArray<double, 2> xrp2({{{1, ndi}, {1, nj}}});
    FArray<double, 2> ylw2({{{1, nj}, {1, nk}}});
    FArray<double, 2> ymd2({{{1, nj}, {1, nk}}});
    FArray<double, 2> yup2({{{1, nj}, {1, nk}}});
    FArray<double, 2> ysl2({{{1, nj}, {1, nk}}});
    FArray<double, 2> yrh2({{{1, nj}, {1, nk}}});
    FArray<double, 2> ysp2({{{1, ndj}, {1, nk}}});
    FArray<double, 2> yrp2({{{1, ndj}, {1, nk}}});
    FArray<double, 2> zlw2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zmd2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zup2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zsl2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zrh2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zsp2({{{1, ndk}, {1, ni}}});
    FArray<double, 2> zrp2({{{1, ndk}, {1, ni}}});
    FArray<double, 2> rmi({{{1, nj}, {1, 2}}});
    FArray<double, 2> smi({{{1, nj}, {1, 2}}});
    FArray<double, 2> rmj({{{1, nk}, {1, 2}}});
    FArray<double, 2> smj({{{1, nk}, {1, 2}}});
    FArray<double, 2> rmk({{{1, ni}, {1, 2}}});
    FArray<double, 2> smk({{{1, ni}, {1, 2}}});
    FArray<double, 3> trn({{{1, ni}, {1, nj}, {1, nk}}});
    // advtp.F90:41
    c1 = (-2.e0);
    // advtp.F90:42
    c2 = (1.e0 / 3.e0);
    // advtp.F90:44
    bgam = (((gamm - 1.e0)) / gamm);
    // advtp.F90:46
    bdt = ((ht * beta_rk(ks)) / ((re * pr)));
    // advtp.F90:48
    cf1 = (((alph_rk(ks) + beta_rk(ks))) * ht);
    // advtp.F90:49
    cf2 = (gamm_rk(ks) * ht);
    // advtp.F90:50
    cf3 = (sigm_rk(ks) * ht);
    // advtp.F90:52
    if ((inob == 0)) {
        // advtp.F90:54
        for (k = 1; k <= nk; k += 1) {
            // advtp.F90:55
            {
                const int _n0 = (xmd2.upper(0)) - (xmd2.lower(0)) + 1;
                const int _n1 = (xmd2.upper(1)) - (xmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xmd2((xmd2.lower(0)) + _a0, (xmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:56
            {
                const int _n0 = (xlw2.upper(0)) - (xlw2.lower(0)) + 1;
                const int _n1 = (xlw2.upper(1)) - (xlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xlw2((xlw2.lower(0)) + _a0, (xlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:57
            {
                const int _n0 = (xup2.upper(0)) - (xup2.lower(0)) + 1;
                const int _n1 = (xup2.upper(1)) - (xup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xup2((xup2.lower(0)) + _a0, (xup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:58
            {
                const int _n0 = (xsl2.upper(0)) - (xsl2.lower(0)) + 1;
                const int _n1 = (xsl2.upper(1)) - (xsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsl2((xsl2.lower(0)) + _a0, (xsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:59
            {
                const int _n0 = (xrh2.upper(0)) - (xrh2.lower(0)) + 1;
                const int _n1 = (xrh2.upper(1)) - (xrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrh2((xrh2.lower(0)) + _a0, (xrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:60
            {
                const int _n0 = (xsp2.upper(0)) - (xsp2.lower(0)) + 1;
                const int _n1 = (xsp2.upper(1)) - (xsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsp2((xsp2.lower(0)) + _a0, (xsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:61
            {
                const int _n0 = (xrp2.upper(0)) - (xrp2.lower(0)) + 1;
                const int _n1 = (xrp2.upper(1)) - (xrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrp2((xrp2.lower(0)) + _a0, (xrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:63
            for (j = 1; j <= nj; j += 1) {
                // advtp.F90:64
                for (i = 1; i <= ni; i += 1) {
                    // advtp.F90:65
                    xrh2(i, j) = (((cf1 * diff(i, j, k)) + (cf2 * (((-scal(i, j, k)) + (bgam * dpdt))))) + (cf3 * (((-scal0(i, j, k)) + (bgam * dpdt0)))));
                    // advtp.F90:68
                }
                // advtp.F90:69
            }
            // advtp.F90:71
            for (j = 1; j <= nj; j += 1) {
                // advtp.F90:72
                for (i = 1; i <= ni; i += 1) {
                    // advtp.F90:73
                    kl = ((hetl((2 * j)) * hzel((2 * k))) / hxil(((2 * i) - 1)));
                    // advtp.F90:74
                    kr = ((hetl((2 * j)) * hzel((2 * k))) / hxil(((2 * i) + 1)));
                    // advtp.F90:75
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel((2 * k)));
                    // advtp.F90:76
                    lmd = (bdt / jac);
                    // advtp.F90:78
                    xlw2(i, j) = ((-lmd) * kl);
                    // advtp.F90:79
                    xmd2(i, j) = (1.e0 + (lmd * ((kl + kr))));
                    // advtp.F90:80
                    xup2(i, j) = ((-lmd) * kr);
                    // advtp.F90:81
                }
                // advtp.F90:82
            }
            // advtp.F90:84
            if ((ipd(1) == 0)) {
                // advtp.F90:86
                if ((my_back == MPI_PROC_NULL)) {
                    // advtp.F90:87
                    if ((ibc(1, 1) == 1)) {
                        // advtp.F90:88
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(1, (1) + _a0) = (xmd2(1, (1) + _a0) + (xlw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advtp.F90:89
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(1, (1) + _a0) = (xup2(1, (1) + _a0) + (xlw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advtp.F90:90
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:91
                    } else if ((ibc(1, 1) == 2)) {
                        // advtp.F90:92
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(1, (1) + _a0) = (xmd2(1, (1) + _a0) + xlw2(1, (1) + _a0));
                            }
                        }
                        // advtp.F90:93
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:94
                    }
                    // advtp.F90:95
                }
                // advtp.F90:97
                if ((my_front == MPI_PROC_NULL)) {
                    // advtp.F90:98
                    if ((ibc(2, 1) == 1)) {
                        // advtp.F90:99
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(ni, (1) + _a0) = (xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * c1));
                            }
                        }
                        // advtp.F90:100
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(ni, (1) + _a0) = (xlw2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * c2));
                            }
                        }
                        // advtp.F90:101
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(ni, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:102
                    } else if ((ibc(2, 1) == 2)) {
                        // advtp.F90:103
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(ni, (1) + _a0) = (xmd2(ni, (1) + _a0) + xup2(ni, (1) + _a0));
                            }
                        }
                        // advtp.F90:104
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(ni, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:105
                    }
                    // advtp.F90:106
                }
                // advtp.F90:109
                btdma_fw(ni, nj, xmd2, xlw2, xup2, xrh2, my_back, my_front);
                // advtp.F90:111
                btdma_bw(ni, nj, xmd2, xup2, xrh2, xsl2, my_back, my_front);
                // advtp.F90:112
            }
            // advtp.F90:114
            if ((ipd(1) == 1)) {
                // advtp.F90:116
                if ((ipx == 0)) {
                    // advtp.F90:117
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(1, (1) + _a0) = (-xlw2(1, (1) + _a0));
                        }
                    }
                    // advtp.F90:118
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advtp.F90:119
                } else if ((ipx == (npx - 1))) {
                    // advtp.F90:120
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(ndi, (1) + _a0) = (-xup2(ndi, (1) + _a0));
                        }
                    }
                    // advtp.F90:121
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xup2(ndi, (1) + _a0) = 0.e0;
                        }
                    }
                    // advtp.F90:122
                }
                // advtp.F90:124
                btdma_fw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xlw2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advtp.F90:128
                btdma_bw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), xsl2.section(Range(1, ndi), Range(1, nj)), xsp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advtp.F90:132
                if ((npx >= 2)) {
                    // advtp.F90:134
                    if ((ipx == 0)) {
                        // advtp.F90:135
                        len_msg = nj;
                        // advtp.F90:137
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(1, (1) + _a0);
                            }
                        }
                        // advtp.F90:138
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 2) = xsp2(1, (1) + _a0);
                            }
                        }
                        // advtp.F90:140
                        ierr = f_mpi_send(smi, (len_msg * 2), MPI_DOUBLE, my_back, 1, comm3d);
                        // advtp.F90:141
                    }
                    // advtp.F90:143
                    if ((ipx == (npx - 1))) {
                        // advtp.F90:144
                        len_msg = nj;
                        // advtp.F90:146
                        ierr = f_mpi_recv(rmi, (len_msg * 2), MPI_DOUBLE, my_front, 1, comm3d, stat);
                        // advtp.F90:148
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * rmi((1) + _a0, 1))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * rmi((1) + _a0, 2))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                            }
                        }
                        // advtp.F90:154
                    }
                    // advtp.F90:156
                    ierr = MPI_Barrier(comm3d);
                    // advtp.F90:158
                    if ((ipx == (npx - 1))) {
                        // advtp.F90:159
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(ni, (1) + _a0);
                            }
                        }
                        // advtp.F90:160
                        len_msg = nj;
                        // advtp.F90:162
                        for (i = 0; i <= (npx - 2); i += 1) {
                            // advtp.F90:163
                            idto = ((((i * npy) * npz) + (jpy * npz)) + kpz);
                            // advtp.F90:164
                            itag = (myid + idto);
                            // advtp.F90:166
                            ierr = f_mpi_send(smi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advtp.F90:167
                        }
                        // advtp.F90:169
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmi((1) + _a0, 1) = smi((1) + _a0, 1);
                            }
                        }
                        // advtp.F90:170
                    } else {
                        // advtp.F90:171
                        idfr = ((((((npx - 1)) * npy) * npz) + (jpy * npz)) + kpz);
                        // advtp.F90:172
                        itag = (myid + idfr);
                        // advtp.F90:174
                        len_msg = nj;
                        // advtp.F90:176
                        ierr = f_mpi_recv(rmi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advtp.F90:177
                    }
                    // advtp.F90:179
                    for (i = 1; i <= ndi; i += 1) {
                        // advtp.F90:180
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (rmi((1) + _a0, 1) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advtp.F90:181
                    }
                    // advtp.F90:183
                } else {
                    // advtp.F90:184
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * xsl2(1, (1) + _a0))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * xsp2(1, (1) + _a0))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                        }
                    }
                    // advtp.F90:191
                    for (i = 1; i <= ndi; i += 1) {
                        // advtp.F90:192
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (xsl2(ni, (1) + _a0) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advtp.F90:193
                    }
                    // advtp.F90:194
                }
                // advtp.F90:195
            }
            // advtp.F90:197
            for (j = 1; j <= nj; j += 1) {
                // advtp.F90:198
                for (i = 1; i <= ni; i += 1) {
                    // advtp.F90:199
                    trn(i, j, k) = xsl2(i, j);
                    // advtp.F90:200
                }
                // advtp.F90:201
            }
            // advtp.F90:202
        }
        // advtp.F90:204
        for (i = 1; i <= ni; i += 1) {
            // advtp.F90:205
            {
                const int _n0 = (ymd2.upper(0)) - (ymd2.lower(0)) + 1;
                const int _n1 = (ymd2.upper(1)) - (ymd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ymd2((ymd2.lower(0)) + _a0, (ymd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:206
            {
                const int _n0 = (ylw2.upper(0)) - (ylw2.lower(0)) + 1;
                const int _n1 = (ylw2.upper(1)) - (ylw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ylw2((ylw2.lower(0)) + _a0, (ylw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:207
            {
                const int _n0 = (yup2.upper(0)) - (yup2.lower(0)) + 1;
                const int _n1 = (yup2.upper(1)) - (yup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yup2((yup2.lower(0)) + _a0, (yup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:208
            {
                const int _n0 = (ysl2.upper(0)) - (ysl2.lower(0)) + 1;
                const int _n1 = (ysl2.upper(1)) - (ysl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysl2((ysl2.lower(0)) + _a0, (ysl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:209
            {
                const int _n0 = (yrh2.upper(0)) - (yrh2.lower(0)) + 1;
                const int _n1 = (yrh2.upper(1)) - (yrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrh2((yrh2.lower(0)) + _a0, (yrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:210
            {
                const int _n0 = (ysp2.upper(0)) - (ysp2.lower(0)) + 1;
                const int _n1 = (ysp2.upper(1)) - (ysp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysp2((ysp2.lower(0)) + _a0, (ysp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:211
            {
                const int _n0 = (yrp2.upper(0)) - (yrp2.lower(0)) + 1;
                const int _n1 = (yrp2.upper(1)) - (yrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrp2((yrp2.lower(0)) + _a0, (yrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:213
            for (k = 1; k <= nk; k += 1) {
                // advtp.F90:214
                for (j = 1; j <= nj; j += 1) {
                    // advtp.F90:215
                    kl = ((hzel((2 * k)) * hxil((2 * i))) / hetl(((2 * j) - 1)));
                    // advtp.F90:216
                    kr = ((hzel((2 * k)) * hxil((2 * i))) / hetl(((2 * j) + 1)));
                    // advtp.F90:217
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel((2 * k)));
                    // advtp.F90:218
                    lmd = (bdt / jac);
                    // advtp.F90:220
                    ylw2(j, k) = ((-lmd) * kl);
                    // advtp.F90:221
                    ymd2(j, k) = (1.e0 + (lmd * ((kl + kr))));
                    // advtp.F90:222
                    yup2(j, k) = ((-lmd) * kr);
                    // advtp.F90:223
                    yrh2(j, k) = trn(i, j, k);
                    // advtp.F90:224
                }
                // advtp.F90:225
            }
            // advtp.F90:227
            if ((ipd(2) == 0)) {
                // advtp.F90:229
                if ((my_west == MPI_PROC_NULL)) {
                    // advtp.F90:230
                    if ((ibc(3, 1) == 1)) {
                        // advtp.F90:231
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(1, (1) + _a0) = (ymd2(1, (1) + _a0) + (ylw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advtp.F90:232
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(1, (1) + _a0) = (yup2(1, (1) + _a0) + (ylw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advtp.F90:233
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:234
                    } else if ((ibc(3, 1) == 2)) {
                        // advtp.F90:235
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(1, (1) + _a0) = (ymd2(1, (1) + _a0) + ylw2(1, (1) + _a0));
                            }
                        }
                        // advtp.F90:236
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:237
                    }
                    // advtp.F90:238
                }
                // advtp.F90:240
                if ((my_east == MPI_PROC_NULL)) {
                    // advtp.F90:241
                    if ((ibc(4, 1) == 1)) {
                        // advtp.F90:242
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(nj, (1) + _a0) = (ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * c1));
                            }
                        }
                        // advtp.F90:243
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(nj, (1) + _a0) = (ylw2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * c2));
                            }
                        }
                        // advtp.F90:244
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(nj, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:245
                    } else if ((ibc(4, 1) == 2)) {
                        // advtp.F90:246
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(nj, (1) + _a0) = (ymd2(nj, (1) + _a0) + yup2(nj, (1) + _a0));
                            }
                        }
                        // advtp.F90:247
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(nj, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:248
                    }
                    // advtp.F90:249
                }
                // advtp.F90:252
                btdma_fw(nj, nk, ymd2, ylw2, yup2, yrh2, my_west, my_east);
                // advtp.F90:254
                btdma_bw(nj, nk, ymd2, yup2, yrh2, ysl2, my_west, my_east);
                // advtp.F90:255
            }
            // advtp.F90:257
            if ((ipd(2) == 1)) {
                // advtp.F90:259
                if ((jpy == 0)) {
                    // advtp.F90:260
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(1, (1) + _a0) = (-ylw2(1, (1) + _a0));
                        }
                    }
                    // advtp.F90:261
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ylw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advtp.F90:262
                } else if ((jpy == (npy - 1))) {
                    // advtp.F90:263
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(ndj, (1) + _a0) = (-yup2(ndj, (1) + _a0));
                        }
                    }
                    // advtp.F90:264
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yup2(ndj, (1) + _a0) = 0.e0;
                        }
                    }
                    // advtp.F90:265
                }
                // advtp.F90:267
                btdma_fw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), ylw2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advtp.F90:271
                btdma_bw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), ysl2.section(Range(1, ndj), Range(1, nk)), ysp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advtp.F90:275
                if ((npy >= 2)) {
                    // advtp.F90:277
                    if ((jpy == 0)) {
                        // advtp.F90:278
                        len_msg = nk;
                        // advtp.F90:280
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(1, (1) + _a0);
                            }
                        }
                        // advtp.F90:281
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 2) = ysp2(1, (1) + _a0);
                            }
                        }
                        // advtp.F90:283
                        ierr = f_mpi_send(smj, (len_msg * 2), MPI_DOUBLE, my_west, 1, comm3d);
                        // advtp.F90:284
                    }
                    // advtp.F90:286
                    if ((jpy == (npy - 1))) {
                        // advtp.F90:287
                        len_msg = nk;
                        // advtp.F90:289
                        ierr = f_mpi_recv(rmj, (len_msg * 2), MPI_DOUBLE, my_east, 1, comm3d, stat);
                        // advtp.F90:291
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * rmj((1) + _a0, 1))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * rmj((1) + _a0, 2))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                            }
                        }
                        // advtp.F90:297
                    }
                    // advtp.F90:299
                    ierr = MPI_Barrier(comm3d);
                    // advtp.F90:301
                    if ((jpy == (npy - 1))) {
                        // advtp.F90:302
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(nj, (1) + _a0);
                            }
                        }
                        // advtp.F90:303
                        len_msg = nk;
                        // advtp.F90:305
                        for (j = 0; j <= (npy - 2); j += 1) {
                            // advtp.F90:306
                            idto = ((((ipx * npy) * npz) + (j * npz)) + kpz);
                            // advtp.F90:307
                            itag = (myid + idto);
                            // advtp.F90:309
                            ierr = f_mpi_send(smj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advtp.F90:310
                        }
                        // advtp.F90:312
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmj((1) + _a0, 1) = smj((1) + _a0, 1);
                            }
                        }
                        // advtp.F90:313
                    } else {
                        // advtp.F90:314
                        idfr = ((((ipx * npy) * npz) + (((npy - 1)) * npz)) + kpz);
                        // advtp.F90:315
                        itag = (myid + idfr);
                        // advtp.F90:317
                        len_msg = nk;
                        // advtp.F90:319
                        ierr = f_mpi_recv(rmj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advtp.F90:320
                    }
                    // advtp.F90:322
                    for (j = 1; j <= ndj; j += 1) {
                        // advtp.F90:323
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (rmj((1) + _a0, 1) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advtp.F90:324
                    }
                    // advtp.F90:326
                } else {
                    // advtp.F90:327
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * ysl2(1, (1) + _a0))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * ysp2(1, (1) + _a0))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                        }
                    }
                    // advtp.F90:334
                    for (j = 1; j <= ndj; j += 1) {
                        // advtp.F90:335
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (ysl2(nj, (1) + _a0) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advtp.F90:336
                    }
                    // advtp.F90:337
                }
                // advtp.F90:338
            }
            // advtp.F90:340
            for (k = 1; k <= nk; k += 1) {
                // advtp.F90:341
                for (j = 1; j <= nj; j += 1) {
                    // advtp.F90:342
                    trn(i, j, k) = ysl2(j, k);
                    // advtp.F90:343
                }
                // advtp.F90:344
            }
            // advtp.F90:345
        }
        // advtp.F90:347
        for (j = 1; j <= nj; j += 1) {
            // advtp.F90:348
            {
                const int _n0 = (zmd2.upper(0)) - (zmd2.lower(0)) + 1;
                const int _n1 = (zmd2.upper(1)) - (zmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zmd2((zmd2.lower(0)) + _a0, (zmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:349
            {
                const int _n0 = (zlw2.upper(0)) - (zlw2.lower(0)) + 1;
                const int _n1 = (zlw2.upper(1)) - (zlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zlw2((zlw2.lower(0)) + _a0, (zlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:350
            {
                const int _n0 = (zup2.upper(0)) - (zup2.lower(0)) + 1;
                const int _n1 = (zup2.upper(1)) - (zup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zup2((zup2.lower(0)) + _a0, (zup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:351
            {
                const int _n0 = (zsl2.upper(0)) - (zsl2.lower(0)) + 1;
                const int _n1 = (zsl2.upper(1)) - (zsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsl2((zsl2.lower(0)) + _a0, (zsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:352
            {
                const int _n0 = (zrh2.upper(0)) - (zrh2.lower(0)) + 1;
                const int _n1 = (zrh2.upper(1)) - (zrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrh2((zrh2.lower(0)) + _a0, (zrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:353
            {
                const int _n0 = (zsp2.upper(0)) - (zsp2.lower(0)) + 1;
                const int _n1 = (zsp2.upper(1)) - (zsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsp2((zsp2.lower(0)) + _a0, (zsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:354
            {
                const int _n0 = (zrp2.upper(0)) - (zrp2.lower(0)) + 1;
                const int _n1 = (zrp2.upper(1)) - (zrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrp2((zrp2.lower(0)) + _a0, (zrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:356
            for (i = 1; i <= ni; i += 1) {
                // advtp.F90:357
                for (k = 1; k <= nk; k += 1) {
                    // advtp.F90:358
                    kl = ((hxil((2 * i)) * hetl((2 * j))) / hzel(((2 * k) - 1)));
                    // advtp.F90:359
                    kr = ((hxil((2 * i)) * hetl((2 * j))) / hzel(((2 * k) + 1)));
                    // advtp.F90:360
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel((2 * k)));
                    // advtp.F90:361
                    lmd = (bdt / jac);
                    // advtp.F90:363
                    zlw2(k, i) = ((-lmd) * kl);
                    // advtp.F90:364
                    zmd2(k, i) = (1.e0 + (lmd * ((kl + kr))));
                    // advtp.F90:365
                    zup2(k, i) = ((-lmd) * kr);
                    // advtp.F90:366
                    zrh2(k, i) = trn(i, j, k);
                    // advtp.F90:367
                }
                // advtp.F90:368
            }
            // advtp.F90:370
            if ((ipd(3) == 0)) {
                // advtp.F90:372
                if ((my_south == MPI_PROC_NULL)) {
                    // advtp.F90:373
                    if ((ibc(5, 1) == 1)) {
                        // advtp.F90:374
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(1, (1) + _a0) = (zmd2(1, (1) + _a0) + (zlw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advtp.F90:375
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(1, (1) + _a0) = (zup2(1, (1) + _a0) + (zlw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advtp.F90:376
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:377
                    } else if ((ibc(5, 1) == 2)) {
                        // advtp.F90:378
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(1, (1) + _a0) = (zmd2(1, (1) + _a0) + zlw2(1, (1) + _a0));
                            }
                        }
                        // advtp.F90:379
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:380
                    }
                    // advtp.F90:381
                }
                // advtp.F90:383
                if ((my_north == MPI_PROC_NULL)) {
                    // advtp.F90:384
                    if ((ibc(6, 1) == 1)) {
                        // advtp.F90:385
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(nk, (1) + _a0) = (zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * c1));
                            }
                        }
                        // advtp.F90:386
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(nk, (1) + _a0) = (zlw2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * c2));
                            }
                        }
                        // advtp.F90:387
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(nk, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:388
                    } else if ((ibc(6, 1) == 2)) {
                        // advtp.F90:389
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(nk, (1) + _a0) = (zmd2(nk, (1) + _a0) + zup2(nk, (1) + _a0));
                            }
                        }
                        // advtp.F90:390
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(nk, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:391
                    }
                    // advtp.F90:392
                }
                // advtp.F90:395
                btdma_fw(nk, ni, zmd2, zlw2, zup2, zrh2, my_south, my_north);
                // advtp.F90:397
                btdma_bw(nk, ni, zmd2, zup2, zrh2, zsl2, my_south, my_north);
                // advtp.F90:398
            }
            // advtp.F90:400
            if ((ipd(3) == 1)) {
                // advtp.F90:402
                if ((kpz == 0)) {
                    // advtp.F90:403
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(1, (1) + _a0) = (-zlw2(1, (1) + _a0));
                        }
                    }
                    // advtp.F90:404
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advtp.F90:405
                } else if ((kpz == (npz - 1))) {
                    // advtp.F90:406
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(ndk, (1) + _a0) = (-zup2(ndk, (1) + _a0));
                        }
                    }
                    // advtp.F90:407
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zup2(ndk, (1) + _a0) = 0.e0;
                        }
                    }
                    // advtp.F90:408
                }
                // advtp.F90:410
                btdma_fw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zlw2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advtp.F90:414
                btdma_bw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), zsl2.section(Range(1, ndk), Range(1, ni)), zsp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advtp.F90:418
                if ((npz >= 2)) {
                    // advtp.F90:420
                    if ((kpz == 0)) {
                        // advtp.F90:421
                        len_msg = ni;
                        // advtp.F90:423
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(1, (1) + _a0);
                            }
                        }
                        // advtp.F90:424
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 2) = zsp2(1, (1) + _a0);
                            }
                        }
                        // advtp.F90:426
                        ierr = f_mpi_send(smk, (len_msg * 2), MPI_DOUBLE, my_south, 1, comm3d);
                        // advtp.F90:427
                    }
                    // advtp.F90:429
                    if ((kpz == (npz - 1))) {
                        // advtp.F90:430
                        len_msg = ni;
                        // advtp.F90:432
                        ierr = f_mpi_recv(rmk, (len_msg * 2), MPI_DOUBLE, my_north, 1, comm3d, stat);
                        // advtp.F90:434
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * rmk((1) + _a0, 1))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * rmk((1) + _a0, 2))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                            }
                        }
                        // advtp.F90:440
                    }
                    // advtp.F90:442
                    ierr = MPI_Barrier(comm3d);
                    // advtp.F90:444
                    if ((kpz == (npz - 1))) {
                        // advtp.F90:445
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(nk, (1) + _a0);
                            }
                        }
                        // advtp.F90:446
                        len_msg = ni;
                        // advtp.F90:448
                        for (k = 0; k <= (npz - 2); k += 1) {
                            // advtp.F90:449
                            idto = ((((ipx * npy) * npz) + (jpy * npz)) + k);
                            // advtp.F90:450
                            itag = (myid + idto);
                            // advtp.F90:452
                            ierr = f_mpi_send(smk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advtp.F90:453
                        }
                        // advtp.F90:455
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmk((1) + _a0, 1) = smk((1) + _a0, 1);
                            }
                        }
                        // advtp.F90:456
                    } else {
                        // advtp.F90:457
                        idfr = ((((ipx * npy) * npz) + (jpy * npz)) + ((npz - 1)));
                        // advtp.F90:458
                        itag = (myid + idfr);
                        // advtp.F90:460
                        len_msg = ni;
                        // advtp.F90:462
                        ierr = f_mpi_recv(rmk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advtp.F90:463
                    }
                    // advtp.F90:465
                    for (k = 1; k <= ndk; k += 1) {
                        // advtp.F90:466
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (rmk((1) + _a0, 1) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advtp.F90:467
                    }
                    // advtp.F90:469
                } else {
                    // advtp.F90:470
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * zsl2(1, (1) + _a0))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * zsp2(1, (1) + _a0))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                        }
                    }
                    // advtp.F90:477
                    for (k = 1; k <= ndk; k += 1) {
                        // advtp.F90:478
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (zsl2(nk, (1) + _a0) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advtp.F90:479
                    }
                    // advtp.F90:480
                }
                // advtp.F90:481
            }
            // advtp.F90:483
            for (i = 1; i <= ni; i += 1) {
                // advtp.F90:484
                for (k = 1; k <= nk; k += 1) {
                    // advtp.F90:485
                    trn(i, j, k) = zsl2(k, i);
                    // advtp.F90:486
                }
                // advtp.F90:487
            }
            // advtp.F90:488
        }
        // advtp.F90:490
    } else if ((inob == 1)) {
        // advtp.F90:492
        for (k = 1; k <= nk; k += 1) {
            // advtp.F90:493
            {
                const int _n0 = (xmd2.upper(0)) - (xmd2.lower(0)) + 1;
                const int _n1 = (xmd2.upper(1)) - (xmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xmd2((xmd2.lower(0)) + _a0, (xmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:494
            {
                const int _n0 = (xlw2.upper(0)) - (xlw2.lower(0)) + 1;
                const int _n1 = (xlw2.upper(1)) - (xlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xlw2((xlw2.lower(0)) + _a0, (xlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:495
            {
                const int _n0 = (xup2.upper(0)) - (xup2.lower(0)) + 1;
                const int _n1 = (xup2.upper(1)) - (xup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xup2((xup2.lower(0)) + _a0, (xup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:496
            {
                const int _n0 = (xsl2.upper(0)) - (xsl2.lower(0)) + 1;
                const int _n1 = (xsl2.upper(1)) - (xsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsl2((xsl2.lower(0)) + _a0, (xsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:497
            {
                const int _n0 = (xrh2.upper(0)) - (xrh2.lower(0)) + 1;
                const int _n1 = (xrh2.upper(1)) - (xrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrh2((xrh2.lower(0)) + _a0, (xrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:498
            {
                const int _n0 = (xsp2.upper(0)) - (xsp2.lower(0)) + 1;
                const int _n1 = (xsp2.upper(1)) - (xsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsp2((xsp2.lower(0)) + _a0, (xsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:499
            {
                const int _n0 = (xrp2.upper(0)) - (xrp2.lower(0)) + 1;
                const int _n1 = (xrp2.upper(1)) - (xrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrp2((xrp2.lower(0)) + _a0, (xrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:501
            for (j = 1; j <= nj; j += 1) {
                // advtp.F90:502
                for (i = 1; i <= ni; i += 1) {
                    // advtp.F90:503
                    xrh2(i, j) = (((cf1 * diff(i, j, k)) + (cf2 * (((-scal(i, j, k)) + (bgam * dpdt))))) + (cf3 * (((-scal0(i, j, k)) + (bgam * dpdt0)))));
                    // advtp.F90:506
                    xrh2(i, j) = (xrh2(i, j) / ro(i, j, k));
                    // advtp.F90:507
                }
                // advtp.F90:508
            }
            // advtp.F90:510
            for (j = 1; j <= nj; j += 1) {
                // advtp.F90:511
                for (i = 1; i <= ni; i += 1) {
                    // advtp.F90:512
                    kl = ((((0.5e0 * ((kc((i - 1), j, k) + kc(i, j, k)))) * hetl((2 * j))) * hzel((2 * k))) / hxil(((2 * i) - 1)));
                    // advtp.F90:513
                    kr = ((((0.5e0 * ((kc(i, j, k) + kc((i + 1), j, k)))) * hetl((2 * j))) * hzel((2 * k))) / hxil(((2 * i) + 1)));
                    // advtp.F90:514
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel((2 * k)));
                    // advtp.F90:515
                    lmd = ((bdt / ro(i, j, k)) / jac);
                    // advtp.F90:517
                    xlw2(i, j) = ((-lmd) * kl);
                    // advtp.F90:518
                    xmd2(i, j) = (1.e0 + (lmd * ((kl + kr))));
                    // advtp.F90:519
                    xup2(i, j) = ((-lmd) * kr);
                    // advtp.F90:520
                }
                // advtp.F90:521
            }
            // advtp.F90:523
            if ((ipd(1) == 0)) {
                // advtp.F90:525
                if ((my_back == MPI_PROC_NULL)) {
                    // advtp.F90:526
                    if ((ibc(1, 1) == 1)) {
                        // advtp.F90:527
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(1, (1) + _a0) = (xmd2(1, (1) + _a0) + (xlw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advtp.F90:528
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(1, (1) + _a0) = (xup2(1, (1) + _a0) + (xlw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advtp.F90:529
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:530
                    } else if ((ibc(1, 1) == 2)) {
                        // advtp.F90:531
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(1, (1) + _a0) = (xmd2(1, (1) + _a0) + xlw2(1, (1) + _a0));
                            }
                        }
                        // advtp.F90:532
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:533
                    }
                    // advtp.F90:534
                }
                // advtp.F90:536
                if ((my_front == MPI_PROC_NULL)) {
                    // advtp.F90:537
                    if ((ibc(2, 1) == 1)) {
                        // advtp.F90:538
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(ni, (1) + _a0) = (xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * c1));
                            }
                        }
                        // advtp.F90:539
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(ni, (1) + _a0) = (xlw2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * c2));
                            }
                        }
                        // advtp.F90:540
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(ni, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:541
                    } else if ((ibc(2, 1) == 2)) {
                        // advtp.F90:542
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(ni, (1) + _a0) = (xmd2(ni, (1) + _a0) + xup2(ni, (1) + _a0));
                            }
                        }
                        // advtp.F90:543
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(ni, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:544
                    }
                    // advtp.F90:545
                }
                // advtp.F90:548
                btdma_fw(ni, nj, xmd2, xlw2, xup2, xrh2, my_back, my_front);
                // advtp.F90:550
                btdma_bw(ni, nj, xmd2, xup2, xrh2, xsl2, my_back, my_front);
                // advtp.F90:551
            }
            // advtp.F90:553
            if ((ipd(1) == 1)) {
                // advtp.F90:555
                if ((ipx == 0)) {
                    // advtp.F90:556
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(1, (1) + _a0) = (-xlw2(1, (1) + _a0));
                        }
                    }
                    // advtp.F90:557
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advtp.F90:558
                } else if ((ipx == (npx - 1))) {
                    // advtp.F90:559
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(ndi, (1) + _a0) = (-xup2(ndi, (1) + _a0));
                        }
                    }
                    // advtp.F90:560
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xup2(ndi, (1) + _a0) = 0.e0;
                        }
                    }
                    // advtp.F90:561
                }
                // advtp.F90:563
                btdma_fw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xlw2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advtp.F90:567
                btdma_bw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), xsl2.section(Range(1, ndi), Range(1, nj)), xsp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advtp.F90:571
                if ((npx >= 2)) {
                    // advtp.F90:573
                    if ((ipx == 0)) {
                        // advtp.F90:574
                        len_msg = nj;
                        // advtp.F90:576
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(1, (1) + _a0);
                            }
                        }
                        // advtp.F90:577
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 2) = xsp2(1, (1) + _a0);
                            }
                        }
                        // advtp.F90:579
                        ierr = f_mpi_send(smi, (len_msg * 2), MPI_DOUBLE, my_back, 1, comm3d);
                        // advtp.F90:580
                    }
                    // advtp.F90:582
                    if ((ipx == (npx - 1))) {
                        // advtp.F90:583
                        len_msg = nj;
                        // advtp.F90:585
                        ierr = f_mpi_recv(rmi, (len_msg * 2), MPI_DOUBLE, my_front, 1, comm3d, stat);
                        // advtp.F90:587
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * rmi((1) + _a0, 1))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * rmi((1) + _a0, 2))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                            }
                        }
                        // advtp.F90:593
                    }
                    // advtp.F90:595
                    ierr = MPI_Barrier(comm3d);
                    // advtp.F90:597
                    if ((ipx == (npx - 1))) {
                        // advtp.F90:598
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(ni, (1) + _a0);
                            }
                        }
                        // advtp.F90:599
                        len_msg = nj;
                        // advtp.F90:601
                        for (i = 0; i <= (npx - 2); i += 1) {
                            // advtp.F90:602
                            idto = ((((i * npy) * npz) + (jpy * npz)) + kpz);
                            // advtp.F90:603
                            itag = (myid + idto);
                            // advtp.F90:605
                            ierr = f_mpi_send(smi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advtp.F90:606
                        }
                        // advtp.F90:608
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmi((1) + _a0, 1) = smi((1) + _a0, 1);
                            }
                        }
                        // advtp.F90:609
                    } else {
                        // advtp.F90:610
                        idfr = ((((((npx - 1)) * npy) * npz) + (jpy * npz)) + kpz);
                        // advtp.F90:611
                        itag = (myid + idfr);
                        // advtp.F90:613
                        len_msg = nj;
                        // advtp.F90:615
                        ierr = f_mpi_recv(rmi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advtp.F90:616
                    }
                    // advtp.F90:618
                    for (i = 1; i <= ndi; i += 1) {
                        // advtp.F90:619
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (rmi((1) + _a0, 1) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advtp.F90:620
                    }
                    // advtp.F90:622
                } else {
                    // advtp.F90:623
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * xsl2(1, (1) + _a0))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * xsp2(1, (1) + _a0))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                        }
                    }
                    // advtp.F90:630
                    for (i = 1; i <= ndi; i += 1) {
                        // advtp.F90:631
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (xsl2(ni, (1) + _a0) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advtp.F90:632
                    }
                    // advtp.F90:633
                }
                // advtp.F90:634
            }
            // advtp.F90:636
            for (j = 1; j <= nj; j += 1) {
                // advtp.F90:637
                for (i = 1; i <= ni; i += 1) {
                    // advtp.F90:638
                    trn(i, j, k) = xsl2(i, j);
                    // advtp.F90:639
                }
                // advtp.F90:640
            }
            // advtp.F90:641
        }
        // advtp.F90:643
        for (i = 1; i <= ni; i += 1) {
            // advtp.F90:644
            {
                const int _n0 = (ymd2.upper(0)) - (ymd2.lower(0)) + 1;
                const int _n1 = (ymd2.upper(1)) - (ymd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ymd2((ymd2.lower(0)) + _a0, (ymd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:645
            {
                const int _n0 = (ylw2.upper(0)) - (ylw2.lower(0)) + 1;
                const int _n1 = (ylw2.upper(1)) - (ylw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ylw2((ylw2.lower(0)) + _a0, (ylw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:646
            {
                const int _n0 = (yup2.upper(0)) - (yup2.lower(0)) + 1;
                const int _n1 = (yup2.upper(1)) - (yup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yup2((yup2.lower(0)) + _a0, (yup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:647
            {
                const int _n0 = (ysl2.upper(0)) - (ysl2.lower(0)) + 1;
                const int _n1 = (ysl2.upper(1)) - (ysl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysl2((ysl2.lower(0)) + _a0, (ysl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:648
            {
                const int _n0 = (yrh2.upper(0)) - (yrh2.lower(0)) + 1;
                const int _n1 = (yrh2.upper(1)) - (yrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrh2((yrh2.lower(0)) + _a0, (yrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:649
            {
                const int _n0 = (ysp2.upper(0)) - (ysp2.lower(0)) + 1;
                const int _n1 = (ysp2.upper(1)) - (ysp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysp2((ysp2.lower(0)) + _a0, (ysp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:650
            {
                const int _n0 = (yrp2.upper(0)) - (yrp2.lower(0)) + 1;
                const int _n1 = (yrp2.upper(1)) - (yrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrp2((yrp2.lower(0)) + _a0, (yrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:652
            for (k = 1; k <= nk; k += 1) {
                // advtp.F90:653
                for (j = 1; j <= nj; j += 1) {
                    // advtp.F90:654
                    kl = ((((0.5e0 * ((kc(i, (j - 1), k) + kc(i, j, k)))) * hzel((2 * k))) * hxil((2 * i))) / hetl(((2 * j) - 1)));
                    // advtp.F90:655
                    kr = ((((0.5e0 * ((kc(i, j, k) + kc(i, (j + 1), k)))) * hzel((2 * k))) * hxil((2 * i))) / hetl(((2 * j) + 1)));
                    // advtp.F90:656
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel((2 * k)));
                    // advtp.F90:657
                    lmd = ((bdt / ro(i, j, k)) / jac);
                    // advtp.F90:659
                    ylw2(j, k) = ((-lmd) * kl);
                    // advtp.F90:660
                    ymd2(j, k) = (1.e0 + (lmd * ((kl + kr))));
                    // advtp.F90:661
                    yup2(j, k) = ((-lmd) * kr);
                    // advtp.F90:662
                    yrh2(j, k) = trn(i, j, k);
                    // advtp.F90:663
                }
                // advtp.F90:664
            }
            // advtp.F90:666
            if ((ipd(2) == 0)) {
                // advtp.F90:668
                if ((my_west == MPI_PROC_NULL)) {
                    // advtp.F90:669
                    if ((ibc(3, 1) == 1)) {
                        // advtp.F90:670
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(1, (1) + _a0) = (ymd2(1, (1) + _a0) + (ylw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advtp.F90:671
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(1, (1) + _a0) = (yup2(1, (1) + _a0) + (ylw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advtp.F90:672
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:673
                    } else if ((ibc(3, 1) == 2)) {
                        // advtp.F90:674
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(1, (1) + _a0) = (ymd2(1, (1) + _a0) + ylw2(1, (1) + _a0));
                            }
                        }
                        // advtp.F90:675
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:676
                    }
                    // advtp.F90:677
                }
                // advtp.F90:679
                if ((my_east == MPI_PROC_NULL)) {
                    // advtp.F90:680
                    if ((ibc(4, 1) == 1)) {
                        // advtp.F90:681
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(nj, (1) + _a0) = (ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * c1));
                            }
                        }
                        // advtp.F90:682
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(nj, (1) + _a0) = (ylw2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * c2));
                            }
                        }
                        // advtp.F90:683
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(nj, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:684
                    } else if ((ibc(4, 1) == 2)) {
                        // advtp.F90:685
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(nj, (1) + _a0) = (ymd2(nj, (1) + _a0) + yup2(nj, (1) + _a0));
                            }
                        }
                        // advtp.F90:686
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(nj, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:687
                    }
                    // advtp.F90:688
                }
                // advtp.F90:691
                btdma_fw(nj, nk, ymd2, ylw2, yup2, yrh2, my_west, my_east);
                // advtp.F90:693
                btdma_bw(nj, nk, ymd2, yup2, yrh2, ysl2, my_west, my_east);
                // advtp.F90:694
            }
            // advtp.F90:696
            if ((ipd(2) == 1)) {
                // advtp.F90:698
                if ((jpy == 0)) {
                    // advtp.F90:699
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(1, (1) + _a0) = (-ylw2(1, (1) + _a0));
                        }
                    }
                    // advtp.F90:700
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ylw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advtp.F90:701
                } else if ((jpy == (npy - 1))) {
                    // advtp.F90:702
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(ndj, (1) + _a0) = (-yup2(ndj, (1) + _a0));
                        }
                    }
                    // advtp.F90:703
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yup2(ndj, (1) + _a0) = 0.e0;
                        }
                    }
                    // advtp.F90:704
                }
                // advtp.F90:706
                btdma_fw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), ylw2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advtp.F90:710
                btdma_bw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), ysl2.section(Range(1, ndj), Range(1, nk)), ysp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advtp.F90:714
                if ((npy >= 2)) {
                    // advtp.F90:716
                    if ((jpy == 0)) {
                        // advtp.F90:717
                        len_msg = nk;
                        // advtp.F90:719
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(1, (1) + _a0);
                            }
                        }
                        // advtp.F90:720
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 2) = ysp2(1, (1) + _a0);
                            }
                        }
                        // advtp.F90:722
                        ierr = f_mpi_send(smj, (len_msg * 2), MPI_DOUBLE, my_west, 1, comm3d);
                        // advtp.F90:723
                    }
                    // advtp.F90:725
                    if ((jpy == (npy - 1))) {
                        // advtp.F90:726
                        len_msg = nk;
                        // advtp.F90:728
                        ierr = f_mpi_recv(rmj, (len_msg * 2), MPI_DOUBLE, my_east, 1, comm3d, stat);
                        // advtp.F90:730
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * rmj((1) + _a0, 1))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * rmj((1) + _a0, 2))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                            }
                        }
                        // advtp.F90:736
                    }
                    // advtp.F90:738
                    ierr = MPI_Barrier(comm3d);
                    // advtp.F90:740
                    if ((jpy == (npy - 1))) {
                        // advtp.F90:741
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(nj, (1) + _a0);
                            }
                        }
                        // advtp.F90:742
                        len_msg = nk;
                        // advtp.F90:744
                        for (j = 0; j <= (npy - 2); j += 1) {
                            // advtp.F90:745
                            idto = ((((ipx * npy) * npz) + (j * npz)) + kpz);
                            // advtp.F90:746
                            itag = (myid + idto);
                            // advtp.F90:748
                            ierr = f_mpi_send(smj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advtp.F90:749
                        }
                        // advtp.F90:751
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmj((1) + _a0, 1) = smj((1) + _a0, 1);
                            }
                        }
                        // advtp.F90:752
                    } else {
                        // advtp.F90:753
                        idfr = ((((ipx * npy) * npz) + (((npy - 1)) * npz)) + kpz);
                        // advtp.F90:754
                        itag = (myid + idfr);
                        // advtp.F90:756
                        len_msg = nk;
                        // advtp.F90:758
                        ierr = f_mpi_recv(rmj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advtp.F90:759
                    }
                    // advtp.F90:761
                    for (j = 1; j <= ndj; j += 1) {
                        // advtp.F90:762
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (rmj((1) + _a0, 1) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advtp.F90:763
                    }
                    // advtp.F90:765
                } else {
                    // advtp.F90:766
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * ysl2(1, (1) + _a0))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * ysp2(1, (1) + _a0))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                        }
                    }
                    // advtp.F90:773
                    for (j = 1; j <= ndj; j += 1) {
                        // advtp.F90:774
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (ysl2(nj, (1) + _a0) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advtp.F90:775
                    }
                    // advtp.F90:776
                }
                // advtp.F90:777
            }
            // advtp.F90:779
            for (k = 1; k <= nk; k += 1) {
                // advtp.F90:780
                for (j = 1; j <= nj; j += 1) {
                    // advtp.F90:781
                    trn(i, j, k) = ysl2(j, k);
                    // advtp.F90:782
                }
                // advtp.F90:783
            }
            // advtp.F90:784
        }
        // advtp.F90:786
        for (j = 1; j <= nj; j += 1) {
            // advtp.F90:787
            {
                const int _n0 = (zmd2.upper(0)) - (zmd2.lower(0)) + 1;
                const int _n1 = (zmd2.upper(1)) - (zmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zmd2((zmd2.lower(0)) + _a0, (zmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:788
            {
                const int _n0 = (zlw2.upper(0)) - (zlw2.lower(0)) + 1;
                const int _n1 = (zlw2.upper(1)) - (zlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zlw2((zlw2.lower(0)) + _a0, (zlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:789
            {
                const int _n0 = (zup2.upper(0)) - (zup2.lower(0)) + 1;
                const int _n1 = (zup2.upper(1)) - (zup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zup2((zup2.lower(0)) + _a0, (zup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:790
            {
                const int _n0 = (zsl2.upper(0)) - (zsl2.lower(0)) + 1;
                const int _n1 = (zsl2.upper(1)) - (zsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsl2((zsl2.lower(0)) + _a0, (zsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:791
            {
                const int _n0 = (zrh2.upper(0)) - (zrh2.lower(0)) + 1;
                const int _n1 = (zrh2.upper(1)) - (zrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrh2((zrh2.lower(0)) + _a0, (zrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:792
            {
                const int _n0 = (zsp2.upper(0)) - (zsp2.lower(0)) + 1;
                const int _n1 = (zsp2.upper(1)) - (zsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsp2((zsp2.lower(0)) + _a0, (zsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:793
            {
                const int _n0 = (zrp2.upper(0)) - (zrp2.lower(0)) + 1;
                const int _n1 = (zrp2.upper(1)) - (zrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrp2((zrp2.lower(0)) + _a0, (zrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advtp.F90:795
            for (i = 1; i <= ni; i += 1) {
                // advtp.F90:796
                for (k = 1; k <= nk; k += 1) {
                    // advtp.F90:797
                    kl = ((((0.5e0 * ((kc(i, j, (k - 1)) + kc(i, j, k)))) * hxil((2 * i))) * hetl((2 * j))) / hzel(((2 * k) - 1)));
                    // advtp.F90:798
                    kr = ((((0.5e0 * ((kc(i, j, k) + kc(i, j, (k + 1))))) * hxil((2 * i))) * hetl((2 * j))) / hzel(((2 * k) + 1)));
                    // advtp.F90:799
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel((2 * k)));
                    // advtp.F90:800
                    lmd = ((bdt / ro(i, j, k)) / jac);
                    // advtp.F90:802
                    zlw2(k, i) = ((-lmd) * kl);
                    // advtp.F90:803
                    zmd2(k, i) = (1.e0 + (lmd * ((kl + kr))));
                    // advtp.F90:804
                    zup2(k, i) = ((-lmd) * kr);
                    // advtp.F90:805
                    zrh2(k, i) = trn(i, j, k);
                    // advtp.F90:806
                }
                // advtp.F90:807
            }
            // advtp.F90:809
            if ((ipd(3) == 0)) {
                // advtp.F90:811
                if ((my_south == MPI_PROC_NULL)) {
                    // advtp.F90:812
                    if ((ibc(5, 1) == 1)) {
                        // advtp.F90:813
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(1, (1) + _a0) = (zmd2(1, (1) + _a0) + (zlw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advtp.F90:814
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(1, (1) + _a0) = (zup2(1, (1) + _a0) + (zlw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advtp.F90:815
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:816
                    } else if ((ibc(5, 1) == 2)) {
                        // advtp.F90:817
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(1, (1) + _a0) = (zmd2(1, (1) + _a0) + zlw2(1, (1) + _a0));
                            }
                        }
                        // advtp.F90:818
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:819
                    }
                    // advtp.F90:820
                }
                // advtp.F90:822
                if ((my_north == MPI_PROC_NULL)) {
                    // advtp.F90:823
                    if ((ibc(6, 1) == 1)) {
                        // advtp.F90:824
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(nk, (1) + _a0) = (zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * c1));
                            }
                        }
                        // advtp.F90:825
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(nk, (1) + _a0) = (zlw2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * c2));
                            }
                        }
                        // advtp.F90:826
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(nk, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:827
                    } else if ((ibc(6, 1) == 2)) {
                        // advtp.F90:828
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(nk, (1) + _a0) = (zmd2(nk, (1) + _a0) + zup2(nk, (1) + _a0));
                            }
                        }
                        // advtp.F90:829
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(nk, (1) + _a0) = 0.e0;
                            }
                        }
                        // advtp.F90:830
                    }
                    // advtp.F90:831
                }
                // advtp.F90:834
                btdma_fw(nk, ni, zmd2, zlw2, zup2, zrh2, my_south, my_north);
                // advtp.F90:836
                btdma_bw(nk, ni, zmd2, zup2, zrh2, zsl2, my_south, my_north);
                // advtp.F90:837
            }
            // advtp.F90:839
            if ((ipd(3) == 1)) {
                // advtp.F90:841
                if ((kpz == 0)) {
                    // advtp.F90:842
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(1, (1) + _a0) = (-zlw2(1, (1) + _a0));
                        }
                    }
                    // advtp.F90:843
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advtp.F90:844
                } else if ((kpz == (npz - 1))) {
                    // advtp.F90:845
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(ndk, (1) + _a0) = (-zup2(ndk, (1) + _a0));
                        }
                    }
                    // advtp.F90:846
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zup2(ndk, (1) + _a0) = 0.e0;
                        }
                    }
                    // advtp.F90:847
                }
                // advtp.F90:849
                btdma_fw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zlw2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advtp.F90:853
                btdma_bw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), zsl2.section(Range(1, ndk), Range(1, ni)), zsp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advtp.F90:857
                if ((npz >= 2)) {
                    // advtp.F90:859
                    if ((kpz == 0)) {
                        // advtp.F90:860
                        len_msg = ni;
                        // advtp.F90:862
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(1, (1) + _a0);
                            }
                        }
                        // advtp.F90:863
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 2) = zsp2(1, (1) + _a0);
                            }
                        }
                        // advtp.F90:865
                        ierr = f_mpi_send(smk, (len_msg * 2), MPI_DOUBLE, my_south, 1, comm3d);
                        // advtp.F90:866
                    }
                    // advtp.F90:868
                    if ((kpz == (npz - 1))) {
                        // advtp.F90:869
                        len_msg = ni;
                        // advtp.F90:871
                        ierr = f_mpi_recv(rmk, (len_msg * 2), MPI_DOUBLE, my_north, 1, comm3d, stat);
                        // advtp.F90:873
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * rmk((1) + _a0, 1))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * rmk((1) + _a0, 2))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                            }
                        }
                        // advtp.F90:879
                    }
                    // advtp.F90:881
                    ierr = MPI_Barrier(comm3d);
                    // advtp.F90:883
                    if ((kpz == (npz - 1))) {
                        // advtp.F90:884
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(nk, (1) + _a0);
                            }
                        }
                        // advtp.F90:885
                        len_msg = ni;
                        // advtp.F90:887
                        for (k = 0; k <= (npz - 2); k += 1) {
                            // advtp.F90:888
                            idto = ((((ipx * npy) * npz) + (jpy * npz)) + k);
                            // advtp.F90:889
                            itag = (myid + idto);
                            // advtp.F90:891
                            ierr = f_mpi_send(smk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advtp.F90:892
                        }
                        // advtp.F90:894
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmk((1) + _a0, 1) = smk((1) + _a0, 1);
                            }
                        }
                        // advtp.F90:895
                    } else {
                        // advtp.F90:896
                        idfr = ((((ipx * npy) * npz) + (jpy * npz)) + ((npz - 1)));
                        // advtp.F90:897
                        itag = (myid + idfr);
                        // advtp.F90:899
                        len_msg = ni;
                        // advtp.F90:901
                        ierr = f_mpi_recv(rmk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advtp.F90:902
                    }
                    // advtp.F90:904
                    for (k = 1; k <= ndk; k += 1) {
                        // advtp.F90:905
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (rmk((1) + _a0, 1) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advtp.F90:906
                    }
                    // advtp.F90:908
                } else {
                    // advtp.F90:909
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * zsl2(1, (1) + _a0))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * zsp2(1, (1) + _a0))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                        }
                    }
                    // advtp.F90:916
                    for (k = 1; k <= ndk; k += 1) {
                        // advtp.F90:917
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (zsl2(nk, (1) + _a0) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advtp.F90:918
                    }
                    // advtp.F90:919
                }
                // advtp.F90:920
            }
            // advtp.F90:922
            for (i = 1; i <= ni; i += 1) {
                // advtp.F90:923
                for (k = 1; k <= nk; k += 1) {
                    // advtp.F90:924
                    trn(i, j, k) = zsl2(k, i);
                    // advtp.F90:925
                }
                // advtp.F90:926
            }
            // advtp.F90:927
        }
        // advtp.F90:928
    }
    // advtp.F90:930
    {
        const int _n0 = (ni) - (1) + 1;
        const int _n1 = (nj) - (1) + 1;
        const int _n2 = (nk) - (1) + 1;
        for (int _a2 = 0; _a2 < _n2; ++_a2) {
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    tp((1) + _a0, (1) + _a1, (1) + _a2) = (tp((1) + _a0, (1) + _a1, (1) + _a2) + trn((1) + _a0, (1) + _a1, (1) + _a2));
                }
            }
        }
    }
    // advtp.F90:932
    return ;
}
