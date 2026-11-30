// C++17 translation of lmn3d/src/advvh.F90.
#include "lmn3d.hpp"
void advvh(int ni, int nj, int nk, int ndi, int ndj, int ndk, int ks, FArray<double, 3> expl, FArray<double, 3> expl0, FArray<double, 3> impl) {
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
    FArray<double, 2> ylw2({{{1, nj}, {1, nk}}});
    FArray<double, 2> ymd2({{{1, nj}, {1, nk}}});
    FArray<double, 2> yup2({{{1, nj}, {1, nk}}});
    FArray<double, 2> ysl2({{{1, nj}, {1, nk}}});
    FArray<double, 2> yrh2({{{1, nj}, {1, nk}}});
    FArray<double, 2> yrp2({{{1, ndj}, {1, nk}}});
    FArray<double, 2> ysp2({{{1, ndj}, {1, nk}}});
    FArray<double, 2> zlw2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zmd2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zup2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zsl2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zrh2({{{1, nk}, {1, ni}}});
    FArray<double, 2> zrp2({{{1, ndk}, {1, ni}}});
    FArray<double, 2> zsp2({{{1, ndk}, {1, ni}}});
    FArray<double, 2> xlw2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xmd2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xup2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xsl2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xrh2({{{1, ni}, {1, nj}}});
    FArray<double, 2> xrp2({{{1, ndi}, {1, nj}}});
    FArray<double, 2> xsp2({{{1, ndi}, {1, nj}}});
    FArray<double, 2> rmi({{{1, nj}, {1, 2}}});
    FArray<double, 2> smi({{{1, nj}, {1, 2}}});
    FArray<double, 2> rmj({{{1, nk}, {1, 2}}});
    FArray<double, 2> smj({{{1, nk}, {1, 2}}});
    FArray<double, 2> rmk({{{1, ni}, {1, 2}}});
    FArray<double, 2> smk({{{1, ni}, {1, 2}}});
    FArray<double, 3> trn({{{1, ni}, {1, nj}, {1, nk}}});
    // advvh.F90:42
    c1 = (-2.e0);
    // advvh.F90:43
    c2 = (1.e0 / 3.e0);
    // advvh.F90:45
    bdt = ((beta_rk(ks) * ht) / re);
    // advvh.F90:47
    ht_ab = (ht * ((alph_rk(ks) + beta_rk(ks))));
    // advvh.F90:48
    ht_ga = (ht * gamm_rk(ks));
    // advvh.F90:49
    ht_si = (ht * sigm_rk(ks));
    // advvh.F90:51
    if ((inob == 0)) {
        // advvh.F90:53
        for (i = 1; i <= ni; i += 1) {
            // advvh.F90:54
            {
                const int _n0 = (ymd2.upper(0)) - (ymd2.lower(0)) + 1;
                const int _n1 = (ymd2.upper(1)) - (ymd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ymd2((ymd2.lower(0)) + _a0, (ymd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:55
            {
                const int _n0 = (ylw2.upper(0)) - (ylw2.lower(0)) + 1;
                const int _n1 = (ylw2.upper(1)) - (ylw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ylw2((ylw2.lower(0)) + _a0, (ylw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:56
            {
                const int _n0 = (yup2.upper(0)) - (yup2.lower(0)) + 1;
                const int _n1 = (yup2.upper(1)) - (yup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yup2((yup2.lower(0)) + _a0, (yup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:57
            {
                const int _n0 = (yrh2.upper(0)) - (yrh2.lower(0)) + 1;
                const int _n1 = (yrh2.upper(1)) - (yrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrh2((yrh2.lower(0)) + _a0, (yrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:58
            {
                const int _n0 = (ysl2.upper(0)) - (ysl2.lower(0)) + 1;
                const int _n1 = (ysl2.upper(1)) - (ysl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysl2((ysl2.lower(0)) + _a0, (ysl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:59
            {
                const int _n0 = (yrp2.upper(0)) - (yrp2.lower(0)) + 1;
                const int _n1 = (yrp2.upper(1)) - (yrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrp2((yrp2.lower(0)) + _a0, (yrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:60
            {
                const int _n0 = (ysp2.upper(0)) - (ysp2.lower(0)) + 1;
                const int _n1 = (ysp2.upper(1)) - (ysp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysp2((ysp2.lower(0)) + _a0, (ysp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:62
            for (k = 1; k <= nk; k += 1) {
                // advvh.F90:63
                for (j = 1; j <= nj; j += 1) {
                    // advvh.F90:64
                    yrh2(j, k) = (((ht_ga * expl(i, j, k)) + (ht_si * expl0(i, j, k))) + (ht_ab * impl(i, j, k)));
                    // advvh.F90:65
                }
                // advvh.F90:66
            }
            // advvh.F90:68
            for (k = 1; k <= nk; k += 1) {
                // advvh.F90:69
                for (j = 1; j <= nj; j += 1) {
                    // advvh.F90:70
                    jac = ((hxil((2 * i)) * hetl(((2 * j) - 1))) * hzel((2 * k)));
                    // advvh.F90:72
                    thz = hzel((2 * k));
                    // advvh.F90:73
                    thx = hxil((2 * i));
                    // advvh.F90:75
                    the = hetl(((2 * j) - 2));
                    // advvh.F90:76
                    k0 = ((thz * thx) / the);
                    // advvh.F90:78
                    the = hetl((2 * j));
                    // advvh.F90:79
                    k1 = ((thz * thx) / the);
                    // advvh.F90:81
                    lmd = (bdt / jac);
                    // advvh.F90:83
                    ylw2(j, k) = ((-lmd) * k0);
                    // advvh.F90:84
                    ymd2(j, k) = (1.e0 + (lmd * ((k0 + k1))));
                    // advvh.F90:85
                    yup2(j, k) = ((-lmd) * k1);
                    // advvh.F90:86
                }
                // advvh.F90:87
            }
            // advvh.F90:89
            if ((ipd(2) == 0)) {
                // advvh.F90:90
                if ((my_west == MPI_PROC_NULL)) {
                    // advvh.F90:91
                    if ((ibc(3, 3) == 1)) {
                        // advvh.F90:92
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:93
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(1, (1) + _a0) = 1.e0;
                            }
                        }
                        // advvh.F90:94
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:95
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(2, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:96
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yrh2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:97
                    }
                    // advvh.F90:98
                }
                // advvh.F90:100
                if ((my_east == MPI_PROC_NULL)) {
                    // advvh.F90:101
                    if ((ibc(4, 3) == 1)) {
                        // advvh.F90:102
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(nj, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:103
                    }
                    // advvh.F90:104
                }
                // advvh.F90:107
                btdma_fw(nj, nk, ymd2, ylw2, yup2, yrh2, my_west, my_east);
                // advvh.F90:109
                btdma_bw(nj, nk, ymd2, yup2, yrh2, ysl2, my_west, my_east);
                // advvh.F90:110
            }
            // advvh.F90:112
            if ((ipd(2) == 1)) {
                // advvh.F90:114
                if ((jpy == 0)) {
                    // advvh.F90:115
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(1, (1) + _a0) = (-ylw2(1, (1) + _a0));
                        }
                    }
                    // advvh.F90:116
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ylw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advvh.F90:117
                } else if ((jpy == (npy - 1))) {
                    // advvh.F90:118
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(ndj, (1) + _a0) = (-yup2(ndj, (1) + _a0));
                        }
                    }
                    // advvh.F90:119
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yup2(ndj, (1) + _a0) = 0.e0;
                        }
                    }
                    // advvh.F90:120
                }
                // advvh.F90:122
                btdma_fw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), ylw2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advvh.F90:126
                btdma_bw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), ysl2.section(Range(1, ndj), Range(1, nk)), ysp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advvh.F90:130
                if ((npy >= 2)) {
                    // advvh.F90:132
                    if ((jpy == 0)) {
                        // advvh.F90:133
                        len_msg = nk;
                        // advvh.F90:135
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(1, (1) + _a0);
                            }
                        }
                        // advvh.F90:136
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 2) = ysp2(1, (1) + _a0);
                            }
                        }
                        // advvh.F90:138
                        ierr = f_mpi_send(smj, (len_msg * 2), MPI_DOUBLE, my_west, 1, comm3d);
                        // advvh.F90:139
                    }
                    // advvh.F90:141
                    if ((jpy == (npy - 1))) {
                        // advvh.F90:142
                        len_msg = nk;
                        // advvh.F90:144
                        ierr = f_mpi_recv(rmj, (len_msg * 2), MPI_DOUBLE, my_east, 1, comm3d, stat);
                        // advvh.F90:146
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * rmj((1) + _a0, 1))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * rmj((1) + _a0, 2))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                            }
                        }
                        // advvh.F90:152
                    }
                    // advvh.F90:154
                    ierr = MPI_Barrier(comm3d);
                    // advvh.F90:156
                    if ((jpy == (npy - 1))) {
                        // advvh.F90:157
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(nj, (1) + _a0);
                            }
                        }
                        // advvh.F90:158
                        len_msg = nk;
                        // advvh.F90:160
                        for (j = 0; j <= (npy - 2); j += 1) {
                            // advvh.F90:161
                            idto = ((((ipx * npy) * npz) + (j * npz)) + kpz);
                            // advvh.F90:162
                            itag = (myid + idto);
                            // advvh.F90:164
                            ierr = f_mpi_send(smj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advvh.F90:165
                        }
                        // advvh.F90:167
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmj((1) + _a0, 1) = smj((1) + _a0, 1);
                            }
                        }
                        // advvh.F90:168
                    } else {
                        // advvh.F90:169
                        idfr = ((((ipx * npy) * npz) + (((npy - 1)) * npz)) + kpz);
                        // advvh.F90:170
                        itag = (myid + idfr);
                        // advvh.F90:172
                        len_msg = nk;
                        // advvh.F90:174
                        ierr = f_mpi_recv(rmj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advvh.F90:175
                    }
                    // advvh.F90:177
                    for (j = 1; j <= ndj; j += 1) {
                        // advvh.F90:178
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (rmj((1) + _a0, 1) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advvh.F90:179
                    }
                    // advvh.F90:181
                } else {
                    // advvh.F90:182
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * ysl2(1, (1) + _a0))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * ysp2(1, (1) + _a0))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                        }
                    }
                    // advvh.F90:189
                    for (j = 1; j <= ndj; j += 1) {
                        // advvh.F90:190
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (ysl2(nj, (1) + _a0) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advvh.F90:191
                    }
                    // advvh.F90:192
                }
                // advvh.F90:193
            }
            // advvh.F90:195
            for (k = 1; k <= nk; k += 1) {
                // advvh.F90:196
                for (j = 1; j <= nj; j += 1) {
                    // advvh.F90:197
                    trn(i, j, k) = ysl2(j, k);
                    // advvh.F90:198
                }
                // advvh.F90:199
            }
            // advvh.F90:200
        }
        // advvh.F90:202
        for (j = 1; j <= nj; j += 1) {
            // advvh.F90:203
            {
                const int _n0 = (zmd2.upper(0)) - (zmd2.lower(0)) + 1;
                const int _n1 = (zmd2.upper(1)) - (zmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zmd2((zmd2.lower(0)) + _a0, (zmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:204
            {
                const int _n0 = (zlw2.upper(0)) - (zlw2.lower(0)) + 1;
                const int _n1 = (zlw2.upper(1)) - (zlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zlw2((zlw2.lower(0)) + _a0, (zlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:205
            {
                const int _n0 = (zup2.upper(0)) - (zup2.lower(0)) + 1;
                const int _n1 = (zup2.upper(1)) - (zup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zup2((zup2.lower(0)) + _a0, (zup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:206
            {
                const int _n0 = (zrh2.upper(0)) - (zrh2.lower(0)) + 1;
                const int _n1 = (zrh2.upper(1)) - (zrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrh2((zrh2.lower(0)) + _a0, (zrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:207
            {
                const int _n0 = (zsl2.upper(0)) - (zsl2.lower(0)) + 1;
                const int _n1 = (zsl2.upper(1)) - (zsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsl2((zsl2.lower(0)) + _a0, (zsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:208
            {
                const int _n0 = (zrp2.upper(0)) - (zrp2.lower(0)) + 1;
                const int _n1 = (zrp2.upper(1)) - (zrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrp2((zrp2.lower(0)) + _a0, (zrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:209
            {
                const int _n0 = (zsp2.upper(0)) - (zsp2.lower(0)) + 1;
                const int _n1 = (zsp2.upper(1)) - (zsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsp2((zsp2.lower(0)) + _a0, (zsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:211
            for (i = 1; i <= ni; i += 1) {
                // advvh.F90:212
                for (k = 1; k <= nk; k += 1) {
                    // advvh.F90:213
                    jac = ((hxil((2 * i)) * hetl(((2 * j) - 1))) * hzel((2 * k)));
                    // advvh.F90:215
                    thx = hxil((2 * i));
                    // advvh.F90:216
                    the = hetl(((2 * j) - 1));
                    // advvh.F90:218
                    thz = hzel(((2 * k) - 1));
                    // advvh.F90:219
                    k0 = ((thx * the) / thz);
                    // advvh.F90:221
                    thz = hzel(((2 * k) + 1));
                    // advvh.F90:222
                    k1 = ((thx * the) / thz);
                    // advvh.F90:224
                    lmd = (bdt / jac);
                    // advvh.F90:226
                    zlw2(k, i) = ((-lmd) * k0);
                    // advvh.F90:227
                    zmd2(k, i) = (1.e0 + (lmd * ((k0 + k1))));
                    // advvh.F90:228
                    zup2(k, i) = ((-lmd) * k1);
                    // advvh.F90:229
                    zrh2(k, i) = trn(i, j, k);
                    // advvh.F90:230
                }
                // advvh.F90:231
            }
            // advvh.F90:233
            if ((ipd(3) == 0)) {
                // advvh.F90:234
                if ((my_south == MPI_PROC_NULL)) {
                    // advvh.F90:235
                    if ((ibc(5, 3) == 1)) {
                        // advvh.F90:236
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(1, (1) + _a0) = (zmd2(1, (1) + _a0) + (zlw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advvh.F90:237
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(1, (1) + _a0) = (zup2(1, (1) + _a0) + (zlw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advvh.F90:238
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:239
                    }
                    // advvh.F90:240
                }
                // advvh.F90:242
                if ((my_north == MPI_PROC_NULL)) {
                    // advvh.F90:243
                    if ((ibc(6, 3) == 1)) {
                        // advvh.F90:244
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(nk, (1) + _a0) = (zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * c1));
                            }
                        }
                        // advvh.F90:245
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(nk, (1) + _a0) = (zlw2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * c2));
                            }
                        }
                        // advvh.F90:246
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(nk, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:247
                    }
                    // advvh.F90:248
                }
                // advvh.F90:251
                btdma_fw(nk, ni, zmd2, zlw2, zup2, zrh2, my_south, my_north);
                // advvh.F90:253
                btdma_bw(nk, ni, zmd2, zup2, zrh2, zsl2, my_south, my_north);
                // advvh.F90:254
            }
            // advvh.F90:256
            if ((ipd(3) == 1)) {
                // advvh.F90:258
                if ((kpz == 0)) {
                    // advvh.F90:259
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(1, (1) + _a0) = (-zlw2(1, (1) + _a0));
                        }
                    }
                    // advvh.F90:260
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advvh.F90:261
                } else if ((kpz == (npz - 1))) {
                    // advvh.F90:262
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(ndk, (1) + _a0) = (-zup2(ndk, (1) + _a0));
                        }
                    }
                    // advvh.F90:263
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zup2(ndk, (1) + _a0) = 0.e0;
                        }
                    }
                    // advvh.F90:264
                }
                // advvh.F90:266
                btdma_fw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zlw2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advvh.F90:270
                btdma_bw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), zsl2.section(Range(1, ndk), Range(1, ni)), zsp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advvh.F90:274
                if ((npz >= 2)) {
                    // advvh.F90:276
                    if ((kpz == 0)) {
                        // advvh.F90:277
                        len_msg = ni;
                        // advvh.F90:279
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(1, (1) + _a0);
                            }
                        }
                        // advvh.F90:280
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 2) = zsp2(1, (1) + _a0);
                            }
                        }
                        // advvh.F90:282
                        ierr = f_mpi_send(smk, (len_msg * 2), MPI_DOUBLE, my_south, 1, comm3d);
                        // advvh.F90:283
                    }
                    // advvh.F90:285
                    if ((kpz == (npz - 1))) {
                        // advvh.F90:286
                        len_msg = ni;
                        // advvh.F90:288
                        ierr = f_mpi_recv(rmk, (len_msg * 2), MPI_DOUBLE, my_north, 1, comm3d, stat);
                        // advvh.F90:290
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * rmk((1) + _a0, 1))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * rmk((1) + _a0, 2))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                            }
                        }
                        // advvh.F90:296
                    }
                    // advvh.F90:298
                    ierr = MPI_Barrier(comm3d);
                    // advvh.F90:300
                    if ((kpz == (npz - 1))) {
                        // advvh.F90:301
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(nk, (1) + _a0);
                            }
                        }
                        // advvh.F90:302
                        len_msg = ni;
                        // advvh.F90:304
                        for (k = 0; k <= (npz - 2); k += 1) {
                            // advvh.F90:305
                            idto = ((((ipx * npy) * npz) + (jpy * npz)) + k);
                            // advvh.F90:306
                            itag = (myid + idto);
                            // advvh.F90:308
                            ierr = f_mpi_send(smk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advvh.F90:309
                        }
                        // advvh.F90:311
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmk((1) + _a0, 1) = smk((1) + _a0, 1);
                            }
                        }
                        // advvh.F90:312
                    } else {
                        // advvh.F90:313
                        idfr = ((((ipx * npy) * npz) + (jpy * npz)) + ((npz - 1)));
                        // advvh.F90:314
                        itag = (myid + idfr);
                        // advvh.F90:316
                        len_msg = ni;
                        // advvh.F90:318
                        ierr = f_mpi_recv(rmk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advvh.F90:319
                    }
                    // advvh.F90:321
                    for (k = 1; k <= ndk; k += 1) {
                        // advvh.F90:322
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (rmk((1) + _a0, 1) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advvh.F90:323
                    }
                    // advvh.F90:325
                } else {
                    // advvh.F90:326
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * zsl2(1, (1) + _a0))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * zsp2(1, (1) + _a0))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                        }
                    }
                    // advvh.F90:333
                    for (k = 1; k <= ndk; k += 1) {
                        // advvh.F90:334
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (zsl2(nk, (1) + _a0) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advvh.F90:335
                    }
                    // advvh.F90:336
                }
                // advvh.F90:337
            }
            // advvh.F90:339
            for (i = 1; i <= ni; i += 1) {
                // advvh.F90:340
                for (k = 1; k <= nk; k += 1) {
                    // advvh.F90:341
                    trn(i, j, k) = zsl2(k, i);
                    // advvh.F90:342
                }
                // advvh.F90:343
            }
            // advvh.F90:344
        }
        // advvh.F90:346
        for (k = 1; k <= nk; k += 1) {
            // advvh.F90:347
            {
                const int _n0 = (xmd2.upper(0)) - (xmd2.lower(0)) + 1;
                const int _n1 = (xmd2.upper(1)) - (xmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xmd2((xmd2.lower(0)) + _a0, (xmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:348
            {
                const int _n0 = (xlw2.upper(0)) - (xlw2.lower(0)) + 1;
                const int _n1 = (xlw2.upper(1)) - (xlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xlw2((xlw2.lower(0)) + _a0, (xlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:349
            {
                const int _n0 = (xup2.upper(0)) - (xup2.lower(0)) + 1;
                const int _n1 = (xup2.upper(1)) - (xup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xup2((xup2.lower(0)) + _a0, (xup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:350
            {
                const int _n0 = (xrh2.upper(0)) - (xrh2.lower(0)) + 1;
                const int _n1 = (xrh2.upper(1)) - (xrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrh2((xrh2.lower(0)) + _a0, (xrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:351
            {
                const int _n0 = (xsl2.upper(0)) - (xsl2.lower(0)) + 1;
                const int _n1 = (xsl2.upper(1)) - (xsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsl2((xsl2.lower(0)) + _a0, (xsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:352
            {
                const int _n0 = (xrp2.upper(0)) - (xrp2.lower(0)) + 1;
                const int _n1 = (xrp2.upper(1)) - (xrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrp2((xrp2.lower(0)) + _a0, (xrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:353
            {
                const int _n0 = (xsp2.upper(0)) - (xsp2.lower(0)) + 1;
                const int _n1 = (xsp2.upper(1)) - (xsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsp2((xsp2.lower(0)) + _a0, (xsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:355
            for (j = 1; j <= nj; j += 1) {
                // advvh.F90:356
                for (i = 1; i <= ni; i += 1) {
                    // advvh.F90:357
                    jac = ((hxil((2 * i)) * hetl(((2 * j) - 1))) * hzel((2 * k)));
                    // advvh.F90:359
                    the = hetl(((2 * j) - 1));
                    // advvh.F90:360
                    thz = hzel((2 * k));
                    // advvh.F90:362
                    thx = hxil(((2 * i) - 1));
                    // advvh.F90:363
                    k0 = ((the * thz) / thx);
                    // advvh.F90:365
                    thx = hxil(((2 * i) + 1));
                    // advvh.F90:366
                    k1 = ((the * thz) / thx);
                    // advvh.F90:368
                    lmd = (bdt / jac);
                    // advvh.F90:370
                    xlw2(i, j) = ((-lmd) * k0);
                    // advvh.F90:371
                    xmd2(i, j) = (1.e0 + (lmd * ((k0 + k1))));
                    // advvh.F90:372
                    xup2(i, j) = ((-lmd) * k1);
                    // advvh.F90:373
                    xrh2(i, j) = trn(i, j, k);
                    // advvh.F90:374
                }
                // advvh.F90:375
            }
            // advvh.F90:377
            if ((ipd(1) == 0)) {
                // advvh.F90:378
                if ((my_back == MPI_PROC_NULL)) {
                    // advvh.F90:379
                    if ((ibc(1, 3) == 1)) {
                        // advvh.F90:380
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(1, (1) + _a0) = (xmd2(1, (1) + _a0) + (xlw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advvh.F90:381
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(1, (1) + _a0) = (xup2(1, (1) + _a0) + (xlw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advvh.F90:382
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:383
                    }
                    // advvh.F90:384
                }
                // advvh.F90:386
                if ((my_front == MPI_PROC_NULL)) {
                    // advvh.F90:387
                    if ((ibc(2, 3) == 1)) {
                        // advvh.F90:388
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(ni, (1) + _a0) = (xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * c1));
                            }
                        }
                        // advvh.F90:389
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(ni, (1) + _a0) = (xlw2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * c2));
                            }
                        }
                        // advvh.F90:390
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(ni, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:391
                    }
                    // advvh.F90:392
                }
                // advvh.F90:395
                btdma_fw(ni, nj, xmd2, xlw2, xup2, xrh2, my_back, my_front);
                // advvh.F90:397
                btdma_bw(ni, nj, xmd2, xup2, xrh2, xsl2, my_back, my_front);
                // advvh.F90:398
            }
            // advvh.F90:400
            if ((ipd(1) == 1)) {
                // advvh.F90:402
                if ((ipx == 0)) {
                    // advvh.F90:403
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(1, (1) + _a0) = (-xlw2(1, (1) + _a0));
                        }
                    }
                    // advvh.F90:404
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advvh.F90:405
                } else if ((ipx == (npx - 1))) {
                    // advvh.F90:406
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(ndi, (1) + _a0) = (-xup2(ndi, (1) + _a0));
                        }
                    }
                    // advvh.F90:407
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xup2(ndi, (1) + _a0) = 0.e0;
                        }
                    }
                    // advvh.F90:408
                }
                // advvh.F90:410
                btdma_fw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xlw2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advvh.F90:414
                btdma_bw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), xsl2.section(Range(1, ndi), Range(1, nj)), xsp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advvh.F90:418
                if ((npx >= 2)) {
                    // advvh.F90:420
                    if ((ipx == 0)) {
                        // advvh.F90:421
                        len_msg = nj;
                        // advvh.F90:423
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(1, (1) + _a0);
                            }
                        }
                        // advvh.F90:424
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 2) = xsp2(1, (1) + _a0);
                            }
                        }
                        // advvh.F90:426
                        ierr = f_mpi_send(smi, (len_msg * 2), MPI_DOUBLE, my_back, 1, comm3d);
                        // advvh.F90:427
                    }
                    // advvh.F90:429
                    if ((ipx == (npx - 1))) {
                        // advvh.F90:430
                        len_msg = nj;
                        // advvh.F90:432
                        ierr = f_mpi_recv(rmi, (len_msg * 2), MPI_DOUBLE, my_front, 1, comm3d, stat);
                        // advvh.F90:434
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * rmi((1) + _a0, 1))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * rmi((1) + _a0, 2))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                            }
                        }
                        // advvh.F90:440
                    }
                    // advvh.F90:442
                    ierr = MPI_Barrier(comm3d);
                    // advvh.F90:444
                    if ((ipx == (npx - 1))) {
                        // advvh.F90:445
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(ni, (1) + _a0);
                            }
                        }
                        // advvh.F90:446
                        len_msg = nj;
                        // advvh.F90:448
                        for (i = 0; i <= (npx - 2); i += 1) {
                            // advvh.F90:449
                            idto = ((((i * npy) * npz) + (jpy * npz)) + kpz);
                            // advvh.F90:450
                            itag = (myid + idto);
                            // advvh.F90:452
                            ierr = f_mpi_send(smi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advvh.F90:453
                        }
                        // advvh.F90:455
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmi((1) + _a0, 1) = smi((1) + _a0, 1);
                            }
                        }
                        // advvh.F90:456
                    } else {
                        // advvh.F90:457
                        idfr = ((((((npx - 1)) * npy) * npz) + (jpy * npz)) + kpz);
                        // advvh.F90:458
                        itag = (myid + idfr);
                        // advvh.F90:460
                        len_msg = nj;
                        // advvh.F90:462
                        ierr = f_mpi_recv(rmi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advvh.F90:463
                    }
                    // advvh.F90:465
                    for (i = 1; i <= ndi; i += 1) {
                        // advvh.F90:466
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (rmi((1) + _a0, 1) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advvh.F90:467
                    }
                    // advvh.F90:469
                } else {
                    // advvh.F90:470
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * xsl2(1, (1) + _a0))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * xsp2(1, (1) + _a0))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                        }
                    }
                    // advvh.F90:477
                    for (i = 1; i <= ndi; i += 1) {
                        // advvh.F90:478
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (xsl2(ni, (1) + _a0) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advvh.F90:479
                    }
                    // advvh.F90:480
                }
                // advvh.F90:481
            }
            // advvh.F90:483
            for (j = 1; j <= nj; j += 1) {
                // advvh.F90:484
                for (i = 1; i <= ni; i += 1) {
                    // advvh.F90:485
                    trn(i, j, k) = xsl2(i, j);
                    // advvh.F90:486
                }
                // advvh.F90:487
            }
            // advvh.F90:488
        }
        // advvh.F90:490
    } else if ((inob == 1)) {
        // advvh.F90:492
        for (i = 1; i <= ni; i += 1) {
            // advvh.F90:493
            {
                const int _n0 = (ymd2.upper(0)) - (ymd2.lower(0)) + 1;
                const int _n1 = (ymd2.upper(1)) - (ymd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ymd2((ymd2.lower(0)) + _a0, (ymd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:494
            {
                const int _n0 = (ylw2.upper(0)) - (ylw2.lower(0)) + 1;
                const int _n1 = (ylw2.upper(1)) - (ylw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ylw2((ylw2.lower(0)) + _a0, (ylw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:495
            {
                const int _n0 = (yup2.upper(0)) - (yup2.lower(0)) + 1;
                const int _n1 = (yup2.upper(1)) - (yup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yup2((yup2.lower(0)) + _a0, (yup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:496
            {
                const int _n0 = (yrh2.upper(0)) - (yrh2.lower(0)) + 1;
                const int _n1 = (yrh2.upper(1)) - (yrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrh2((yrh2.lower(0)) + _a0, (yrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:497
            {
                const int _n0 = (ysl2.upper(0)) - (ysl2.lower(0)) + 1;
                const int _n1 = (ysl2.upper(1)) - (ysl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysl2((ysl2.lower(0)) + _a0, (ysl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:498
            {
                const int _n0 = (yrp2.upper(0)) - (yrp2.lower(0)) + 1;
                const int _n1 = (yrp2.upper(1)) - (yrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        yrp2((yrp2.lower(0)) + _a0, (yrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:499
            {
                const int _n0 = (ysp2.upper(0)) - (ysp2.lower(0)) + 1;
                const int _n1 = (ysp2.upper(1)) - (ysp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ysp2((ysp2.lower(0)) + _a0, (ysp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:501
            for (k = 1; k <= nk; k += 1) {
                // advvh.F90:502
                for (j = 1; j <= nj; j += 1) {
                    // advvh.F90:503
                    yrh2(j, k) = (((ht_ga * expl(i, j, k)) + (ht_si * expl0(i, j, k))) + (ht_ab * impl(i, j, k)));
                    // advvh.F90:504
                    tro = (((ro(i, (j - 1), k) + ro(i, j, k))) * 0.5e0);
                    // advvh.F90:505
                    yrh2(j, k) = (yrh2(j, k) / tro);
                    // advvh.F90:506
                }
                // advvh.F90:507
            }
            // advvh.F90:509
            for (k = 1; k <= nk; k += 1) {
                // advvh.F90:510
                for (j = 1; j <= nj; j += 1) {
                    // advvh.F90:511
                    jac = ((hxil((2 * i)) * hetl(((2 * j) - 1))) * hzel((2 * k)));
                    // advvh.F90:513
                    thz = hzel((2 * k));
                    // advvh.F90:514
                    thx = hxil((2 * i));
                    // advvh.F90:516
                    the = hetl(((2 * j) - 2));
                    // advvh.F90:517
                    tmu = mu(i, (j - 1), k);
                    // advvh.F90:518
                    k0 = (((thz * thx) / the) * tmu);
                    // advvh.F90:520
                    the = hetl((2 * j));
                    // advvh.F90:521
                    tmu = mu(i, j, k);
                    // advvh.F90:522
                    k1 = (((thz * thx) / the) * tmu);
                    // advvh.F90:524
                    tro = (((ro(i, (j - 1), k) + ro(i, j, k))) * 0.5e0);
                    // advvh.F90:525
                    lmd = (((bdt / tro) * ((4.e0 / 3.e0))) / jac);
                    // advvh.F90:527
                    ylw2(j, k) = ((-lmd) * k0);
                    // advvh.F90:528
                    ymd2(j, k) = (1.e0 + (lmd * ((k0 + k1))));
                    // advvh.F90:529
                    yup2(j, k) = ((-lmd) * k1);
                    // advvh.F90:530
                }
                // advvh.F90:531
            }
            // advvh.F90:533
            if ((ipd(2) == 0)) {
                // advvh.F90:534
                if ((my_west == MPI_PROC_NULL)) {
                    // advvh.F90:535
                    if ((ibc(3, 3) == 1)) {
                        // advvh.F90:536
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:537
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ymd2(1, (1) + _a0) = 1.e0;
                            }
                        }
                        // advvh.F90:538
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:539
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ylw2(2, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:540
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yrh2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:541
                    }
                    // advvh.F90:542
                }
                // advvh.F90:544
                if ((my_east == MPI_PROC_NULL)) {
                    // advvh.F90:545
                    if ((ibc(4, 3) == 1)) {
                        // advvh.F90:546
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                yup2(nj, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:547
                    }
                    // advvh.F90:548
                }
                // advvh.F90:551
                btdma_fw(nj, nk, ymd2, ylw2, yup2, yrh2, my_west, my_east);
                // advvh.F90:553
                btdma_bw(nj, nk, ymd2, yup2, yrh2, ysl2, my_west, my_east);
                // advvh.F90:554
            }
            // advvh.F90:556
            if ((ipd(2) == 1)) {
                // advvh.F90:558
                if ((jpy == 0)) {
                    // advvh.F90:559
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(1, (1) + _a0) = (-ylw2(1, (1) + _a0));
                        }
                    }
                    // advvh.F90:560
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ylw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advvh.F90:561
                } else if ((jpy == (npy - 1))) {
                    // advvh.F90:562
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yrp2(ndj, (1) + _a0) = (-yup2(ndj, (1) + _a0));
                        }
                    }
                    // advvh.F90:563
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            yup2(ndj, (1) + _a0) = 0.e0;
                        }
                    }
                    // advvh.F90:564
                }
                // advvh.F90:566
                btdma_fw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), ylw2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advvh.F90:570
                btdma_bw_p(ndj, nk, ymd2.section(Range(1, ndj), Range(1, nk)), yup2.section(Range(1, ndj), Range(1, nk)), yrh2.section(Range(1, ndj), Range(1, nk)), yrp2.section(Range(1, ndj), Range(1, nk)), ysl2.section(Range(1, ndj), Range(1, nk)), ysp2.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                // advvh.F90:574
                if ((npy >= 2)) {
                    // advvh.F90:576
                    if ((jpy == 0)) {
                        // advvh.F90:577
                        len_msg = nk;
                        // advvh.F90:579
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(1, (1) + _a0);
                            }
                        }
                        // advvh.F90:580
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 2) = ysp2(1, (1) + _a0);
                            }
                        }
                        // advvh.F90:582
                        ierr = f_mpi_send(smj, (len_msg * 2), MPI_DOUBLE, my_west, 1, comm3d);
                        // advvh.F90:583
                    }
                    // advvh.F90:585
                    if ((jpy == (npy - 1))) {
                        // advvh.F90:586
                        len_msg = nk;
                        // advvh.F90:588
                        ierr = f_mpi_recv(rmj, (len_msg * 2), MPI_DOUBLE, my_east, 1, comm3d, stat);
                        // advvh.F90:590
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * rmj((1) + _a0, 1))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * rmj((1) + _a0, 2))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                            }
                        }
                        // advvh.F90:596
                    }
                    // advvh.F90:598
                    ierr = MPI_Barrier(comm3d);
                    // advvh.F90:600
                    if ((jpy == (npy - 1))) {
                        // advvh.F90:601
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smj((1) + _a0, 1) = ysl2(nj, (1) + _a0);
                            }
                        }
                        // advvh.F90:602
                        len_msg = nk;
                        // advvh.F90:604
                        for (j = 0; j <= (npy - 2); j += 1) {
                            // advvh.F90:605
                            idto = ((((ipx * npy) * npz) + (j * npz)) + kpz);
                            // advvh.F90:606
                            itag = (myid + idto);
                            // advvh.F90:608
                            ierr = f_mpi_send(smj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advvh.F90:609
                        }
                        // advvh.F90:611
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmj((1) + _a0, 1) = smj((1) + _a0, 1);
                            }
                        }
                        // advvh.F90:612
                    } else {
                        // advvh.F90:613
                        idfr = ((((ipx * npy) * npz) + (((npy - 1)) * npz)) + kpz);
                        // advvh.F90:614
                        itag = (myid + idfr);
                        // advvh.F90:616
                        len_msg = nk;
                        // advvh.F90:618
                        ierr = f_mpi_recv(rmj.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advvh.F90:619
                    }
                    // advvh.F90:621
                    for (j = 1; j <= ndj; j += 1) {
                        // advvh.F90:622
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (rmj((1) + _a0, 1) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advvh.F90:623
                    }
                    // advvh.F90:625
                } else {
                    // advvh.F90:626
                    {
                        const int _n0 = (nk) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ysl2(nj, (1) + _a0) = ((((yrh2(nj, (1) + _a0) - (yup2(nj, (1) + _a0) * ysl2(1, (1) + _a0))) - (ylw2(nj, (1) + _a0) * ysl2(ndj, (1) + _a0)))) / (((ymd2(nj, (1) + _a0) + (yup2(nj, (1) + _a0) * ysp2(1, (1) + _a0))) + (ylw2(nj, (1) + _a0) * ysp2(ndj, (1) + _a0)))));
                        }
                    }
                    // advvh.F90:633
                    for (j = 1; j <= ndj; j += 1) {
                        // advvh.F90:634
                        {
                            const int _n0 = (nk) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                ysl2(j, (1) + _a0) = (ysl2(j, (1) + _a0) + (ysl2(nj, (1) + _a0) * ysp2(j, (1) + _a0)));
                            }
                        }
                        // advvh.F90:635
                    }
                    // advvh.F90:636
                }
                // advvh.F90:637
            }
            // advvh.F90:639
            for (k = 1; k <= nk; k += 1) {
                // advvh.F90:640
                for (j = 1; j <= nj; j += 1) {
                    // advvh.F90:641
                    trn(i, j, k) = ysl2(j, k);
                    // advvh.F90:642
                }
                // advvh.F90:643
            }
            // advvh.F90:644
        }
        // advvh.F90:646
        for (j = 1; j <= nj; j += 1) {
            // advvh.F90:647
            {
                const int _n0 = (zmd2.upper(0)) - (zmd2.lower(0)) + 1;
                const int _n1 = (zmd2.upper(1)) - (zmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zmd2((zmd2.lower(0)) + _a0, (zmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:648
            {
                const int _n0 = (zlw2.upper(0)) - (zlw2.lower(0)) + 1;
                const int _n1 = (zlw2.upper(1)) - (zlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zlw2((zlw2.lower(0)) + _a0, (zlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:649
            {
                const int _n0 = (zup2.upper(0)) - (zup2.lower(0)) + 1;
                const int _n1 = (zup2.upper(1)) - (zup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zup2((zup2.lower(0)) + _a0, (zup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:650
            {
                const int _n0 = (zrh2.upper(0)) - (zrh2.lower(0)) + 1;
                const int _n1 = (zrh2.upper(1)) - (zrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrh2((zrh2.lower(0)) + _a0, (zrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:651
            {
                const int _n0 = (zsl2.upper(0)) - (zsl2.lower(0)) + 1;
                const int _n1 = (zsl2.upper(1)) - (zsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsl2((zsl2.lower(0)) + _a0, (zsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:652
            {
                const int _n0 = (zrp2.upper(0)) - (zrp2.lower(0)) + 1;
                const int _n1 = (zrp2.upper(1)) - (zrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zrp2((zrp2.lower(0)) + _a0, (zrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:653
            {
                const int _n0 = (zsp2.upper(0)) - (zsp2.lower(0)) + 1;
                const int _n1 = (zsp2.upper(1)) - (zsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zsp2((zsp2.lower(0)) + _a0, (zsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:655
            for (i = 1; i <= ni; i += 1) {
                // advvh.F90:656
                for (k = 1; k <= nk; k += 1) {
                    // advvh.F90:657
                    jac = ((hxil((2 * i)) * hetl(((2 * j) - 1))) * hzel((2 * k)));
                    // advvh.F90:659
                    thx = hxil((2 * i));
                    // advvh.F90:660
                    the = hetl(((2 * j) - 1));
                    // advvh.F90:662
                    thz = hzel(((2 * k) - 1));
                    // advvh.F90:663
                    tmu = (0.25e0 * ((((mu(i, (j - 1), (k - 1)) + mu(i, (j - 1), k)) + mu(i, j, (k - 1))) + mu(i, j, k))));
                    // advvh.F90:664
                    k0 = (((thx * the) / thz) * tmu);
                    // advvh.F90:666
                    thz = hzel(((2 * k) + 1));
                    // advvh.F90:667
                    tmu = (0.25e0 * ((((mu(i, (j - 1), k) + mu(i, (j - 1), (k + 1))) + mu(i, j, k)) + mu(i, j, (k + 1)))));
                    // advvh.F90:668
                    k1 = (((thx * the) / thz) * tmu);
                    // advvh.F90:670
                    tro = (((ro(i, (j - 1), k) + ro(i, j, k))) * 0.5e0);
                    // advvh.F90:671
                    lmd = ((bdt / tro) / jac);
                    // advvh.F90:673
                    zlw2(k, i) = ((-lmd) * k0);
                    // advvh.F90:674
                    zmd2(k, i) = (1.e0 + (lmd * ((k0 + k1))));
                    // advvh.F90:675
                    zup2(k, i) = ((-lmd) * k1);
                    // advvh.F90:676
                    zrh2(k, i) = trn(i, j, k);
                    // advvh.F90:677
                }
                // advvh.F90:678
            }
            // advvh.F90:680
            if ((ipd(3) == 0)) {
                // advvh.F90:681
                if ((my_south == MPI_PROC_NULL)) {
                    // advvh.F90:682
                    if ((ibc(5, 3) == 1)) {
                        // advvh.F90:683
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(1, (1) + _a0) = (zmd2(1, (1) + _a0) + (zlw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advvh.F90:684
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(1, (1) + _a0) = (zup2(1, (1) + _a0) + (zlw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advvh.F90:685
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:686
                    }
                    // advvh.F90:687
                }
                // advvh.F90:689
                if ((my_north == MPI_PROC_NULL)) {
                    // advvh.F90:690
                    if ((ibc(6, 3) == 1)) {
                        // advvh.F90:691
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zmd2(nk, (1) + _a0) = (zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * c1));
                            }
                        }
                        // advvh.F90:692
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zlw2(nk, (1) + _a0) = (zlw2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * c2));
                            }
                        }
                        // advvh.F90:693
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zup2(nk, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:694
                    }
                    // advvh.F90:695
                }
                // advvh.F90:698
                btdma_fw(nk, ni, zmd2, zlw2, zup2, zrh2, my_south, my_north);
                // advvh.F90:700
                btdma_bw(nk, ni, zmd2, zup2, zrh2, zsl2, my_south, my_north);
                // advvh.F90:701
            }
            // advvh.F90:703
            if ((ipd(3) == 1)) {
                // advvh.F90:705
                if ((kpz == 0)) {
                    // advvh.F90:706
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(1, (1) + _a0) = (-zlw2(1, (1) + _a0));
                        }
                    }
                    // advvh.F90:707
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advvh.F90:708
                } else if ((kpz == (npz - 1))) {
                    // advvh.F90:709
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zrp2(ndk, (1) + _a0) = (-zup2(ndk, (1) + _a0));
                        }
                    }
                    // advvh.F90:710
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zup2(ndk, (1) + _a0) = 0.e0;
                        }
                    }
                    // advvh.F90:711
                }
                // advvh.F90:713
                btdma_fw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zlw2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advvh.F90:717
                btdma_bw_p(ndk, ni, zmd2.section(Range(1, ndk), Range(1, ni)), zup2.section(Range(1, ndk), Range(1, ni)), zrh2.section(Range(1, ndk), Range(1, ni)), zrp2.section(Range(1, ndk), Range(1, ni)), zsl2.section(Range(1, ndk), Range(1, ni)), zsp2.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                // advvh.F90:721
                if ((npz >= 2)) {
                    // advvh.F90:723
                    if ((kpz == 0)) {
                        // advvh.F90:724
                        len_msg = ni;
                        // advvh.F90:726
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(1, (1) + _a0);
                            }
                        }
                        // advvh.F90:727
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 2) = zsp2(1, (1) + _a0);
                            }
                        }
                        // advvh.F90:729
                        ierr = f_mpi_send(smk, (len_msg * 2), MPI_DOUBLE, my_south, 1, comm3d);
                        // advvh.F90:730
                    }
                    // advvh.F90:732
                    if ((kpz == (npz - 1))) {
                        // advvh.F90:733
                        len_msg = ni;
                        // advvh.F90:735
                        ierr = f_mpi_recv(rmk, (len_msg * 2), MPI_DOUBLE, my_north, 1, comm3d, stat);
                        // advvh.F90:737
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * rmk((1) + _a0, 1))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * rmk((1) + _a0, 2))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                            }
                        }
                        // advvh.F90:743
                    }
                    // advvh.F90:745
                    ierr = MPI_Barrier(comm3d);
                    // advvh.F90:747
                    if ((kpz == (npz - 1))) {
                        // advvh.F90:748
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smk((1) + _a0, 1) = zsl2(nk, (1) + _a0);
                            }
                        }
                        // advvh.F90:749
                        len_msg = ni;
                        // advvh.F90:751
                        for (k = 0; k <= (npz - 2); k += 1) {
                            // advvh.F90:752
                            idto = ((((ipx * npy) * npz) + (jpy * npz)) + k);
                            // advvh.F90:753
                            itag = (myid + idto);
                            // advvh.F90:755
                            ierr = f_mpi_send(smk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advvh.F90:756
                        }
                        // advvh.F90:758
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmk((1) + _a0, 1) = smk((1) + _a0, 1);
                            }
                        }
                        // advvh.F90:759
                    } else {
                        // advvh.F90:760
                        idfr = ((((ipx * npy) * npz) + (jpy * npz)) + ((npz - 1)));
                        // advvh.F90:761
                        itag = (myid + idfr);
                        // advvh.F90:763
                        len_msg = ni;
                        // advvh.F90:765
                        ierr = f_mpi_recv(rmk.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advvh.F90:766
                    }
                    // advvh.F90:768
                    for (k = 1; k <= ndk; k += 1) {
                        // advvh.F90:769
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (rmk((1) + _a0, 1) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advvh.F90:770
                    }
                    // advvh.F90:772
                } else {
                    // advvh.F90:773
                    {
                        const int _n0 = (ni) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            zsl2(nk, (1) + _a0) = ((((zrh2(nk, (1) + _a0) - (zup2(nk, (1) + _a0) * zsl2(1, (1) + _a0))) - (zlw2(nk, (1) + _a0) * zsl2(ndk, (1) + _a0)))) / (((zmd2(nk, (1) + _a0) + (zup2(nk, (1) + _a0) * zsp2(1, (1) + _a0))) + (zlw2(nk, (1) + _a0) * zsp2(ndk, (1) + _a0)))));
                        }
                    }
                    // advvh.F90:780
                    for (k = 1; k <= ndk; k += 1) {
                        // advvh.F90:781
                        {
                            const int _n0 = (ni) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                zsl2(k, (1) + _a0) = (zsl2(k, (1) + _a0) + (zsl2(nk, (1) + _a0) * zsp2(k, (1) + _a0)));
                            }
                        }
                        // advvh.F90:782
                    }
                    // advvh.F90:783
                }
                // advvh.F90:784
            }
            // advvh.F90:786
            for (i = 1; i <= ni; i += 1) {
                // advvh.F90:787
                for (k = 1; k <= nk; k += 1) {
                    // advvh.F90:788
                    trn(i, j, k) = zsl2(k, i);
                    // advvh.F90:789
                }
                // advvh.F90:790
            }
            // advvh.F90:791
        }
        // advvh.F90:793
        for (k = 1; k <= nk; k += 1) {
            // advvh.F90:794
            {
                const int _n0 = (xmd2.upper(0)) - (xmd2.lower(0)) + 1;
                const int _n1 = (xmd2.upper(1)) - (xmd2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xmd2((xmd2.lower(0)) + _a0, (xmd2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:795
            {
                const int _n0 = (xlw2.upper(0)) - (xlw2.lower(0)) + 1;
                const int _n1 = (xlw2.upper(1)) - (xlw2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xlw2((xlw2.lower(0)) + _a0, (xlw2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:796
            {
                const int _n0 = (xup2.upper(0)) - (xup2.lower(0)) + 1;
                const int _n1 = (xup2.upper(1)) - (xup2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xup2((xup2.lower(0)) + _a0, (xup2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:797
            {
                const int _n0 = (xrh2.upper(0)) - (xrh2.lower(0)) + 1;
                const int _n1 = (xrh2.upper(1)) - (xrh2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrh2((xrh2.lower(0)) + _a0, (xrh2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:798
            {
                const int _n0 = (xsl2.upper(0)) - (xsl2.lower(0)) + 1;
                const int _n1 = (xsl2.upper(1)) - (xsl2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsl2((xsl2.lower(0)) + _a0, (xsl2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:799
            {
                const int _n0 = (xrp2.upper(0)) - (xrp2.lower(0)) + 1;
                const int _n1 = (xrp2.upper(1)) - (xrp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xrp2((xrp2.lower(0)) + _a0, (xrp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:800
            {
                const int _n0 = (xsp2.upper(0)) - (xsp2.lower(0)) + 1;
                const int _n1 = (xsp2.upper(1)) - (xsp2.lower(1)) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xsp2((xsp2.lower(0)) + _a0, (xsp2.lower(1)) + _a1) = 0.e0;
                    }
                }
            }
            // advvh.F90:802
            for (j = 1; j <= nj; j += 1) {
                // advvh.F90:803
                for (i = 1; i <= ni; i += 1) {
                    // advvh.F90:804
                    jac = ((hxil((2 * i)) * hetl(((2 * j) - 1))) * hzel((2 * k)));
                    // advvh.F90:806
                    the = hetl(((2 * j) - 1));
                    // advvh.F90:807
                    thz = hzel((2 * k));
                    // advvh.F90:809
                    thx = hxil(((2 * i) - 1));
                    // advvh.F90:810
                    tmu = (0.25e0 * ((((mu((i - 1), (j - 1), k) + mu((i - 1), j, k)) + mu(i, (j - 1), k)) + mu(i, j, k))));
                    // advvh.F90:811
                    k0 = (((the * thz) / thx) * tmu);
                    // advvh.F90:813
                    thx = hxil(((2 * i) + 1));
                    // advvh.F90:814
                    tmu = (0.25e0 * ((((mu(i, (j - 1), k) + mu(i, j, k)) + mu((i + 1), (j - 1), k)) + mu((i + 1), j, k))));
                    // advvh.F90:815
                    k1 = (((the * thz) / thx) * tmu);
                    // advvh.F90:817
                    tro = (((ro(i, (j - 1), k) + ro(i, j, k))) * 0.5e0);
                    // advvh.F90:818
                    lmd = ((bdt / tro) / jac);
                    // advvh.F90:820
                    xlw2(i, j) = ((-lmd) * k0);
                    // advvh.F90:821
                    xmd2(i, j) = (1.e0 + (lmd * ((k0 + k1))));
                    // advvh.F90:822
                    xup2(i, j) = ((-lmd) * k1);
                    // advvh.F90:823
                    xrh2(i, j) = trn(i, j, k);
                    // advvh.F90:824
                }
                // advvh.F90:825
            }
            // advvh.F90:827
            if ((ipd(1) == 0)) {
                // advvh.F90:828
                if ((my_back == MPI_PROC_NULL)) {
                    // advvh.F90:829
                    if ((ibc(1, 3) == 1)) {
                        // advvh.F90:830
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(1, (1) + _a0) = (xmd2(1, (1) + _a0) + (xlw2(1, (1) + _a0) * c1));
                            }
                        }
                        // advvh.F90:831
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(1, (1) + _a0) = (xup2(1, (1) + _a0) + (xlw2(1, (1) + _a0) * c2));
                            }
                        }
                        // advvh.F90:832
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(1, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:833
                    }
                    // advvh.F90:834
                }
                // advvh.F90:836
                if ((my_front == MPI_PROC_NULL)) {
                    // advvh.F90:837
                    if ((ibc(2, 3) == 1)) {
                        // advvh.F90:838
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xmd2(ni, (1) + _a0) = (xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * c1));
                            }
                        }
                        // advvh.F90:839
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xlw2(ni, (1) + _a0) = (xlw2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * c2));
                            }
                        }
                        // advvh.F90:840
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xup2(ni, (1) + _a0) = 0.e0;
                            }
                        }
                        // advvh.F90:841
                    }
                    // advvh.F90:842
                }
                // advvh.F90:845
                btdma_fw(ni, nj, xmd2, xlw2, xup2, xrh2, my_back, my_front);
                // advvh.F90:847
                btdma_bw(ni, nj, xmd2, xup2, xrh2, xsl2, my_back, my_front);
                // advvh.F90:848
            }
            // advvh.F90:850
            if ((ipd(1) == 1)) {
                // advvh.F90:852
                if ((ipx == 0)) {
                    // advvh.F90:853
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(1, (1) + _a0) = (-xlw2(1, (1) + _a0));
                        }
                    }
                    // advvh.F90:854
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xlw2(1, (1) + _a0) = 0.e0;
                        }
                    }
                    // advvh.F90:855
                } else if ((ipx == (npx - 1))) {
                    // advvh.F90:856
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xrp2(ndi, (1) + _a0) = (-xup2(ndi, (1) + _a0));
                        }
                    }
                    // advvh.F90:857
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xup2(ndi, (1) + _a0) = 0.e0;
                        }
                    }
                    // advvh.F90:858
                }
                // advvh.F90:860
                btdma_fw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xlw2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advvh.F90:864
                btdma_bw_p(ndi, nj, xmd2.section(Range(1, ndi), Range(1, nj)), xup2.section(Range(1, ndi), Range(1, nj)), xrh2.section(Range(1, ndi), Range(1, nj)), xrp2.section(Range(1, ndi), Range(1, nj)), xsl2.section(Range(1, ndi), Range(1, nj)), xsp2.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                // advvh.F90:868
                if ((npx >= 2)) {
                    // advvh.F90:870
                    if ((ipx == 0)) {
                        // advvh.F90:871
                        len_msg = nj;
                        // advvh.F90:873
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(1, (1) + _a0);
                            }
                        }
                        // advvh.F90:874
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 2) = xsp2(1, (1) + _a0);
                            }
                        }
                        // advvh.F90:876
                        ierr = f_mpi_send(smi, (len_msg * 2), MPI_DOUBLE, my_back, 1, comm3d);
                        // advvh.F90:877
                    }
                    // advvh.F90:879
                    if ((ipx == (npx - 1))) {
                        // advvh.F90:880
                        len_msg = nj;
                        // advvh.F90:882
                        ierr = f_mpi_recv(rmi, (len_msg * 2), MPI_DOUBLE, my_front, 1, comm3d, stat);
                        // advvh.F90:884
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * rmi((1) + _a0, 1))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * rmi((1) + _a0, 2))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                            }
                        }
                        // advvh.F90:890
                    }
                    // advvh.F90:892
                    ierr = MPI_Barrier(comm3d);
                    // advvh.F90:894
                    if ((ipx == (npx - 1))) {
                        // advvh.F90:895
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                smi((1) + _a0, 1) = xsl2(ni, (1) + _a0);
                            }
                        }
                        // advvh.F90:896
                        len_msg = nj;
                        // advvh.F90:898
                        for (i = 0; i <= (npx - 2); i += 1) {
                            // advvh.F90:899
                            idto = ((((i * npy) * npz) + (jpy * npz)) + kpz);
                            // advvh.F90:900
                            itag = (myid + idto);
                            // advvh.F90:902
                            ierr = f_mpi_send(smi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                            // advvh.F90:903
                        }
                        // advvh.F90:905
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                rmi((1) + _a0, 1) = smi((1) + _a0, 1);
                            }
                        }
                        // advvh.F90:906
                    } else {
                        // advvh.F90:907
                        idfr = ((((((npx - 1)) * npy) * npz) + (jpy * npz)) + kpz);
                        // advvh.F90:908
                        itag = (myid + idfr);
                        // advvh.F90:910
                        len_msg = nj;
                        // advvh.F90:912
                        ierr = f_mpi_recv(rmi.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                        // advvh.F90:913
                    }
                    // advvh.F90:915
                    for (i = 1; i <= ndi; i += 1) {
                        // advvh.F90:916
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (rmi((1) + _a0, 1) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advvh.F90:917
                    }
                    // advvh.F90:919
                } else {
                    // advvh.F90:920
                    {
                        const int _n0 = (nj) - (1) + 1;
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            xsl2(ni, (1) + _a0) = ((((xrh2(ni, (1) + _a0) - (xup2(ni, (1) + _a0) * xsl2(1, (1) + _a0))) - (xlw2(ni, (1) + _a0) * xsl2(ndi, (1) + _a0)))) / (((xmd2(ni, (1) + _a0) + (xup2(ni, (1) + _a0) * xsp2(1, (1) + _a0))) + (xlw2(ni, (1) + _a0) * xsp2(ndi, (1) + _a0)))));
                        }
                    }
                    // advvh.F90:927
                    for (i = 1; i <= ndi; i += 1) {
                        // advvh.F90:928
                        {
                            const int _n0 = (nj) - (1) + 1;
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                xsl2(i, (1) + _a0) = (xsl2(i, (1) + _a0) + (xsl2(ni, (1) + _a0) * xsp2(i, (1) + _a0)));
                            }
                        }
                        // advvh.F90:929
                    }
                    // advvh.F90:930
                }
                // advvh.F90:931
            }
            // advvh.F90:933
            for (j = 1; j <= nj; j += 1) {
                // advvh.F90:934
                for (i = 1; i <= ni; i += 1) {
                    // advvh.F90:935
                    trn(i, j, k) = xsl2(i, j);
                    // advvh.F90:936
                }
                // advvh.F90:937
            }
            // advvh.F90:938
        }
        // advvh.F90:939
    }
    // advvh.F90:941
    {
        const int _n0 = (ni) - (1) + 1;
        const int _n1 = (nj) - (1) + 1;
        const int _n2 = (nk) - (1) + 1;
        for (int _a2 = 0; _a2 < _n2; ++_a2) {
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, (1) + _a1, (1) + _a2) = (vy((1) + _a0, (1) + _a1, (1) + _a2) + trn((1) + _a0, (1) + _a1, (1) + _a2));
                }
            }
        }
    }
    // advvh.F90:943
    return ;
}
