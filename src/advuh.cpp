// C++17 translation of lmn3d/src/advuh.F90.
#include "lmn3d.hpp"
void advuh(int ni, int nj, int nk, int ndi, int ndj, int ndk, int ks, FArray<double, 3> expl, FArray<double, 3> expl0, FArray<double, 3> impl) {
    expl.rebase({{{1, ni}, {1, nj}, {1, nk}}});
    expl0.rebase({{{1, ni}, {1, nj}, {1, nk}}});
    impl.rebase({{{1, ni}, {1, nj}, {1, nk}}});
    int i{};
    int j{};
    int k{};
    int idto{};
    int idfr{};
    int itag{};
    int len_msg{};
    MPI_Status stat{};
    double k0{};
    double k1{};
    double bdt{};
    double lmd{};
    double c1{};
    double c2{};
    double ht_ga{};
    double ht_si{};
    double ht_ab{};
    double tro{};
    double tmu{};
    double thx{};
    double the{};
    double thz{};
    double jac{};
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
    // advuh.F90:41
    c1 = (-2.e0);
    // advuh.F90:42
    c2 = (1.e0 / 3.e0);
    // advuh.F90:44
    bdt = ((beta_rk(ks) * ht) / re);
    // advuh.F90:46
    ht_ab = (ht * ((alph_rk(ks) + beta_rk(ks))));
    // advuh.F90:47
    ht_ga = (ht * gamm_rk(ks));
    // advuh.F90:48
    ht_si = (ht * sigm_rk(ks));
    // advuh.F90:50
    if ((inob == 0)) {
        // advuh.F90:52
        for (k = 1; k <= nk; k += 1) {
            // advuh.F90:53
            {
                const int _n0 = (xmd2.upper(0)) - (xmd2.lower(0)) + 1;
                const int _n1 = (xmd2.upper(1)) - (xmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xmd2((xmd2.lower(0)) + _a0, (xmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:54
            {
                const int _n0 = (xlw2.upper(0)) - (xlw2.lower(0)) + 1;
                const int _n1 = (xlw2.upper(1)) - (xlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xlw2((xlw2.lower(0)) + _a0, (xlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:55
            {
                const int _n0 = (xup2.upper(0)) - (xup2.lower(0)) + 1;
                const int _n1 = (xup2.upper(1)) - (xup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xup2((xup2.lower(0)) + _a0, (xup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:56
            {
                const int _n0 = (xsl2.upper(0)) - (xsl2.lower(0)) + 1;
                const int _n1 = (xsl2.upper(1)) - (xsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsl2((xsl2.lower(0)) + _a0, (xsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:57
            {
                const int _n0 = (xrh2.upper(0)) - (xrh2.lower(0)) + 1;
                const int _n1 = (xrh2.upper(1)) - (xrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrh2((xrh2.lower(0)) + _a0, (xrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:58
            {
                const int _n0 = (xsp2.upper(0)) - (xsp2.lower(0)) + 1;
                const int _n1 = (xsp2.upper(1)) - (xsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsp2((xsp2.lower(0)) + _a0, (xsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:59
            {
                const int _n0 = (xrp2.upper(0)) - (xrp2.lower(0)) + 1;
                const int _n1 = (xrp2.upper(1)) - (xrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrp2((xrp2.lower(0)) + _a0, (xrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:61
            for (j = 1; j <= nj; j += 1) {
                // advuh.F90:62
                for (i = 1; i <= ni; i += 1) {
                    // advuh.F90:63
                    xrh2(i, j) = (((ht_ga * expl(i, j, k)) + (ht_si * expl0(i, j, k))) + (ht_ab * impl(i, j, k)));
                    // advuh.F90:64
                }
                // advuh.F90:65
            }
            // advuh.F90:67
            for (j = 1; j <= nj; j += 1) {
                // advuh.F90:68
                for (i = 1; i <= ni; i += 1) {
                    // advuh.F90:69
                    jac = ((hxil(((2 * i) - 1)) * hetl((2 * j))) * hzel((2 * k)));
                    // advuh.F90:71
                    the = hetl((2 * j));
                    // advuh.F90:72
                    thz = hzel((2 * k));
                    // advuh.F90:74
                    thx = hxil(((2 * i) - 2));
                    // advuh.F90:75
                    k0 = ((the * thz) / thx);
                    // advuh.F90:77
                    thx = hxil((2 * i));
                    // advuh.F90:78
                    k1 = ((the * thz) / thx);
                    // advuh.F90:80
                    lmd = (bdt / jac);
                    // advuh.F90:82
                    xlw2(i, j) = ((-lmd) * k0);
                    // advuh.F90:83
                    xmd2(i, j) = (1.e0 + (lmd * ((k0 + k1))));
                    // advuh.F90:84
                    xup2(i, j) = ((-lmd) * k1);
                    // advuh.F90:85
                }
                // advuh.F90:86
            }
            // advuh.F90:88
            if ((ipd(1) == 0)) {
                // advuh.F90:89
                if ((my_back == MPI_PROC_NULL)) {
                    // advuh.F90:90
                    if ((ibc(1, 2) == 1)) {
                        // advuh.F90:91
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:92
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(1, (1) + _a0) = 1.e0;
                            }
                        }
                        // advuh.F90:93
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:94
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(2, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:95
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xrh2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:96
                    }
                    // advuh.F90:97
                }
                // advuh.F90:99
                if ((my_front == MPI_PROC_NULL)) {
                    // advuh.F90:100
                    if ((ibc(2, 2) == 1)) {
                        // advuh.F90:101
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(ni, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:102
                    }
                    // advuh.F90:103
                }
                // advuh.F90:106
                btdma_fw(ni, nj, xmd2, xlw2, xup2, xrh2, my_back, my_front);
                // advuh.F90:108
                btdma_bw(ni, nj, xmd2, xup2, xrh2, xsl2, my_back, my_front);
                // advuh.F90:109
            }
            // advuh.F90:111
            if ((ipd(1) == 1)) {
                // advuh.F90:113
                if ((ipx == 0)) {
                    // advuh.F90:114
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(1, (1) + _a0) = (-xlw2(1, (1) + _a0));
                        }
                    }
                    // advuh.F90:115
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advuh.F90:116
                } else if ((ipx == (npx - 1))) {
                    // advuh.F90:117
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(ndi, (1) + _a0) = (-xup2(ndi, (1) + _a0));
                        }
                    }
                    // advuh.F90:118
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xup2(ndi, (1) + _a0) = 0.e0;
                        }
                    }
                    // advuh.F90:119
                }
                // advuh.F90:121
                btdma_fw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xlw2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advuh.F90:125
                btdma_bw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), xsl2.section(Range(1, ndi), Range(1, nj)), xsp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advuh.F90:129
                if ((npx >= 2)) {
                    // advuh.F90:131
                    if ((ipx == 0)) {
                        // advuh.F90:132
                        len_msg = nj;
                        // advuh.F90:134
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(1, (1) + _a0);
                            }
                        }
                        // advuh.F90:135
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 2) = xsp2(1, (1) + _a0);
                            }
                        }
                        // advuh.F90:137
                        ierr = f_mpi_send(smi, (len_msg * 2), MPI_DOUBLE, my_back, 1, comm3d);
                        // advuh.F90:138
                    }
                    // advuh.F90:140
                    if ((ipx == (npx - 1))) {
                        // advuh.F90:141
                        len_msg = nj;
                        // advuh.F90:143
                        ierr = f_mpi_recv(rmi, (len_msg * 2), MPI_DOUBLE, my_front, 1, comm3d, stat);
                        // advuh.F90:145
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * rmi((1) + _a0, 1))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * rmi((1) + _a0, 2))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                            }
                        }
                        // advuh.F90:151
                    }
                    // advuh.F90:153
                    ierr = MPI_Barrier(comm3d);
                    // advuh.F90:155
                    if ((ipx == (npx - 1))) {
                        // advuh.F90:156
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(ni, (1) + _a0);
                            }
                        }
                        // advuh.F90:157
                        len_msg = nj;
                        // advuh.F90:159
                        for (i = 0; i <= (npx - 2); i += 1) {
                            // advuh.F90:160
                            idto = ((((i * npy) * npz) + (jpy * npz)) + kpz);
                            // advuh.F90:161
                            itag = (myid + idto);
                            // advuh.F90:163
                            ierr = f_mpi_send(smi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advuh.F90:164
                        }
                        // advuh.F90:166
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmi((1) + _a0, 1) = smi((1) + _a0, 1);
                            }
                        }
                        // advuh.F90:167
                    } else {
                        // advuh.F90:168
                        idfr = ((((((npx - 1)) * npy) * npz) + (jpy * npz)) + kpz);
                        // advuh.F90:169
                        itag = (myid + idfr);
                        // advuh.F90:171
                        len_msg = nj;
                        // advuh.F90:173
                        ierr = f_mpi_recv(rmi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advuh.F90:174
                    }
                    // advuh.F90:176
                    for (i = 1; i <= ndi; i += 1) {
                        // advuh.F90:177
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (rmi((1) + _a0, 1) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advuh.F90:178
                    }
                    // advuh.F90:180
                } else {
                    // advuh.F90:181
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * xsl2(1, (1) + _a0))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * xsp2(1, (1) + _a0))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                        }
                    }
                    // advuh.F90:188
                    for (i = 1; i <= ndi; i += 1) {
                        // advuh.F90:189
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (xsl2(ni, (1) + _a0) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advuh.F90:190
                    }
                    // advuh.F90:191
                }
                // advuh.F90:192
            }
            // advuh.F90:194
            for (j = 1; j <= nj; j += 1) {
                // advuh.F90:195
                for (i = 1; i <= ni; i += 1) {
                    // advuh.F90:196
                    trn(i, j, k) = xsl2(i, j);
                    // advuh.F90:197
                }
                // advuh.F90:198
            }
            // advuh.F90:199
        }
        // advuh.F90:201
        for (i = 1; i <= ni; i += 1) {
            // advuh.F90:202
            {
                const int _n0 = (ymd2.upper(0)) - (ymd2.lower(0)) + 1;
                const int _n1 = (ymd2.upper(1)) - (ymd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ymd2((ymd2.lower(0)) + _a0, (ymd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:203
            {
                const int _n0 = (ylw2.upper(0)) - (ylw2.lower(0)) + 1;
                const int _n1 = (ylw2.upper(1)) - (ylw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ylw2((ylw2.lower(0)) + _a0, (ylw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:204
            {
                const int _n0 = (yup2.upper(0)) - (yup2.lower(0)) + 1;
                const int _n1 = (yup2.upper(1)) - (yup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yup2((yup2.lower(0)) + _a0, (yup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:205
            {
                const int _n0 = (yrh2.upper(0)) - (yrh2.lower(0)) + 1;
                const int _n1 = (yrh2.upper(1)) - (yrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrh2((yrh2.lower(0)) + _a0, (yrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:206
            {
                const int _n0 = (ysl2.upper(0)) - (ysl2.lower(0)) + 1;
                const int _n1 = (ysl2.upper(1)) - (ysl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysl2((ysl2.lower(0)) + _a0, (ysl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:207
            {
                const int _n0 = (yrp2.upper(0)) - (yrp2.lower(0)) + 1;
                const int _n1 = (yrp2.upper(1)) - (yrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrp2((yrp2.lower(0)) + _a0, (yrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:208
            {
                const int _n0 = (ysp2.upper(0)) - (ysp2.lower(0)) + 1;
                const int _n1 = (ysp2.upper(1)) - (ysp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysp2((ysp2.lower(0)) + _a0, (ysp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:210
            for (k = 1; k <= nk; k += 1) {
                // advuh.F90:211
                for (j = 1; j <= nj; j += 1) {
                    // advuh.F90:212
                    jac = ((hxil(((2 * i) - 1)) * hetl((2 * j))) * hzel((2 * k)));
                    // advuh.F90:214
                    thz = hzel((2 * k));
                    // advuh.F90:215
                    thx = hxil(((2 * i) - 1));
                    // advuh.F90:217
                    the = hetl(((2 * j) - 1));
                    // advuh.F90:218
                    k0 = ((thz * thx) / the);
                    // advuh.F90:220
                    the = hetl(((2 * j) + 1));
                    // advuh.F90:221
                    k1 = ((thz * thx) / the);
                    // advuh.F90:223
                    lmd = (bdt / jac);
                    // advuh.F90:225
                    ylw2(j, k) = ((-lmd) * k0);
                    // advuh.F90:226
                    ymd2(j, k) = (1.e0 + (lmd * ((k0 + k1))));
                    // advuh.F90:227
                    yup2(j, k) = ((-lmd) * k1);
                    // advuh.F90:228
                    yrh2(j, k) = trn(i, j, k);
                    // advuh.F90:229
                }
                // advuh.F90:230
            }
            // advuh.F90:232
            if ((ipd(2) == 0)) {
                // advuh.F90:233
                if ((my_west == MPI_PROC_NULL)) {
                    // advuh.F90:234
                    if ((ibc(3, 2) == 1)) {
                        // advuh.F90:235
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(1, (1) + _a0) = (ymd2(1, (1) + _a0) + (ylw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advuh.F90:236
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(1, (1) + _a0) = (yup2(1, (1) + _a0) + (ylw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advuh.F90:237
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:238
                    }
                    // advuh.F90:239
                }
                // advuh.F90:241
                if ((my_east == MPI_PROC_NULL)) {
                    // advuh.F90:242
                    if ((ibc(4, 2) == 1)) {
                        // advuh.F90:243
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(nj, (1) + _a0) = (ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * c1));
                            }
                        }
                        // advuh.F90:244
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(nj, (1) + _a0) = (ylw2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * c2));
                            }
                        }
                        // advuh.F90:245
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(nj, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:246
                    }
                    // advuh.F90:247
                }
                // advuh.F90:250
                btdma_fw(nj, nk, ymd2, ylw2, yup2, yrh2, my_west, my_east);
                // advuh.F90:252
                btdma_bw(nj, nk, ymd2, yup2, yrh2, ysl2, my_west, my_east);
                // advuh.F90:253
            }
            // advuh.F90:255
            if ((ipd(2) == 1)) {
                // advuh.F90:257
                if ((jpy == 0)) {
                    // advuh.F90:258
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(1, (1) + _a0) = (-ylw2(1, (1) + _a0));
                        }
                    }
                    // advuh.F90:259
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ylw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advuh.F90:260
                } else if ((jpy == (npy - 1))) {
                    // advuh.F90:261
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(ndj, (1) + _a0) = (-yup2(ndj, (1) + _a0));
                        }
                    }
                    // advuh.F90:262
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yup2(ndj, (1) + _a0) = 0.e0;
                        }
                    }
                    // advuh.F90:263
                }
                // advuh.F90:265
                btdma_fw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), ylw2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advuh.F90:269
                btdma_bw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), ysl2.section(Range(1, ndj), Range(1, nk)), ysp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advuh.F90:273
                if ((npy >= 2)) {
                    // advuh.F90:275
                    if ((jpy == 0)) {
                        // advuh.F90:276
                        len_msg = nk;
                        // advuh.F90:278
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(1, (1) + _a0);
                            }
                        }
                        // advuh.F90:279
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 2) = ysp2(1, (1) + _a0);
                            }
                        }
                        // advuh.F90:281
                        ierr = f_mpi_send(smj, (len_msg * 2), MPI_DOUBLE, my_west, 1, comm3d);
                        // advuh.F90:282
                    }
                    // advuh.F90:284
                    if ((jpy == (npy - 1))) {
                        // advuh.F90:285
                        len_msg = nk;
                        // advuh.F90:287
                        ierr = f_mpi_recv(rmj, (len_msg * 2), MPI_DOUBLE, my_east, 1, comm3d, stat);
                        // advuh.F90:289
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * rmj((1) + _a0, 1))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * rmj((1) + _a0, 2))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                            }
                        }
                        // advuh.F90:295
                    }
                    // advuh.F90:297
                    ierr = MPI_Barrier(comm3d);
                    // advuh.F90:299
                    if ((jpy == (npy - 1))) {
                        // advuh.F90:300
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(nj, (1) + _a0);
                            }
                        }
                        // advuh.F90:301
                        len_msg = nk;
                        // advuh.F90:303
                        for (j = 0; j <= (npy - 2); j += 1) {
                            // advuh.F90:304
                            idto = ((((ipx * npy) * npz) + (j * npz)) + kpz);
                            // advuh.F90:305
                            itag = (myid + idto);
                            // advuh.F90:307
                            ierr = f_mpi_send(smj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advuh.F90:308
                        }
                        // advuh.F90:310
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmj((1) + _a0, 1) = smj((1) + _a0, 1);
                            }
                        }
                        // advuh.F90:311
                    } else {
                        // advuh.F90:312
                        idfr = ((((ipx * npy) * npz) + (((npy - 1)) * npz)) + kpz);
                        // advuh.F90:313
                        itag = (myid + idfr);
                        // advuh.F90:315
                        len_msg = nk;
                        // advuh.F90:317
                        ierr = f_mpi_recv(rmj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advuh.F90:318
                    }
                    // advuh.F90:320
                    for (j = 1; j <= ndj; j += 1) {
                        // advuh.F90:321
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (rmj((1) + _a0, 1) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advuh.F90:322
                    }
                    // advuh.F90:324
                } else {
                    // advuh.F90:325
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * ysl2(1, (1) + _a0))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * ysp2(1, (1) + _a0))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                        }
                    }
                    // advuh.F90:332
                    for (j = 1; j <= ndj; j += 1) {
                        // advuh.F90:333
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (ysl2(nj, (1) + _a0) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advuh.F90:334
                    }
                    // advuh.F90:335
                }
                // advuh.F90:336
            }
            // advuh.F90:338
            for (k = 1; k <= nk; k += 1) {
                // advuh.F90:339
                for (j = 1; j <= nj; j += 1) {
                    // advuh.F90:340
                    trn(i, j, k) = ysl2(j, k);
                    // advuh.F90:341
                }
                // advuh.F90:342
            }
            // advuh.F90:343
        }
        // advuh.F90:345
        for (j = 1; j <= nj; j += 1) {
            // advuh.F90:346
            {
                const int _n0 = (zmd2.upper(0)) - (zmd2.lower(0)) + 1;
                const int _n1 = (zmd2.upper(1)) - (zmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zmd2((zmd2.lower(0)) + _a0, (zmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:347
            {
                const int _n0 = (zlw2.upper(0)) - (zlw2.lower(0)) + 1;
                const int _n1 = (zlw2.upper(1)) - (zlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zlw2((zlw2.lower(0)) + _a0, (zlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:348
            {
                const int _n0 = (zup2.upper(0)) - (zup2.lower(0)) + 1;
                const int _n1 = (zup2.upper(1)) - (zup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zup2((zup2.lower(0)) + _a0, (zup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:349
            {
                const int _n0 = (zrh2.upper(0)) - (zrh2.lower(0)) + 1;
                const int _n1 = (zrh2.upper(1)) - (zrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrh2((zrh2.lower(0)) + _a0, (zrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:350
            {
                const int _n0 = (zsl2.upper(0)) - (zsl2.lower(0)) + 1;
                const int _n1 = (zsl2.upper(1)) - (zsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsl2((zsl2.lower(0)) + _a0, (zsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:351
            {
                const int _n0 = (zrp2.upper(0)) - (zrp2.lower(0)) + 1;
                const int _n1 = (zrp2.upper(1)) - (zrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrp2((zrp2.lower(0)) + _a0, (zrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:352
            {
                const int _n0 = (zsp2.upper(0)) - (zsp2.lower(0)) + 1;
                const int _n1 = (zsp2.upper(1)) - (zsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsp2((zsp2.lower(0)) + _a0, (zsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:354
            for (i = 1; i <= ni; i += 1) {
                // advuh.F90:355
                for (k = 1; k <= nk; k += 1) {
                    // advuh.F90:356
                    jac = ((hxil(((2 * i) - 1)) * hetl((2 * j))) * hzel((2 * k)));
                    // advuh.F90:358
                    thx = hxil(((2 * i) - 1));
                    // advuh.F90:359
                    the = hetl((2 * j));
                    // advuh.F90:361
                    thz = hzel(((2 * k) - 1));
                    // advuh.F90:362
                    k0 = ((thx * the) / thz);
                    // advuh.F90:364
                    thz = hzel(((2 * k) + 1));
                    // advuh.F90:365
                    k1 = ((thx * the) / thz);
                    // advuh.F90:367
                    lmd = (bdt / jac);
                    // advuh.F90:369
                    zlw2(k, i) = ((-lmd) * k0);
                    // advuh.F90:370
                    zmd2(k, i) = (1.e0 + (lmd * ((k0 + k1))));
                    // advuh.F90:371
                    zup2(k, i) = ((-lmd) * k1);
                    // advuh.F90:372
                    zrh2(k, i) = trn(i, j, k);
                    // advuh.F90:373
                }
                // advuh.F90:374
            }
            // advuh.F90:376
            if ((ipd(3) == 0)) {
                // advuh.F90:377
                if ((my_south == MPI_PROC_NULL)) {
                    // advuh.F90:378
                    if ((ibc(5, 2) == 1)) {
                        // advuh.F90:379
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(1, (1) + _a0) = (zmd2(1, (1) + _a0) + (zlw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advuh.F90:380
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(1, (1) + _a0) = (zup2(1, (1) + _a0) + (zlw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advuh.F90:381
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:382
                    }
                    // advuh.F90:383
                }
                // advuh.F90:385
                if ((my_north == MPI_PROC_NULL)) {
                    // advuh.F90:386
                    if ((ibc(6, 2) == 1)) {
                        // advuh.F90:387
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(nk, (1) + _a0) = (zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * c1));
                            }
                        }
                        // advuh.F90:388
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(nk, (1) + _a0) = (zlw2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * c2));
                            }
                        }
                        // advuh.F90:389
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(nk, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:390
                    }
                    // advuh.F90:391
                }
                // advuh.F90:394
                btdma_fw(nk, ni, zmd2, zlw2, zup2, zrh2, my_south, my_north);
                // advuh.F90:396
                btdma_bw(nk, ni, zmd2, zup2, zrh2, zsl2, my_south, my_north);
                // advuh.F90:397
            }
            // advuh.F90:399
            if ((ipd(3) == 1)) {
                // advuh.F90:401
                if ((kpz == 0)) {
                    // advuh.F90:402
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(1, (1) + _a0) = (-zlw2(1, (1) + _a0));
                        }
                    }
                    // advuh.F90:403
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advuh.F90:404
                } else if ((kpz == (npz - 1))) {
                    // advuh.F90:405
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(ndk, (1) + _a0) = (-zup2(ndk, (1) + _a0));
                        }
                    }
                    // advuh.F90:406
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zup2(ndk, (1) + _a0) = 0.e0;
                        }
                    }
                    // advuh.F90:407
                }
                // advuh.F90:409
                btdma_fw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zlw2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advuh.F90:413
                btdma_bw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), zsl2.section(Range(1, ndk), Range(1, ni)), zsp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advuh.F90:417
                if ((npz >= 2)) {
                    // advuh.F90:419
                    if ((kpz == 0)) {
                        // advuh.F90:420
                        len_msg = ni;
                        // advuh.F90:422
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(1, (1) + _a0);
                            }
                        }
                        // advuh.F90:423
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 2) = zsp2(1, (1) + _a0);
                            }
                        }
                        // advuh.F90:425
                        ierr = f_mpi_send(smk, (len_msg * 2), MPI_DOUBLE, my_south, 1, comm3d);
                        // advuh.F90:426
                    }
                    // advuh.F90:428
                    if ((kpz == (npz - 1))) {
                        // advuh.F90:429
                        len_msg = ni;
                        // advuh.F90:431
                        ierr = f_mpi_recv(rmk, (len_msg * 2), MPI_DOUBLE, my_north, 1, comm3d, stat);
                        // advuh.F90:433
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * rmk((1) + _a0, 1))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * rmk((1) + _a0, 2))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                            }
                        }
                        // advuh.F90:439
                    }
                    // advuh.F90:441
                    ierr = MPI_Barrier(comm3d);
                    // advuh.F90:443
                    if ((kpz == (npz - 1))) {
                        // advuh.F90:444
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(nk, (1) + _a0);
                            }
                        }
                        // advuh.F90:445
                        len_msg = ni;
                        // advuh.F90:447
                        for (k = 0; k <= (npz - 2); k += 1) {
                            // advuh.F90:448
                            idto = ((((ipx * npy) * npz) + (jpy * npz)) + k);
                            // advuh.F90:449
                            itag = (myid + idto);
                            // advuh.F90:451
                            ierr = f_mpi_send(smk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advuh.F90:452
                        }
                        // advuh.F90:454
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmk((1) + _a0, 1) = smk((1) + _a0, 1);
                            }
                        }
                        // advuh.F90:455
                    } else {
                        // advuh.F90:456
                        idfr = ((((ipx * npy) * npz) + (jpy * npz)) + ((npz - 1)));
                        // advuh.F90:457
                        itag = (myid + idfr);
                        // advuh.F90:459
                        len_msg = ni;
                        // advuh.F90:461
                        ierr = f_mpi_recv(rmk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advuh.F90:462
                    }
                    // advuh.F90:464
                    for (k = 1; k <= ndk; k += 1) {
                        // advuh.F90:465
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (rmk((1) + _a0, 1) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advuh.F90:466
                    }
                    // advuh.F90:468
                } else {
                    // advuh.F90:469
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * zsl2(1, (1) + _a0))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * zsp2(1, (1) + _a0))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                        }
                    }
                    // advuh.F90:476
                    for (k = 1; k <= ndk; k += 1) {
                        // advuh.F90:477
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (zsl2(nk, (1) + _a0) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advuh.F90:478
                    }
                    // advuh.F90:479
                }
                // advuh.F90:480
            }
            // advuh.F90:482
            for (i = 1; i <= ni; i += 1) {
                // advuh.F90:483
                for (k = 1; k <= nk; k += 1) {
                    // advuh.F90:484
                    trn(i, j, k) = zsl2(k, i);
                    // advuh.F90:485
                }
                // advuh.F90:486
            }
            // advuh.F90:487
        }
        // advuh.F90:489
    } else if ((inob == 1)) {
        // advuh.F90:491
        for (k = 1; k <= nk; k += 1) {
            // advuh.F90:492
            {
                const int _n0 = (xmd2.upper(0)) - (xmd2.lower(0)) + 1;
                const int _n1 = (xmd2.upper(1)) - (xmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xmd2((xmd2.lower(0)) + _a0, (xmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:493
            {
                const int _n0 = (xlw2.upper(0)) - (xlw2.lower(0)) + 1;
                const int _n1 = (xlw2.upper(1)) - (xlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xlw2((xlw2.lower(0)) + _a0, (xlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:494
            {
                const int _n0 = (xup2.upper(0)) - (xup2.lower(0)) + 1;
                const int _n1 = (xup2.upper(1)) - (xup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xup2((xup2.lower(0)) + _a0, (xup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:495
            {
                const int _n0 = (xsl2.upper(0)) - (xsl2.lower(0)) + 1;
                const int _n1 = (xsl2.upper(1)) - (xsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsl2((xsl2.lower(0)) + _a0, (xsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:496
            {
                const int _n0 = (xrh2.upper(0)) - (xrh2.lower(0)) + 1;
                const int _n1 = (xrh2.upper(1)) - (xrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrh2((xrh2.lower(0)) + _a0, (xrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:497
            {
                const int _n0 = (xsp2.upper(0)) - (xsp2.lower(0)) + 1;
                const int _n1 = (xsp2.upper(1)) - (xsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsp2((xsp2.lower(0)) + _a0, (xsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:498
            {
                const int _n0 = (xrp2.upper(0)) - (xrp2.lower(0)) + 1;
                const int _n1 = (xrp2.upper(1)) - (xrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrp2((xrp2.lower(0)) + _a0, (xrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:500
            for (j = 1; j <= nj; j += 1) {
                // advuh.F90:501
                for (i = 1; i <= ni; i += 1) {
                    // advuh.F90:502
                    xrh2(i, j) = (((ht_ga * expl(i, j, k)) + (ht_si * expl0(i, j, k))) + (ht_ab * impl(i, j, k)));
                    // advuh.F90:503
                    tro = (((ro((i - 1), j, k) + ro(i, j, k))) * 0.5e0);
                    // advuh.F90:504
                    xrh2(i, j) = (xrh2(i, j) / tro);
                    // advuh.F90:505
                }
                // advuh.F90:506
            }
            // advuh.F90:508
            for (j = 1; j <= nj; j += 1) {
                // advuh.F90:509
                for (i = 1; i <= ni; i += 1) {
                    // advuh.F90:510
                    jac = ((hxil(((2 * i) - 1)) * hetl((2 * j))) * hzel((2 * k)));
                    // advuh.F90:512
                    the = hetl((2 * j));
                    // advuh.F90:513
                    thz = hzel((2 * k));
                    // advuh.F90:515
                    thx = hxil(((2 * i) - 2));
                    // advuh.F90:516
                    tmu = mu((i - 1), j, k);
                    // advuh.F90:517
                    k0 = (((the * thz) / thx) * tmu);
                    // advuh.F90:519
                    thx = hxil((2 * i));
                    // advuh.F90:520
                    tmu = mu(i, j, k);
                    // advuh.F90:521
                    k1 = (((the * thz) / thx) * tmu);
                    // advuh.F90:523
                    tro = (((ro((i - 1), j, k) + ro(i, j, k))) * 0.5e0);
                    // advuh.F90:524
                    lmd = (((bdt / tro) * ((4.e0 / 3.e0))) / jac);
                    // advuh.F90:526
                    xlw2(i, j) = ((-lmd) * k0);
                    // advuh.F90:527
                    xmd2(i, j) = (1.e0 + (lmd * ((k0 + k1))));
                    // advuh.F90:528
                    xup2(i, j) = ((-lmd) * k1);
                    // advuh.F90:529
                }
                // advuh.F90:530
            }
            // advuh.F90:532
            if ((ipd(1) == 0)) {
                // advuh.F90:533
                if ((my_back == MPI_PROC_NULL)) {
                    // advuh.F90:534
                    if ((ibc(1, 2) == 1)) {
                        // advuh.F90:535
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:536
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(1, (1) + _a0) = 1.e0;
                            }
                        }
                        // advuh.F90:537
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:538
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(2, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:539
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xrh2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:540
                    }
                    // advuh.F90:541
                }
                // advuh.F90:543
                if ((my_front == MPI_PROC_NULL)) {
                    // advuh.F90:544
                    if ((ibc(2, 2) == 1)) {
                        // advuh.F90:545
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(ni, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:546
                    }
                    // advuh.F90:547
                }
                // advuh.F90:550
                btdma_fw(ni, nj, xmd2, xlw2, xup2, xrh2, my_back, my_front);
                // advuh.F90:552
                btdma_bw(ni, nj, xmd2, xup2, xrh2, xsl2, my_back, my_front);
                // advuh.F90:553
            }
            // advuh.F90:555
            if ((ipd(1) == 1)) {
                // advuh.F90:557
                if ((ipx == 0)) {
                    // advuh.F90:558
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(1, (1) + _a0) = (-xlw2(1, (1) + _a0));
                        }
                    }
                    // advuh.F90:559
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advuh.F90:560
                } else if ((ipx == (npx - 1))) {
                    // advuh.F90:561
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(ndi, (1) + _a0) = (-xup2(ndi, (1) + _a0));
                        }
                    }
                    // advuh.F90:562
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xup2(ndi, (1) + _a0) = 0.e0;
                        }
                    }
                    // advuh.F90:563
                }
                // advuh.F90:565
                btdma_fw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xlw2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advuh.F90:569
                btdma_bw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), xsl2.section(Range(1, ndi), Range(1, nj)), xsp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advuh.F90:573
                if ((npx >= 2)) {
                    // advuh.F90:575
                    if ((ipx == 0)) {
                        // advuh.F90:576
                        len_msg = nj;
                        // advuh.F90:578
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(1, (1) + _a0);
                            }
                        }
                        // advuh.F90:579
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 2) = xsp2(1, (1) + _a0);
                            }
                        }
                        // advuh.F90:581
                        ierr = f_mpi_send(smi, (len_msg * 2), MPI_DOUBLE, my_back, 1, comm3d);
                        // advuh.F90:582
                    }
                    // advuh.F90:584
                    if ((ipx == (npx - 1))) {
                        // advuh.F90:585
                        len_msg = nj;
                        // advuh.F90:587
                        ierr = f_mpi_recv(rmi, (len_msg * 2), MPI_DOUBLE, my_front, 1, comm3d, stat);
                        // advuh.F90:589
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * rmi((1) + _a0, 1))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * rmi((1) + _a0, 2))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                            }
                        }
                        // advuh.F90:595
                    }
                    // advuh.F90:597
                    ierr = MPI_Barrier(comm3d);
                    // advuh.F90:599
                    if ((ipx == (npx - 1))) {
                        // advuh.F90:600
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(ni, (1) + _a0);
                            }
                        }
                        // advuh.F90:601
                        len_msg = nj;
                        // advuh.F90:603
                        for (i = 0; i <= (npx - 2); i += 1) {
                            // advuh.F90:604
                            idto = ((((i * npy) * npz) + (jpy * npz)) + kpz);
                            // advuh.F90:605
                            itag = (myid + idto);
                            // advuh.F90:607
                            ierr = f_mpi_send(smi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advuh.F90:608
                        }
                        // advuh.F90:610
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmi((1) + _a0, 1) = smi((1) + _a0, 1);
                            }
                        }
                        // advuh.F90:611
                    } else {
                        // advuh.F90:612
                        idfr = ((((((npx - 1)) * npy) * npz) + (jpy * npz)) + kpz);
                        // advuh.F90:613
                        itag = (myid + idfr);
                        // advuh.F90:615
                        len_msg = nj;
                        // advuh.F90:617
                        ierr = f_mpi_recv(rmi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advuh.F90:618
                    }
                    // advuh.F90:620
                    for (i = 1; i <= ndi; i += 1) {
                        // advuh.F90:621
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (rmi((1) + _a0, 1) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advuh.F90:622
                    }
                    // advuh.F90:624
                } else {
                    // advuh.F90:625
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * xsl2(1, (1) + _a0))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * xsp2(1, (1) + _a0))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                        }
                    }
                    // advuh.F90:632
                    for (i = 1; i <= ndi; i += 1) {
                        // advuh.F90:633
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (xsl2(ni, (1) + _a0) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advuh.F90:634
                    }
                    // advuh.F90:635
                }
                // advuh.F90:636
            }
            // advuh.F90:638
            for (j = 1; j <= nj; j += 1) {
                // advuh.F90:639
                for (i = 1; i <= ni; i += 1) {
                    // advuh.F90:640
                    trn(i, j, k) = xsl2(i, j);
                    // advuh.F90:641
                }
                // advuh.F90:642
            }
            // advuh.F90:643
        }
        // advuh.F90:645
        for (i = 1; i <= ni; i += 1) {
            // advuh.F90:646
            {
                const int _n0 = (ymd2.upper(0)) - (ymd2.lower(0)) + 1;
                const int _n1 = (ymd2.upper(1)) - (ymd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ymd2((ymd2.lower(0)) + _a0, (ymd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:647
            {
                const int _n0 = (ylw2.upper(0)) - (ylw2.lower(0)) + 1;
                const int _n1 = (ylw2.upper(1)) - (ylw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ylw2((ylw2.lower(0)) + _a0, (ylw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:648
            {
                const int _n0 = (yup2.upper(0)) - (yup2.lower(0)) + 1;
                const int _n1 = (yup2.upper(1)) - (yup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yup2((yup2.lower(0)) + _a0, (yup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:649
            {
                const int _n0 = (yrh2.upper(0)) - (yrh2.lower(0)) + 1;
                const int _n1 = (yrh2.upper(1)) - (yrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrh2((yrh2.lower(0)) + _a0, (yrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:650
            {
                const int _n0 = (ysl2.upper(0)) - (ysl2.lower(0)) + 1;
                const int _n1 = (ysl2.upper(1)) - (ysl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysl2((ysl2.lower(0)) + _a0, (ysl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:651
            {
                const int _n0 = (yrp2.upper(0)) - (yrp2.lower(0)) + 1;
                const int _n1 = (yrp2.upper(1)) - (yrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrp2((yrp2.lower(0)) + _a0, (yrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:652
            {
                const int _n0 = (ysp2.upper(0)) - (ysp2.lower(0)) + 1;
                const int _n1 = (ysp2.upper(1)) - (ysp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysp2((ysp2.lower(0)) + _a0, (ysp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:654
            for (k = 1; k <= nk; k += 1) {
                // advuh.F90:655
                for (j = 1; j <= nj; j += 1) {
                    // advuh.F90:656
                    jac = ((hxil(((2 * i) - 1)) * hetl((2 * j))) * hzel((2 * k)));
                    // advuh.F90:658
                    thz = hzel((2 * k));
                    // advuh.F90:659
                    thx = hxil(((2 * i) - 1));
                    // advuh.F90:661
                    the = hetl(((2 * j) - 1));
                    // advuh.F90:662
                    tmu = (0.25e0 * ((((mu((i - 1), (j - 1), k) + mu((i - 1), j, k)) + mu(i, (j - 1), k)) + mu(i, j, k))));
                    // advuh.F90:663
                    k0 = (((thz * thx) / the) * tmu);
                    // advuh.F90:665
                    the = hetl(((2 * j) + 1));
                    // advuh.F90:666
                    tmu = (0.25e0 * ((((mu((i - 1), j, k) + mu((i - 1), (j + 1), k)) + mu(i, j, k)) + mu(i, (j + 1), k))));
                    // advuh.F90:667
                    k1 = (((thz * thx) / the) * tmu);
                    // advuh.F90:669
                    tro = (((ro((i - 1), j, k) + ro(i, j, k))) * 0.5e0);
                    // advuh.F90:670
                    lmd = ((bdt / tro) / jac);
                    // advuh.F90:672
                    ylw2(j, k) = ((-lmd) * k0);
                    // advuh.F90:673
                    ymd2(j, k) = (1.e0 + (lmd * ((k0 + k1))));
                    // advuh.F90:674
                    yup2(j, k) = ((-lmd) * k1);
                    // advuh.F90:675
                    yrh2(j, k) = trn(i, j, k);
                    // advuh.F90:676
                }
                // advuh.F90:677
            }
            // advuh.F90:679
            if ((ipd(2) == 0)) {
                // advuh.F90:680
                if ((my_west == MPI_PROC_NULL)) {
                    // advuh.F90:681
                    if ((ibc(3, 2) == 1)) {
                        // advuh.F90:682
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(1, (1) + _a0) = (ymd2(1, (1) + _a0) + (ylw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advuh.F90:683
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(1, (1) + _a0) = (yup2(1, (1) + _a0) + (ylw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advuh.F90:684
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:685
                    }
                    // advuh.F90:686
                }
                // advuh.F90:688
                if ((my_east == MPI_PROC_NULL)) {
                    // advuh.F90:689
                    if ((ibc(4, 2) == 1)) {
                        // advuh.F90:690
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(nj, (1) + _a0) = (ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * c1));
                            }
                        }
                        // advuh.F90:691
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(nj, (1) + _a0) = (ylw2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * c2));
                            }
                        }
                        // advuh.F90:692
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(nj, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:693
                    }
                    // advuh.F90:694
                }
                // advuh.F90:697
                btdma_fw(nj, nk, ymd2, ylw2, yup2, yrh2, my_west, my_east);
                // advuh.F90:699
                btdma_bw(nj, nk, ymd2, yup2, yrh2, ysl2, my_west, my_east);
                // advuh.F90:700
            }
            // advuh.F90:702
            if ((ipd(2) == 1)) {
                // advuh.F90:704
                if ((jpy == 0)) {
                    // advuh.F90:705
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(1, (1) + _a0) = (-ylw2(1, (1) + _a0));
                        }
                    }
                    // advuh.F90:706
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ylw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advuh.F90:707
                } else if ((jpy == (npy - 1))) {
                    // advuh.F90:708
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(ndj, (1) + _a0) = (-yup2(ndj, (1) + _a0));
                        }
                    }
                    // advuh.F90:709
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yup2(ndj, (1) + _a0) = 0.e0;
                        }
                    }
                    // advuh.F90:710
                }
                // advuh.F90:712
                btdma_fw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), ylw2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advuh.F90:716
                btdma_bw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), ysl2.section(Range(1, ndj), Range(1, nk)), ysp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advuh.F90:720
                if ((npy >= 2)) {
                    // advuh.F90:722
                    if ((jpy == 0)) {
                        // advuh.F90:723
                        len_msg = nk;
                        // advuh.F90:725
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(1, (1) + _a0);
                            }
                        }
                        // advuh.F90:726
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 2) = ysp2(1, (1) + _a0);
                            }
                        }
                        // advuh.F90:728
                        ierr = f_mpi_send(smj, (len_msg * 2), MPI_DOUBLE, my_west, 1, comm3d);
                        // advuh.F90:729
                    }
                    // advuh.F90:731
                    if ((jpy == (npy - 1))) {
                        // advuh.F90:732
                        len_msg = nk;
                        // advuh.F90:734
                        ierr = f_mpi_recv(rmj, (len_msg * 2), MPI_DOUBLE, my_east, 1, comm3d, stat);
                        // advuh.F90:736
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * rmj((1) + _a0, 1))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * rmj((1) + _a0, 2))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                            }
                        }
                        // advuh.F90:742
                    }
                    // advuh.F90:744
                    ierr = MPI_Barrier(comm3d);
                    // advuh.F90:746
                    if ((jpy == (npy - 1))) {
                        // advuh.F90:747
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(nj, (1) + _a0);
                            }
                        }
                        // advuh.F90:748
                        len_msg = nk;
                        // advuh.F90:750
                        for (j = 0; j <= (npy - 2); j += 1) {
                            // advuh.F90:751
                            idto = ((((ipx * npy) * npz) + (j * npz)) + kpz);
                            // advuh.F90:752
                            itag = (myid + idto);
                            // advuh.F90:754
                            ierr = f_mpi_send(smj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advuh.F90:755
                        }
                        // advuh.F90:757
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmj((1) + _a0, 1) = smj((1) + _a0, 1);
                            }
                        }
                        // advuh.F90:758
                    } else {
                        // advuh.F90:759
                        idfr = ((((ipx * npy) * npz) + (((npy - 1)) * npz)) + kpz);
                        // advuh.F90:760
                        itag = (myid + idfr);
                        // advuh.F90:762
                        len_msg = nk;
                        // advuh.F90:764
                        ierr = f_mpi_recv(rmj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advuh.F90:765
                    }
                    // advuh.F90:767
                    for (j = 1; j <= ndj; j += 1) {
                        // advuh.F90:768
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (rmj((1) + _a0, 1) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advuh.F90:769
                    }
                    // advuh.F90:771
                } else {
                    // advuh.F90:772
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * ysl2(1, (1) + _a0))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * ysp2(1, (1) + _a0))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                        }
                    }
                    // advuh.F90:779
                    for (j = 1; j <= ndj; j += 1) {
                        // advuh.F90:780
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (ysl2(nj, (1) + _a0) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advuh.F90:781
                    }
                    // advuh.F90:782
                }
                // advuh.F90:783
            }
            // advuh.F90:785
            for (k = 1; k <= nk; k += 1) {
                // advuh.F90:786
                for (j = 1; j <= nj; j += 1) {
                    // advuh.F90:787
                    trn(i, j, k) = ysl2(j, k);
                    // advuh.F90:788
                }
                // advuh.F90:789
            }
            // advuh.F90:790
        }
        // advuh.F90:792
        for (j = 1; j <= nj; j += 1) {
            // advuh.F90:793
            {
                const int _n0 = (zmd2.upper(0)) - (zmd2.lower(0)) + 1;
                const int _n1 = (zmd2.upper(1)) - (zmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zmd2((zmd2.lower(0)) + _a0, (zmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:794
            {
                const int _n0 = (zlw2.upper(0)) - (zlw2.lower(0)) + 1;
                const int _n1 = (zlw2.upper(1)) - (zlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zlw2((zlw2.lower(0)) + _a0, (zlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:795
            {
                const int _n0 = (zup2.upper(0)) - (zup2.lower(0)) + 1;
                const int _n1 = (zup2.upper(1)) - (zup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zup2((zup2.lower(0)) + _a0, (zup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:796
            {
                const int _n0 = (zrh2.upper(0)) - (zrh2.lower(0)) + 1;
                const int _n1 = (zrh2.upper(1)) - (zrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrh2((zrh2.lower(0)) + _a0, (zrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:797
            {
                const int _n0 = (zsl2.upper(0)) - (zsl2.lower(0)) + 1;
                const int _n1 = (zsl2.upper(1)) - (zsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsl2((zsl2.lower(0)) + _a0, (zsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:798
            {
                const int _n0 = (zrp2.upper(0)) - (zrp2.lower(0)) + 1;
                const int _n1 = (zrp2.upper(1)) - (zrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrp2((zrp2.lower(0)) + _a0, (zrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:799
            {
                const int _n0 = (zsp2.upper(0)) - (zsp2.lower(0)) + 1;
                const int _n1 = (zsp2.upper(1)) - (zsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsp2((zsp2.lower(0)) + _a0, (zsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advuh.F90:801
            for (i = 1; i <= ni; i += 1) {
                // advuh.F90:802
                for (k = 1; k <= nk; k += 1) {
                    // advuh.F90:803
                    jac = ((hxil(((2 * i) - 1)) * hetl((2 * j))) * hzel((2 * k)));
                    // advuh.F90:805
                    thx = hxil(((2 * i) - 1));
                    // advuh.F90:806
                    the = hetl((2 * j));
                    // advuh.F90:808
                    thz = hzel(((2 * k) - 1));
                    // advuh.F90:809
                    tmu = (0.25e0 * ((((mu((i - 1), j, (k - 1)) + mu((i - 1), j, k)) + mu(i, j, (k - 1))) + mu(i, j, k))));
                    // advuh.F90:810
                    k0 = (((thx * the) / thz) * tmu);
                    // advuh.F90:812
                    thz = hzel(((2 * k) + 1));
                    // advuh.F90:813
                    tmu = (0.25e0 * ((((mu((i - 1), j, k) + mu((i - 1), j, (k + 1))) + mu(i, j, k)) + mu(i, j, (k + 1)))));
                    // advuh.F90:814
                    k1 = (((thx * the) / thz) * tmu);
                    // advuh.F90:816
                    tro = (((ro((i - 1), j, k) + ro(i, j, k))) * 0.5e0);
                    // advuh.F90:817
                    lmd = ((bdt / tro) / jac);
                    // advuh.F90:819
                    zlw2(k, i) = ((-lmd) * k0);
                    // advuh.F90:820
                    zmd2(k, i) = (1.e0 + (lmd * ((k0 + k1))));
                    // advuh.F90:821
                    zup2(k, i) = ((-lmd) * k1);
                    // advuh.F90:822
                    zrh2(k, i) = trn(i, j, k);
                    // advuh.F90:823
                }
                // advuh.F90:824
            }
            // advuh.F90:826
            if ((ipd(3) == 0)) {
                // advuh.F90:827
                if ((my_south == MPI_PROC_NULL)) {
                    // advuh.F90:828
                    if ((ibc(5, 2) == 1)) {
                        // advuh.F90:829
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(1, (1) + _a0) = (zmd2(1, (1) + _a0) + (zlw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advuh.F90:830
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(1, (1) + _a0) = (zup2(1, (1) + _a0) + (zlw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advuh.F90:831
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:832
                    }
                    // advuh.F90:833
                }
                // advuh.F90:835
                if ((my_north == MPI_PROC_NULL)) {
                    // advuh.F90:836
                    if ((ibc(6, 2) == 1)) {
                        // advuh.F90:837
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(nk, (1) + _a0) = (zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * c1));
                            }
                        }
                        // advuh.F90:838
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(nk, (1) + _a0) = (zlw2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * c2));
                            }
                        }
                        // advuh.F90:839
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(nk, (1) + _a0) = 0.e0;
                            }
                        }
                        // advuh.F90:840
                    }
                    // advuh.F90:841
                }
                // advuh.F90:844
                btdma_fw(nk, ni, zmd2, zlw2, zup2, zrh2, my_south, my_north);
                // advuh.F90:846
                btdma_bw(nk, ni, zmd2, zup2, zrh2, zsl2, my_south, my_north);
                // advuh.F90:847
            }
            // advuh.F90:849
            if ((ipd(3) == 1)) {
                // advuh.F90:851
                if ((kpz == 0)) {
                    // advuh.F90:852
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(1, (1) + _a0) = (-zlw2(1, (1) + _a0));
                        }
                    }
                    // advuh.F90:853
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advuh.F90:854
                } else if ((kpz == (npz - 1))) {
                    // advuh.F90:855
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(ndk, (1) + _a0) = (-zup2(ndk, (1) + _a0));
                        }
                    }
                    // advuh.F90:856
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zup2(ndk, (1) + _a0) = 0.e0;
                        }
                    }
                    // advuh.F90:857
                }
                // advuh.F90:859
                btdma_fw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zlw2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advuh.F90:863
                btdma_bw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), zsl2.section(Range(1, ndk), Range(1, ni)), zsp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advuh.F90:867
                if ((npz >= 2)) {
                    // advuh.F90:869
                    if ((kpz == 0)) {
                        // advuh.F90:870
                        len_msg = ni;
                        // advuh.F90:872
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(1, (1) + _a0);
                            }
                        }
                        // advuh.F90:873
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 2) = zsp2(1, (1) + _a0);
                            }
                        }
                        // advuh.F90:875
                        ierr = f_mpi_send(smk, (len_msg * 2), MPI_DOUBLE, my_south, 1, comm3d);
                        // advuh.F90:876
                    }
                    // advuh.F90:878
                    if ((kpz == (npz - 1))) {
                        // advuh.F90:879
                        len_msg = ni;
                        // advuh.F90:881
                        ierr = f_mpi_recv(rmk, (len_msg * 2), MPI_DOUBLE, my_north, 1, comm3d, stat);
                        // advuh.F90:883
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * rmk((1) + _a0, 1))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * rmk((1) + _a0, 2))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                            }
                        }
                        // advuh.F90:889
                    }
                    // advuh.F90:891
                    ierr = MPI_Barrier(comm3d);
                    // advuh.F90:893
                    if ((kpz == (npz - 1))) {
                        // advuh.F90:894
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(nk, (1) + _a0);
                            }
                        }
                        // advuh.F90:895
                        len_msg = ni;
                        // advuh.F90:897
                        for (k = 0; k <= (npz - 2); k += 1) {
                            // advuh.F90:898
                            idto = ((((ipx * npy) * npz) + (jpy * npz)) + k);
                            // advuh.F90:899
                            itag = (myid + idto);
                            // advuh.F90:901
                            ierr = f_mpi_send(smk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advuh.F90:902
                        }
                        // advuh.F90:904
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmk((1) + _a0, 1) = smk((1) + _a0, 1);
                            }
                        }
                        // advuh.F90:905
                    } else {
                        // advuh.F90:906
                        idfr = ((((ipx * npy) * npz) + (jpy * npz)) + ((npz - 1)));
                        // advuh.F90:907
                        itag = (myid + idfr);
                        // advuh.F90:909
                        len_msg = ni;
                        // advuh.F90:911
                        ierr = f_mpi_recv(rmk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advuh.F90:912
                    }
                    // advuh.F90:914
                    for (k = 1; k <= ndk; k += 1) {
                        // advuh.F90:915
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (rmk((1) + _a0, 1) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advuh.F90:916
                    }
                    // advuh.F90:918
                } else {
                    // advuh.F90:919
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * zsl2(1, (1) + _a0))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * zsp2(1, (1) + _a0))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                        }
                    }
                    // advuh.F90:926
                    for (k = 1; k <= ndk; k += 1) {
                        // advuh.F90:927
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (zsl2(nk, (1) + _a0) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advuh.F90:928
                    }
                    // advuh.F90:929
                }
                // advuh.F90:930
            }
            // advuh.F90:932
            for (i = 1; i <= ni; i += 1) {
                // advuh.F90:933
                for (k = 1; k <= nk; k += 1) {
                    // advuh.F90:934
                    trn(i, j, k) = zsl2(k, i);
                    // advuh.F90:935
                }
                // advuh.F90:936
            }
            // advuh.F90:937
        }
        // advuh.F90:938
    }
    // advuh.F90:940
    {
        const int _n0 = (ni) - (1) + 1;
        const int _n1 = (nj) - (1) + 1;
        const int _n2 = (nk) - (1) + 1;
        for (int _a2 = 0; _a2 < _n2; ++_a2) {
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, (1) + _a1, (1) + _a2) = (ux((1) + _a0, (1) + _a1, (1) + _a2) + trn((1) + _a0, (1) + _a1, (1) + _a2));
                }
            }
        }
    }
    // advuh.F90:942
    return ;
}
