// C++17 translation of lmn3d/src/modf_mg.F90.
#include "lmn3d.hpp"
namespace modf_mg {
    void mgs(FArray<double, 3> rhsp) {
        rhsp.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
        int i{};
        int j{};
        int k{};
        int bf{};
        int iv{};
        int il{};
        int ndi{};
        int ndj{};
        int ndk{};
        int ni{};
        int nj{};
        int nk{};
        int ixg{};
        int ixyg{};
        int kb{};
        int jb{};
        int is{};
        int ie{};
        double rsi{};
        double rsil{};
        double rsf{};
        double rsfl{};
        double sml{};
        double lrg{};
        // modf_mg.F90:48
        f_assign(rhs_mg, [&](std::size_t _i) { return 0.e0; });
        // modf_mg.F90:49
        f_assign(sol_mg, [&](std::size_t _i) { return 0.e0; });
        // modf_mg.F90:51
        ni = nxl;
        // modf_mg.F90:52
        nj = nyl;
        // modf_mg.F90:53
        nk = nzl;
        // modf_mg.F90:55
        is = (pmg(nlev) + 1);
        // modf_mg.F90:56
        ie = (pmg(nlev) + ijk(nlev));
        // modf_mg.F90:58
        ndi = ni;
        // modf_mg.F90:59
        ndj = nj;
        // modf_mg.F90:60
        ndk = nk;
        // modf_mg.F90:62
        if (((ipd(1) == 1) && (ipx == (npx - 1)))) {
            ndi = (ni - 1);
        }
        // modf_mg.F90:63
        if (((ipd(2) == 1) && (jpy == (npy - 1)))) {
            ndj = (nj - 1);
        }
        // modf_mg.F90:64
        if (((ipd(3) == 1) && (kpz == (npz - 1)))) {
            ndk = (nk - 1);
        }
        // modf_mg.F90:66
        ixyg = (((ni + 2)) * ((nj + 2)));
        // modf_mg.F90:67
        ixg = ((ni + 2));
        // modf_mg.F90:69
        for (k = 1; k <= nk; k += 1) {
            // modf_mg.F90:70
            kb = (k * ixyg);
            // modf_mg.F90:71
            for (j = 1; j <= nj; j += 1) {
                // modf_mg.F90:72
                jb = (j * ixg);
                // modf_mg.F90:73
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:74
                    bf = (((kb + jb) + ((i + 1))) + pmg(nlev));
                    // modf_mg.F90:76
                    rhs_mg(bf) = rhsp(i, j, k);
                    // modf_mg.F90:77
                    sol_mg(bf) = fi(i, j, k);
                    // modf_mg.F90:78
                }
                // modf_mg.F90:79
            }
            // modf_mg.F90:80
        }
        // modf_mg.F90:84
        ghost_bc(nlev, nig(nlev), njg(nlev), nkg(nlev));
        // modf_mg.F90:86
        rsil = 0.e0;
        // modf_mg.F90:88
        for (k = 1; k <= nk; k += 1) {
            // modf_mg.F90:89
            kb = (k * ixyg);
            // modf_mg.F90:90
            for (j = 1; j <= nj; j += 1) {
                // modf_mg.F90:91
                jb = (j * ixg);
                // modf_mg.F90:92
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:93
                    bf = (((kb + jb) + ((i + 1))) + pmg(nlev));
                    // modf_mg.F90:95
                    res_mg(bf) = (((((((lwx_mg(bf) * sol_mg((bf - 1))) + (upx_mg(bf) * sol_mg((bf + 1)))) + (lwy_mg(bf) * sol_mg((bf - ixg)))) + (upy_mg(bf) * sol_mg((bf + ixg)))) + (lwz_mg(bf) * sol_mg((bf - ixyg)))) + (upz_mg(bf) * sol_mg((bf + ixyg)))) + (dig_mg(bf) * sol_mg(bf)));
                    // modf_mg.F90:100
                    res_mg(bf) = (rhs_mg(bf) - res_mg(bf));
                    // modf_mg.F90:102
                    if ((rsil < std::abs(res_mg(bf)))) {
                        rsil = std::abs(res_mg(bf));
                    }
                    // modf_mg.F90:103
                }
                // modf_mg.F90:104
            }
            // modf_mg.F90:105
        }
        // modf_mg.F90:107
        ierr = MPI_Allreduce(f_ptr(rsil), f_ptr(rsi), 1, MPI_DOUBLE, MPI_MAX, comm3d);
        // modf_mg.F90:109
        rsdi = rsi;
        // modf_mg.F90:111
        iv = 1;
        // modf_mg.F90:112
        while (true) {
            // modf_mg.F90:114
            if ((smth == 1)) {
                // modf_mg.F90:115
                lgs_mg(ni, nj, nk, ndi, ndj, ndk, nlev, nud);
                // modf_mg.F90:116
            } else if ((smth == 2)) {
                // modf_mg.F90:117
                pgs_mg(nlev, nud);
                // modf_mg.F90:118
            } else if ((smth == 3)) {
                // modf_mg.F90:119
                srj2_mg(is, ie, nlev, nud);
                // modf_mg.F90:120
            } else {
                // modf_mg.F90:121
                srj3_mg(is, ie, nlev, nud);
                // modf_mg.F90:122
            }
            // modf_mg.F90:124
            for (il = (nlev - 1); il >= 1; il += (-1)) {
                // modf_mg.F90:125
                rstr_mg(il);
                // modf_mg.F90:126
            }
            // modf_mg.F90:128
            for (il = 1; il <= (nlev - 1); il += 1) {
                // modf_mg.F90:129
                itpl_mg(il);
                // modf_mg.F90:130
            }
            // modf_mg.F90:132
            rsfl = 0.e0;
            // modf_mg.F90:133
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:134
                kb = (k * ixyg);
                // modf_mg.F90:135
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:136
                    jb = (j * ((ni + 2)));
                    // modf_mg.F90:137
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:138
                        bf = (((kb + jb) + ((i + 1))) + pmg(nlev));
                        // modf_mg.F90:140
                        if ((rsfl < std::abs(res_mg(bf)))) {
                            rsfl = std::abs(res_mg(bf));
                        }
                        // modf_mg.F90:141
                    }
                    // modf_mg.F90:142
                }
                // modf_mg.F90:143
            }
            // modf_mg.F90:145
            ierr = MPI_Allreduce(f_ptr(rsfl), f_ptr(rsf), 1, MPI_DOUBLE, MPI_MAX, comm3d);
            // modf_mg.F90:147
            rsdf = rsf;
            // modf_mg.F90:148
            if (((rsf / rsi) <= rerp)) {
                // modf_mg.F90:149
                break;
                // modf_mg.F90:150
            }
            // modf_mg.F90:152
            if (((rsf <= 1.e-20) || (rsf >= 1.e10))) {
                // modf_mg.F90:153
                if ((myid == 0)) {
                    {
                        std::vector<FValue> _vals;
                        f_values(_vals, std::string("  rsf too large/small"));
                        f_write(uinf, std::string("(a21)"), _vals);
                    }
                }
                // modf_mg.F90:155
                ierr = MPI_Finalize();
                // modf_mg.F90:156
                std::exit(0);
                // modf_mg.F90:157
            }
            // modf_mg.F90:159
            if ((iv >= maxv)) {
                // modf_mg.F90:160
                if ((myid == 0)) {
                    {
                        std::vector<FValue> _vals;
                        f_values(_vals, std::string("  iter fail"));
                        f_write(uinf, std::string("(a11)"), _vals);
                    }
                }
                // modf_mg.F90:162
                ierr = MPI_Finalize();
                // modf_mg.F90:163
                std::exit(0);
                // modf_mg.F90:164
            }
            // modf_mg.F90:166
            iv = (iv + 1);
            // modf_mg.F90:167
        }
        // modf_mg.F90:169
        vlp = iv;
        // modf_mg.F90:171
        for (k = 0; k <= (nk + 1); k += 1) {
            // modf_mg.F90:172
            kb = (k * ixyg);
            // modf_mg.F90:173
            for (j = 0; j <= (nj + 1); j += 1) {
                // modf_mg.F90:174
                jb = (j * ((ni + 2)));
                // modf_mg.F90:175
                for (i = 0; i <= (ni + 1); i += 1) {
                    // modf_mg.F90:176
                    bf = (((kb + jb) + ((i + 1))) + pmg(nlev));
                    // modf_mg.F90:178
                    fi(i, j, k) = sol_mg(bf);
                    // modf_mg.F90:179
                }
                // modf_mg.F90:180
            }
            // modf_mg.F90:181
        }
        // modf_mg.F90:183
        return ;
    }
    void mg_alloc(int ista) {
        int il{};
        // modf_mg.F90:212
        if ((ista == 0)) {
            // modf_mg.F90:213
            nig(nlev) = nxl;
            // modf_mg.F90:214
            njg(nlev) = nyl;
            // modf_mg.F90:215
            nkg(nlev) = nzl;
            // modf_mg.F90:217
            ijk(nlev) = ((((nig(nlev) + 2)) * ((njg(nlev) + 2))) * ((nkg(nlev) + 2)));
            // modf_mg.F90:219
            ijkif(nlev, 1) = ((((nig(nlev) + 1)) * njg(nlev)) * nkg(nlev));
            // modf_mg.F90:220
            ijkif(nlev, 2) = ((((njg(nlev) + 1)) * nkg(nlev)) * nig(nlev));
            // modf_mg.F90:221
            ijkif(nlev, 3) = ((((nkg(nlev) + 1)) * nig(nlev)) * njg(nlev));
            // modf_mg.F90:223
            ncmg = ijk(nlev);
            // modf_mg.F90:224
            f_assign(ncmgif.section(Range(1, 3)), [&](std::size_t _i) { return ijkif.section(nlev, Range(1, 3)).flat(_i); });
            // modf_mg.F90:226
            for (il = (nlev - 1); il >= 1; il += (-1)) {
                // modf_mg.F90:227
                nig(il) = (nig((il + 1)) / 2);
                // modf_mg.F90:228
                njg(il) = (njg((il + 1)) / 2);
                // modf_mg.F90:229
                nkg(il) = (nkg((il + 1)) / 2);
                // modf_mg.F90:231
                ijk(il) = ((((nig(il) + 2)) * ((njg(il) + 2))) * ((nkg(il) + 2)));
                // modf_mg.F90:232
                ncmg = (ncmg + ijk(il));
                // modf_mg.F90:234
                ijkif(il, 1) = ((((nig(il) + 1)) * njg(il)) * nkg(il));
                // modf_mg.F90:235
                ijkif(il, 2) = ((((njg(il) + 1)) * nkg(il)) * nig(il));
                // modf_mg.F90:236
                ijkif(il, 3) = ((((nkg(il) + 1)) * nig(il)) * njg(il));
                // modf_mg.F90:238
                f_assign(ncmgif.section(Range(1, 3)), [&](std::size_t _i) { return (ncmgif.section(Range(1, 3)).flat(_i) + ijkif.section(il, Range(1, 3)).flat(_i)); });
                // modf_mg.F90:239
            }
            // modf_mg.F90:241
            lwz_mg.allocate({{{1, ncmg}}});
            // modf_mg.F90:242
            lwy_mg.allocate({{{1, ncmg}}});
            // modf_mg.F90:243
            lwx_mg.allocate({{{1, ncmg}}});
            // modf_mg.F90:244
            dig_mg.allocate({{{1, ncmg}}});
            // modf_mg.F90:245
            upx_mg.allocate({{{1, ncmg}}});
            // modf_mg.F90:246
            upy_mg.allocate({{{1, ncmg}}});
            // modf_mg.F90:247
            upz_mg.allocate({{{1, ncmg}}});
            // modf_mg.F90:249
            sol_mg.allocate({{{1, ncmg}}});
            // modf_mg.F90:250
            rhs_mg.allocate({{{1, ncmg}}});
            // modf_mg.F90:251
            res_mg.allocate({{{1, ncmg}}});
            // modf_mg.F90:253
            pmg(1) = 0;
            // modf_mg.F90:255
            pmgif(1, 1) = 0;
            // modf_mg.F90:256
            pmgif(1, 2) = 0;
            // modf_mg.F90:257
            pmgif(1, 3) = 0;
            // modf_mg.F90:259
            for (il = 2; il <= nlev; il += 1) {
                // modf_mg.F90:260
                pmg(il) = (pmg((il - 1)) + ijk((il - 1)));
                // modf_mg.F90:262
                pmgif(il, 1) = (pmgif((il - 1), 1) + ijkif((il - 1), 1));
                // modf_mg.F90:263
                pmgif(il, 2) = (pmgif((il - 1), 2) + ijkif((il - 1), 2));
                // modf_mg.F90:264
                pmgif(il, 3) = (pmgif((il - 1), 3) + ijkif((il - 1), 3));
                // modf_mg.F90:265
            }
            // modf_mg.F90:266
        }
        // modf_mg.F90:268
        if ((ista == 1)) {
            // modf_mg.F90:269
            lwx_mg.deallocate();
            // modf_mg.F90:270
            lwy_mg.deallocate();
            // modf_mg.F90:271
            lwz_mg.deallocate();
            // modf_mg.F90:272
            dig_mg.deallocate();
            // modf_mg.F90:273
            upx_mg.deallocate();
            // modf_mg.F90:274
            upy_mg.deallocate();
            // modf_mg.F90:275
            upz_mg.deallocate();
            // modf_mg.F90:277
            sol_mg.deallocate();
            // modf_mg.F90:278
            rhs_mg.deallocate();
            // modf_mg.F90:279
            res_mg.deallocate();
            // modf_mg.F90:280
        }
        // modf_mg.F90:282
        return ;
    }
    void coef_ob_mg(int nfx, int nfy, int nfz) {
        int xy{};
        int xyf{};
        int xy_x{};
        int xy_y{};
        int xy_z{};
        int ka{};
        int kax{};
        int kay{};
        int kaz{};
        int kka{};
        int ja{};
        int jax{};
        int jay{};
        int jaz{};
        int jja{};
        int i{};
        int ii{};
        int j{};
        int jj{};
        int k{};
        int kk{};
        int af{};
        int bf1{};
        int bf2{};
        int bf3{};
        int bf4{};
        int il{};
        double dxi2_mg{};
        double det2_mg{};
        double dze2_mg{};
        FArray<double, 1> rx_mg({{{1, nfx}}});
        FArray<double, 1> ry_mg({{{1, nfy}}});
        FArray<double, 1> rz_mg({{{1, nfz}}});
        FArray<double, 1> dgx_mg({{{1, ncmg}}});
        FArray<double, 1> dgy_mg({{{1, ncmg}}});
        FArray<double, 1> dgz_mg({{{1, ncmg}}});
        // modf_mg.F90:310
        xy = (((nxl + 1)) * nyl);
        // modf_mg.F90:312
        for (k = 1; k <= nzl; k += 1) {
            // modf_mg.F90:313
            ka = (((k - 1)) * xy);
            // modf_mg.F90:314
            for (j = 1; j <= nyl; j += 1) {
                // modf_mg.F90:315
                ja = (((j - 1)) * ((nxl + 1)));
                // modf_mg.F90:316
                for (i = 1; i <= (nxl + 1); i += 1) {
                    // modf_mg.F90:317
                    af = (((ka + ja) + i) + pmgif(nlev, 1));
                    // modf_mg.F90:318
                    rx_mg(af) = ((hetl((2 * j)) * hzel((2 * k))) / hxil(((2 * i) - 1)));
                    // modf_mg.F90:319
                }
                // modf_mg.F90:320
            }
            // modf_mg.F90:321
        }
        // modf_mg.F90:323
        xy = (nxl * ((nyl + 1)));
        // modf_mg.F90:325
        for (k = 1; k <= nzl; k += 1) {
            // modf_mg.F90:326
            ka = (((k - 1)) * xy);
            // modf_mg.F90:327
            for (j = 1; j <= (nyl + 1); j += 1) {
                // modf_mg.F90:328
                ja = (((j - 1)) * nxl);
                // modf_mg.F90:329
                for (i = 1; i <= nxl; i += 1) {
                    // modf_mg.F90:330
                    af = (((ka + ja) + i) + pmgif(nlev, 2));
                    // modf_mg.F90:331
                    ry_mg(af) = ((hzel((2 * k)) * hxil((2 * i))) / hetl(((2 * j) - 1)));
                    // modf_mg.F90:332
                }
                // modf_mg.F90:333
            }
            // modf_mg.F90:334
        }
        // modf_mg.F90:336
        xy = (nxl * nyl);
        // modf_mg.F90:338
        for (k = 1; k <= (nzl + 1); k += 1) {
            // modf_mg.F90:339
            ka = (((k - 1)) * xy);
            // modf_mg.F90:340
            for (j = 1; j <= nyl; j += 1) {
                // modf_mg.F90:341
                ja = (((j - 1)) * nxl);
                // modf_mg.F90:342
                for (i = 1; i <= nxl; i += 1) {
                    // modf_mg.F90:343
                    af = (((ka + ja) + i) + pmgif(nlev, 3));
                    // modf_mg.F90:344
                    rz_mg(af) = ((hxil((2 * i)) * hetl((2 * j))) / hzel(((2 * k) - 1)));
                    // modf_mg.F90:345
                }
                // modf_mg.F90:346
            }
            // modf_mg.F90:347
        }
        // modf_mg.F90:349
        for (il = (nlev - 1); il >= 1; il += (-1)) {
            // modf_mg.F90:351
            xy = (((nig(il) + 1)) * njg(il));
            // modf_mg.F90:352
            xyf = (((nig((il + 1)) + 1)) * njg((il + 1)));
            // modf_mg.F90:354
            for (k = 1; k <= nkg(il); k += 1) {
                // modf_mg.F90:355
                ka = (((k - 1)) * xy);
                // modf_mg.F90:356
                kk = (2 * k);
                // modf_mg.F90:357
                kka = (((kk - 1)) * xyf);
                // modf_mg.F90:358
                for (j = 1; j <= njg(il); j += 1) {
                    // modf_mg.F90:359
                    ja = (((j - 1)) * ((nig(il) + 1)));
                    // modf_mg.F90:360
                    jj = (2 * j);
                    // modf_mg.F90:361
                    jja = (((jj - 1)) * ((nig((il + 1)) + 1)));
                    // modf_mg.F90:362
                    for (i = 1; i <= (nig(il) + 1); i += 1) {
                        // modf_mg.F90:363
                        af = (((ka + ja) + i) + pmgif(il, 1));
                        // modf_mg.F90:364
                        ii = ((2 * i) - 1);
                        // modf_mg.F90:366
                        bf1 = (((kka + jja) + ii) + pmgif((il + 1), 1));
                        // modf_mg.F90:367
                        bf2 = (bf1 - xyf);
                        // modf_mg.F90:368
                        bf3 = (bf1 - ((nig((il + 1)) + 1)));
                        // modf_mg.F90:369
                        bf4 = ((bf1 - xyf) - ((nig((il + 1)) + 1)));
                        // modf_mg.F90:371
                        rx_mg(af) = (0.25e0 * ((((rx_mg(bf1) + rx_mg(bf2)) + rx_mg(bf3)) + rx_mg(bf4))));
                        // modf_mg.F90:372
                    }
                    // modf_mg.F90:373
                }
                // modf_mg.F90:374
            }
            // modf_mg.F90:376
            xy = (nig(il) * ((njg(il) + 1)));
            // modf_mg.F90:377
            xyf = (nig((il + 1)) * ((njg((il + 1)) + 1)));
            // modf_mg.F90:379
            for (k = 1; k <= nkg(il); k += 1) {
                // modf_mg.F90:380
                ka = (((k - 1)) * xy);
                // modf_mg.F90:381
                kk = (2 * k);
                // modf_mg.F90:382
                kka = (((kk - 1)) * xyf);
                // modf_mg.F90:383
                for (j = 1; j <= (njg(il) + 1); j += 1) {
                    // modf_mg.F90:384
                    ja = (((j - 1)) * nig(il));
                    // modf_mg.F90:385
                    jj = ((2 * j) - 1);
                    // modf_mg.F90:386
                    jja = (((jj - 1)) * nig((il + 1)));
                    // modf_mg.F90:387
                    for (i = 1; i <= nig(il); i += 1) {
                        // modf_mg.F90:388
                        af = (((ka + ja) + i) + pmgif(il, 2));
                        // modf_mg.F90:389
                        ii = (2 * i);
                        // modf_mg.F90:391
                        bf1 = (((kka + jja) + ii) + pmgif((il + 1), 2));
                        // modf_mg.F90:392
                        bf2 = (bf1 - xyf);
                        // modf_mg.F90:393
                        bf3 = (bf1 - 1);
                        // modf_mg.F90:394
                        bf4 = ((bf1 - xyf) - 1);
                        // modf_mg.F90:396
                        ry_mg(af) = (0.25e0 * ((((ry_mg(bf1) + ry_mg(bf2)) + ry_mg(bf3)) + ry_mg(bf4))));
                        // modf_mg.F90:397
                    }
                    // modf_mg.F90:398
                }
                // modf_mg.F90:399
            }
            // modf_mg.F90:401
            xy = (nig(il) * njg(il));
            // modf_mg.F90:402
            xyf = (nig((il + 1)) * njg((il + 1)));
            // modf_mg.F90:404
            for (k = 1; k <= (nkg(il) + 1); k += 1) {
                // modf_mg.F90:405
                ka = (((k - 1)) * xy);
                // modf_mg.F90:406
                kk = ((2 * k) - 1);
                // modf_mg.F90:407
                kka = (((kk - 1)) * xyf);
                // modf_mg.F90:408
                for (j = 1; j <= njg(il); j += 1) {
                    // modf_mg.F90:409
                    ja = (((j - 1)) * nig(il));
                    // modf_mg.F90:410
                    jj = (2 * j);
                    // modf_mg.F90:411
                    jja = (((jj - 1)) * nig((il + 1)));
                    // modf_mg.F90:412
                    for (i = 1; i <= nig(il); i += 1) {
                        // modf_mg.F90:413
                        af = (((ka + ja) + i) + pmgif(il, 3));
                        // modf_mg.F90:414
                        ii = (2 * i);
                        // modf_mg.F90:416
                        bf1 = (((kka + jja) + ii) + pmgif((il + 1), 3));
                        // modf_mg.F90:417
                        bf2 = (bf1 - nig((il + 1)));
                        // modf_mg.F90:418
                        bf3 = (bf1 - 1);
                        // modf_mg.F90:419
                        bf4 = ((bf1 - nig((il + 1))) - 1);
                        // modf_mg.F90:421
                        rz_mg(af) = (0.25e0 * ((((rz_mg(bf1) + rz_mg(bf2)) + rz_mg(bf3)) + rz_mg(bf4))));
                        // modf_mg.F90:422
                    }
                    // modf_mg.F90:423
                }
                // modf_mg.F90:424
            }
            // modf_mg.F90:425
        }
        // modf_mg.F90:427
        for (il = 1; il <= nlev; il += 1) {
            // modf_mg.F90:428
            dxi2_mg = static_cast<double>(std::pow(4, ((nlev - il))));
            // modf_mg.F90:429
            det2_mg = static_cast<double>(std::pow(4, ((nlev - il))));
            // modf_mg.F90:430
            dze2_mg = static_cast<double>(std::pow(4, ((nlev - il))));
            // modf_mg.F90:432
            xy = (((nig(il) + 2)) * ((njg(il) + 2)));
            // modf_mg.F90:434
            xy_z = (nig(il) * njg(il));
            // modf_mg.F90:435
            xy_y = (nig(il) * ((njg(il) + 1)));
            // modf_mg.F90:436
            xy_x = (((nig(il) + 1)) * njg(il));
            // modf_mg.F90:440
            for (k = 1; k <= nkg(il); k += 1) {
                // modf_mg.F90:441
                ka = (k * xy);
                // modf_mg.F90:442
                kaz = (((k - 1)) * xy_z);
                // modf_mg.F90:443
                kay = (((k - 1)) * xy_y);
                // modf_mg.F90:444
                kax = (((k - 1)) * xy_x);
                // modf_mg.F90:445
                for (j = 1; j <= njg(il); j += 1) {
                    // modf_mg.F90:446
                    ja = (j * ((nig(il) + 2)));
                    // modf_mg.F90:447
                    jaz = (((j - 1)) * nig(il));
                    // modf_mg.F90:448
                    jay = jaz;
                    // modf_mg.F90:449
                    jax = (jaz + ((j - 1)));
                    // modf_mg.F90:450
                    for (i = 1; i <= nig(il); i += 1) {
                        // modf_mg.F90:451
                        af = (((ka + ja) + ((i + 1))) + pmg(il));
                        // modf_mg.F90:453
                        bf1 = (((kax + jax) + i) + pmgif(il, 1));
                        // modf_mg.F90:454
                        bf2 = (bf1 + 1);
                        // modf_mg.F90:456
                        lwx_mg(af) = ((-rx_mg(bf1)) / dxi2_mg);
                        // modf_mg.F90:457
                        dgx_mg(af) = (((rx_mg(bf1) + rx_mg(bf2))) / dxi2_mg);
                        // modf_mg.F90:458
                        upx_mg(af) = ((-rx_mg(bf2)) / dxi2_mg);
                        // modf_mg.F90:460
                        bf1 = (((kay + jay) + i) + pmgif(il, 2));
                        // modf_mg.F90:461
                        bf2 = (bf1 + nig(il));
                        // modf_mg.F90:463
                        lwy_mg(af) = ((-ry_mg(bf1)) / det2_mg);
                        // modf_mg.F90:464
                        dgy_mg(af) = (((ry_mg(bf1) + ry_mg(bf2))) / det2_mg);
                        // modf_mg.F90:465
                        upy_mg(af) = ((-ry_mg(bf2)) / det2_mg);
                        // modf_mg.F90:467
                        bf1 = (((kaz + jaz) + i) + pmgif(il, 3));
                        // modf_mg.F90:468
                        bf2 = (bf1 + xy_z);
                        // modf_mg.F90:470
                        lwz_mg(af) = ((-rz_mg(bf1)) / dze2_mg);
                        // modf_mg.F90:471
                        dgz_mg(af) = (((rz_mg(bf1) + rz_mg(bf2))) / dze2_mg);
                        // modf_mg.F90:472
                        upz_mg(af) = ((-rz_mg(bf2)) / dze2_mg);
                        // modf_mg.F90:474
                        dig_mg(af) = ((dgx_mg(af) + dgy_mg(af)) + dgz_mg(af));
                        // modf_mg.F90:475
                    }
                    // modf_mg.F90:476
                }
                // modf_mg.F90:477
            }
            // modf_mg.F90:478
        }
        // modf_mg.F90:480
        return ;
    }
    void coef_nob_mg(int nfx, int nfy, int nfz) {
        int xy{};
        int xyf{};
        int xy_x{};
        int xy_y{};
        int xy_z{};
        int ka{};
        int kax{};
        int kay{};
        int kaz{};
        int kka{};
        int ja{};
        int jax{};
        int jay{};
        int jaz{};
        int jja{};
        int i{};
        int ii{};
        int j{};
        int jj{};
        int k{};
        int kk{};
        int af{};
        int bf1{};
        int bf2{};
        int bf3{};
        int bf4{};
        int il{};
        double dxi2_mg{};
        double det2_mg{};
        double dze2_mg{};
        FArray<double, 1> rx_mg({{{1, nfx}}});
        FArray<double, 1> ry_mg({{{1, nfy}}});
        FArray<double, 1> rz_mg({{{1, nfz}}});
        FArray<double, 1> dgx_mg({{{1, ncmg}}});
        FArray<double, 1> dgy_mg({{{1, ncmg}}});
        FArray<double, 1> dgz_mg({{{1, ncmg}}});
        // modf_mg.F90:508
        xy = (((nxl + 1)) * nyl);
        // modf_mg.F90:510
        for (k = 1; k <= nzl; k += 1) {
            // modf_mg.F90:511
            ka = (((k - 1)) * xy);
            // modf_mg.F90:512
            for (j = 1; j <= nyl; j += 1) {
                // modf_mg.F90:513
                ja = (((j - 1)) * ((nxl + 1)));
                // modf_mg.F90:514
                for (i = 1; i <= (nxl + 1); i += 1) {
                    // modf_mg.F90:515
                    af = (((ka + ja) + i) + pmgif(nlev, 1));
                    // modf_mg.F90:516
                    rx_mg(af) = (((hetl((2 * j)) * hzel((2 * k))) / hxil(((2 * i) - 1))) * ((2.e0 / ((ro((i - 1), j, k) + ro(i, j, k))))));
                    // modf_mg.F90:518
                }
                // modf_mg.F90:519
            }
            // modf_mg.F90:520
        }
        // modf_mg.F90:522
        xy = (nxl * ((nyl + 1)));
        // modf_mg.F90:524
        for (k = 1; k <= nzl; k += 1) {
            // modf_mg.F90:525
            ka = (((k - 1)) * xy);
            // modf_mg.F90:526
            for (j = 1; j <= (nyl + 1); j += 1) {
                // modf_mg.F90:527
                ja = (((j - 1)) * nxl);
                // modf_mg.F90:528
                for (i = 1; i <= nxl; i += 1) {
                    // modf_mg.F90:529
                    af = (((ka + ja) + i) + pmgif(nlev, 2));
                    // modf_mg.F90:530
                    ry_mg(af) = (((hzel((2 * k)) * hxil((2 * i))) / hetl(((2 * j) - 1))) * ((2.e0 / ((ro(i, (j - 1), k) + ro(i, j, k))))));
                    // modf_mg.F90:532
                }
                // modf_mg.F90:533
            }
            // modf_mg.F90:534
        }
        // modf_mg.F90:536
        xy = (nxl * nyl);
        // modf_mg.F90:538
        for (k = 1; k <= (nzl + 1); k += 1) {
            // modf_mg.F90:539
            ka = (((k - 1)) * xy);
            // modf_mg.F90:540
            for (j = 1; j <= nyl; j += 1) {
                // modf_mg.F90:541
                ja = (((j - 1)) * nxl);
                // modf_mg.F90:542
                for (i = 1; i <= nxl; i += 1) {
                    // modf_mg.F90:543
                    af = (((ka + ja) + i) + pmgif(nlev, 3));
                    // modf_mg.F90:544
                    rz_mg(af) = (((hxil((2 * i)) * hetl((2 * j))) / hzel(((2 * k) - 1))) * ((2.e0 / ((ro(i, j, (k - 1)) + ro(i, j, k))))));
                    // modf_mg.F90:546
                }
                // modf_mg.F90:547
            }
            // modf_mg.F90:548
        }
        // modf_mg.F90:550
        for (il = (nlev - 1); il >= 1; il += (-1)) {
            // modf_mg.F90:552
            xy = (((nig(il) + 1)) * njg(il));
            // modf_mg.F90:553
            xyf = (((nig((il + 1)) + 1)) * njg((il + 1)));
            // modf_mg.F90:555
            for (k = 1; k <= nkg(il); k += 1) {
                // modf_mg.F90:556
                ka = (((k - 1)) * xy);
                // modf_mg.F90:557
                kk = (2 * k);
                // modf_mg.F90:558
                kka = (((kk - 1)) * xyf);
                // modf_mg.F90:559
                for (j = 1; j <= njg(il); j += 1) {
                    // modf_mg.F90:560
                    ja = (((j - 1)) * ((nig(il) + 1)));
                    // modf_mg.F90:561
                    jj = (2 * j);
                    // modf_mg.F90:562
                    jja = (((jj - 1)) * ((nig((il + 1)) + 1)));
                    // modf_mg.F90:563
                    for (i = 1; i <= (nig(il) + 1); i += 1) {
                        // modf_mg.F90:564
                        af = (((ka + ja) + i) + pmgif(il, 1));
                        // modf_mg.F90:565
                        ii = ((2 * i) - 1);
                        // modf_mg.F90:567
                        bf1 = (((kka + jja) + ii) + pmgif((il + 1), 1));
                        // modf_mg.F90:568
                        bf2 = (bf1 - xyf);
                        // modf_mg.F90:569
                        bf3 = (bf1 - ((nig((il + 1)) + 1)));
                        // modf_mg.F90:570
                        bf4 = ((bf1 - xyf) - ((nig((il + 1)) + 1)));
                        // modf_mg.F90:572
                        rx_mg(af) = (0.25e0 * ((((rx_mg(bf1) + rx_mg(bf2)) + rx_mg(bf3)) + rx_mg(bf4))));
                        // modf_mg.F90:573
                    }
                    // modf_mg.F90:574
                }
                // modf_mg.F90:575
            }
            // modf_mg.F90:577
            xy = (nig(il) * ((njg(il) + 1)));
            // modf_mg.F90:578
            xyf = (nig((il + 1)) * ((njg((il + 1)) + 1)));
            // modf_mg.F90:580
            for (k = 1; k <= nkg(il); k += 1) {
                // modf_mg.F90:581
                ka = (((k - 1)) * xy);
                // modf_mg.F90:582
                kk = (2 * k);
                // modf_mg.F90:583
                kka = (((kk - 1)) * xyf);
                // modf_mg.F90:584
                for (j = 1; j <= (njg(il) + 1); j += 1) {
                    // modf_mg.F90:585
                    ja = (((j - 1)) * nig(il));
                    // modf_mg.F90:586
                    jj = ((2 * j) - 1);
                    // modf_mg.F90:587
                    jja = (((jj - 1)) * nig((il + 1)));
                    // modf_mg.F90:588
                    for (i = 1; i <= nig(il); i += 1) {
                        // modf_mg.F90:589
                        af = (((ka + ja) + i) + pmgif(il, 2));
                        // modf_mg.F90:590
                        ii = (2 * i);
                        // modf_mg.F90:592
                        bf1 = (((kka + jja) + ii) + pmgif((il + 1), 2));
                        // modf_mg.F90:593
                        bf2 = (bf1 - xyf);
                        // modf_mg.F90:594
                        bf3 = (bf1 - 1);
                        // modf_mg.F90:595
                        bf4 = ((bf1 - xyf) - 1);
                        // modf_mg.F90:597
                        ry_mg(af) = (0.25e0 * ((((ry_mg(bf1) + ry_mg(bf2)) + ry_mg(bf3)) + ry_mg(bf4))));
                        // modf_mg.F90:598
                    }
                    // modf_mg.F90:599
                }
                // modf_mg.F90:600
            }
            // modf_mg.F90:602
            xy = (nig(il) * njg(il));
            // modf_mg.F90:603
            xyf = (nig((il + 1)) * njg((il + 1)));
            // modf_mg.F90:605
            for (k = 1; k <= (nkg(il) + 1); k += 1) {
                // modf_mg.F90:606
                ka = (((k - 1)) * xy);
                // modf_mg.F90:607
                kk = ((2 * k) - 1);
                // modf_mg.F90:608
                kka = (((kk - 1)) * xyf);
                // modf_mg.F90:609
                for (j = 1; j <= njg(il); j += 1) {
                    // modf_mg.F90:610
                    ja = (((j - 1)) * nig(il));
                    // modf_mg.F90:611
                    jj = (2 * j);
                    // modf_mg.F90:612
                    jja = (((jj - 1)) * nig((il + 1)));
                    // modf_mg.F90:613
                    for (i = 1; i <= nig(il); i += 1) {
                        // modf_mg.F90:614
                        af = (((ka + ja) + i) + pmgif(il, 3));
                        // modf_mg.F90:615
                        ii = (2 * i);
                        // modf_mg.F90:617
                        bf1 = (((kka + jja) + ii) + pmgif((il + 1), 3));
                        // modf_mg.F90:618
                        bf2 = (bf1 - nig((il + 1)));
                        // modf_mg.F90:619
                        bf3 = (bf1 - 1);
                        // modf_mg.F90:620
                        bf4 = ((bf1 - nig((il + 1))) - 1);
                        // modf_mg.F90:622
                        rz_mg(af) = (0.25e0 * ((((rz_mg(bf1) + rz_mg(bf2)) + rz_mg(bf3)) + rz_mg(bf4))));
                        // modf_mg.F90:623
                    }
                    // modf_mg.F90:624
                }
                // modf_mg.F90:625
            }
            // modf_mg.F90:626
        }
        // modf_mg.F90:628
        for (il = 1; il <= nlev; il += 1) {
            // modf_mg.F90:629
            dxi2_mg = static_cast<double>(std::pow(4, ((nlev - il))));
            // modf_mg.F90:630
            det2_mg = static_cast<double>(std::pow(4, ((nlev - il))));
            // modf_mg.F90:631
            dze2_mg = static_cast<double>(std::pow(4, ((nlev - il))));
            // modf_mg.F90:633
            xy = (((nig(il) + 2)) * ((njg(il) + 2)));
            // modf_mg.F90:635
            xy_z = (nig(il) * njg(il));
            // modf_mg.F90:636
            xy_y = (nig(il) * ((njg(il) + 1)));
            // modf_mg.F90:637
            xy_x = (((nig(il) + 1)) * njg(il));
            // modf_mg.F90:641
            for (k = 1; k <= nkg(il); k += 1) {
                // modf_mg.F90:642
                ka = (k * xy);
                // modf_mg.F90:643
                kaz = (((k - 1)) * xy_z);
                // modf_mg.F90:644
                kay = (((k - 1)) * xy_y);
                // modf_mg.F90:645
                kax = (((k - 1)) * xy_x);
                // modf_mg.F90:646
                for (j = 1; j <= njg(il); j += 1) {
                    // modf_mg.F90:647
                    ja = (j * ((nig(il) + 2)));
                    // modf_mg.F90:648
                    jaz = (((j - 1)) * nig(il));
                    // modf_mg.F90:649
                    jay = jaz;
                    // modf_mg.F90:650
                    jax = (jaz + ((j - 1)));
                    // modf_mg.F90:651
                    for (i = 1; i <= nig(il); i += 1) {
                        // modf_mg.F90:652
                        af = (((ka + ja) + ((i + 1))) + pmg(il));
                        // modf_mg.F90:654
                        bf1 = (((kax + jax) + i) + pmgif(il, 1));
                        // modf_mg.F90:655
                        bf2 = (bf1 + 1);
                        // modf_mg.F90:657
                        lwx_mg(af) = ((-rx_mg(bf1)) / dxi2_mg);
                        // modf_mg.F90:658
                        dgx_mg(af) = (((rx_mg(bf1) + rx_mg(bf2))) / dxi2_mg);
                        // modf_mg.F90:659
                        upx_mg(af) = ((-rx_mg(bf2)) / dxi2_mg);
                        // modf_mg.F90:661
                        bf1 = (((kay + jay) + i) + pmgif(il, 2));
                        // modf_mg.F90:662
                        bf2 = (bf1 + nig(il));
                        // modf_mg.F90:664
                        lwy_mg(af) = ((-ry_mg(bf1)) / det2_mg);
                        // modf_mg.F90:665
                        dgy_mg(af) = (((ry_mg(bf1) + ry_mg(bf2))) / det2_mg);
                        // modf_mg.F90:666
                        upy_mg(af) = ((-ry_mg(bf2)) / det2_mg);
                        // modf_mg.F90:668
                        bf1 = (((kaz + jaz) + i) + pmgif(il, 3));
                        // modf_mg.F90:669
                        bf2 = (bf1 + xy_z);
                        // modf_mg.F90:671
                        lwz_mg(af) = ((-rz_mg(bf1)) / dze2_mg);
                        // modf_mg.F90:672
                        dgz_mg(af) = (((rz_mg(bf1) + rz_mg(bf2))) / dze2_mg);
                        // modf_mg.F90:673
                        upz_mg(af) = ((-rz_mg(bf2)) / dze2_mg);
                        // modf_mg.F90:675
                        dig_mg(af) = ((dgx_mg(af) + dgy_mg(af)) + dgz_mg(af));
                        // modf_mg.F90:676
                    }
                    // modf_mg.F90:677
                }
                // modf_mg.F90:678
            }
            // modf_mg.F90:679
        }
        // modf_mg.F90:681
        return ;
    }
    void lgs_mg(int ni, int nj, int nk, int ndi, int ndj, int ndk, int ilev, int nloop) {
        int ixyg{};
        int ixg{};
        int n{};
        int i{};
        int j{};
        int k{};
        int af{};
        int ja{};
        int ka{};
        int idto{};
        int idfr{};
        int itag{};
        int len_msg{};
        MPI_Status stat{};
        double rlx_f{};
        double rsi{};
        double rsil{};
        double rsf{};
        double rsfl{};
        FArray<double, 2> zllw({{{1, nk}, {1, ni}}});
        FArray<double, 2> zldg({{{1, nk}, {1, ni}}});
        FArray<double, 2> zlup({{{1, nk}, {1, ni}}});
        FArray<double, 2> zlrf({{{1, nk}, {1, ni}}});
        FArray<double, 2> zlsl({{{1, nk}, {1, ni}}});
        FArray<double, 2> yllw({{{1, nj}, {1, nk}}});
        FArray<double, 2> yldg({{{1, nj}, {1, nk}}});
        FArray<double, 2> ylup({{{1, nj}, {1, nk}}});
        FArray<double, 2> ylrf({{{1, nj}, {1, nk}}});
        FArray<double, 2> ylsl({{{1, nj}, {1, nk}}});
        FArray<double, 2> xllw({{{1, ni}, {1, nj}}});
        FArray<double, 2> xldg({{{1, ni}, {1, nj}}});
        FArray<double, 2> xlup({{{1, ni}, {1, nj}}});
        FArray<double, 2> xlrf({{{1, ni}, {1, nj}}});
        FArray<double, 2> xlsl({{{1, ni}, {1, nj}}});
        FArray<double, 2> zprh({{{1, ndk}, {1, ni}}});
        FArray<double, 2> zpsl({{{1, ndk}, {1, ni}}});
        FArray<double, 2> yprh({{{1, ndj}, {1, nk}}});
        FArray<double, 2> ypsl({{{1, ndj}, {1, nk}}});
        FArray<double, 2> xprh({{{1, ndi}, {1, nj}}});
        FArray<double, 2> xpsl({{{1, ndi}, {1, nj}}});
        FArray<double, 2> zrmg({{{1, ni}, {1, 2}}});
        FArray<double, 2> zsmg({{{1, ni}, {1, 2}}});
        FArray<double, 2> yrmg({{{1, nk}, {1, 2}}});
        FArray<double, 2> ysmg({{{1, nk}, {1, 2}}});
        FArray<double, 2> xrmg({{{1, nj}, {1, 2}}});
        FArray<double, 2> xsmg({{{1, nj}, {1, 2}}});
        // modf_mg.F90:724
        ixyg = (((ni + 2)) * ((nj + 2)));
        // modf_mg.F90:725
        ixg = ((ni + 2));
        // modf_mg.F90:729
        if ((ilev == 1)) {
            // modf_mg.F90:730
            rsil = 0.e0;
            // modf_mg.F90:732
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:733
                ka = (k * ixyg);
                // modf_mg.F90:734
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:735
                    ja = (j * ixg);
                    // modf_mg.F90:736
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:737
                        af = (((ka + ja) + ((i + 1))) + pmg(ilev));
                        // modf_mg.F90:739
                        res_mg(af) = (((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg)))) + (dig_mg(af) * sol_mg(af)));
                        // modf_mg.F90:744
                        res_mg(af) = (rhs_mg(af) - res_mg(af));
                        // modf_mg.F90:746
                        if ((rsil < std::abs(res_mg(af)))) {
                            rsil = std::abs(res_mg(af));
                        }
                        // modf_mg.F90:747
                    }
                    // modf_mg.F90:748
                }
                // modf_mg.F90:749
            }
            // modf_mg.F90:751
            ierr = MPI_Allreduce(f_ptr(rsil), f_ptr(rsi), 1, MPI_DOUBLE, MPI_MAX, comm3d);
            // modf_mg.F90:752
        }
        // modf_mg.F90:755
        rlx_f = 1.0e0;
        // modf_mg.F90:757
        n = 0;
        // modf_mg.F90:759
        while ((n < nloop)) {
            // modf_mg.F90:760
            n = (n + 1);
            // modf_mg.F90:762
            for (j = 1; j <= nj; j += 1) {
                // modf_mg.F90:763
                f_assign(zllw, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:764
                f_assign(zldg, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:765
                f_assign(zlup, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:766
                f_assign(zlrf, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:767
                f_assign(zlsl, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:768
                f_assign(zprh, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:769
                f_assign(zpsl, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:770
                f_assign(zsmg, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:771
                f_assign(zrmg, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:773
                ja = (j * ixg);
                // modf_mg.F90:774
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:775
                    for (k = 1; k <= nk; k += 1) {
                        // modf_mg.F90:776
                        ka = (k * ixyg);
                        // modf_mg.F90:777
                        af = (((ka + ja) + ((i + 1))) + pmg(ilev));
                        // modf_mg.F90:779
                        zllw(k, i) = lwz_mg(af);
                        // modf_mg.F90:780
                        zldg(k, i) = dig_mg(af);
                        // modf_mg.F90:781
                        zlup(k, i) = upz_mg(af);
                        // modf_mg.F90:783
                        zlrf(k, i) = ((((rhs_mg(af) - (lwx_mg(af) * sol_mg((af - 1)))) - (upx_mg(af) * sol_mg((af + 1)))) - (lwy_mg(af) * sol_mg((af - ixg)))) - (upy_mg(af) * sol_mg((af + ixg))));
                        // modf_mg.F90:787
                    }
                    // modf_mg.F90:788
                }
                // modf_mg.F90:790
                if ((ipd(3) == 0)) {
                    // modf_mg.F90:792
                    if ((my_south == MPI_PROC_NULL)) {
                        // modf_mg.F90:793
                        f_assign(zldg.section(1, Range(1, ni)), [&](std::size_t _i) { return (zldg.section(1, Range(1, ni)).flat(_i) + zllw.section(1, Range(1, ni)).flat(_i)); });
                        // modf_mg.F90:794
                        f_assign(zllw.section(1, Range(1, ni)), [&](std::size_t _i) { return 0.e0; });
                        // modf_mg.F90:795
                    }
                    // modf_mg.F90:797
                    if ((my_north == MPI_PROC_NULL)) {
                        // modf_mg.F90:798
                        f_assign(zldg.section(nk, Range(1, ni)), [&](std::size_t _i) { return (zldg.section(nk, Range(1, ni)).flat(_i) + zlup.section(nk, Range(1, ni)).flat(_i)); });
                        // modf_mg.F90:799
                        f_assign(zlup.section(nk, Range(1, ni)), [&](std::size_t _i) { return 0.e0; });
                        // modf_mg.F90:800
                    }
                    // modf_mg.F90:803
                    btdma_fw(nk, ni, zldg, zllw, zlup, zlrf, my_south, my_north);
                    // modf_mg.F90:804
                    btdma_bw(nk, ni, zldg, zlup, zlrf, zlsl, my_south, my_north);
                    // modf_mg.F90:805
                }
                // modf_mg.F90:807
                if ((ipd(3) == 1)) {
                    // modf_mg.F90:809
                    if ((kpz == 0)) {
                        // modf_mg.F90:810
                        f_assign(zprh.section(1, Range(1, ni)), [&](std::size_t _i) { return (-zllw.section(1, Range(1, ni)).flat(_i)); });
                        // modf_mg.F90:811
                        f_assign(zllw.section(1, Range(1, ni)), [&](std::size_t _i) { return 0.e0; });
                        // modf_mg.F90:812
                    }
                    // modf_mg.F90:814
                    if ((kpz == (npz - 1))) {
                        // modf_mg.F90:815
                        f_assign(zprh.section(ndk, Range(1, ni)), [&](std::size_t _i) { return (-zlup.section(ndk, Range(1, ni)).flat(_i)); });
                        // modf_mg.F90:816
                        f_assign(zlup.section(ndk, Range(1, ni)), [&](std::size_t _i) { return 0.e0; });
                        // modf_mg.F90:817
                    }
                    // modf_mg.F90:819
                    btdma_fw_p(ndk, ni, zldg.section(Range(1, ndk), Range(1, ni)), zllw.section(Range(1, ndk), Range(1, ni)), zlup.section(Range(1, ndk), Range(1, ni)), zlrf.section(Range(1, ndk), Range(1, ni)), zprh.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                    // modf_mg.F90:823
                    btdma_bw_p(ndk, ni, zldg.section(Range(1, ndk), Range(1, ni)), zlup.section(Range(1, ndk), Range(1, ni)), zlrf.section(Range(1, ndk), Range(1, ni)), zprh.section(Range(1, ndk), Range(1, ni)), zlsl.section(Range(1, ndk), Range(1, ni)), zpsl.section(Range(1, ndk), Range(1, ni)), my_south, my_north);
                    // modf_mg.F90:827
                    if ((npz >= 2)) {
                        // modf_mg.F90:829
                        if ((kpz == 0)) {
                            // modf_mg.F90:830
                            len_msg = ni;
                            // modf_mg.F90:832
                            f_assign(zsmg.section(Range(1, ni), 1), [&](std::size_t _i) { return zlsl.section(1, Range(1, ni)).flat(_i); });
                            // modf_mg.F90:833
                            f_assign(zsmg.section(Range(1, ni), 2), [&](std::size_t _i) { return zpsl.section(1, Range(1, ni)).flat(_i); });
                            // modf_mg.F90:835
                            ierr = f_mpi_send(zsmg, (len_msg * 2), MPI_DOUBLE, my_south, 1, comm3d);
                            // modf_mg.F90:836
                        }
                        // modf_mg.F90:838
                        if ((kpz == (npz - 1))) {
                            // modf_mg.F90:839
                            len_msg = ni;
                            // modf_mg.F90:841
                            ierr = f_mpi_recv(zrmg, (len_msg * 2), MPI_DOUBLE, my_north, 1, comm3d, stat);
                            // modf_mg.F90:843
                            f_assign(zlsl.section(nk, Range(1, ni)), [&](std::size_t _i) { return ((((zlrf.section(nk, Range(1, ni)).flat(_i) - (zlup.section(nk, Range(1, ni)).flat(_i) * zrmg.section(Range(1, ni), 1).flat(_i))) - (zllw.section(nk, Range(1, ni)).flat(_i) * zlsl.section(ndk, Range(1, ni)).flat(_i)))) / (((zldg.section(nk, Range(1, ni)).flat(_i) + (zlup.section(nk, Range(1, ni)).flat(_i) * zrmg.section(Range(1, ni), 2).flat(_i))) + (zllw.section(nk, Range(1, ni)).flat(_i) * zpsl.section(ndk, Range(1, ni)).flat(_i))))); });
                            // modf_mg.F90:849
                        }
                        // modf_mg.F90:851
                        ierr = MPI_Barrier(comm3d);
                        // modf_mg.F90:853
                        if ((kpz == (npz - 1))) {
                            // modf_mg.F90:854
                            f_assign(zsmg.section(Range(1, ni), 1), [&](std::size_t _i) { return zlsl.section(nk, Range(1, ni)).flat(_i); });
                            // modf_mg.F90:855
                            len_msg = ni;
                            // modf_mg.F90:857
                            for (k = 0; k <= (npz - 2); k += 1) {
                                // modf_mg.F90:858
                                idto = ((((ipx * npy) * npz) + (jpy * npz)) + k);
                                // modf_mg.F90:859
                                itag = (myid + idto);
                                // modf_mg.F90:861
                                ierr = f_mpi_send(zsmg.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                                // modf_mg.F90:862
                            }
                            // modf_mg.F90:864
                            f_assign(zrmg.section(Range(1, ni), 1), [&](std::size_t _i) { return zsmg.section(Range(1, ni), 1).flat(_i); });
                            // modf_mg.F90:865
                        } else {
                            // modf_mg.F90:866
                            idfr = ((((ipx * npy) * npz) + (jpy * npz)) + ((npz - 1)));
                            // modf_mg.F90:867
                            itag = (myid + idfr);
                            // modf_mg.F90:869
                            len_msg = ni;
                            // modf_mg.F90:871
                            ierr = f_mpi_recv(zrmg.section(Range(1, ni), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                            // modf_mg.F90:872
                        }
                        // modf_mg.F90:874
                        for (k = 1; k <= ndk; k += 1) {
                            // modf_mg.F90:875
                            f_assign(zlsl.section(k, Range(1, ni)), [&](std::size_t _i) { return (zlsl.section(k, Range(1, ni)).flat(_i) + (zrmg.section(Range(1, ni), 1).flat(_i) * zpsl.section(k, Range(1, ni)).flat(_i))); });
                            // modf_mg.F90:876
                        }
                        // modf_mg.F90:878
                    } else {
                        // modf_mg.F90:879
                        f_assign(zlsl.section(nk, Range(1, ni)), [&](std::size_t _i) { return ((((zlrf.section(nk, Range(1, ni)).flat(_i) - (zlup.section(nk, Range(1, ni)).flat(_i) * zlsl.section(1, Range(1, ni)).flat(_i))) - (zllw.section(nk, Range(1, ni)).flat(_i) * zlsl.section(ndk, Range(1, ni)).flat(_i)))) / (((zldg.section(nk, Range(1, ni)).flat(_i) + (zlup.section(nk, Range(1, ni)).flat(_i) * zpsl.section(1, Range(1, ni)).flat(_i))) + (zllw.section(nk, Range(1, ni)).flat(_i) * zpsl.section(ndk, Range(1, ni)).flat(_i))))); });
                        // modf_mg.F90:886
                        for (k = 1; k <= ndk; k += 1) {
                            // modf_mg.F90:887
                            f_assign(zlsl.section(k, Range(1, ni)), [&](std::size_t _i) { return (zlsl.section(k, Range(1, ni)).flat(_i) + (zlsl.section(nk, Range(1, ni)).flat(_i) * zpsl.section(k, Range(1, ni)).flat(_i))); });
                            // modf_mg.F90:888
                        }
                        // modf_mg.F90:889
                    }
                    // modf_mg.F90:890
                }
                // modf_mg.F90:892
                ja = (j * ixg);
                // modf_mg.F90:894
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:895
                    for (k = 1; k <= nk; k += 1) {
                        // modf_mg.F90:896
                        ka = (k * ixyg);
                        // modf_mg.F90:897
                        af = (((ka + ja) + ((i + 1))) + pmg(ilev));
                        // modf_mg.F90:898
                        sol_mg(af) = (sol_mg(af) + (rlx_f * ((zlsl(k, i) - sol_mg(af)))));
                        // modf_mg.F90:899
                    }
                    // modf_mg.F90:900
                }
                // modf_mg.F90:901
            }
            // modf_mg.F90:903
            ghost_bc(ilev, nig(ilev), njg(ilev), nkg(ilev));
            // modf_mg.F90:905
            for (i = 1; i <= ni; i += 1) {
                // modf_mg.F90:906
                f_assign(yllw, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:907
                f_assign(yldg, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:908
                f_assign(ylup, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:909
                f_assign(ylrf, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:910
                f_assign(ylsl, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:911
                f_assign(yprh, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:912
                f_assign(ypsl, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:913
                f_assign(ysmg, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:914
                f_assign(yrmg, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:916
                for (k = 1; k <= nk; k += 1) {
                    // modf_mg.F90:917
                    ka = (k * ixyg);
                    // modf_mg.F90:918
                    for (j = 1; j <= nj; j += 1) {
                        // modf_mg.F90:919
                        ja = (j * ixg);
                        // modf_mg.F90:920
                        af = (((ka + ja) + ((i + 1))) + pmg(ilev));
                        // modf_mg.F90:922
                        yllw(j, k) = lwy_mg(af);
                        // modf_mg.F90:923
                        yldg(j, k) = dig_mg(af);
                        // modf_mg.F90:924
                        ylup(j, k) = upy_mg(af);
                        // modf_mg.F90:926
                        ylrf(j, k) = ((((rhs_mg(af) - (lwx_mg(af) * sol_mg((af - 1)))) - (upx_mg(af) * sol_mg((af + 1)))) - (lwz_mg(af) * sol_mg((af - ixyg)))) - (upz_mg(af) * sol_mg((af + ixyg))));
                        // modf_mg.F90:930
                    }
                    // modf_mg.F90:931
                }
                // modf_mg.F90:933
                if ((ipd(2) == 0)) {
                    // modf_mg.F90:935
                    if ((my_west == MPI_PROC_NULL)) {
                        // modf_mg.F90:936
                        f_assign(yldg.section(1, Range(1, nk)), [&](std::size_t _i) { return (yldg.section(1, Range(1, nk)).flat(_i) + yllw.section(1, Range(1, nk)).flat(_i)); });
                        // modf_mg.F90:937
                        f_assign(yllw.section(1, Range(1, nk)), [&](std::size_t _i) { return 0.e0; });
                        // modf_mg.F90:938
                    }
                    // modf_mg.F90:940
                    if ((my_east == MPI_PROC_NULL)) {
                        // modf_mg.F90:941
                        f_assign(yldg.section(nj, Range(1, nk)), [&](std::size_t _i) { return (yldg.section(nj, Range(1, nk)).flat(_i) + ylup.section(nj, Range(1, nk)).flat(_i)); });
                        // modf_mg.F90:942
                        f_assign(ylup.section(nj, Range(1, nk)), [&](std::size_t _i) { return 0.e0; });
                        // modf_mg.F90:943
                    }
                    // modf_mg.F90:947
                    btdma_fw(nj, nk, yldg, yllw, ylup, ylrf, my_west, my_east);
                    // modf_mg.F90:948
                    btdma_bw(nj, nk, yldg, ylup, ylrf, ylsl, my_west, my_east);
                    // modf_mg.F90:949
                }
                // modf_mg.F90:951
                if ((ipd(2) == 1)) {
                    // modf_mg.F90:953
                    if ((jpy == 0)) {
                        // modf_mg.F90:954
                        f_assign(yprh.section(1, Range(1, nk)), [&](std::size_t _i) { return (-yllw.section(1, Range(1, nk)).flat(_i)); });
                        // modf_mg.F90:955
                        f_assign(yllw.section(1, Range(1, nk)), [&](std::size_t _i) { return 0.e0; });
                        // modf_mg.F90:956
                    }
                    // modf_mg.F90:958
                    if ((jpy == (npy - 1))) {
                        // modf_mg.F90:959
                        f_assign(yprh.section(ndj, Range(1, nk)), [&](std::size_t _i) { return (-ylup.section(ndj, Range(1, nk)).flat(_i)); });
                        // modf_mg.F90:960
                        f_assign(ylup.section(ndj, Range(1, nk)), [&](std::size_t _i) { return 0.e0; });
                        // modf_mg.F90:961
                    }
                    // modf_mg.F90:963
                    btdma_fw_p(ndj, nk, yldg.section(Range(1, ndj), Range(1, nk)), yllw.section(Range(1, ndj), Range(1, nk)), ylup.section(Range(1, ndj), Range(1, nk)), ylrf.section(Range(1, ndj), Range(1, nk)), yprh.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                    // modf_mg.F90:967
                    btdma_bw_p(ndj, nk, yldg.section(Range(1, ndj), Range(1, nk)), ylup.section(Range(1, ndj), Range(1, nk)), ylrf.section(Range(1, ndj), Range(1, nk)), yprh.section(Range(1, ndj), Range(1, nk)), ylsl.section(Range(1, ndj), Range(1, nk)), ypsl.section(Range(1, ndj), Range(1, nk)), my_west, my_east);
                    // modf_mg.F90:971
                    if ((npy >= 2)) {
                        // modf_mg.F90:973
                        if ((jpy == 0)) {
                            // modf_mg.F90:974
                            len_msg = nk;
                            // modf_mg.F90:976
                            f_assign(ysmg.section(Range(1, nk), 1), [&](std::size_t _i) { return ylsl.section(1, Range(1, nk)).flat(_i); });
                            // modf_mg.F90:977
                            f_assign(ysmg.section(Range(1, nk), 2), [&](std::size_t _i) { return ypsl.section(1, Range(1, nk)).flat(_i); });
                            // modf_mg.F90:979
                            ierr = f_mpi_send(ysmg, (len_msg * 2), MPI_DOUBLE, my_west, 1, comm3d);
                            // modf_mg.F90:980
                        }
                        // modf_mg.F90:982
                        if ((jpy == (npy - 1))) {
                            // modf_mg.F90:983
                            len_msg = nk;
                            // modf_mg.F90:985
                            ierr = f_mpi_recv(yrmg, (len_msg * 2), MPI_DOUBLE, my_east, 1, comm3d, stat);
                            // modf_mg.F90:987
                            f_assign(ylsl.section(nj, Range(1, nk)), [&](std::size_t _i) { return ((((ylrf.section(nj, Range(1, nk)).flat(_i) - (ylup.section(nj, Range(1, nk)).flat(_i) * yrmg.section(Range(1, nk), 1).flat(_i))) - (yllw.section(nj, Range(1, nk)).flat(_i) * ylsl.section(ndj, Range(1, nk)).flat(_i)))) / (((yldg.section(nj, Range(1, nk)).flat(_i) + (ylup.section(nj, Range(1, nk)).flat(_i) * yrmg.section(Range(1, nk), 2).flat(_i))) + (yllw.section(nj, Range(1, nk)).flat(_i) * ypsl.section(ndj, Range(1, nk)).flat(_i))))); });
                            // modf_mg.F90:993
                        }
                        // modf_mg.F90:995
                        ierr = MPI_Barrier(comm3d);
                        // modf_mg.F90:997
                        if ((jpy == (npy - 1))) {
                            // modf_mg.F90:998
                            f_assign(ysmg.section(Range(1, nk), 1), [&](std::size_t _i) { return ylsl.section(nj, Range(1, nk)).flat(_i); });
                            // modf_mg.F90:999
                            len_msg = nk;
                            // modf_mg.F90:1001
                            for (j = 0; j <= (npy - 2); j += 1) {
                                // modf_mg.F90:1002
                                idto = ((((ipx * npy) * npz) + (j * npz)) + kpz);
                                // modf_mg.F90:1003
                                itag = (myid + idto);
                                // modf_mg.F90:1005
                                ierr = f_mpi_send(ysmg.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                                // modf_mg.F90:1006
                            }
                            // modf_mg.F90:1008
                            f_assign(yrmg.section(Range(1, nk), 1), [&](std::size_t _i) { return ysmg.section(Range(1, nk), 1).flat(_i); });
                            // modf_mg.F90:1009
                        } else {
                            // modf_mg.F90:1010
                            idfr = ((((ipx * npy) * npz) + (((npy - 1)) * npz)) + kpz);
                            // modf_mg.F90:1011
                            itag = (myid + idfr);
                            // modf_mg.F90:1013
                            len_msg = nk;
                            // modf_mg.F90:1015
                            ierr = f_mpi_recv(yrmg.section(Range(1, nk), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                            // modf_mg.F90:1016
                        }
                        // modf_mg.F90:1018
                        for (j = 1; j <= ndj; j += 1) {
                            // modf_mg.F90:1019
                            f_assign(ylsl.section(j, Range(1, nk)), [&](std::size_t _i) { return (ylsl.section(j, Range(1, nk)).flat(_i) + (yrmg.section(Range(1, nk), 1).flat(_i) * ypsl.section(j, Range(1, nk)).flat(_i))); });
                            // modf_mg.F90:1020
                        }
                        // modf_mg.F90:1022
                    } else {
                        // modf_mg.F90:1023
                        f_assign(ylsl.section(nj, Range(1, nk)), [&](std::size_t _i) { return ((((ylrf.section(nj, Range(1, nk)).flat(_i) - (ylup.section(nj, Range(1, nk)).flat(_i) * ylsl.section(1, Range(1, nk)).flat(_i))) - (yllw.section(nj, Range(1, nk)).flat(_i) * ylsl.section(ndj, Range(1, nk)).flat(_i)))) / (((yldg.section(nj, Range(1, nk)).flat(_i) + (ylup.section(nj, Range(1, nk)).flat(_i) * ypsl.section(1, Range(1, nk)).flat(_i))) + (yllw.section(nj, Range(1, nk)).flat(_i) * ypsl.section(ndj, Range(1, nk)).flat(_i))))); });
                        // modf_mg.F90:1030
                        for (j = 1; j <= ndj; j += 1) {
                            // modf_mg.F90:1031
                            f_assign(ylsl.section(j, Range(1, nk)), [&](std::size_t _i) { return (ylsl.section(j, Range(1, nk)).flat(_i) + (ylsl.section(nj, Range(1, nk)).flat(_i) * ypsl.section(j, Range(1, nk)).flat(_i))); });
                            // modf_mg.F90:1032
                        }
                        // modf_mg.F90:1033
                    }
                    // modf_mg.F90:1034
                }
                // modf_mg.F90:1036
                for (k = 1; k <= nk; k += 1) {
                    // modf_mg.F90:1037
                    ka = (k * ixyg);
                    // modf_mg.F90:1038
                    for (j = 1; j <= nj; j += 1) {
                        // modf_mg.F90:1039
                        ja = (j * ixg);
                        // modf_mg.F90:1040
                        af = (((ka + ja) + ((i + 1))) + pmg(ilev));
                        // modf_mg.F90:1041
                        sol_mg(af) = (sol_mg(af) + (rlx_f * ((ylsl(j, k) - sol_mg(af)))));
                        // modf_mg.F90:1042
                    }
                    // modf_mg.F90:1043
                }
                // modf_mg.F90:1044
            }
            // modf_mg.F90:1046
            ghost_bc(ilev, nig(ilev), njg(ilev), nkg(ilev));
            // modf_mg.F90:1048
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1049
                f_assign(xllw, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:1050
                f_assign(xldg, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:1051
                f_assign(xlup, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:1052
                f_assign(xlrf, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:1053
                f_assign(xlsl, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:1054
                f_assign(xprh, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:1055
                f_assign(xpsl, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:1056
                f_assign(xsmg, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:1057
                f_assign(xrmg, [&](std::size_t _i) { return 0.e0; });
                // modf_mg.F90:1059
                ka = (k * ixyg);
                // modf_mg.F90:1060
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1061
                    ja = (j * ixg);
                    // modf_mg.F90:1062
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1063
                        af = (((ka + ja) + ((i + 1))) + pmg(ilev));
                        // modf_mg.F90:1065
                        xllw(i, j) = lwx_mg(af);
                        // modf_mg.F90:1066
                        xldg(i, j) = dig_mg(af);
                        // modf_mg.F90:1067
                        xlup(i, j) = upx_mg(af);
                        // modf_mg.F90:1069
                        xlrf(i, j) = ((((rhs_mg(af) - (lwz_mg(af) * sol_mg((af - ixyg)))) - (upz_mg(af) * sol_mg((af + ixyg)))) - (lwy_mg(af) * sol_mg((af - ixg)))) - (upy_mg(af) * sol_mg((af + ixg))));
                        // modf_mg.F90:1073
                    }
                    // modf_mg.F90:1074
                }
                // modf_mg.F90:1076
                if ((ipd(1) == 0)) {
                    // modf_mg.F90:1078
                    if ((my_back == MPI_PROC_NULL)) {
                        // modf_mg.F90:1079
                        f_assign(xldg.section(1, Range(1, nj)), [&](std::size_t _i) { return (xldg.section(1, Range(1, nj)).flat(_i) + xllw.section(1, Range(1, nj)).flat(_i)); });
                        // modf_mg.F90:1080
                        f_assign(xllw.section(1, Range(1, nj)), [&](std::size_t _i) { return 0.e0; });
                        // modf_mg.F90:1081
                    }
                    // modf_mg.F90:1083
                    if ((my_front == MPI_PROC_NULL)) {
                        // modf_mg.F90:1084
                        f_assign(xldg.section(ni, Range(1, nj)), [&](std::size_t _i) { return (xldg.section(ni, Range(1, nj)).flat(_i) + xlup.section(ni, Range(1, nj)).flat(_i)); });
                        // modf_mg.F90:1085
                        f_assign(xlup.section(ni, Range(1, nj)), [&](std::size_t _i) { return 0.e0; });
                        // modf_mg.F90:1086
                    }
                    // modf_mg.F90:1089
                    btdma_fw(ni, nj, xldg, xllw, xlup, xlrf, my_back, my_front);
                    // modf_mg.F90:1090
                    btdma_bw(ni, nj, xldg, xlup, xlrf, xlsl, my_back, my_front);
                    // modf_mg.F90:1091
                }
                // modf_mg.F90:1093
                if ((ipd(1) == 1)) {
                    // modf_mg.F90:1095
                    if ((ipx == 0)) {
                        // modf_mg.F90:1096
                        f_assign(xprh.section(1, Range(1, nj)), [&](std::size_t _i) { return (-xllw.section(1, Range(1, nj)).flat(_i)); });
                        // modf_mg.F90:1097
                        f_assign(xllw.section(1, Range(1, nj)), [&](std::size_t _i) { return 0.e0; });
                        // modf_mg.F90:1098
                    }
                    // modf_mg.F90:1100
                    if ((ipx == (npx - 1))) {
                        // modf_mg.F90:1101
                        f_assign(xprh.section(ndi, Range(1, nj)), [&](std::size_t _i) { return (-xlup.section(ndi, Range(1, nj)).flat(_i)); });
                        // modf_mg.F90:1102
                        f_assign(xlup.section(ndi, Range(1, nj)), [&](std::size_t _i) { return 0.e0; });
                        // modf_mg.F90:1103
                    }
                    // modf_mg.F90:1105
                    btdma_fw_p(ndi, nj, xldg.section(Range(1, ndi), Range(1, nj)), xllw.section(Range(1, ndi), Range(1, nj)), xlup.section(Range(1, ndi), Range(1, nj)), xlrf.section(Range(1, ndi), Range(1, nj)), xprh.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                    // modf_mg.F90:1109
                    btdma_bw_p(ndi, nj, xldg.section(Range(1, ndi), Range(1, nj)), xlup.section(Range(1, ndi), Range(1, nj)), xlrf.section(Range(1, ndi), Range(1, nj)), xprh.section(Range(1, ndi), Range(1, nj)), xlsl.section(Range(1, ndi), Range(1, nj)), xpsl.section(Range(1, ndi), Range(1, nj)), my_back, my_front);
                    // modf_mg.F90:1113
                    if ((npx >= 2)) {
                        // modf_mg.F90:1115
                        if ((ipx == 0)) {
                            // modf_mg.F90:1116
                            len_msg = nj;
                            // modf_mg.F90:1118
                            f_assign(xsmg.section(Range(1, nj), 1), [&](std::size_t _i) { return xlsl.section(1, Range(1, nk)).flat(_i); });
                            // modf_mg.F90:1119
                            f_assign(xsmg.section(Range(1, nj), 2), [&](std::size_t _i) { return xpsl.section(1, Range(1, nk)).flat(_i); });
                            // modf_mg.F90:1121
                            ierr = f_mpi_send(xsmg, (len_msg * 2), MPI_DOUBLE, my_back, 1, comm3d);
                            // modf_mg.F90:1122
                        }
                        // modf_mg.F90:1124
                        if ((ipx == (npx - 1))) {
                            // modf_mg.F90:1125
                            len_msg = nj;
                            // modf_mg.F90:1127
                            ierr = f_mpi_recv(xrmg, (len_msg * 2), MPI_DOUBLE, my_front, 1, comm3d, stat);
                            // modf_mg.F90:1129
                            f_assign(xlsl.section(ni, Range(1, nj)), [&](std::size_t _i) { return ((((xlrf.section(ni, Range(1, nj)).flat(_i) - (xlup.section(ni, Range(1, nj)).flat(_i) * xrmg.section(Range(1, nj), 1).flat(_i))) - (xllw.section(ni, Range(1, nj)).flat(_i) * xlsl.section(ndi, Range(1, nj)).flat(_i)))) / (((xldg.section(ni, Range(1, nj)).flat(_i) + (xlup.section(ni, Range(1, nj)).flat(_i) * xrmg.section(Range(1, nj), 2).flat(_i))) + (xllw.section(ni, Range(1, nj)).flat(_i) * xpsl.section(ndi, Range(1, nj)).flat(_i))))); });
                            // modf_mg.F90:1135
                        }
                        // modf_mg.F90:1137
                        ierr = MPI_Barrier(comm3d);
                        // modf_mg.F90:1139
                        if ((ipx == (npx - 1))) {
                            // modf_mg.F90:1140
                            f_assign(xsmg.section(Range(1, nj), 1), [&](std::size_t _i) { return xlsl.section(ni, Range(1, nj)).flat(_i); });
                            // modf_mg.F90:1141
                            len_msg = nj;
                            // modf_mg.F90:1143
                            for (i = 0; i <= (npx - 2); i += 1) {
                                // modf_mg.F90:1144
                                idto = ((((i * npy) * npz) + (jpy * npz)) + kpz);
                                // modf_mg.F90:1145
                                itag = (myid + idto);
                                // modf_mg.F90:1147
                                ierr = f_mpi_send(xsmg.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idto, itag, comm3d);
                                // modf_mg.F90:1148
                            }
                            // modf_mg.F90:1150
                            f_assign(xrmg.section(Range(1, nj), 1), [&](std::size_t _i) { return xsmg.section(Range(1, nj), 1).flat(_i); });
                            // modf_mg.F90:1151
                        } else {
                            // modf_mg.F90:1152
                            idfr = ((((((npx - 1)) * npy) * npz) + (jpy * npz)) + kpz);
                            // modf_mg.F90:1153
                            itag = (myid + idfr);
                            // modf_mg.F90:1155
                            len_msg = nj;
                            // modf_mg.F90:1157
                            ierr = f_mpi_recv(xrmg.section(Range(1, nj), 1), len_msg, MPI_DOUBLE, idfr, itag, comm3d, stat);
                            // modf_mg.F90:1158
                        }
                        // modf_mg.F90:1160
                        for (i = 1; i <= ndi; i += 1) {
                            // modf_mg.F90:1161
                            f_assign(xlsl.section(i, Range(1, nj)), [&](std::size_t _i) { return (xlsl.section(i, Range(1, nj)).flat(_i) + (xrmg.section(Range(1, nj), 1).flat(_i) * xpsl.section(i, Range(1, nj)).flat(_i))); });
                            // modf_mg.F90:1162
                        }
                        // modf_mg.F90:1164
                    } else {
                        // modf_mg.F90:1165
                        f_assign(xlsl.section(ni, Range(1, nj)), [&](std::size_t _i) { return ((((xlrf.section(ni, Range(1, nj)).flat(_i) - (xlup.section(ni, Range(1, nj)).flat(_i) * xlsl.section(1, Range(1, nj)).flat(_i))) - (xllw.section(ni, Range(1, nj)).flat(_i) * xlsl.section(ndi, Range(1, nj)).flat(_i)))) / (((xldg.section(ni, Range(1, nj)).flat(_i) + (xlup.section(ni, Range(1, nj)).flat(_i) * xpsl.section(1, Range(1, nj)).flat(_i))) + (xllw.section(ni, Range(1, nj)).flat(_i) * xpsl.section(ndi, Range(1, nj)).flat(_i))))); });
                        // modf_mg.F90:1172
                        for (i = 1; i <= ndi; i += 1) {
                            // modf_mg.F90:1173
                            f_assign(xlsl.section(i, Range(1, nj)), [&](std::size_t _i) { return (xlsl.section(i, Range(1, nj)).flat(_i) + (xlsl.section(ni, Range(1, nj)).flat(_i) * xpsl.section(i, Range(1, nj)).flat(_i))); });
                            // modf_mg.F90:1174
                        }
                        // modf_mg.F90:1175
                    }
                    // modf_mg.F90:1176
                }
                // modf_mg.F90:1178
                ka = (k * ixyg);
                // modf_mg.F90:1180
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1181
                    ja = (j * ixg);
                    // modf_mg.F90:1182
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1183
                        af = (((ka + ja) + ((i + 1))) + pmg(ilev));
                        // modf_mg.F90:1184
                        sol_mg(af) = (sol_mg(af) + (rlx_f * ((xlsl(i, j) - sol_mg(af)))));
                        // modf_mg.F90:1185
                    }
                    // modf_mg.F90:1186
                }
                // modf_mg.F90:1187
            }
            // modf_mg.F90:1189
            ghost_bc(ilev, nig(ilev), njg(ilev), nkg(ilev));
            // modf_mg.F90:1191
            if ((ilev == 1)) {
                // modf_mg.F90:1192
                rsfl = 0.e0;
                // modf_mg.F90:1194
                for (k = 1; k <= nk; k += 1) {
                    // modf_mg.F90:1195
                    ka = ((((k + 1) - 1)) * ixyg);
                    // modf_mg.F90:1196
                    for (j = 1; j <= nj; j += 1) {
                        // modf_mg.F90:1197
                        ja = ((((j + 1) - 1)) * ixg);
                        // modf_mg.F90:1198
                        for (i = 1; i <= ni; i += 1) {
                            // modf_mg.F90:1199
                            af = (((ka + ja) + ((i + 1))) + pmg(ilev));
                            // modf_mg.F90:1201
                            res_mg(af) = (((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg)))) + (dig_mg(af) * sol_mg(af)));
                            // modf_mg.F90:1206
                            res_mg(af) = (rhs_mg(af) - res_mg(af));
                            // modf_mg.F90:1208
                            if ((rsfl < std::abs(res_mg(af)))) {
                                rsfl = std::abs(res_mg(af));
                            }
                            // modf_mg.F90:1209
                        }
                        // modf_mg.F90:1210
                    }
                    // modf_mg.F90:1211
                }
                // modf_mg.F90:1213
                ierr = MPI_Allreduce(f_ptr(rsfl), f_ptr(rsf), 1, MPI_DOUBLE, MPI_MAX, comm3d);
                // modf_mg.F90:1215
                if (((rsf / rsi) <= 1.e-2)) {
                    // modf_mg.F90:1216
                    return ;
                    // modf_mg.F90:1217
                }
                // modf_mg.F90:1218
            }
            // modf_mg.F90:1219
        }
        // modf_mg.F90:1221
        for (k = 1; k <= nk; k += 1) {
            // modf_mg.F90:1222
            ka = ((((k + 1) - 1)) * ixyg);
            // modf_mg.F90:1223
            for (j = 1; j <= nj; j += 1) {
                // modf_mg.F90:1224
                ja = ((((j + 1) - 1)) * ixg);
                // modf_mg.F90:1225
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:1226
                    af = (((ka + ja) + ((i + 1))) + pmg(ilev));
                    // modf_mg.F90:1228
                    res_mg(af) = (((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg)))) + (dig_mg(af) * sol_mg(af)));
                    // modf_mg.F90:1233
                    res_mg(af) = (rhs_mg(af) - res_mg(af));
                    // modf_mg.F90:1234
                }
                // modf_mg.F90:1235
            }
            // modf_mg.F90:1236
        }
        // modf_mg.F90:1238
        return ;
    }
    void srj2_mg(int is, int ie, int il, int nloop) {
        int ni{};
        int nj{};
        int nk{};
        int ixyg{};
        int ixg{};
        int n{};
        int i{};
        int j{};
        int k{};
        int af{};
        int ja{};
        int ka{};
        double rsi{};
        double rsil{};
        double rsf{};
        double rsfl{};
        double rlxf1{};
        double rlxf2{};
        FArray<double, 1> psl({{{is, ie}}});
        // modf_mg.F90:1262
        ni = nig(il);
        // modf_mg.F90:1263
        nj = njg(il);
        // modf_mg.F90:1264
        nk = nkg(il);
        // modf_mg.F90:1266
        ixyg = (((ni + 2)) * ((nj + 2)));
        // modf_mg.F90:1267
        ixg = ((ni + 2));
        // modf_mg.F90:1270
        if ((il == 1)) {
            // modf_mg.F90:1271
            rsil = 0.e0;
            // modf_mg.F90:1273
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1274
                ka = (k * ixyg);
                // modf_mg.F90:1275
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1276
                    ja = (j * ixg);
                    // modf_mg.F90:1277
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1278
                        af = (((ka + ja) + ((i + 1))) + pmg(il));
                        // modf_mg.F90:1280
                        res_mg(af) = (((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg)))) + (dig_mg(af) * sol_mg(af)));
                        // modf_mg.F90:1285
                        res_mg(af) = (rhs_mg(af) - res_mg(af));
                        // modf_mg.F90:1287
                        if ((rsil < std::abs(res_mg(af)))) {
                            rsil = std::abs(res_mg(af));
                        }
                        // modf_mg.F90:1288
                    }
                    // modf_mg.F90:1289
                }
                // modf_mg.F90:1290
            }
            // modf_mg.F90:1292
            ierr = MPI_Allreduce(f_ptr(rsil), f_ptr(rsi), 1, MPI_DOUBLE, MPI_MAX, comm3d);
            // modf_mg.F90:1293
        }
        // modf_mg.F90:1297
        rlxf1 = 1.7319e0;
        // modf_mg.F90:1298
        rlxf2 = 0.5695e0;
        // modf_mg.F90:1300
        n = 0;
        // modf_mg.F90:1302
        while ((n < nloop)) {
            // modf_mg.F90:1303
            n = (n + 1);
            // modf_mg.F90:1305
            f_assign(psl, [&](std::size_t _i) { return 0.e0; });
            // modf_mg.F90:1307
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1308
                ka = (k * ixyg);
                // modf_mg.F90:1309
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1310
                    ja = (j * ixg);
                    // modf_mg.F90:1311
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1312
                        af = (((ka + ja) + ((i + 1))) + pmg(il));
                        // modf_mg.F90:1314
                        psl(af) = ((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg))));
                        // modf_mg.F90:1318
                        psl(af) = (((rhs_mg(af) - psl(af))) / dig_mg(af));
                        // modf_mg.F90:1319
                    }
                    // modf_mg.F90:1320
                }
                // modf_mg.F90:1321
            }
            // modf_mg.F90:1323
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1324
                ka = (k * ixyg);
                // modf_mg.F90:1325
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1326
                    ja = (j * ixg);
                    // modf_mg.F90:1327
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1328
                        af = (((ka + ja) + ((i + 1))) + pmg(il));
                        // modf_mg.F90:1330
                        sol_mg(af) = (sol_mg(af) + (rlxf1 * ((psl(af) - sol_mg(af)))));
                        // modf_mg.F90:1331
                    }
                    // modf_mg.F90:1332
                }
                // modf_mg.F90:1333
            }
            // modf_mg.F90:1335
            ghost_bc(il, nig(il), njg(il), nkg(il));
            // modf_mg.F90:1337
            f_assign(psl, [&](std::size_t _i) { return 0.e0; });
            // modf_mg.F90:1339
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1340
                ka = (k * ixyg);
                // modf_mg.F90:1341
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1342
                    ja = (j * ixg);
                    // modf_mg.F90:1343
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1344
                        af = (((ka + ja) + ((i + 1))) + pmg(il));
                        // modf_mg.F90:1346
                        psl(af) = ((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg))));
                        // modf_mg.F90:1350
                        psl(af) = (((rhs_mg(af) - psl(af))) / dig_mg(af));
                        // modf_mg.F90:1351
                    }
                    // modf_mg.F90:1352
                }
                // modf_mg.F90:1353
            }
            // modf_mg.F90:1355
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1356
                ka = (k * ixyg);
                // modf_mg.F90:1357
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1358
                    ja = (j * ixg);
                    // modf_mg.F90:1359
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1360
                        af = (((ka + ja) + ((i + 1))) + pmg(il));
                        // modf_mg.F90:1362
                        sol_mg(af) = (sol_mg(af) + (rlxf2 * ((psl(af) - sol_mg(af)))));
                        // modf_mg.F90:1363
                    }
                    // modf_mg.F90:1364
                }
                // modf_mg.F90:1365
            }
            // modf_mg.F90:1367
            ghost_bc(il, nig(il), njg(il), nkg(il));
            // modf_mg.F90:1371
            if ((il == 1)) {
                // modf_mg.F90:1372
                rsfl = 0.e0;
                // modf_mg.F90:1374
                for (k = 1; k <= nk; k += 1) {
                    // modf_mg.F90:1375
                    ka = (k * ixyg);
                    // modf_mg.F90:1376
                    for (j = 1; j <= nj; j += 1) {
                        // modf_mg.F90:1377
                        ja = (j * ixg);
                        // modf_mg.F90:1378
                        for (i = 1; i <= ni; i += 1) {
                            // modf_mg.F90:1379
                            af = (((ka + ja) + ((i + 1))) + pmg(il));
                            // modf_mg.F90:1381
                            res_mg(af) = (((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg)))) + (dig_mg(af) * sol_mg(af)));
                            // modf_mg.F90:1386
                            res_mg(af) = (rhs_mg(af) - res_mg(af));
                            // modf_mg.F90:1388
                            if ((rsfl < std::abs(res_mg(af)))) {
                                rsfl = std::abs(res_mg(af));
                            }
                            // modf_mg.F90:1389
                        }
                        // modf_mg.F90:1390
                    }
                    // modf_mg.F90:1391
                }
                // modf_mg.F90:1393
                ierr = MPI_Allreduce(f_ptr(rsfl), f_ptr(rsf), 1, MPI_DOUBLE, MPI_MAX, comm3d);
                // modf_mg.F90:1395
                if (((rsf / rsi) <= 1.e-1)) {
                    // modf_mg.F90:1396
                    return ;
                    // modf_mg.F90:1397
                }
                // modf_mg.F90:1398
            }
            // modf_mg.F90:1399
        }
        // modf_mg.F90:1401
        for (k = 1; k <= nk; k += 1) {
            // modf_mg.F90:1402
            ka = (k * ixyg);
            // modf_mg.F90:1403
            for (j = 1; j <= nj; j += 1) {
                // modf_mg.F90:1404
                ja = (j * ixg);
                // modf_mg.F90:1405
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:1406
                    af = (((ka + ja) + ((i + 1))) + pmg(il));
                    // modf_mg.F90:1408
                    res_mg(af) = (((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg)))) + (dig_mg(af) * sol_mg(af)));
                    // modf_mg.F90:1413
                    res_mg(af) = (rhs_mg(af) - res_mg(af));
                    // modf_mg.F90:1414
                }
                // modf_mg.F90:1415
            }
            // modf_mg.F90:1416
        }
        // modf_mg.F90:1418
        return ;
    }
    void srj3_mg(int is, int ie, int il, int nloop) {
        int ni{};
        int nj{};
        int nk{};
        int ixyg{};
        int ixg{};
        int n{};
        int i{};
        int j{};
        int k{};
        int af{};
        int ja{};
        int ka{};
        double rsi{};
        double rsil{};
        double rsf{};
        double rsfl{};
        double rlxf1{};
        double rlxf2{};
        double rlxf3{};
        FArray<double, 1> psl({{{is, ie}}});
        // modf_mg.F90:1442
        ni = nig(il);
        // modf_mg.F90:1443
        nj = njg(il);
        // modf_mg.F90:1444
        nk = nkg(il);
        // modf_mg.F90:1446
        ixyg = (((ni + 2)) * ((nj + 2)));
        // modf_mg.F90:1447
        ixg = ((ni + 2));
        // modf_mg.F90:1450
        if ((il == 1)) {
            // modf_mg.F90:1451
            rsil = 0.e0;
            // modf_mg.F90:1453
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1454
                ka = (k * ixyg);
                // modf_mg.F90:1455
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1456
                    ja = (j * ixg);
                    // modf_mg.F90:1457
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1458
                        af = (((ka + ja) + ((i + 1))) + pmg(il));
                        // modf_mg.F90:1460
                        res_mg(af) = (((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg)))) + (dig_mg(af) * sol_mg(af)));
                        // modf_mg.F90:1465
                        res_mg(af) = (rhs_mg(af) - res_mg(af));
                        // modf_mg.F90:1467
                        if ((rsil < std::abs(res_mg(af)))) {
                            rsil = std::abs(res_mg(af));
                        }
                        // modf_mg.F90:1468
                    }
                    // modf_mg.F90:1469
                }
                // modf_mg.F90:1470
            }
            // modf_mg.F90:1472
            ierr = MPI_Allreduce(f_ptr(rsil), f_ptr(rsi), 1, MPI_DOUBLE, MPI_MAX, comm3d);
            // modf_mg.F90:1473
        }
        // modf_mg.F90:1477
        rlxf1 = 2.2473e0;
        // modf_mg.F90:1478
        rlxf2 = 0.8571e0;
        // modf_mg.F90:1479
        rlxf3 = 0.5296e0;
        // modf_mg.F90:1481
        n = 0;
        // modf_mg.F90:1483
        while ((n < nloop)) {
            // modf_mg.F90:1484
            n = (n + 1);
            // modf_mg.F90:1486
            f_assign(psl, [&](std::size_t _i) { return 0.e0; });
            // modf_mg.F90:1488
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1489
                ka = (k * ixyg);
                // modf_mg.F90:1490
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1491
                    ja = (j * ixg);
                    // modf_mg.F90:1492
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1493
                        af = (((ka + ja) + ((i + 1))) + pmg(il));
                        // modf_mg.F90:1495
                        psl(af) = ((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg))));
                        // modf_mg.F90:1499
                        psl(af) = (((rhs_mg(af) - psl(af))) / dig_mg(af));
                        // modf_mg.F90:1500
                    }
                    // modf_mg.F90:1501
                }
                // modf_mg.F90:1502
            }
            // modf_mg.F90:1504
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1505
                ka = (k * ixyg);
                // modf_mg.F90:1506
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1507
                    ja = (j * ixg);
                    // modf_mg.F90:1508
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1509
                        af = (((ka + ja) + ((i + 1))) + pmg(il));
                        // modf_mg.F90:1511
                        sol_mg(af) = (sol_mg(af) + (rlxf1 * ((psl(af) - sol_mg(af)))));
                        // modf_mg.F90:1512
                    }
                    // modf_mg.F90:1513
                }
                // modf_mg.F90:1514
            }
            // modf_mg.F90:1516
            ghost_bc(il, nig(il), njg(il), nkg(il));
            // modf_mg.F90:1518
            f_assign(psl, [&](std::size_t _i) { return 0.e0; });
            // modf_mg.F90:1520
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1521
                ka = (k * ixyg);
                // modf_mg.F90:1522
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1523
                    ja = (j * ixg);
                    // modf_mg.F90:1524
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1525
                        af = (((ka + ja) + ((i + 1))) + pmg(il));
                        // modf_mg.F90:1527
                        psl(af) = ((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg))));
                        // modf_mg.F90:1531
                        psl(af) = (((rhs_mg(af) - psl(af))) / dig_mg(af));
                        // modf_mg.F90:1532
                    }
                    // modf_mg.F90:1533
                }
                // modf_mg.F90:1534
            }
            // modf_mg.F90:1536
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1537
                ka = (k * ixyg);
                // modf_mg.F90:1538
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1539
                    ja = (j * ixg);
                    // modf_mg.F90:1540
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1541
                        af = (((ka + ja) + ((i + 1))) + pmg(il));
                        // modf_mg.F90:1543
                        sol_mg(af) = (sol_mg(af) + (rlxf2 * ((psl(af) - sol_mg(af)))));
                        // modf_mg.F90:1544
                    }
                    // modf_mg.F90:1545
                }
                // modf_mg.F90:1546
            }
            // modf_mg.F90:1548
            ghost_bc(il, nig(il), njg(il), nkg(il));
            // modf_mg.F90:1550
            f_assign(psl, [&](std::size_t _i) { return 0.e0; });
            // modf_mg.F90:1552
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1553
                ka = (k * ixyg);
                // modf_mg.F90:1554
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1555
                    ja = (j * ixg);
                    // modf_mg.F90:1556
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1557
                        af = (((ka + ja) + ((i + 1))) + pmg(il));
                        // modf_mg.F90:1559
                        psl(af) = ((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg))));
                        // modf_mg.F90:1563
                        psl(af) = (((rhs_mg(af) - psl(af))) / dig_mg(af));
                        // modf_mg.F90:1564
                    }
                    // modf_mg.F90:1565
                }
                // modf_mg.F90:1566
            }
            // modf_mg.F90:1568
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1569
                ka = (k * ixyg);
                // modf_mg.F90:1570
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1571
                    ja = (j * ixg);
                    // modf_mg.F90:1572
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1573
                        af = (((ka + ja) + ((i + 1))) + pmg(il));
                        // modf_mg.F90:1575
                        sol_mg(af) = (sol_mg(af) + (rlxf3 * ((psl(af) - sol_mg(af)))));
                        // modf_mg.F90:1576
                    }
                    // modf_mg.F90:1577
                }
                // modf_mg.F90:1578
            }
            // modf_mg.F90:1580
            ghost_bc(il, nig(il), njg(il), nkg(il));
            // modf_mg.F90:1584
            if ((il == 1)) {
                // modf_mg.F90:1585
                rsfl = 0.e0;
                // modf_mg.F90:1587
                for (k = 1; k <= nk; k += 1) {
                    // modf_mg.F90:1588
                    ka = (k * ixyg);
                    // modf_mg.F90:1589
                    for (j = 1; j <= nj; j += 1) {
                        // modf_mg.F90:1590
                        ja = (j * ixg);
                        // modf_mg.F90:1591
                        for (i = 1; i <= ni; i += 1) {
                            // modf_mg.F90:1592
                            af = (((ka + ja) + ((i + 1))) + pmg(il));
                            // modf_mg.F90:1594
                            res_mg(af) = (((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg)))) + (dig_mg(af) * sol_mg(af)));
                            // modf_mg.F90:1599
                            res_mg(af) = (rhs_mg(af) - res_mg(af));
                            // modf_mg.F90:1601
                            if ((rsfl < std::abs(res_mg(af)))) {
                                rsfl = std::abs(res_mg(af));
                            }
                            // modf_mg.F90:1602
                        }
                        // modf_mg.F90:1603
                    }
                    // modf_mg.F90:1604
                }
                // modf_mg.F90:1606
                ierr = MPI_Allreduce(f_ptr(rsfl), f_ptr(rsf), 1, MPI_DOUBLE, MPI_MAX, comm3d);
                // modf_mg.F90:1608
                if (((rsf / rsi) <= 1.e-1)) {
                    // modf_mg.F90:1609
                    return ;
                    // modf_mg.F90:1610
                }
                // modf_mg.F90:1611
            }
            // modf_mg.F90:1612
        }
        // modf_mg.F90:1614
        for (k = 1; k <= nk; k += 1) {
            // modf_mg.F90:1615
            ka = (k * ixyg);
            // modf_mg.F90:1616
            for (j = 1; j <= nj; j += 1) {
                // modf_mg.F90:1617
                ja = (j * ixg);
                // modf_mg.F90:1618
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:1619
                    af = (((ka + ja) + ((i + 1))) + pmg(il));
                    // modf_mg.F90:1621
                    res_mg(af) = (((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg)))) + (dig_mg(af) * sol_mg(af)));
                    // modf_mg.F90:1626
                    res_mg(af) = (rhs_mg(af) - res_mg(af));
                    // modf_mg.F90:1627
                }
                // modf_mg.F90:1628
            }
            // modf_mg.F90:1629
        }
        // modf_mg.F90:1631
        return ;
    }
    void pgs_mg(int ilev, int nloop) {
        int ni{};
        int nj{};
        int nk{};
        int ixyg{};
        int ixg{};
        int n{};
        int i{};
        int j{};
        int k{};
        int af{};
        int ja{};
        int ka{};
        int bf{};
        double psl{};
        double rlx_f{};
        double rsi{};
        double rsil{};
        double rsf{};
        double rsfl{};
        // modf_mg.F90:1653
        ni = nig(ilev);
        // modf_mg.F90:1654
        nj = njg(ilev);
        // modf_mg.F90:1655
        nk = nkg(ilev);
        // modf_mg.F90:1657
        ixyg = (((ni + 2)) * ((nj + 2)));
        // modf_mg.F90:1658
        ixg = ((ni + 2));
        // modf_mg.F90:1661
        if ((ilev == 1)) {
            // modf_mg.F90:1662
            rsil = 0.e0;
            // modf_mg.F90:1664
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1665
                ka = (k * ixyg);
                // modf_mg.F90:1666
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1667
                    ja = (j * ixg);
                    // modf_mg.F90:1668
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1669
                        af = (((ka + ja) + ((i + 1))) + pmg(ilev));
                        // modf_mg.F90:1671
                        res_mg(af) = (((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg)))) + (dig_mg(af) * sol_mg(af)));
                        // modf_mg.F90:1676
                        res_mg(af) = (rhs_mg(af) - res_mg(af));
                        // modf_mg.F90:1678
                        if ((rsil < std::abs(res_mg(af)))) {
                            rsil = std::abs(res_mg(af));
                        }
                        // modf_mg.F90:1679
                    }
                    // modf_mg.F90:1680
                }
                // modf_mg.F90:1681
            }
            // modf_mg.F90:1683
            ierr = MPI_Allreduce(f_ptr(rsil), f_ptr(rsi), 1, MPI_DOUBLE, MPI_MAX, comm3d);
            // modf_mg.F90:1684
        }
        // modf_mg.F90:1687
        rlx_f = 1.e0;
        // modf_mg.F90:1689
        n = 0;
        // modf_mg.F90:1691
        while ((n < nloop)) {
            // modf_mg.F90:1692
            n = (n + 1);
            // modf_mg.F90:1694
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1695
                ka = (k * ixyg);
                // modf_mg.F90:1696
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1697
                    ja = (j * ixg);
                    // modf_mg.F90:1698
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1699
                        bf = (((((i + (ipx * ni)) + j) + (jpy * nj)) + k) + (kpz * nk));
                        // modf_mg.F90:1700
                        if ((f_mod(bf, 2) == 0)) {
                            continue;
                        }
                        // modf_mg.F90:1702
                        af = (((ka + ja) + ((i + 1))) + pmg(ilev));
                        // modf_mg.F90:1704
                        psl = ((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg))));
                        // modf_mg.F90:1708
                        psl = (((rhs_mg(af) - psl)) / dig_mg(af));
                        // modf_mg.F90:1710
                        sol_mg(af) = (sol_mg(af) + (rlx_f * ((psl - sol_mg(af)))));
                        // modf_mg.F90:1711
                    }
                    // modf_mg.F90:1712
                }
                // modf_mg.F90:1713
            }
            // modf_mg.F90:1716
            ghost_bc(ilev, nig(ilev), njg(ilev), nkg(ilev));
            // modf_mg.F90:1718
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:1719
                ka = (k * ixyg);
                // modf_mg.F90:1720
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:1721
                    ja = (j * ixg);
                    // modf_mg.F90:1722
                    for (i = 1; i <= ni; i += 1) {
                        // modf_mg.F90:1723
                        bf = (((((i + (ipx * ni)) + j) + (jpy * nj)) + k) + (kpz * nk));
                        // modf_mg.F90:1724
                        if ((f_mod(bf, 2) == 1)) {
                            continue;
                        }
                        // modf_mg.F90:1726
                        af = (((ka + ja) + ((i + 1))) + pmg(ilev));
                        // modf_mg.F90:1728
                        psl = ((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg))));
                        // modf_mg.F90:1732
                        psl = (((rhs_mg(af) - psl)) / dig_mg(af));
                        // modf_mg.F90:1734
                        sol_mg(af) = (sol_mg(af) + (rlx_f * ((psl - sol_mg(af)))));
                        // modf_mg.F90:1735
                    }
                    // modf_mg.F90:1736
                }
                // modf_mg.F90:1737
            }
            // modf_mg.F90:1739
            ghost_bc(ilev, nig(ilev), njg(ilev), nkg(ilev));
            // modf_mg.F90:1741
            if ((ilev == 1)) {
                // modf_mg.F90:1742
                rsfl = 0.e0;
                // modf_mg.F90:1744
                for (k = 1; k <= nk; k += 1) {
                    // modf_mg.F90:1745
                    ka = (k * ixyg);
                    // modf_mg.F90:1746
                    for (j = 1; j <= nj; j += 1) {
                        // modf_mg.F90:1747
                        ja = (j * ixg);
                        // modf_mg.F90:1748
                        for (i = 1; i <= ni; i += 1) {
                            // modf_mg.F90:1749
                            af = (((ka + ja) + ((i + 1))) + pmg(ilev));
                            // modf_mg.F90:1751
                            res_mg(af) = (((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg)))) + (dig_mg(af) * sol_mg(af)));
                            // modf_mg.F90:1756
                            res_mg(af) = (rhs_mg(af) - res_mg(af));
                            // modf_mg.F90:1758
                            if ((rsfl < std::abs(res_mg(af)))) {
                                rsfl = std::abs(res_mg(af));
                            }
                            // modf_mg.F90:1759
                        }
                        // modf_mg.F90:1760
                    }
                    // modf_mg.F90:1761
                }
                // modf_mg.F90:1763
                ierr = MPI_Allreduce(f_ptr(rsfl), f_ptr(rsf), 1, MPI_DOUBLE, MPI_MAX, comm3d);
                // modf_mg.F90:1765
                if (((rsf / rsi) <= 1.e-1)) {
                    // modf_mg.F90:1766
                    return ;
                    // modf_mg.F90:1767
                }
                // modf_mg.F90:1768
            }
            // modf_mg.F90:1769
        }
        // modf_mg.F90:1771
        for (k = 1; k <= nk; k += 1) {
            // modf_mg.F90:1772
            ka = (k * ixyg);
            // modf_mg.F90:1773
            for (j = 1; j <= nj; j += 1) {
                // modf_mg.F90:1774
                ja = (j * ixg);
                // modf_mg.F90:1775
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:1776
                    af = (((ka + ja) + ((i + 1))) + pmg(ilev));
                    // modf_mg.F90:1778
                    res_mg(af) = (((((((lwx_mg(af) * sol_mg((af - 1))) + (upx_mg(af) * sol_mg((af + 1)))) + (lwy_mg(af) * sol_mg((af - ixg)))) + (upy_mg(af) * sol_mg((af + ixg)))) + (lwz_mg(af) * sol_mg((af - ixyg)))) + (upz_mg(af) * sol_mg((af + ixyg)))) + (dig_mg(af) * sol_mg(af)));
                    // modf_mg.F90:1783
                    res_mg(af) = (rhs_mg(af) - res_mg(af));
                    // modf_mg.F90:1784
                }
                // modf_mg.F90:1785
            }
            // modf_mg.F90:1786
        }
        // modf_mg.F90:1788
        return ;
    }
    void rstr_mg(int il) {
        int ndi{};
        int ndj{};
        int ndk{};
        int is{};
        int ie{};
        int i{};
        int ii{};
        int j{};
        int jj{};
        int k{};
        int kk{};
        int af{};
        int ka{};
        int kka{};
        int ja{};
        int jja{};
        int bf1{};
        int bf2{};
        int bf3{};
        int bf4{};
        int bf5{};
        int bf6{};
        int bf7{};
        int bf8{};
        int nif{};
        int nic{};
        int njf{};
        int njc{};
        int nkf{};
        int nkc{};
        int ijkf{};
        int ijkc{};
        int xyf{};
        int xyc{};
        // modf_mg.F90:1812
        nif = nig((il + 1));
        // modf_mg.F90:1813
        njf = njg((il + 1));
        // modf_mg.F90:1814
        nkf = nkg((il + 1));
        // modf_mg.F90:1816
        nic = nig(il);
        // modf_mg.F90:1817
        njc = njg(il);
        // modf_mg.F90:1818
        nkc = nkg(il);
        // modf_mg.F90:1820
        is = (pmg(il) + 1);
        // modf_mg.F90:1821
        ie = (pmg(il) + ijk(il));
        // modf_mg.F90:1823
        ndi = nic;
        // modf_mg.F90:1824
        ndj = njc;
        // modf_mg.F90:1825
        ndk = nkc;
        // modf_mg.F90:1827
        if (((ipd(1) == 1) && (ipx == (npx - 1)))) {
            ndi = (nic - 1);
        }
        // modf_mg.F90:1828
        if (((ipd(2) == 1) && (jpy == (npy - 1)))) {
            ndj = (njc - 1);
        }
        // modf_mg.F90:1829
        if (((ipd(3) == 1) && (kpz == (npz - 1)))) {
            ndk = (nkc - 1);
        }
        // modf_mg.F90:1831
        xyf = (((nif + 2)) * ((njf + 2)));
        // modf_mg.F90:1832
        xyc = (((nic + 2)) * ((njc + 2)));
        // modf_mg.F90:1834
        ijkf = ijk((il + 1));
        // modf_mg.F90:1835
        ijkc = ijk(il);
        // modf_mg.F90:1837
        for (k = 1; k <= nkc; k += 1) {
            // modf_mg.F90:1838
            ka = (k * xyc);
            // modf_mg.F90:1839
            kk = (2 * k);
            // modf_mg.F90:1840
            kka = (kk * xyf);
            // modf_mg.F90:1841
            for (j = 1; j <= njc; j += 1) {
                // modf_mg.F90:1842
                ja = (j * ((nic + 2)));
                // modf_mg.F90:1843
                jj = (2 * j);
                // modf_mg.F90:1844
                jja = (jj * ((nif + 2)));
                // modf_mg.F90:1845
                for (i = 1; i <= nic; i += 1) {
                    // modf_mg.F90:1846
                    ii = (2 * i);
                    // modf_mg.F90:1847
                    af = (((ka + ja) + ((i + 1))) + pmg(il));
                    // modf_mg.F90:1849
                    bf1 = (((kka + jja) + ((ii + 1))) + pmg((il + 1)));
                    // modf_mg.F90:1850
                    bf2 = (bf1 - 1);
                    // modf_mg.F90:1851
                    bf3 = (bf1 - ((nif + 2)));
                    // modf_mg.F90:1852
                    bf4 = ((bf1 - ((nif + 2))) - 1);
                    // modf_mg.F90:1853
                    bf5 = (bf1 - xyf);
                    // modf_mg.F90:1854
                    bf6 = (bf2 - xyf);
                    // modf_mg.F90:1855
                    bf7 = (bf3 - xyf);
                    // modf_mg.F90:1856
                    bf8 = (bf4 - xyf);
                    // modf_mg.F90:1858
                    rhs_mg(af) = (0.125e0 * ((((((((res_mg(bf1) + res_mg(bf2)) + res_mg(bf3)) + res_mg(bf4)) + res_mg(bf5)) + res_mg(bf6)) + res_mg(bf7)) + res_mg(bf8))));
                    // modf_mg.F90:1860
                }
                // modf_mg.F90:1861
            }
            // modf_mg.F90:1862
        }
        // modf_mg.F90:1865
        if ((smth == 1)) {
            // modf_mg.F90:1866
            if ((il == 1)) {
                // modf_mg.F90:1867
                lgs_mg(nic, njc, nkc, ndi, ndj, ndk, il, 500);
                // modf_mg.F90:1868
            } else {
                // modf_mg.F90:1869
                lgs_mg(nic, njc, nkc, ndi, ndj, ndk, il, nud);
                // modf_mg.F90:1870
            }
            // modf_mg.F90:1871
        } else if ((smth == 2)) {
            // modf_mg.F90:1872
            if ((il == 1)) {
                // modf_mg.F90:1873
                pgs_mg(il, 500);
                // modf_mg.F90:1874
            } else {
                // modf_mg.F90:1875
                pgs_mg(il, nud);
                // modf_mg.F90:1876
            }
            // modf_mg.F90:1877
        } else if ((smth == 3)) {
            // modf_mg.F90:1878
            if ((il == 1)) {
                // modf_mg.F90:1879
                srj2_mg(is, ie, il, 500);
                // modf_mg.F90:1880
            } else {
                // modf_mg.F90:1881
                srj2_mg(is, ie, il, nud);
                // modf_mg.F90:1882
            }
            // modf_mg.F90:1883
        } else {
            // modf_mg.F90:1884
            if ((il == 1)) {
                // modf_mg.F90:1885
                srj3_mg(is, ie, il, 500);
                // modf_mg.F90:1886
            } else {
                // modf_mg.F90:1887
                srj3_mg(is, ie, il, nud);
                // modf_mg.F90:1888
            }
            // modf_mg.F90:1889
        }
        // modf_mg.F90:1891
        return ;
    }
    void itpl_mg(int il) {
        int ndi{};
        int ndj{};
        int ndk{};
        int i{};
        int j{};
        int k{};
        int ii{};
        int jj{};
        int kk{};
        int af1{};
        int af2{};
        int af3{};
        int af4{};
        int af5{};
        int af6{};
        int af7{};
        int af8{};
        int bf1{};
        int bf2{};
        int bf3{};
        int bf4{};
        int bf5{};
        int bf6{};
        int bf7{};
        int bf8{};
        int nic{};
        int njc{};
        int nkc{};
        int nif{};
        int njf{};
        int nkf{};
        int xyc{};
        int xyf{};
        int dimsta{};
        int dimend{};
        int ka{};
        int ja{};
        int kka{};
        int jja{};
        int is{};
        int ie{};
        double c1{};
        double c2{};
        double c3{};
        double c4{};
        // modf_mg.F90:1918
        nic = nig(il);
        // modf_mg.F90:1919
        njc = njg(il);
        // modf_mg.F90:1920
        nkc = nkg(il);
        // modf_mg.F90:1922
        nif = nig((il + 1));
        // modf_mg.F90:1923
        njf = njg((il + 1));
        // modf_mg.F90:1924
        nkf = nkg((il + 1));
        // modf_mg.F90:1926
        is = (pmg((il + 1)) + 1);
        // modf_mg.F90:1927
        ie = (pmg((il + 1)) + ijk((il + 1)));
        // modf_mg.F90:1929
        ndi = nif;
        // modf_mg.F90:1930
        ndj = njf;
        // modf_mg.F90:1931
        ndk = nkf;
        // modf_mg.F90:1933
        if (((ipd(1) == 1) && (ipx == (npx - 1)))) {
            ndi = (nif - 1);
        }
        // modf_mg.F90:1934
        if (((ipd(2) == 1) && (jpy == (npy - 1)))) {
            ndj = (njf - 1);
        }
        // modf_mg.F90:1935
        if (((ipd(3) == 1) && (kpz == (npz - 1)))) {
            ndk = (nkf - 1);
        }
        // modf_mg.F90:1937
        xyc = (((nic + 2)) * ((njc + 2)));
        // modf_mg.F90:1938
        xyf = (((nif + 2)) * ((njf + 2)));
        // modf_mg.F90:1940
        ghost_bc(il, nig(il), njg(il), nkg(il));
        // modf_mg.F90:1943
        c1 = (27.e0 / 64.e0);
        // modf_mg.F90:1944
        c2 = (9.e0 / 64.e0);
        // modf_mg.F90:1945
        c3 = (3.e0 / 64.e0);
        // modf_mg.F90:1946
        c4 = (1.e0 / 64.e0);
        // modf_mg.F90:1950
        for (k = 0; k <= nkc; k += 1) {
            // modf_mg.F90:1951
            ka = (k * xyc);
            // modf_mg.F90:1952
            kk = (2 * k);
            // modf_mg.F90:1953
            kka = (kk * xyf);
            // modf_mg.F90:1954
            for (j = 0; j <= njc; j += 1) {
                // modf_mg.F90:1955
                ja = (j * ((nic + 2)));
                // modf_mg.F90:1956
                jj = (2 * j);
                // modf_mg.F90:1957
                jja = (jj * ((nif + 2)));
                // modf_mg.F90:1958
                for (i = 0; i <= nic; i += 1) {
                    // modf_mg.F90:1959
                    ii = (2 * i);
                    // modf_mg.F90:1961
                    af1 = (((ka + ja) + ((i + 1))) + pmg(il));
                    // modf_mg.F90:1962
                    af2 = (af1 + 1);
                    // modf_mg.F90:1963
                    af3 = (af1 + ((nic + 2)));
                    // modf_mg.F90:1964
                    af4 = ((af1 + 1) + ((nic + 2)));
                    // modf_mg.F90:1966
                    af5 = (af1 + xyc);
                    // modf_mg.F90:1967
                    af6 = (af2 + xyc);
                    // modf_mg.F90:1968
                    af7 = (af3 + xyc);
                    // modf_mg.F90:1969
                    af8 = (af4 + xyc);
                    // modf_mg.F90:1971
                    bf1 = (((kka + jja) + ((ii + 1))) + pmg((il + 1)));
                    // modf_mg.F90:1972
                    bf2 = (bf1 + 1);
                    // modf_mg.F90:1973
                    bf3 = (bf1 + ((nif + 2)));
                    // modf_mg.F90:1974
                    bf4 = ((bf1 + 1) + ((nif + 2)));
                    // modf_mg.F90:1976
                    bf5 = (bf1 + xyf);
                    // modf_mg.F90:1977
                    bf6 = (bf2 + xyf);
                    // modf_mg.F90:1978
                    bf7 = (bf3 + xyf);
                    // modf_mg.F90:1979
                    bf8 = (bf4 + xyf);
                    // modf_mg.F90:1981
                    sol_mg(bf1) = ((((sol_mg(bf1) + (c1 * sol_mg(af1))) + (c4 * sol_mg(af8))) + (c2 * (((sol_mg(af2) + sol_mg(af3)) + sol_mg(af5))))) + (c3 * (((sol_mg(af4) + sol_mg(af6)) + sol_mg(af7)))));
                    // modf_mg.F90:1985
                    sol_mg(bf2) = ((((sol_mg(bf2) + (c1 * sol_mg(af2))) + (c4 * sol_mg(af7))) + (c2 * (((sol_mg(af1) + sol_mg(af4)) + sol_mg(af6))))) + (c3 * (((sol_mg(af3) + sol_mg(af5)) + sol_mg(af8)))));
                    // modf_mg.F90:1989
                    sol_mg(bf3) = ((((sol_mg(bf3) + (c1 * sol_mg(af3))) + (c4 * sol_mg(af6))) + (c2 * (((sol_mg(af1) + sol_mg(af4)) + sol_mg(af7))))) + (c3 * (((sol_mg(af2) + sol_mg(af5)) + sol_mg(af8)))));
                    // modf_mg.F90:1993
                    sol_mg(bf4) = ((((sol_mg(bf4) + (c1 * sol_mg(af4))) + (c4 * sol_mg(af5))) + (c2 * (((sol_mg(af2) + sol_mg(af3)) + sol_mg(af8))))) + (c3 * (((sol_mg(af1) + sol_mg(af6)) + sol_mg(af7)))));
                    // modf_mg.F90:1997
                    sol_mg(bf5) = ((((sol_mg(bf5) + (c1 * sol_mg(af5))) + (c4 * sol_mg(af4))) + (c2 * (((sol_mg(af1) + sol_mg(af6)) + sol_mg(af7))))) + (c3 * (((sol_mg(af2) + sol_mg(af3)) + sol_mg(af8)))));
                    // modf_mg.F90:2001
                    sol_mg(bf6) = ((((sol_mg(bf6) + (c1 * sol_mg(af6))) + (c4 * sol_mg(af3))) + (c2 * (((sol_mg(af2) + sol_mg(af5)) + sol_mg(af8))))) + (c3 * (((sol_mg(af1) + sol_mg(af4)) + sol_mg(af7)))));
                    // modf_mg.F90:2005
                    sol_mg(bf7) = ((((sol_mg(bf7) + (c1 * sol_mg(af7))) + (c4 * sol_mg(af2))) + (c2 * (((sol_mg(af3) + sol_mg(af5)) + sol_mg(af8))))) + (c3 * (((sol_mg(af1) + sol_mg(af4)) + sol_mg(af6)))));
                    // modf_mg.F90:2009
                    sol_mg(bf8) = ((((sol_mg(bf8) + (c1 * sol_mg(af8))) + (c4 * sol_mg(af1))) + (c2 * (((sol_mg(af4) + sol_mg(af6)) + sol_mg(af7))))) + (c3 * (((sol_mg(af2) + sol_mg(af3)) + sol_mg(af5)))));
                    // modf_mg.F90:2012
                }
                // modf_mg.F90:2013
            }
            // modf_mg.F90:2014
        }
        // modf_mg.F90:2016
        ghost_bc((il + 1), nig((il + 1)), njg((il + 1)), nkg((il + 1)));
        // modf_mg.F90:2019
        dimsta = (pmg(il) + 1);
        // modf_mg.F90:2020
        dimend = (pmg(il) + ijk(il));
        // modf_mg.F90:2022
        f_assign(sol_mg.section(Range(dimsta, dimend)), [&](std::size_t _i) { return 0.e0; });
        // modf_mg.F90:2024
        if ((smth == 1)) {
            // modf_mg.F90:2025
            lgs_mg(nif, njf, nkf, ndi, ndj, ndk, (il + 1), nuu);
            // modf_mg.F90:2026
        } else if ((smth == 2)) {
            // modf_mg.F90:2027
            pgs_mg((il + 1), nuu);
            // modf_mg.F90:2028
        } else if ((smth == 3)) {
            // modf_mg.F90:2029
            srj2_mg(is, ie, (il + 1), nuu);
            // modf_mg.F90:2030
        } else {
            // modf_mg.F90:2031
            srj3_mg(is, ie, (il + 1), nuu);
            // modf_mg.F90:2032
        }
        // modf_mg.F90:2034
        ghost_bc((il + 1), nig((il + 1)), njg((il + 1)), nkg((il + 1)));
        // modf_mg.F90:2036
        return ;
    }
    void ghost_bc(int il, int ni, int nj, int nk) {
        int len_msg{};
        int af1{};
        int af2{};
        int af3{};
        int i{};
        int j{};
        int k{};
        int ja{};
        int ka{};
        int af{};
        int bf{};
        int iin{};
        int jin{};
        int kin{};
        int ixyg{};
        int ixg{};
        FArray<MPI_Request, 1> req({{{1, 4}}});
        FArray<MPI_Status, 1> stat({{{1, 4}}});
        FArray<double, 2> xrmsgm({{{1, nj}, {1, nk}}});
        FArray<double, 2> xsmsgm({{{1, nj}, {1, nk}}});
        FArray<double, 2> xrmsgp({{{1, nj}, {1, nk}}});
        FArray<double, 2> xsmsgp({{{1, nj}, {1, nk}}});
        FArray<double, 2> yrmsgm({{{1, ni}, {1, nk}}});
        FArray<double, 2> ysmsgm({{{1, ni}, {1, nk}}});
        FArray<double, 2> yrmsgp({{{1, ni}, {1, nk}}});
        FArray<double, 2> ysmsgp({{{1, ni}, {1, nk}}});
        FArray<double, 2> zrmsgm({{{1, ni}, {1, nj}}});
        FArray<double, 2> zsmsgm({{{1, ni}, {1, nj}}});
        FArray<double, 2> zrmsgp({{{1, ni}, {1, nj}}});
        FArray<double, 2> zsmsgp({{{1, ni}, {1, nj}}});
        // modf_mg.F90:2068
        ixyg = (((ni + 2)) * ((nj + 2)));
        // modf_mg.F90:2069
        ixg = ((ni + 2));
        // modf_mg.F90:2072
        len_msg = (nj * nk);
        // modf_mg.F90:2074
        ierr = MPI_Irecv(f_ptr(xrmsgm), len_msg, MPI_DOUBLE, my_back, 0, comm3d, &req(1));
        // modf_mg.F90:2076
        iin = 1;
        // modf_mg.F90:2078
        for (k = 1; k <= nk; k += 1) {
            // modf_mg.F90:2079
            ka = (k * ixyg);
            // modf_mg.F90:2080
            for (j = 1; j <= nj; j += 1) {
                // modf_mg.F90:2081
                ja = (j * ixg);
                // modf_mg.F90:2083
                af = (((ka + ja) + ((iin + 1))) + pmg(il));
                // modf_mg.F90:2084
                xsmsgm(j, k) = sol_mg(af);
                // modf_mg.F90:2085
            }
            // modf_mg.F90:2086
        }
        // modf_mg.F90:2088
        ierr = MPI_Isend(f_ptr(xsmsgm), len_msg, MPI_DOUBLE, my_back, 1, comm3d, &req(2));
        // modf_mg.F90:2090
        ierr = MPI_Irecv(f_ptr(xrmsgp), len_msg, MPI_DOUBLE, my_front, 1, comm3d, &req(3));
        // modf_mg.F90:2092
        iin = ni;
        // modf_mg.F90:2094
        for (k = 1; k <= nk; k += 1) {
            // modf_mg.F90:2095
            ka = (k * ixyg);
            // modf_mg.F90:2096
            for (j = 1; j <= nj; j += 1) {
                // modf_mg.F90:2097
                ja = (j * ixg);
                // modf_mg.F90:2099
                af = (((ka + ja) + ((iin + 1))) + pmg(il));
                // modf_mg.F90:2100
                xsmsgp(j, k) = sol_mg(af);
                // modf_mg.F90:2101
            }
            // modf_mg.F90:2102
        }
        // modf_mg.F90:2104
        ierr = MPI_Isend(f_ptr(xsmsgp), len_msg, MPI_DOUBLE, my_front, 0, comm3d, &req(4));
        // modf_mg.F90:2106
        ierr = MPI_Waitall(4, f_ptr(req), f_ptr(stat));
        // modf_mg.F90:2108
        if ((my_back == MPI_PROC_NULL)) {
            // modf_mg.F90:2109
            iin = 1;
            // modf_mg.F90:2111
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:2112
                ka = (k * ixyg);
                // modf_mg.F90:2113
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:2114
                    ja = (j * ixg);
                    // modf_mg.F90:2116
                    af = (((ka + ja) + ((iin + 1))) + pmg(il));
                    // modf_mg.F90:2117
                    bf = (af - 1);
                    // modf_mg.F90:2119
                    sol_mg(bf) = sol_mg(af);
                    // modf_mg.F90:2120
                }
                // modf_mg.F90:2121
            }
            // modf_mg.F90:2122
        } else {
            // modf_mg.F90:2123
            iin = 1;
            // modf_mg.F90:2125
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:2126
                ka = (k * ixyg);
                // modf_mg.F90:2127
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:2128
                    ja = (j * ixg);
                    // modf_mg.F90:2130
                    af = (((ka + ja) + ((iin + 1))) + pmg(il));
                    // modf_mg.F90:2131
                    bf = (af - 1);
                    // modf_mg.F90:2133
                    sol_mg(bf) = xrmsgm(j, k);
                    // modf_mg.F90:2134
                }
                // modf_mg.F90:2135
            }
            // modf_mg.F90:2136
        }
        // modf_mg.F90:2138
        if ((my_front == MPI_PROC_NULL)) {
            // modf_mg.F90:2139
            iin = ni;
            // modf_mg.F90:2141
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:2142
                ka = (k * ixyg);
                // modf_mg.F90:2143
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:2144
                    ja = (j * ixg);
                    // modf_mg.F90:2146
                    af = (((ka + ja) + ((iin + 1))) + pmg(il));
                    // modf_mg.F90:2147
                    bf = (af + 1);
                    // modf_mg.F90:2149
                    sol_mg(bf) = sol_mg(af);
                    // modf_mg.F90:2150
                }
                // modf_mg.F90:2151
            }
            // modf_mg.F90:2152
        } else {
            // modf_mg.F90:2153
            iin = ni;
            // modf_mg.F90:2155
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:2156
                ka = (k * ixyg);
                // modf_mg.F90:2157
                for (j = 1; j <= nj; j += 1) {
                    // modf_mg.F90:2158
                    ja = (j * ixg);
                    // modf_mg.F90:2160
                    af = (((ka + ja) + ((iin + 1))) + pmg(il));
                    // modf_mg.F90:2161
                    bf = (af + 1);
                    // modf_mg.F90:2163
                    sol_mg(bf) = xrmsgp(j, k);
                    // modf_mg.F90:2164
                }
                // modf_mg.F90:2165
            }
            // modf_mg.F90:2166
        }
        // modf_mg.F90:2168
        len_msg = (ni * nk);
        // modf_mg.F90:2170
        ierr = MPI_Irecv(f_ptr(yrmsgm), len_msg, MPI_DOUBLE, my_west, 0, comm3d, &req(1));
        // modf_mg.F90:2172
        jin = 1;
        // modf_mg.F90:2173
        ja = (jin * ixg);
        // modf_mg.F90:2175
        for (k = 1; k <= nk; k += 1) {
            // modf_mg.F90:2176
            ka = (k * ixyg);
            // modf_mg.F90:2177
            for (i = 1; i <= ni; i += 1) {
                // modf_mg.F90:2178
                af = (((ka + ja) + ((i + 1))) + pmg(il));
                // modf_mg.F90:2180
                ysmsgm(i, k) = sol_mg(af);
                // modf_mg.F90:2181
            }
            // modf_mg.F90:2182
        }
        // modf_mg.F90:2184
        ierr = MPI_Isend(f_ptr(ysmsgm), len_msg, MPI_DOUBLE, my_west, 1, comm3d, &req(2));
        // modf_mg.F90:2186
        ierr = MPI_Irecv(f_ptr(yrmsgp), len_msg, MPI_DOUBLE, my_east, 1, comm3d, &req(3));
        // modf_mg.F90:2188
        jin = nj;
        // modf_mg.F90:2189
        ja = (jin * ixg);
        // modf_mg.F90:2191
        for (k = 1; k <= nk; k += 1) {
            // modf_mg.F90:2192
            ka = (k * ixyg);
            // modf_mg.F90:2193
            for (i = 1; i <= ni; i += 1) {
                // modf_mg.F90:2194
                af = (((ka + ja) + ((i + 1))) + pmg(il));
                // modf_mg.F90:2196
                ysmsgp(i, k) = sol_mg(af);
                // modf_mg.F90:2197
            }
            // modf_mg.F90:2198
        }
        // modf_mg.F90:2200
        ierr = MPI_Isend(f_ptr(ysmsgp), len_msg, MPI_DOUBLE, my_east, 0, comm3d, &req(4));
        // modf_mg.F90:2202
        ierr = MPI_Waitall(4, f_ptr(req), f_ptr(stat));
        // modf_mg.F90:2204
        if ((my_west == MPI_PROC_NULL)) {
            // modf_mg.F90:2205
            jin = 1;
            // modf_mg.F90:2206
            ja = (jin * ixg);
            // modf_mg.F90:2208
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:2209
                ka = (k * ixyg);
                // modf_mg.F90:2210
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:2211
                    af = (((ka + ja) + ((i + 1))) + pmg(il));
                    // modf_mg.F90:2212
                    bf = (af - ixg);
                    // modf_mg.F90:2214
                    sol_mg(bf) = sol_mg(af);
                    // modf_mg.F90:2215
                }
                // modf_mg.F90:2216
            }
            // modf_mg.F90:2217
        } else {
            // modf_mg.F90:2218
            jin = 1;
            // modf_mg.F90:2219
            ja = (jin * ixg);
            // modf_mg.F90:2221
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:2222
                ka = (k * ixyg);
                // modf_mg.F90:2223
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:2224
                    af = (((ka + ja) + ((i + 1))) + pmg(il));
                    // modf_mg.F90:2225
                    bf = (af - ixg);
                    // modf_mg.F90:2227
                    sol_mg(bf) = yrmsgm(i, k);
                    // modf_mg.F90:2228
                }
                // modf_mg.F90:2229
            }
            // modf_mg.F90:2230
        }
        // modf_mg.F90:2232
        if ((my_east == MPI_PROC_NULL)) {
            // modf_mg.F90:2233
            jin = nj;
            // modf_mg.F90:2234
            ja = (jin * ixg);
            // modf_mg.F90:2236
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:2237
                ka = (k * ixyg);
                // modf_mg.F90:2238
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:2239
                    af = (((ka + ja) + ((i + 1))) + pmg(il));
                    // modf_mg.F90:2240
                    bf = (af + ixg);
                    // modf_mg.F90:2242
                    sol_mg(bf) = sol_mg(af);
                    // modf_mg.F90:2243
                }
                // modf_mg.F90:2244
            }
            // modf_mg.F90:2245
        } else {
            // modf_mg.F90:2246
            jin = nj;
            // modf_mg.F90:2247
            ja = (jin * ixg);
            // modf_mg.F90:2249
            for (k = 1; k <= nk; k += 1) {
                // modf_mg.F90:2250
                ka = (k * ixyg);
                // modf_mg.F90:2251
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:2252
                    af = (((ka + ja) + ((i + 1))) + pmg(il));
                    // modf_mg.F90:2253
                    bf = (af + ixg);
                    // modf_mg.F90:2255
                    sol_mg(bf) = yrmsgp(i, k);
                    // modf_mg.F90:2256
                }
                // modf_mg.F90:2257
            }
            // modf_mg.F90:2258
        }
        // modf_mg.F90:2260
        len_msg = (ni * nj);
        // modf_mg.F90:2262
        ierr = MPI_Irecv(f_ptr(zrmsgm), len_msg, MPI_DOUBLE, my_south, 0, comm3d, &req(1));
        // modf_mg.F90:2264
        kin = 1;
        // modf_mg.F90:2265
        ka = (kin * ixyg);
        // modf_mg.F90:2267
        for (j = 1; j <= nj; j += 1) {
            // modf_mg.F90:2268
            ja = (j * ixg);
            // modf_mg.F90:2269
            for (i = 1; i <= ni; i += 1) {
                // modf_mg.F90:2270
                af = (((ka + ja) + ((i + 1))) + pmg(il));
                // modf_mg.F90:2271
                zsmsgm(i, j) = sol_mg(af);
                // modf_mg.F90:2272
            }
            // modf_mg.F90:2273
        }
        // modf_mg.F90:2275
        ierr = MPI_Isend(f_ptr(zsmsgm), len_msg, MPI_DOUBLE, my_south, 1, comm3d, &req(2));
        // modf_mg.F90:2277
        ierr = MPI_Irecv(f_ptr(zrmsgp), len_msg, MPI_DOUBLE, my_north, 1, comm3d, &req(3));
        // modf_mg.F90:2279
        kin = nk;
        // modf_mg.F90:2280
        ka = (kin * ixyg);
        // modf_mg.F90:2282
        for (j = 1; j <= nj; j += 1) {
            // modf_mg.F90:2283
            ja = (j * ixg);
            // modf_mg.F90:2284
            for (i = 1; i <= ni; i += 1) {
                // modf_mg.F90:2285
                af = (((ka + ja) + ((i + 1))) + pmg(il));
                // modf_mg.F90:2286
                zsmsgp(i, j) = sol_mg(af);
                // modf_mg.F90:2287
            }
            // modf_mg.F90:2288
        }
        // modf_mg.F90:2290
        ierr = MPI_Isend(f_ptr(zsmsgp), len_msg, MPI_DOUBLE, my_north, 0, comm3d, &req(4));
        // modf_mg.F90:2292
        ierr = MPI_Waitall(4, f_ptr(req), f_ptr(stat));
        // modf_mg.F90:2294
        if ((my_south == MPI_PROC_NULL)) {
            // modf_mg.F90:2295
            kin = 1;
            // modf_mg.F90:2296
            ka = (kin * ixyg);
            // modf_mg.F90:2298
            for (j = 1; j <= nj; j += 1) {
                // modf_mg.F90:2299
                ja = (j * ixg);
                // modf_mg.F90:2300
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:2301
                    af = (((ka + ja) + ((i + 1))) + pmg(il));
                    // modf_mg.F90:2302
                    bf = (af - ixyg);
                    // modf_mg.F90:2304
                    sol_mg(bf) = sol_mg(af);
                    // modf_mg.F90:2305
                }
                // modf_mg.F90:2306
            }
            // modf_mg.F90:2307
        } else {
            // modf_mg.F90:2308
            kin = 1;
            // modf_mg.F90:2309
            ka = (kin * ixyg);
            // modf_mg.F90:2311
            for (j = 1; j <= nj; j += 1) {
                // modf_mg.F90:2312
                ja = (j * ixg);
                // modf_mg.F90:2313
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:2314
                    af = (((ka + ja) + ((i + 1))) + pmg(il));
                    // modf_mg.F90:2315
                    bf = (af - ixyg);
                    // modf_mg.F90:2317
                    sol_mg(bf) = zrmsgm(i, j);
                    // modf_mg.F90:2318
                }
                // modf_mg.F90:2319
            }
            // modf_mg.F90:2320
        }
        // modf_mg.F90:2322
        if ((my_north == MPI_PROC_NULL)) {
            // modf_mg.F90:2323
            kin = nk;
            // modf_mg.F90:2324
            ka = (kin * ixyg);
            // modf_mg.F90:2326
            for (j = 1; j <= nj; j += 1) {
                // modf_mg.F90:2327
                ja = (j * ixg);
                // modf_mg.F90:2328
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:2329
                    af = (((ka + ja) + ((i + 1))) + pmg(il));
                    // modf_mg.F90:2330
                    bf = (af + ixyg);
                    // modf_mg.F90:2332
                    sol_mg(bf) = sol_mg(af);
                    // modf_mg.F90:2333
                }
                // modf_mg.F90:2334
            }
            // modf_mg.F90:2335
        } else {
            // modf_mg.F90:2336
            kin = nk;
            // modf_mg.F90:2337
            ka = (kin * ixyg);
            // modf_mg.F90:2339
            for (j = 1; j <= nj; j += 1) {
                // modf_mg.F90:2340
                ja = (j * ixg);
                // modf_mg.F90:2341
                for (i = 1; i <= ni; i += 1) {
                    // modf_mg.F90:2342
                    af = (((ka + ja) + ((i + 1))) + pmg(il));
                    // modf_mg.F90:2343
                    bf = (af + ixyg);
                    // modf_mg.F90:2345
                    sol_mg(bf) = zrmsgp(i, j);
                    // modf_mg.F90:2346
                }
                // modf_mg.F90:2347
            }
            // modf_mg.F90:2348
        }
        // modf_mg.F90:2355
        j = 0;
        // modf_mg.F90:2355
        ja = (j * ixg);
        // modf_mg.F90:2356
        k = 0;
        // modf_mg.F90:2356
        ka = (k * ixyg);
        // modf_mg.F90:2358
        for (i = 1; i <= ni; i += 1) {
            // modf_mg.F90:2359
            bf = (((ka + ja) + ((i + 1))) + pmg(il));
            // modf_mg.F90:2360
            af1 = (bf + ixg);
            // modf_mg.F90:2361
            af2 = (bf + ixyg);
            // modf_mg.F90:2363
            sol_mg(bf) = (((sol_mg(af1) + sol_mg(af2))) * 0.5e0);
            // modf_mg.F90:2364
        }
        // modf_mg.F90:2366
        j = (nj + 1);
        // modf_mg.F90:2366
        ja = (j * ixg);
        // modf_mg.F90:2367
        k = 0;
        // modf_mg.F90:2367
        ka = (k * ixyg);
        // modf_mg.F90:2369
        for (i = 1; i <= ni; i += 1) {
            // modf_mg.F90:2370
            bf = (((ka + ja) + ((i + 1))) + pmg(il));
            // modf_mg.F90:2371
            af1 = (bf - ixg);
            // modf_mg.F90:2372
            af2 = (bf + ixyg);
            // modf_mg.F90:2374
            sol_mg(bf) = (((sol_mg(af1) + sol_mg(af2))) * 0.5e0);
            // modf_mg.F90:2375
        }
        // modf_mg.F90:2377
        j = 0;
        // modf_mg.F90:2377
        ja = (j * ixg);
        // modf_mg.F90:2378
        k = (nk + 1);
        // modf_mg.F90:2378
        ka = (k * ixyg);
        // modf_mg.F90:2380
        for (i = 1; i <= ni; i += 1) {
            // modf_mg.F90:2381
            bf = (((ka + ja) + ((i + 1))) + pmg(il));
            // modf_mg.F90:2382
            af1 = (bf + ixg);
            // modf_mg.F90:2383
            af2 = (bf - ixyg);
            // modf_mg.F90:2385
            sol_mg(bf) = (((sol_mg(af1) + sol_mg(af2))) * 0.5e0);
            // modf_mg.F90:2386
        }
        // modf_mg.F90:2388
        j = (nj + 1);
        // modf_mg.F90:2388
        ja = (j * ixg);
        // modf_mg.F90:2389
        k = (nk + 1);
        // modf_mg.F90:2389
        ka = (k * ixyg);
        // modf_mg.F90:2391
        for (i = 1; i <= ni; i += 1) {
            // modf_mg.F90:2392
            bf = (((ka + ja) + ((i + 1))) + pmg(il));
            // modf_mg.F90:2393
            af1 = (bf - ixg);
            // modf_mg.F90:2394
            af2 = (bf - ixyg);
            // modf_mg.F90:2396
            sol_mg(bf) = (((sol_mg(af1) + sol_mg(af2))) * 0.5e0);
            // modf_mg.F90:2397
        }
        // modf_mg.F90:2399
        i = 0;
        // modf_mg.F90:2400
        k = 0;
        // modf_mg.F90:2400
        ka = (k * ixyg);
        // modf_mg.F90:2402
        for (j = 1; j <= nj; j += 1) {
            // modf_mg.F90:2403
            ja = (j * ixg);
            // modf_mg.F90:2405
            bf = (((ka + ja) + ((i + 1))) + pmg(il));
            // modf_mg.F90:2406
            af1 = (bf + 1);
            // modf_mg.F90:2407
            af2 = (bf + ixyg);
            // modf_mg.F90:2409
            sol_mg(bf) = (((sol_mg(af1) + sol_mg(af2))) * 0.5e0);
            // modf_mg.F90:2410
        }
        // modf_mg.F90:2412
        i = (ni + 1);
        // modf_mg.F90:2413
        k = 0;
        // modf_mg.F90:2413
        ka = (k * ixyg);
        // modf_mg.F90:2415
        for (j = 1; j <= nj; j += 1) {
            // modf_mg.F90:2416
            ja = (j * ixg);
            // modf_mg.F90:2418
            bf = (((ka + ja) + ((i + 1))) + pmg(il));
            // modf_mg.F90:2419
            af1 = (bf - 1);
            // modf_mg.F90:2420
            af2 = (bf + ixyg);
            // modf_mg.F90:2422
            sol_mg(bf) = (((sol_mg(af1) + sol_mg(af2))) * 0.5e0);
            // modf_mg.F90:2423
        }
        // modf_mg.F90:2425
        i = 0;
        // modf_mg.F90:2426
        k = (nk + 1);
        // modf_mg.F90:2426
        ka = (k * ixyg);
        // modf_mg.F90:2428
        for (j = 1; j <= nj; j += 1) {
            // modf_mg.F90:2429
            ja = (j * ixg);
            // modf_mg.F90:2431
            bf = (((ka + ja) + ((i + 1))) + pmg(il));
            // modf_mg.F90:2432
            af1 = (bf + 1);
            // modf_mg.F90:2433
            af2 = (bf - ixyg);
            // modf_mg.F90:2435
            sol_mg(bf) = (((sol_mg(af1) + sol_mg(af2))) * 0.5e0);
            // modf_mg.F90:2436
        }
        // modf_mg.F90:2438
        i = (ni + 1);
        // modf_mg.F90:2439
        k = (nk + 1);
        // modf_mg.F90:2439
        ka = (k * ixyg);
        // modf_mg.F90:2441
        for (j = 1; j <= nj; j += 1) {
            // modf_mg.F90:2442
            ja = (j * ixg);
            // modf_mg.F90:2444
            bf = (((ka + ja) + ((i + 1))) + pmg(il));
            // modf_mg.F90:2445
            af1 = (bf - 1);
            // modf_mg.F90:2446
            af2 = (bf - ixyg);
            // modf_mg.F90:2448
            sol_mg(bf) = (((sol_mg(af1) + sol_mg(af2))) * 0.5e0);
            // modf_mg.F90:2449
        }
        // modf_mg.F90:2451
        i = 0;
        // modf_mg.F90:2452
        j = 0;
        // modf_mg.F90:2452
        ja = (j * ixg);
        // modf_mg.F90:2454
        for (k = 1; k <= nk; k += 1) {
            // modf_mg.F90:2455
            ka = (k * ixyg);
            // modf_mg.F90:2457
            bf = (((ka + ja) + ((i + 1))) + pmg(il));
            // modf_mg.F90:2458
            af1 = (bf + 1);
            // modf_mg.F90:2459
            af2 = (bf + ixg);
            // modf_mg.F90:2461
            sol_mg(bf) = (((sol_mg(af1) + sol_mg(af2))) * 0.5e0);
            // modf_mg.F90:2462
        }
        // modf_mg.F90:2464
        i = (ni + 1);
        // modf_mg.F90:2465
        j = 0;
        // modf_mg.F90:2465
        ja = (j * ixg);
        // modf_mg.F90:2467
        for (k = 1; k <= nk; k += 1) {
            // modf_mg.F90:2468
            ka = (k * ixyg);
            // modf_mg.F90:2470
            bf = (((ka + ja) + ((i + 1))) + pmg(il));
            // modf_mg.F90:2471
            af1 = (bf - 1);
            // modf_mg.F90:2472
            af2 = (bf + ixg);
            // modf_mg.F90:2474
            sol_mg(bf) = (((sol_mg(af1) + sol_mg(af2))) * 0.5e0);
            // modf_mg.F90:2475
        }
        // modf_mg.F90:2477
        i = 0;
        // modf_mg.F90:2478
        j = (nj + 1);
        // modf_mg.F90:2478
        ja = (j * ixg);
        // modf_mg.F90:2480
        for (k = 1; k <= nk; k += 1) {
            // modf_mg.F90:2481
            ka = (k * ixyg);
            // modf_mg.F90:2483
            bf = (((ka + ja) + ((i + 1))) + pmg(il));
            // modf_mg.F90:2484
            af1 = (bf + 1);
            // modf_mg.F90:2485
            af2 = (bf - ixg);
            // modf_mg.F90:2487
            sol_mg(bf) = (((sol_mg(af1) + sol_mg(af2))) * 0.5e0);
            // modf_mg.F90:2488
        }
        // modf_mg.F90:2490
        i = (ni + 1);
        // modf_mg.F90:2491
        j = (nj + 1);
        // modf_mg.F90:2491
        ja = (j * ixg);
        // modf_mg.F90:2493
        for (k = 1; k <= nk; k += 1) {
            // modf_mg.F90:2494
            ka = (k * ixyg);
            // modf_mg.F90:2496
            bf = (((ka + ja) + ((i + 1))) + pmg(il));
            // modf_mg.F90:2497
            af1 = (bf - 1);
            // modf_mg.F90:2498
            af2 = (bf - ixg);
            // modf_mg.F90:2500
            sol_mg(bf) = (((sol_mg(af1) + sol_mg(af2))) * 0.5e0);
            // modf_mg.F90:2501
        }
        // modf_mg.F90:2503
        i = 0;
        // modf_mg.F90:2503
        j = 0;
        // modf_mg.F90:2503
        k = 0;
        // modf_mg.F90:2504
        ja = (j * ixg);
        // modf_mg.F90:2504
        ka = (k * ixyg);
        // modf_mg.F90:2505
        bf = (((ka + ja) + ((i + 1))) + pmg(il));
        // modf_mg.F90:2506
        af1 = (bf + 1);
        // modf_mg.F90:2507
        af2 = (bf + ixg);
        // modf_mg.F90:2508
        af3 = (bf + ixyg);
        // modf_mg.F90:2510
        sol_mg(bf) = ((((sol_mg(af1) + sol_mg(af2)) + sol_mg(af3))) / 3.e0);
        // modf_mg.F90:2512
        i = (ni + 1);
        // modf_mg.F90:2512
        j = 0;
        // modf_mg.F90:2512
        k = 0;
        // modf_mg.F90:2513
        ja = (j * ixg);
        // modf_mg.F90:2513
        ka = (k * ixyg);
        // modf_mg.F90:2514
        bf = (((ka + ja) + ((i + 1))) + pmg(il));
        // modf_mg.F90:2515
        af1 = (bf - 1);
        // modf_mg.F90:2516
        af2 = (bf + ixg);
        // modf_mg.F90:2517
        af3 = (bf + ixyg);
        // modf_mg.F90:2519
        sol_mg(bf) = ((((sol_mg(af1) + sol_mg(af2)) + sol_mg(af3))) / 3.e0);
        // modf_mg.F90:2521
        i = 0;
        // modf_mg.F90:2521
        j = (nj + 1);
        // modf_mg.F90:2521
        k = 0;
        // modf_mg.F90:2522
        ja = (j * ixg);
        // modf_mg.F90:2522
        ka = (k * ixyg);
        // modf_mg.F90:2523
        bf = (((ka + ja) + ((i + 1))) + pmg(il));
        // modf_mg.F90:2524
        af1 = (bf + 1);
        // modf_mg.F90:2525
        af2 = (bf - ixg);
        // modf_mg.F90:2526
        af3 = (bf + ixyg);
        // modf_mg.F90:2528
        sol_mg(bf) = ((((sol_mg(af1) + sol_mg(af2)) + sol_mg(af3))) / 3.e0);
        // modf_mg.F90:2530
        i = (ni + 1);
        // modf_mg.F90:2530
        j = (nj + 1);
        // modf_mg.F90:2530
        k = 0;
        // modf_mg.F90:2531
        ja = (j * ixg);
        // modf_mg.F90:2531
        ka = (k * ixyg);
        // modf_mg.F90:2532
        bf = (((ka + ja) + ((i + 1))) + pmg(il));
        // modf_mg.F90:2533
        af1 = (bf - 1);
        // modf_mg.F90:2534
        af2 = (bf - ixg);
        // modf_mg.F90:2535
        af3 = (bf + ixyg);
        // modf_mg.F90:2537
        sol_mg(bf) = ((((sol_mg(af1) + sol_mg(af2)) + sol_mg(af3))) / 3.e0);
        // modf_mg.F90:2539
        i = 0;
        // modf_mg.F90:2539
        j = 0;
        // modf_mg.F90:2539
        k = (nk + 1);
        // modf_mg.F90:2540
        ja = (j * ixg);
        // modf_mg.F90:2540
        ka = (k * ixyg);
        // modf_mg.F90:2541
        bf = (((ka + ja) + ((i + 1))) + pmg(il));
        // modf_mg.F90:2542
        af1 = (bf + 1);
        // modf_mg.F90:2543
        af2 = (bf + ixg);
        // modf_mg.F90:2544
        af3 = (bf - ixyg);
        // modf_mg.F90:2546
        sol_mg(bf) = ((((sol_mg(af1) + sol_mg(af2)) + sol_mg(af3))) / 3.e0);
        // modf_mg.F90:2548
        i = (ni + 1);
        // modf_mg.F90:2548
        j = 0;
        // modf_mg.F90:2548
        k = (nk + 1);
        // modf_mg.F90:2549
        ja = (j * ixg);
        // modf_mg.F90:2549
        ka = (k * ixyg);
        // modf_mg.F90:2550
        bf = (((ka + ja) + ((i + 1))) + pmg(il));
        // modf_mg.F90:2551
        af1 = (bf - 1);
        // modf_mg.F90:2552
        af2 = (bf + ixg);
        // modf_mg.F90:2553
        af3 = (bf - ixyg);
        // modf_mg.F90:2555
        sol_mg(bf) = ((((sol_mg(af1) + sol_mg(af2)) + sol_mg(af3))) / 3.e0);
        // modf_mg.F90:2557
        i = 0;
        // modf_mg.F90:2557
        j = (nj + 1);
        // modf_mg.F90:2557
        k = (nk + 1);
        // modf_mg.F90:2558
        ja = (j * ixg);
        // modf_mg.F90:2558
        ka = (k * ixyg);
        // modf_mg.F90:2559
        bf = (((ka + ja) + ((i + 1))) + pmg(il));
        // modf_mg.F90:2560
        af1 = (bf + 1);
        // modf_mg.F90:2561
        af2 = (bf - ixg);
        // modf_mg.F90:2562
        af3 = (bf - ixyg);
        // modf_mg.F90:2564
        sol_mg(bf) = ((((sol_mg(af1) + sol_mg(af2)) + sol_mg(af3))) / 3.e0);
        // modf_mg.F90:2566
        i = (ni + 1);
        // modf_mg.F90:2566
        j = (nj + 1);
        // modf_mg.F90:2566
        k = (nk + 1);
        // modf_mg.F90:2567
        ja = (j * ixg);
        // modf_mg.F90:2567
        ka = (k * ixyg);
        // modf_mg.F90:2568
        bf = (((ka + ja) + ((i + 1))) + pmg(il));
        // modf_mg.F90:2569
        af1 = (bf - 1);
        // modf_mg.F90:2570
        af2 = (bf - ixg);
        // modf_mg.F90:2571
        af3 = (bf - ixyg);
        // modf_mg.F90:2573
        sol_mg(bf) = ((((sol_mg(af1) + sol_mg(af2)) + sol_mg(af3))) / 3.e0);
        // modf_mg.F90:2575
        return ;
    }
}
