// C++17 translation of lmn3d/src/advwh.F90.
#include "lmn3d.hpp"
void advwh(int ni, int nj, int nk, int ndi, int ndj, int ndk, int ks, FArray<double, 3> expl, FArray<double, 3> expl0, FArray<double, 3> impl) {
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
    double ht_ga{};
    double ht_si{};
    double ht_ab{};
    double tro{};
    double tmu{};
    double thx{};
    double the{};
    double thz{};
    double jac{};
    double c1{};
    double c2{};
    FArray<double, 2> zmd2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zlw2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zup2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zrh2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zsl2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zrp2({{{1, ndk}, {1, ni}}});
    FArray<double, 2> zsp2({{{1, ndk}, {1, ni}}});
    FArray<double, 2> xmd2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xlw2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xup2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xrh2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xsl2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xrp2({{{1, ndi}, {1, nj}}});
    FArray<double, 2> xsp2({{{1, ndi}, {1, nj}}});
    FArray<double, 2> ymd2({{{1, nj}, {1, nk}}});
    FArray<double, 2> ylw2({{{1, nj}, {1, nk}}});
    FArray<double, 2> yup2({{{1, nj}, {1, nk}}});
    FArray<double, 2> yrh2({{{1, nj}, {1, nk}}});
    FArray<double, 2> ysl2({{{1, nj}, {1, nk}}});
    FArray<double, 2> yrp2({{{1, ndj}, {1, nk}}});
    FArray<double, 2> ysp2({{{1, ndj}, {1, nk}}});
    FArray<double, 2> rmi({{{1, nj}, {1, 2}}});
    FArray<double, 2> smi({{{1, nj}, {1, 2}}});
    FArray<double, 2> rmj({{{1, nk}, {1, 2}}});
    FArray<double, 2> smj({{{1, nk}, {1, 2}}});
    FArray<double, 2> rmk({{{1, ni}, {1, 2}}});
    FArray<double, 2> smk({{{1, ni}, {1, 2}}});
    FArray<double, 3> trn({{{1, ni}, {1, nj}, {1, nk}}});
    // advwh.F90:43
    c1 = (-2.e0);
    // advwh.F90:44
    c2 = (1.e0 / 3.e0);
    // advwh.F90:46
    bdt = ((beta_rk(ks) * ht) / re);
    // advwh.F90:48
    ht_ab = (ht * ((alph_rk(ks) + beta_rk(ks))));
    // advwh.F90:49
    ht_ga = (ht * gamm_rk(ks));
    // advwh.F90:50
    ht_si = (ht * sigm_rk(ks));
    // advwh.F90:52
    if ((inob == 0)) {
        // advwh.F90:54
        for (j = 1; j <= nj; j += 1) {
            // advwh.F90:55
            {
                const int _n0 = (zmd2.upper(0)) - (zmd2.lower(0)) + 1;
                const int _n1 = (zmd2.upper(1)) - (zmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zmd2((zmd2.lower(0)) + _a0, (zmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:56
            {
                const int _n0 = (zlw2.upper(0)) - (zlw2.lower(0)) + 1;
                const int _n1 = (zlw2.upper(1)) - (zlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zlw2((zlw2.lower(0)) + _a0, (zlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:57
            {
                const int _n0 = (zup2.upper(0)) - (zup2.lower(0)) + 1;
                const int _n1 = (zup2.upper(1)) - (zup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zup2((zup2.lower(0)) + _a0, (zup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:58
            {
                const int _n0 = (zrh2.upper(0)) - (zrh2.lower(0)) + 1;
                const int _n1 = (zrh2.upper(1)) - (zrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrh2((zrh2.lower(0)) + _a0, (zrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:59
            {
                const int _n0 = (zsl2.upper(0)) - (zsl2.lower(0)) + 1;
                const int _n1 = (zsl2.upper(1)) - (zsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsl2((zsl2.lower(0)) + _a0, (zsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:60
            {
                const int _n0 = (zrp2.upper(0)) - (zrp2.lower(0)) + 1;
                const int _n1 = (zrp2.upper(1)) - (zrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrp2((zrp2.lower(0)) + _a0, (zrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:61
            {
                const int _n0 = (zsp2.upper(0)) - (zsp2.lower(0)) + 1;
                const int _n1 = (zsp2.upper(1)) - (zsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsp2((zsp2.lower(0)) + _a0, (zsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:63
            for (i = 1; i <= ni; i += 1) {
                // advwh.F90:64
                for (k = 1; k <= nk; k += 1) {
                    // advwh.F90:65
                    zrh2(k, i) = (((ht_ga * expl(i, j, k)) + (ht_si * expl0(i, j, k))) + (ht_ab * impl(i, j, k)));
                    // advwh.F90:66
                }
                // advwh.F90:67
            }
            // advwh.F90:69
            for (i = 1; i <= ni; i += 1) {
                // advwh.F90:70
                for (k = 1; k <= nk; k += 1) {
                    // advwh.F90:71
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel(((2 * k) - 1)));
                    // advwh.F90:73
                    thx = hxil((2 * i));
                    // advwh.F90:74
                    the = hetl((2 * j));
                    // advwh.F90:76
                    thz = hzel(((2 * k) - 2));
                    // advwh.F90:77
                    k0 = ((thx * the) / thz);
                    // advwh.F90:79
                    thz = hzel((2 * k));
                    // advwh.F90:80
                    k1 = ((thx * the) / thz);
                    // advwh.F90:82
                    lmd = (bdt / jac);
                    // advwh.F90:84
                    zlw2(k, i) = ((-lmd) * k0);
                    // advwh.F90:85
                    zmd2(k, i) = (1.e0 + (lmd * ((k0 + k1))));
                    // advwh.F90:86
                    zup2(k, i) = ((-lmd) * k1);
                    // advwh.F90:87
                }
                // advwh.F90:88
            }
            // advwh.F90:90
            if ((ipd(3) == 0)) {
                // advwh.F90:91
                if ((my_south == MPI_PROC_NULL)) {
                    // advwh.F90:92
                    if ((ibc(5, 4) == 1)) {
                        // advwh.F90:93
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(1, (1) + _a0) = 1.e0;
                            }
                        }
                        // advwh.F90:94
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:95
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:96
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zrh2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:97
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(2, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:98
                    }
                    // advwh.F90:99
                }
                // advwh.F90:101
                if ((my_north == MPI_PROC_NULL)) {
                    // advwh.F90:102
                    if ((ibc(6, 4) == 1)) {
                        // advwh.F90:103
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(nk, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:104
                    }
                    // advwh.F90:105
                }
                // advwh.F90:108
                btdma_fw(nk, ni, zmd2, zlw2, zup2, zrh2, my_south, my_north);
                // advwh.F90:110
                btdma_bw(nk, ni, zmd2, zup2, zrh2, zsl2, my_south, my_north);
                // advwh.F90:111
            }
            // advwh.F90:113
            if ((ipd(3) == 1)) {
                // advwh.F90:115
                if ((kpz == 0)) {
                    // advwh.F90:116
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(1, (1) + _a0) = (-zlw2(1, (1) + _a0));
                        }
                    }
                    // advwh.F90:117
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advwh.F90:118
                } else if ((kpz == (npz - 1))) {
                    // advwh.F90:119
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(ndk, (1) + _a0) = (-zup2(ndk, (1) + _a0));
                        }
                    }
                    // advwh.F90:120
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zup2(ndk, (1) + _a0) = 0.e0;
                        }
                    }
                    // advwh.F90:121
                }
                // advwh.F90:123
                btdma_fw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zlw2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advwh.F90:127
                btdma_bw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), zsl2.section(Range(1, ndk), Range(1, ni)), zsp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advwh.F90:131
                if ((npz >= 2)) {
                    // advwh.F90:133
                    if ((kpz == 0)) {
                        // advwh.F90:134
                        len_msg = ni;
                        // advwh.F90:136
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(1, (1) + _a0);
                            }
                        }
                        // advwh.F90:137
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 2) = zsp2(1, (1) + _a0);
                            }
                        }
                        // advwh.F90:139
                        ierr = f_mpi_send(smk, (len_msg * 2), MPI_DOUBLE, my_south, 1, comm3d);
                        // advwh.F90:140
                    }
                    // advwh.F90:142
                    if ((kpz == (npz - 1))) {
                        // advwh.F90:143
                        len_msg = ni;
                        // advwh.F90:145
                        ierr = f_mpi_recv(rmk, (len_msg * 2), MPI_DOUBLE, my_north, 1, comm3d, stat);
                        // advwh.F90:147
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * rmk((1) + _a0, 1))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * rmk((1) + _a0, 2))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                            }
                        }
                        // advwh.F90:153
                    }
                    // advwh.F90:155
                    ierr = MPI_Barrier(comm3d);
                    // advwh.F90:157
                    if ((kpz == (npz - 1))) {
                        // advwh.F90:158
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(nk, (1) + _a0);
                            }
                        }
                        // advwh.F90:159
                        len_msg = ni;
                        // advwh.F90:161
                        for (k = 0; k <= (npz - 2); k += 1) {
                            // advwh.F90:162
                            idto = ((((ipx * npy) * npz) + (jpy * npz)) + k);
                            // advwh.F90:163
                            itag = (myid + idto);
                            // advwh.F90:165
                            ierr = f_mpi_send(smk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advwh.F90:166
                        }
                        // advwh.F90:168
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmk((1) + _a0, 1) = smk((1) + _a0, 1);
                            }
                        }
                        // advwh.F90:169
                    } else {
                        // advwh.F90:170
                        idfr = ((((ipx * npy) * npz) + (jpy * npz)) + ((npz - 1)));
                        // advwh.F90:171
                        itag = (myid + idfr);
                        // advwh.F90:173
                        len_msg = ni;
                        // advwh.F90:175
                        ierr = f_mpi_recv(rmk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advwh.F90:176
                    }
                    // advwh.F90:178
                    for (k = 1; k <= ndk; k += 1) {
                        // advwh.F90:179
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (rmk((1) + _a0, 1) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advwh.F90:180
                    }
                    // advwh.F90:182
                } else {
                    // advwh.F90:183
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * zsl2(1, (1) + _a0))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * zsp2(1, (1) + _a0))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                        }
                    }
                    // advwh.F90:190
                    for (k = 1; k <= ndk; k += 1) {
                        // advwh.F90:191
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (zsl2(nk, (1) + _a0) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advwh.F90:192
                    }
                    // advwh.F90:193
                }
                // advwh.F90:194
            }
            // advwh.F90:196
            for (i = 1; i <= ni; i += 1) {
                // advwh.F90:197
                for (k = 1; k <= nk; k += 1) {
                    // advwh.F90:198
                    trn(i, j, k) = zsl2(k, i);
                    // advwh.F90:199
                }
                // advwh.F90:200
            }
            // advwh.F90:201
        }
        // advwh.F90:203
        for (k = 1; k <= nk; k += 1) {
            // advwh.F90:204
            {
                const int _n0 = (xmd2.upper(0)) - (xmd2.lower(0)) + 1;
                const int _n1 = (xmd2.upper(1)) - (xmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xmd2((xmd2.lower(0)) + _a0, (xmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:205
            {
                const int _n0 = (xlw2.upper(0)) - (xlw2.lower(0)) + 1;
                const int _n1 = (xlw2.upper(1)) - (xlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xlw2((xlw2.lower(0)) + _a0, (xlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:206
            {
                const int _n0 = (xup2.upper(0)) - (xup2.lower(0)) + 1;
                const int _n1 = (xup2.upper(1)) - (xup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xup2((xup2.lower(0)) + _a0, (xup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:207
            {
                const int _n0 = (xrh2.upper(0)) - (xrh2.lower(0)) + 1;
                const int _n1 = (xrh2.upper(1)) - (xrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrh2((xrh2.lower(0)) + _a0, (xrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:208
            {
                const int _n0 = (xsl2.upper(0)) - (xsl2.lower(0)) + 1;
                const int _n1 = (xsl2.upper(1)) - (xsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsl2((xsl2.lower(0)) + _a0, (xsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:209
            {
                const int _n0 = (xrp2.upper(0)) - (xrp2.lower(0)) + 1;
                const int _n1 = (xrp2.upper(1)) - (xrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrp2((xrp2.lower(0)) + _a0, (xrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:210
            {
                const int _n0 = (xsp2.upper(0)) - (xsp2.lower(0)) + 1;
                const int _n1 = (xsp2.upper(1)) - (xsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsp2((xsp2.lower(0)) + _a0, (xsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:212
            for (j = 1; j <= nj; j += 1) {
                // advwh.F90:213
                for (i = 1; i <= ni; i += 1) {
                    // advwh.F90:214
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel(((2 * k) - 1)));
                    // advwh.F90:216
                    the = hetl((2 * j));
                    // advwh.F90:217
                    thz = hzel(((2 * k) - 1));
                    // advwh.F90:219
                    thx = hxil(((2 * i) - 1));
                    // advwh.F90:220
                    k0 = ((the * thz) / thx);
                    // advwh.F90:222
                    thx = hxil(((2 * i) + 1));
                    // advwh.F90:223
                    k1 = ((the * thz) / thx);
                    // advwh.F90:225
                    lmd = (bdt / jac);
                    // advwh.F90:227
                    xlw2(i, j) = ((-lmd) * k0);
                    // advwh.F90:228
                    xmd2(i, j) = (1.e0 + (lmd * ((k0 + k1))));
                    // advwh.F90:229
                    xup2(i, j) = ((-lmd) * k1);
                    // advwh.F90:230
                    xrh2(i, j) = trn(i, j, k);
                    // advwh.F90:231
                }
                // advwh.F90:232
            }
            // advwh.F90:234
            if ((ipd(1) == 0)) {
                // advwh.F90:235
                if ((my_back == MPI_PROC_NULL)) {
                    // advwh.F90:236
                    if ((ibc(1, 4) == 1)) {
                        // advwh.F90:237
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(1, (1) + _a0) = (xmd2(1, (1) + _a0) + (xlw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advwh.F90:238
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(1, (1) + _a0) = (xup2(1, (1) + _a0) + (xlw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advwh.F90:239
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:240
                    }
                    // advwh.F90:241
                }
                // advwh.F90:243
                if ((my_front == MPI_PROC_NULL)) {
                    // advwh.F90:244
                    if ((ibc(2, 4) == 1)) {
                        // advwh.F90:245
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(ni, (1) + _a0) = (xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * c1));
                            }
                        }
                        // advwh.F90:246
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(ni, (1) + _a0) = (xlw2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * c2));
                            }
                        }
                        // advwh.F90:247
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(ni, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:248
                    }
                    // advwh.F90:249
                }
                // advwh.F90:252
                btdma_fw(ni, nj, xmd2, xlw2, xup2, xrh2, my_back, my_front);
                // advwh.F90:254
                btdma_bw(ni, nj, xmd2, xup2, xrh2, xsl2, my_back, my_front);
                // advwh.F90:255
            }
            // advwh.F90:257
            if ((ipd(1) == 1)) {
                // advwh.F90:259
                if ((ipx == 0)) {
                    // advwh.F90:260
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(1, (1) + _a0) = (-xlw2(1, (1) + _a0));
                        }
                    }
                    // advwh.F90:261
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advwh.F90:262
                } else if ((ipx == (npx - 1))) {
                    // advwh.F90:263
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(ndi, (1) + _a0) = (-xup2(ndi, (1) + _a0));
                        }
                    }
                    // advwh.F90:264
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xup2(ndi, (1) + _a0) = 0.e0;
                        }
                    }
                    // advwh.F90:265
                }
                // advwh.F90:267
                btdma_fw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xlw2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advwh.F90:271
                btdma_bw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), xsl2.section(Range(1, ndi), Range(1, nj)), xsp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advwh.F90:275
                if ((npx >= 2)) {
                    // advwh.F90:277
                    if ((ipx == 0)) {
                        // advwh.F90:278
                        len_msg = nj;
                        // advwh.F90:280
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(1, (1) + _a0);
                            }
                        }
                        // advwh.F90:281
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 2) = xsp2(1, (1) + _a0);
                            }
                        }
                        // advwh.F90:283
                        ierr = f_mpi_send(smi, (len_msg * 2), MPI_DOUBLE, my_back, 1, comm3d);
                        // advwh.F90:284
                    }
                    // advwh.F90:286
                    if ((ipx == (npx - 1))) {
                        // advwh.F90:287
                        len_msg = nj;
                        // advwh.F90:289
                        ierr = f_mpi_recv(rmi, (len_msg * 2), MPI_DOUBLE, my_front, 1, comm3d, stat);
                        // advwh.F90:291
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * rmi((1) + _a0, 1))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * rmi((1) + _a0, 2))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                            }
                        }
                        // advwh.F90:297
                    }
                    // advwh.F90:299
                    ierr = MPI_Barrier(comm3d);
                    // advwh.F90:301
                    if ((ipx == (npx - 1))) {
                        // advwh.F90:302
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(ni, (1) + _a0);
                            }
                        }
                        // advwh.F90:303
                        len_msg = nj;
                        // advwh.F90:305
                        for (i = 0; i <= (npx - 2); i += 1) {
                            // advwh.F90:306
                            idto = ((((i * npy) * npz) + (jpy * npz)) + kpz);
                            // advwh.F90:307
                            itag = (myid + idto);
                            // advwh.F90:309
                            ierr = f_mpi_send(smi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advwh.F90:310
                        }
                        // advwh.F90:312
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmi((1) + _a0, 1) = smi((1) + _a0, 1);
                            }
                        }
                        // advwh.F90:313
                    } else {
                        // advwh.F90:314
                        idfr = ((((((npx - 1)) * npy) * npz) + (jpy * npz)) + kpz);
                        // advwh.F90:315
                        itag = (myid + idfr);
                        // advwh.F90:317
                        len_msg = nj;
                        // advwh.F90:319
                        ierr = f_mpi_recv(rmi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advwh.F90:320
                    }
                    // advwh.F90:322
                    for (i = 1; i <= ndi; i += 1) {
                        // advwh.F90:323
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (rmi((1) + _a0, 1) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advwh.F90:324
                    }
                    // advwh.F90:326
                } else {
                    // advwh.F90:327
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * xsl2(1, (1) + _a0))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * xsp2(1, (1) + _a0))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                        }
                    }
                    // advwh.F90:334
                    for (i = 1; i <= ndi; i += 1) {
                        // advwh.F90:335
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (xsl2(ni, (1) + _a0) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advwh.F90:336
                    }
                    // advwh.F90:337
                }
                // advwh.F90:338
            }
            // advwh.F90:340
            for (j = 1; j <= nj; j += 1) {
                // advwh.F90:341
                for (i = 1; i <= ni; i += 1) {
                    // advwh.F90:342
                    trn(i, j, k) = xsl2(i, j);
                    // advwh.F90:343
                }
                // advwh.F90:344
            }
            // advwh.F90:345
        }
        // advwh.F90:347
        for (i = 1; i <= ni; i += 1) {
            // advwh.F90:348
            {
                const int _n0 = (ymd2.upper(0)) - (ymd2.lower(0)) + 1;
                const int _n1 = (ymd2.upper(1)) - (ymd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ymd2((ymd2.lower(0)) + _a0, (ymd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:349
            {
                const int _n0 = (ylw2.upper(0)) - (ylw2.lower(0)) + 1;
                const int _n1 = (ylw2.upper(1)) - (ylw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ylw2((ylw2.lower(0)) + _a0, (ylw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:350
            {
                const int _n0 = (yup2.upper(0)) - (yup2.lower(0)) + 1;
                const int _n1 = (yup2.upper(1)) - (yup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yup2((yup2.lower(0)) + _a0, (yup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:351
            {
                const int _n0 = (yrh2.upper(0)) - (yrh2.lower(0)) + 1;
                const int _n1 = (yrh2.upper(1)) - (yrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrh2((yrh2.lower(0)) + _a0, (yrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:352
            {
                const int _n0 = (ysl2.upper(0)) - (ysl2.lower(0)) + 1;
                const int _n1 = (ysl2.upper(1)) - (ysl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysl2((ysl2.lower(0)) + _a0, (ysl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:353
            {
                const int _n0 = (yrp2.upper(0)) - (yrp2.lower(0)) + 1;
                const int _n1 = (yrp2.upper(1)) - (yrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrp2((yrp2.lower(0)) + _a0, (yrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:354
            {
                const int _n0 = (ysp2.upper(0)) - (ysp2.lower(0)) + 1;
                const int _n1 = (ysp2.upper(1)) - (ysp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysp2((ysp2.lower(0)) + _a0, (ysp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:356
            for (k = 1; k <= nk; k += 1) {
                // advwh.F90:357
                for (j = 1; j <= nj; j += 1) {
                    // advwh.F90:358
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel(((2 * k) - 1)));
                    // advwh.F90:360
                    thz = hzel(((2 * k) - 1));
                    // advwh.F90:361
                    thx = hxil((2 * i));
                    // advwh.F90:363
                    the = hetl(((2 * j) - 1));
                    // advwh.F90:364
                    k0 = ((thz * thx) / the);
                    // advwh.F90:366
                    the = hetl(((2 * j) + 1));
                    // advwh.F90:367
                    k1 = ((thz * thx) / the);
                    // advwh.F90:369
                    lmd = (bdt / jac);
                    // advwh.F90:371
                    ylw2(j, k) = ((-lmd) * k0);
                    // advwh.F90:372
                    ymd2(j, k) = (1.e0 + (lmd * ((k0 + k1))));
                    // advwh.F90:373
                    yup2(j, k) = ((-lmd) * k1);
                    // advwh.F90:374
                    yrh2(j, k) = trn(i, j, k);
                    // advwh.F90:375
                }
                // advwh.F90:376
            }
            // advwh.F90:378
            if ((ipd(2) == 0)) {
                // advwh.F90:379
                if ((my_west == MPI_PROC_NULL)) {
                    // advwh.F90:380
                    if ((ibc(3, 4) == 1)) {
                        // advwh.F90:381
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(1, (1) + _a0) = (ymd2(1, (1) + _a0) + (ylw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advwh.F90:382
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(1, (1) + _a0) = (yup2(1, (1) + _a0) + (ylw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advwh.F90:383
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:384
                    }
                    // advwh.F90:385
                }
                // advwh.F90:387
                if ((my_east == MPI_PROC_NULL)) {
                    // advwh.F90:388
                    if ((ibc(4, 4) == 1)) {
                        // advwh.F90:389
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(nj, (1) + _a0) = (ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * c1));
                            }
                        }
                        // advwh.F90:390
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(nj, (1) + _a0) = (ylw2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * c2));
                            }
                        }
                        // advwh.F90:391
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(nj, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:392
                    }
                    // advwh.F90:393
                }
                // advwh.F90:396
                btdma_fw(nj, nk, ymd2, ylw2, yup2, yrh2, my_west, my_east);
                // advwh.F90:398
                btdma_bw(nj, nk, ymd2, yup2, yrh2, ysl2, my_west, my_east);
                // advwh.F90:399
            }
            // advwh.F90:401
            if ((ipd(2) == 1)) {
                // advwh.F90:403
                if ((jpy == 0)) {
                    // advwh.F90:404
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(1, (1) + _a0) = (-ylw2(1, (1) + _a0));
                        }
                    }
                    // advwh.F90:405
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ylw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advwh.F90:406
                } else if ((jpy == (npy - 1))) {
                    // advwh.F90:407
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(ndj, (1) + _a0) = (-yup2(ndj, (1) + _a0));
                        }
                    }
                    // advwh.F90:408
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yup2(ndj, (1) + _a0) = 0.e0;
                        }
                    }
                    // advwh.F90:409
                }
                // advwh.F90:411
                btdma_fw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), ylw2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advwh.F90:415
                btdma_bw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), ysl2.section(Range(1, ndj), Range(1, nk)), ysp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advwh.F90:419
                if ((npy >= 2)) {
                    // advwh.F90:421
                    if ((jpy == 0)) {
                        // advwh.F90:422
                        len_msg = nk;
                        // advwh.F90:424
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(1, (1) + _a0);
                            }
                        }
                        // advwh.F90:425
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 2) = ysp2(1, (1) + _a0);
                            }
                        }
                        // advwh.F90:427
                        ierr = f_mpi_send(smj, (len_msg * 2), MPI_DOUBLE, my_west, 1, comm3d);
                        // advwh.F90:428
                    }
                    // advwh.F90:430
                    if ((jpy == (npy - 1))) {
                        // advwh.F90:431
                        len_msg = nk;
                        // advwh.F90:433
                        ierr = f_mpi_recv(rmj, (len_msg * 2), MPI_DOUBLE, my_east, 1, comm3d, stat);
                        // advwh.F90:435
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * rmj((1) + _a0, 1))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * rmj((1) + _a0, 2))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                            }
                        }
                        // advwh.F90:441
                    }
                    // advwh.F90:443
                    ierr = MPI_Barrier(comm3d);
                    // advwh.F90:445
                    if ((jpy == (npy - 1))) {
                        // advwh.F90:446
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(nj, (1) + _a0);
                            }
                        }
                        // advwh.F90:447
                        len_msg = nk;
                        // advwh.F90:449
                        for (j = 0; j <= (npy - 2); j += 1) {
                            // advwh.F90:450
                            idto = ((((ipx * npy) * npz) + (j * npz)) + kpz);
                            // advwh.F90:451
                            itag = (myid + idto);
                            // advwh.F90:453
                            ierr = f_mpi_send(smj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advwh.F90:454
                        }
                        // advwh.F90:456
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmj((1) + _a0, 1) = smj((1) + _a0, 1);
                            }
                        }
                        // advwh.F90:457
                    } else {
                        // advwh.F90:458
                        idfr = ((((ipx * npy) * npz) + (((npy - 1)) * npz)) + kpz);
                        // advwh.F90:459
                        itag = (myid + idfr);
                        // advwh.F90:461
                        len_msg = nk;
                        // advwh.F90:463
                        ierr = f_mpi_recv(rmj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advwh.F90:464
                    }
                    // advwh.F90:466
                    for (j = 1; j <= ndj; j += 1) {
                        // advwh.F90:467
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (rmj((1) + _a0, 1) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advwh.F90:468
                    }
                    // advwh.F90:470
                } else {
                    // advwh.F90:471
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * ysl2(1, (1) + _a0))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * ysp2(1, (1) + _a0))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                        }
                    }
                    // advwh.F90:478
                    for (j = 1; j <= ndj; j += 1) {
                        // advwh.F90:479
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (ysl2(nj, (1) + _a0) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advwh.F90:480
                    }
                    // advwh.F90:481
                }
                // advwh.F90:482
            }
            // advwh.F90:484
            for (k = 1; k <= nk; k += 1) {
                // advwh.F90:485
                for (j = 1; j <= nj; j += 1) {
                    // advwh.F90:486
                    trn(i, j, k) = ysl2(j, k);
                    // advwh.F90:487
                }
                // advwh.F90:488
            }
            // advwh.F90:489
        }
        // advwh.F90:491
    } else if ((inob == 1)) {
        // advwh.F90:493
        for (j = 1; j <= nj; j += 1) {
            // advwh.F90:494
            {
                const int _n0 = (zmd2.upper(0)) - (zmd2.lower(0)) + 1;
                const int _n1 = (zmd2.upper(1)) - (zmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zmd2((zmd2.lower(0)) + _a0, (zmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:495
            {
                const int _n0 = (zlw2.upper(0)) - (zlw2.lower(0)) + 1;
                const int _n1 = (zlw2.upper(1)) - (zlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zlw2((zlw2.lower(0)) + _a0, (zlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:496
            {
                const int _n0 = (zup2.upper(0)) - (zup2.lower(0)) + 1;
                const int _n1 = (zup2.upper(1)) - (zup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zup2((zup2.lower(0)) + _a0, (zup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:497
            {
                const int _n0 = (zrh2.upper(0)) - (zrh2.lower(0)) + 1;
                const int _n1 = (zrh2.upper(1)) - (zrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrh2((zrh2.lower(0)) + _a0, (zrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:498
            {
                const int _n0 = (zsl2.upper(0)) - (zsl2.lower(0)) + 1;
                const int _n1 = (zsl2.upper(1)) - (zsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsl2((zsl2.lower(0)) + _a0, (zsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:499
            {
                const int _n0 = (zrp2.upper(0)) - (zrp2.lower(0)) + 1;
                const int _n1 = (zrp2.upper(1)) - (zrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrp2((zrp2.lower(0)) + _a0, (zrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:500
            {
                const int _n0 = (zsp2.upper(0)) - (zsp2.lower(0)) + 1;
                const int _n1 = (zsp2.upper(1)) - (zsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsp2((zsp2.lower(0)) + _a0, (zsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:502
            for (i = 1; i <= ni; i += 1) {
                // advwh.F90:503
                for (k = 1; k <= nk; k += 1) {
                    // advwh.F90:504
                    zrh2(k, i) = (((ht_ga * expl(i, j, k)) + (ht_si * expl0(i, j, k))) + (ht_ab * impl(i, j, k)));
                    // advwh.F90:505
                    tro = (((ro(i, j, (k - 1)) + ro(i, j, k))) * 0.5e0);
                    // advwh.F90:506
                    zrh2(k, i) = (zrh2(k, i) / tro);
                    // advwh.F90:507
                }
                // advwh.F90:508
            }
            // advwh.F90:510
            for (i = 1; i <= ni; i += 1) {
                // advwh.F90:511
                for (k = 1; k <= nk; k += 1) {
                    // advwh.F90:512
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel(((2 * k) - 1)));
                    // advwh.F90:514
                    thx = hxil((2 * i));
                    // advwh.F90:515
                    the = hetl((2 * j));
                    // advwh.F90:517
                    thz = hzel(((2 * k) - 2));
                    // advwh.F90:518
                    tmu = mu(i, j, (k - 1));
                    // advwh.F90:519
                    k0 = (((thx * the) / thz) * tmu);
                    // advwh.F90:521
                    thz = hzel((2 * k));
                    // advwh.F90:522
                    tmu = mu(i, j, k);
                    // advwh.F90:523
                    k1 = (((thx * the) / thz) * tmu);
                    // advwh.F90:525
                    tro = (((ro(i, j, (k - 1)) + ro(i, j, k))) * 0.5e0);
                    // advwh.F90:526
                    lmd = (((bdt / tro) * ((4.e0 / 3.e0))) / jac);
                    // advwh.F90:528
                    zlw2(k, i) = ((-lmd) * k0);
                    // advwh.F90:529
                    zmd2(k, i) = (1.e0 + (lmd * ((k0 + k1))));
                    // advwh.F90:530
                    zup2(k, i) = ((-lmd) * k1);
                    // advwh.F90:531
                }
                // advwh.F90:532
            }
            // advwh.F90:534
            if ((ipd(3) == 0)) {
                // advwh.F90:535
                if ((my_south == MPI_PROC_NULL)) {
                    // advwh.F90:536
                    if ((ibc(5, 4) == 1)) {
                        // advwh.F90:537
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(1, (1) + _a0) = 1.e0;
                            }
                        }
                        // advwh.F90:538
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:539
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:540
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zrh2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:541
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(2, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:542
                    }
                    // advwh.F90:543
                }
                // advwh.F90:545
                if ((my_north == MPI_PROC_NULL)) {
                    // advwh.F90:546
                    if ((ibc(6, 4) == 1)) {
                        // advwh.F90:547
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(nk, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:548
                    }
                    // advwh.F90:549
                }
                // advwh.F90:552
                btdma_fw(nk, ni, zmd2, zlw2, zup2, zrh2, my_south, my_north);
                // advwh.F90:554
                btdma_bw(nk, ni, zmd2, zup2, zrh2, zsl2, my_south, my_north);
                // advwh.F90:555
            }
            // advwh.F90:557
            if ((ipd(3) == 1)) {
                // advwh.F90:559
                if ((kpz == 0)) {
                    // advwh.F90:560
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(1, (1) + _a0) = (-zlw2(1, (1) + _a0));
                        }
                    }
                    // advwh.F90:561
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advwh.F90:562
                } else if ((kpz == (npz - 1))) {
                    // advwh.F90:563
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(ndk, (1) + _a0) = (-zup2(ndk, (1) + _a0));
                        }
                    }
                    // advwh.F90:564
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zup2(ndk, (1) + _a0) = 0.e0;
                        }
                    }
                    // advwh.F90:565
                }
                // advwh.F90:567
                btdma_fw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zlw2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advwh.F90:571
                btdma_bw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), zsl2.section(Range(1, ndk), Range(1, ni)), zsp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advwh.F90:575
                if ((npz >= 2)) {
                    // advwh.F90:577
                    if ((kpz == 0)) {
                        // advwh.F90:578
                        len_msg = ni;
                        // advwh.F90:580
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(1, (1) + _a0);
                            }
                        }
                        // advwh.F90:581
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 2) = zsp2(1, (1) + _a0);
                            }
                        }
                        // advwh.F90:583
                        ierr = f_mpi_send(smk, (len_msg * 2), MPI_DOUBLE, my_south, 1, comm3d);
                        // advwh.F90:584
                    }
                    // advwh.F90:586
                    if ((kpz == (npz - 1))) {
                        // advwh.F90:587
                        len_msg = ni;
                        // advwh.F90:589
                        ierr = f_mpi_recv(rmk, (len_msg * 2), MPI_DOUBLE, my_north, 1, comm3d, stat);
                        // advwh.F90:591
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * rmk((1) + _a0, 1))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * rmk((1) + _a0, 2))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                            }
                        }
                        // advwh.F90:597
                    }
                    // advwh.F90:599
                    ierr = MPI_Barrier(comm3d);
                    // advwh.F90:601
                    if ((kpz == (npz - 1))) {
                        // advwh.F90:602
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(nk, (1) + _a0);
                            }
                        }
                        // advwh.F90:603
                        len_msg = ni;
                        // advwh.F90:605
                        for (k = 0; k <= (npz - 2); k += 1) {
                            // advwh.F90:606
                            idto = ((((ipx * npy) * npz) + (jpy * npz)) + k);
                            // advwh.F90:607
                            itag = (myid + idto);
                            // advwh.F90:609
                            ierr = f_mpi_send(smk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advwh.F90:610
                        }
                        // advwh.F90:612
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmk((1) + _a0, 1) = smk((1) + _a0, 1);
                            }
                        }
                        // advwh.F90:613
                    } else {
                        // advwh.F90:614
                        idfr = ((((ipx * npy) * npz) + (jpy * npz)) + ((npz - 1)));
                        // advwh.F90:615
                        itag = (myid + idfr);
                        // advwh.F90:617
                        len_msg = ni;
                        // advwh.F90:619
                        ierr = f_mpi_recv(rmk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advwh.F90:620
                    }
                    // advwh.F90:622
                    for (k = 1; k <= ndk; k += 1) {
                        // advwh.F90:623
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (rmk((1) + _a0, 1) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advwh.F90:624
                    }
                    // advwh.F90:626
                } else {
                    // advwh.F90:627
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * zsl2(1, (1) + _a0))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * zsp2(1, (1) + _a0))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                        }
                    }
                    // advwh.F90:634
                    for (k = 1; k <= ndk; k += 1) {
                        // advwh.F90:635
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (zsl2(nk, (1) + _a0) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advwh.F90:636
                    }
                    // advwh.F90:637
                }
                // advwh.F90:638
            }
            // advwh.F90:640
            for (i = 1; i <= ni; i += 1) {
                // advwh.F90:641
                for (k = 1; k <= nk; k += 1) {
                    // advwh.F90:642
                    trn(i, j, k) = zsl2(k, i);
                    // advwh.F90:643
                }
                // advwh.F90:644
            }
            // advwh.F90:645
        }
        // advwh.F90:647
        for (k = 1; k <= nk; k += 1) {
            // advwh.F90:648
            {
                const int _n0 = (xmd2.upper(0)) - (xmd2.lower(0)) + 1;
                const int _n1 = (xmd2.upper(1)) - (xmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xmd2((xmd2.lower(0)) + _a0, (xmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:649
            {
                const int _n0 = (xlw2.upper(0)) - (xlw2.lower(0)) + 1;
                const int _n1 = (xlw2.upper(1)) - (xlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xlw2((xlw2.lower(0)) + _a0, (xlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:650
            {
                const int _n0 = (xup2.upper(0)) - (xup2.lower(0)) + 1;
                const int _n1 = (xup2.upper(1)) - (xup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xup2((xup2.lower(0)) + _a0, (xup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:651
            {
                const int _n0 = (xrh2.upper(0)) - (xrh2.lower(0)) + 1;
                const int _n1 = (xrh2.upper(1)) - (xrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrh2((xrh2.lower(0)) + _a0, (xrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:652
            {
                const int _n0 = (xsl2.upper(0)) - (xsl2.lower(0)) + 1;
                const int _n1 = (xsl2.upper(1)) - (xsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsl2((xsl2.lower(0)) + _a0, (xsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:653
            {
                const int _n0 = (xrp2.upper(0)) - (xrp2.lower(0)) + 1;
                const int _n1 = (xrp2.upper(1)) - (xrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrp2((xrp2.lower(0)) + _a0, (xrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:654
            {
                const int _n0 = (xsp2.upper(0)) - (xsp2.lower(0)) + 1;
                const int _n1 = (xsp2.upper(1)) - (xsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsp2((xsp2.lower(0)) + _a0, (xsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:656
            for (j = 1; j <= nj; j += 1) {
                // advwh.F90:657
                for (i = 1; i <= ni; i += 1) {
                    // advwh.F90:658
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel(((2 * k) - 1)));
                    // advwh.F90:660
                    the = hetl((2 * j));
                    // advwh.F90:661
                    thz = hzel(((2 * k) - 1));
                    // advwh.F90:663
                    thx = hxil(((2 * i) - 1));
                    // advwh.F90:664
                    tmu = (0.25e0 * ((((mu((i - 1), j, (k - 1)) + mu((i - 1), j, k)) + mu(i, j, (k - 1))) + mu(i, j, k))));
                    // advwh.F90:665
                    k0 = (((the * thz) / thx) * tmu);
                    // advwh.F90:667
                    thx = hxil(((2 * i) + 1));
                    // advwh.F90:668
                    tmu = (0.25e0 * ((((mu(i, j, (k - 1)) + mu(i, j, k)) + mu((i + 1), j, (k - 1))) + mu((i + 1), j, k))));
                    // advwh.F90:669
                    k1 = (((the * thz) / thx) * tmu);
                    // advwh.F90:671
                    tro = (((ro(i, j, (k - 1)) + ro(i, j, k))) * 0.5e0);
                    // advwh.F90:672
                    lmd = ((bdt / tro) / jac);
                    // advwh.F90:674
                    xlw2(i, j) = ((-lmd) * k0);
                    // advwh.F90:675
                    xmd2(i, j) = (1.e0 + (lmd * ((k0 + k1))));
                    // advwh.F90:676
                    xup2(i, j) = ((-lmd) * k1);
                    // advwh.F90:677
                    xrh2(i, j) = trn(i, j, k);
                    // advwh.F90:678
                }
                // advwh.F90:679
            }
            // advwh.F90:681
            if ((ipd(1) == 0)) {
                // advwh.F90:682
                if ((my_back == MPI_PROC_NULL)) {
                    // advwh.F90:683
                    if ((ibc(1, 4) == 1)) {
                        // advwh.F90:684
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(1, (1) + _a0) = (xmd2(1, (1) + _a0) + (xlw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advwh.F90:685
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(1, (1) + _a0) = (xup2(1, (1) + _a0) + (xlw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advwh.F90:686
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:687
                    }
                    // advwh.F90:688
                }
                // advwh.F90:690
                if ((my_front == MPI_PROC_NULL)) {
                    // advwh.F90:691
                    if ((ibc(2, 4) == 1)) {
                        // advwh.F90:692
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(ni, (1) + _a0) = (xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * c1));
                            }
                        }
                        // advwh.F90:693
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(ni, (1) + _a0) = (xlw2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * c2));
                            }
                        }
                        // advwh.F90:694
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(ni, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:695
                    }
                    // advwh.F90:696
                }
                // advwh.F90:699
                btdma_fw(ni, nj, xmd2, xlw2, xup2, xrh2, my_back, my_front);
                // advwh.F90:701
                btdma_bw(ni, nj, xmd2, xup2, xrh2, xsl2, my_back, my_front);
                // advwh.F90:702
            }
            // advwh.F90:704
            if ((ipd(1) == 1)) {
                // advwh.F90:706
                if ((ipx == 0)) {
                    // advwh.F90:707
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(1, (1) + _a0) = (-xlw2(1, (1) + _a0));
                        }
                    }
                    // advwh.F90:708
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advwh.F90:709
                } else if ((ipx == (npx - 1))) {
                    // advwh.F90:710
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(ndi, (1) + _a0) = (-xup2(ndi, (1) + _a0));
                        }
                    }
                    // advwh.F90:711
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xup2(ndi, (1) + _a0) = 0.e0;
                        }
                    }
                    // advwh.F90:712
                }
                // advwh.F90:714
                btdma_fw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xlw2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advwh.F90:718
                btdma_bw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), xsl2.section(Range(1, ndi), Range(1, nj)), xsp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advwh.F90:722
                if ((npx >= 2)) {
                    // advwh.F90:724
                    if ((ipx == 0)) {
                        // advwh.F90:725
                        len_msg = nj;
                        // advwh.F90:727
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(1, (1) + _a0);
                            }
                        }
                        // advwh.F90:728
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 2) = xsp2(1, (1) + _a0);
                            }
                        }
                        // advwh.F90:730
                        ierr = f_mpi_send(smi, (len_msg * 2), MPI_DOUBLE, my_back, 1, comm3d);
                        // advwh.F90:731
                    }
                    // advwh.F90:733
                    if ((ipx == (npx - 1))) {
                        // advwh.F90:734
                        len_msg = nj;
                        // advwh.F90:736
                        ierr = f_mpi_recv(rmi, (len_msg * 2), MPI_DOUBLE, my_front, 1, comm3d, stat);
                        // advwh.F90:738
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * rmi((1) + _a0, 1))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * rmi((1) + _a0, 2))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                            }
                        }
                        // advwh.F90:744
                    }
                    // advwh.F90:746
                    ierr = MPI_Barrier(comm3d);
                    // advwh.F90:748
                    if ((ipx == (npx - 1))) {
                        // advwh.F90:749
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(ni, (1) + _a0);
                            }
                        }
                        // advwh.F90:750
                        len_msg = nj;
                        // advwh.F90:752
                        for (i = 0; i <= (npx - 2); i += 1) {
                            // advwh.F90:753
                            idto = ((((i * npy) * npz) + (jpy * npz)) + kpz);
                            // advwh.F90:754
                            itag = (myid + idto);
                            // advwh.F90:756
                            ierr = f_mpi_send(smi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advwh.F90:757
                        }
                        // advwh.F90:759
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmi((1) + _a0, 1) = smi((1) + _a0, 1);
                            }
                        }
                        // advwh.F90:760
                    } else {
                        // advwh.F90:761
                        idfr = ((((((npx - 1)) * npy) * npz) + (jpy * npz)) + kpz);
                        // advwh.F90:762
                        itag = (myid + idfr);
                        // advwh.F90:764
                        len_msg = nj;
                        // advwh.F90:766
                        ierr = f_mpi_recv(rmi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advwh.F90:767
                    }
                    // advwh.F90:769
                    for (i = 1; i <= ndi; i += 1) {
                        // advwh.F90:770
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (rmi((1) + _a0, 1) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advwh.F90:771
                    }
                    // advwh.F90:773
                } else {
                    // advwh.F90:774
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * xsl2(1, (1) + _a0))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * xsp2(1, (1) + _a0))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                        }
                    }
                    // advwh.F90:781
                    for (i = 1; i <= ndi; i += 1) {
                        // advwh.F90:782
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (xsl2(ni, (1) + _a0) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advwh.F90:783
                    }
                    // advwh.F90:784
                }
                // advwh.F90:785
            }
            // advwh.F90:787
            for (j = 1; j <= nj; j += 1) {
                // advwh.F90:788
                for (i = 1; i <= ni; i += 1) {
                    // advwh.F90:789
                    trn(i, j, k) = xsl2(i, j);
                    // advwh.F90:790
                }
                // advwh.F90:791
            }
            // advwh.F90:792
        }
        // advwh.F90:794
        for (i = 1; i <= ni; i += 1) {
            // advwh.F90:795
            {
                const int _n0 = (ymd2.upper(0)) - (ymd2.lower(0)) + 1;
                const int _n1 = (ymd2.upper(1)) - (ymd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ymd2((ymd2.lower(0)) + _a0, (ymd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:796
            {
                const int _n0 = (ylw2.upper(0)) - (ylw2.lower(0)) + 1;
                const int _n1 = (ylw2.upper(1)) - (ylw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ylw2((ylw2.lower(0)) + _a0, (ylw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:797
            {
                const int _n0 = (yup2.upper(0)) - (yup2.lower(0)) + 1;
                const int _n1 = (yup2.upper(1)) - (yup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yup2((yup2.lower(0)) + _a0, (yup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:798
            {
                const int _n0 = (yrh2.upper(0)) - (yrh2.lower(0)) + 1;
                const int _n1 = (yrh2.upper(1)) - (yrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrh2((yrh2.lower(0)) + _a0, (yrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:799
            {
                const int _n0 = (ysl2.upper(0)) - (ysl2.lower(0)) + 1;
                const int _n1 = (ysl2.upper(1)) - (ysl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysl2((ysl2.lower(0)) + _a0, (ysl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:800
            {
                const int _n0 = (yrp2.upper(0)) - (yrp2.lower(0)) + 1;
                const int _n1 = (yrp2.upper(1)) - (yrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrp2((yrp2.lower(0)) + _a0, (yrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:801
            {
                const int _n0 = (ysp2.upper(0)) - (ysp2.lower(0)) + 1;
                const int _n1 = (ysp2.upper(1)) - (ysp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysp2((ysp2.lower(0)) + _a0, (ysp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advwh.F90:803
            for (k = 1; k <= nk; k += 1) {
                // advwh.F90:804
                for (j = 1; j <= nj; j += 1) {
                    // advwh.F90:805
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel(((2 * k) - 1)));
                    // advwh.F90:807
                    thz = hzel(((2 * k) - 1));
                    // advwh.F90:808
                    thx = hxil((2 * i));
                    // advwh.F90:810
                    the = hetl(((2 * j) - 1));
                    // advwh.F90:811
                    tmu = (0.25e0 * ((((mu(i, (j - 1), (k - 1)) + mu(i, (j - 1), k)) + mu(i, j, (k - 1))) + mu(i, j, k))));
                    // advwh.F90:812
                    k0 = (((thz * thx) / the) * tmu);
                    // advwh.F90:814
                    the = hetl(((2 * j) + 1));
                    // advwh.F90:815
                    tmu = (0.25e0 * ((((mu(i, j, (k - 1)) + mu(i, j, k)) + mu(i, (j + 1), (k - 1))) + mu(i, (j + 1), k))));
                    // advwh.F90:816
                    k1 = (((thz * thx) / the) * tmu);
                    // advwh.F90:818
                    tro = (((ro(i, j, (k - 1)) + ro(i, j, k))) * 0.5e0);
                    // advwh.F90:819
                    lmd = ((bdt / tro) / jac);
                    // advwh.F90:821
                    ylw2(j, k) = ((-lmd) * k0);
                    // advwh.F90:822
                    ymd2(j, k) = (1.e0 + (lmd * ((k0 + k1))));
                    // advwh.F90:823
                    yup2(j, k) = ((-lmd) * k1);
                    // advwh.F90:824
                    yrh2(j, k) = trn(i, j, k);
                    // advwh.F90:825
                }
                // advwh.F90:826
            }
            // advwh.F90:828
            if ((ipd(2) == 0)) {
                // advwh.F90:829
                if ((my_west == MPI_PROC_NULL)) {
                    // advwh.F90:830
                    if ((ibc(3, 4) == 1)) {
                        // advwh.F90:831
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(1, (1) + _a0) = (ymd2(1, (1) + _a0) + (ylw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advwh.F90:832
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(1, (1) + _a0) = (yup2(1, (1) + _a0) + (ylw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advwh.F90:833
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:834
                    }
                    // advwh.F90:835
                }
                // advwh.F90:837
                if ((my_east == MPI_PROC_NULL)) {
                    // advwh.F90:838
                    if ((ibc(4, 4) == 1)) {
                        // advwh.F90:839
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(nj, (1) + _a0) = (ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * c1));
                            }
                        }
                        // advwh.F90:840
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(nj, (1) + _a0) = (ylw2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * c2));
                            }
                        }
                        // advwh.F90:841
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(nj, (1) + _a0) = 0.e0;
                            }
                        }
                        // advwh.F90:842
                    }
                    // advwh.F90:843
                }
                // advwh.F90:846
                btdma_fw(nj, nk, ymd2, ylw2, yup2, yrh2, my_west, my_east);
                // advwh.F90:848
                btdma_bw(nj, nk, ymd2, yup2, yrh2, ysl2, my_west, my_east);
                // advwh.F90:849
            }
            // advwh.F90:851
            if ((ipd(2) == 1)) {
                // advwh.F90:853
                if ((jpy == 0)) {
                    // advwh.F90:854
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(1, (1) + _a0) = (-ylw2(1, (1) + _a0));
                        }
                    }
                    // advwh.F90:855
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ylw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advwh.F90:856
                } else if ((jpy == (npy - 1))) {
                    // advwh.F90:857
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(ndj, (1) + _a0) = (-yup2(ndj, (1) + _a0));
                        }
                    }
                    // advwh.F90:858
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yup2(ndj, (1) + _a0) = 0.e0;
                        }
                    }
                    // advwh.F90:859
                }
                // advwh.F90:861
                btdma_fw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), ylw2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advwh.F90:865
                btdma_bw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), ysl2.section(Range(1, ndj), Range(1, nk)), ysp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advwh.F90:869
                if ((npy >= 2)) {
                    // advwh.F90:871
                    if ((jpy == 0)) {
                        // advwh.F90:872
                        len_msg = nk;
                        // advwh.F90:874
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(1, (1) + _a0);
                            }
                        }
                        // advwh.F90:875
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 2) = ysp2(1, (1) + _a0);
                            }
                        }
                        // advwh.F90:877
                        ierr = f_mpi_send(smj, (len_msg * 2), MPI_DOUBLE, my_west, 1, comm3d);
                        // advwh.F90:878
                    }
                    // advwh.F90:880
                    if ((jpy == (npy - 1))) {
                        // advwh.F90:881
                        len_msg = nk;
                        // advwh.F90:883
                        ierr = f_mpi_recv(rmj, (len_msg * 2), MPI_DOUBLE, my_east, 1, comm3d, stat);
                        // advwh.F90:885
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * rmj((1) + _a0, 1))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * rmj((1) + _a0, 2))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                            }
                        }
                        // advwh.F90:891
                    }
                    // advwh.F90:893
                    ierr = MPI_Barrier(comm3d);
                    // advwh.F90:895
                    if ((jpy == (npy - 1))) {
                        // advwh.F90:896
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(nj, (1) + _a0);
                            }
                        }
                        // advwh.F90:897
                        len_msg = nk;
                        // advwh.F90:899
                        for (j = 0; j <= (npy - 2); j += 1) {
                            // advwh.F90:900
                            idto = ((((ipx * npy) * npz) + (j * npz)) + kpz);
                            // advwh.F90:901
                            itag = (myid + idto);
                            // advwh.F90:903
                            ierr = f_mpi_send(smj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advwh.F90:904
                        }
                        // advwh.F90:906
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmj((1) + _a0, 1) = smj((1) + _a0, 1);
                            }
                        }
                        // advwh.F90:907
                    } else {
                        // advwh.F90:908
                        idfr = ((((ipx * npy) * npz) + (((npy - 1)) * npz)) + kpz);
                        // advwh.F90:909
                        itag = (myid + idfr);
                        // advwh.F90:911
                        len_msg = nk;
                        // advwh.F90:913
                        ierr = f_mpi_recv(rmj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advwh.F90:914
                    }
                    // advwh.F90:916
                    for (j = 1; j <= ndj; j += 1) {
                        // advwh.F90:917
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (rmj((1) + _a0, 1) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advwh.F90:918
                    }
                    // advwh.F90:920
                } else {
                    // advwh.F90:921
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * ysl2(1, (1) + _a0))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * ysp2(1, (1) + _a0))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                        }
                    }
                    // advwh.F90:928
                    for (j = 1; j <= ndj; j += 1) {
                        // advwh.F90:929
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (ysl2(nj, (1) + _a0) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advwh.F90:930
                    }
                    // advwh.F90:931
                }
                // advwh.F90:932
            }
            // advwh.F90:934
            for (k = 1; k <= nk; k += 1) {
                // advwh.F90:935
                for (j = 1; j <= nj; j += 1) {
                    // advwh.F90:936
                    trn(i, j, k) = ysl2(j, k);
                    // advwh.F90:937
                }
                // advwh.F90:938
            }
            // advwh.F90:939
        }
        // advwh.F90:940
    }
    // advwh.F90:942
    {
        const int _n0 = (ni) - (1) + 1;
        const int _n1 = (nj) - (1) + 1;
        const int _n2 = (nk) - (1) + 1;
        for (int _a2 = 0; _a2 < _n2; ++_a2) {
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (1) + _a1, (1) + _a2) = (wz((1) + _a0, (1) + _a1, (1) + _a2) + trn((1) + _a0, (1) + _a1, (1) + _a2));
                }
            }
        }
    }
    // advwh.F90:944
    return ;
}
