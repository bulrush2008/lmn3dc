// C++17 translation of lmn3d/src/modf_mt.F90.
#include "lmn3d.hpp"
namespace modf_mt {
    void rmnt() {
        int n{};
        int alive{};
        // modf_mt.F90:31
        if ((myid == 0)) {
            // modf_mt.F90:32
            alive = std::filesystem::exists(f_trim(fmnt));
            // modf_mt.F90:33
        }
        // modf_mt.F90:35
        ierr = MPI_Bcast(f_ptr(alive), 1, MPI_INT, 0, comm3d);
        // modf_mt.F90:37
        if ((!alive)) {
            // modf_mt.F90:38
            if ((myid == 0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string(" where is "));
                    f_values(_vals, fmnt);
                    f_write(uinf, std::string("*"), _vals);
                }
            }
            // modf_mt.F90:40
            ierr = MPI_Finalize();
            // modf_mt.F90:41
            std::exit(0);
            // modf_mt.F90:42
        }
        // modf_mt.F90:44
        if ((myid == 0)) {
            // modf_mt.F90:45
            f_open(umnt, fmnt, std::string("old"), std::string("formatted"), std::string("asis"));
            // modf_mt.F90:47
            f_read_namelist(umnt, "mnt", {{"xmp", nml_target(xmp)}});
            // modf_mt.F90:49
            f_close(umnt);
            // modf_mt.F90:50
        }
        // modf_mt.F90:52
        ierr = MPI_Barrier(comm3d);
        // modf_mt.F90:54
        ierr = MPI_Bcast(f_ptr(xmp), (nmp * 3), MPI_DOUBLE, 0, comm3d);
        // modf_mt.F90:56
        for (n = 1; n <= nmp; n += 1) {
            // modf_mt.F90:57
            if (((xmp(1, n) < 0.e0) || (xmp(1, n) > lx))) {
                // modf_mt.F90:58
                if ((myid == 0)) {
                    {
                        std::vector<FValue> _vals;
                        f_values(_vals, std::string("> xmp-x in rmnp() beyond"));
                        f_write(uinf, std::string("(a24)"), _vals);
                    }
                }
                // modf_mt.F90:60
                ierr = MPI_Finalize();
                // modf_mt.F90:61
                std::exit(0);
                // modf_mt.F90:62
            }
            // modf_mt.F90:64
            if (((xmp(2, n) < 0.e0) || (xmp(2, n) > ly))) {
                // modf_mt.F90:65
                if ((myid == 0)) {
                    {
                        std::vector<FValue> _vals;
                        f_values(_vals, std::string("> xmp-y in rmnp() beyond"));
                        f_write(uinf, std::string("(a24)"), _vals);
                    }
                }
                // modf_mt.F90:67
                ierr = MPI_Finalize();
                // modf_mt.F90:68
                std::exit(0);
                // modf_mt.F90:69
            }
            // modf_mt.F90:71
            if (((xmp(3, n) < 0.e0) || (xmp(3, n) > lz))) {
                // modf_mt.F90:72
                if ((myid == 0)) {
                    {
                        std::vector<FValue> _vals;
                        f_values(_vals, std::string("> xmp-z in rmnp() beyond"));
                        f_write(uinf, std::string("(a24)"), _vals);
                    }
                }
                // modf_mt.F90:74
                ierr = MPI_Finalize();
                // modf_mt.F90:75
                std::exit(0);
                // modf_mt.F90:76
            }
            // modf_mt.F90:77
        }
        // modf_mt.F90:79
        return ;
    }
    void wmnt(int ichc) {
        int i{};
        int j{};
        int k{};
        int n{};
        int ni{};
        int nj{};
        int nk{};
        int nil{};
        int njl{};
        int nkl{};
        int uomn{};
        int ipx_mnt{};
        int jpy_mnt{};
        int kpz_mnt{};
        int id_mnt{};
        int alive{};
        double tp_mnt{};
        double ux_mnt{};
        double vy_mnt{};
        double wz_mnt{};
        std::string file_name = std::string(40, ' ');
        std::string n_str = std::string(40, ' ');
        // modf_mt.F90:103
        ni = nx;
        // modf_mt.F90:104
        nj = ny;
        // modf_mt.F90:105
        nk = nz;
        // modf_mt.F90:107
        nil = nxl;
        // modf_mt.F90:108
        njl = nyl;
        // modf_mt.F90:109
        nkl = nzl;
        // modf_mt.F90:111
        if ((ichc == 0)) {
            // modf_mt.F90:112
            f_assign(open_fmnt.section(Range(1, nmp)), [&](std::size_t _i) { return 0; });
            // modf_mt.F90:113
            for (n = 1; n <= nmp; n += 1) {
                // modf_mt.F90:114
                findi(1, (ni + 1), x, xmp(1, n), imp(1, n));
                // modf_mt.F90:115
                findi(1, (nj + 1), y, xmp(2, n), imp(2, n));
                // modf_mt.F90:116
                findi(1, (nk + 1), z, xmp(3, n), imp(3, n));
                // modf_mt.F90:118
                ipx_mnt = (imp(1, n) / nil);
                // modf_mt.F90:119
                jpy_mnt = (imp(2, n) / njl);
                // modf_mt.F90:120
                kpz_mnt = (imp(3, n) / nkl);
                // modf_mt.F90:122
                imp(1, n) = (imp(1, n) - (ipx_mnt * nil));
                // modf_mt.F90:123
                imp(2, n) = (imp(2, n) - (jpy_mnt * njl));
                // modf_mt.F90:124
                imp(3, n) = (imp(3, n) - (kpz_mnt * nkl));
                // modf_mt.F90:126
                if ((imp(1, n) == 0)) {
                    imp(1, n) = 1;
                }
                // modf_mt.F90:127
                if ((imp(2, n) == 0)) {
                    imp(2, n) = 1;
                }
                // modf_mt.F90:128
                if ((imp(3, n) == 0)) {
                    imp(3, n) = 1;
                }
                // modf_mt.F90:130
                id_mnt = ((((ipx_mnt * npy) * npz) + (jpy_mnt * npz)) + kpz_mnt);
                // modf_mt.F90:132
                if ((myid == id_mnt)) {
                    open_fmnt(n) = 1;
                }
                // modf_mt.F90:134
                if ((open_fmnt(n) == 1)) {
                    // modf_mt.F90:136
                    {
                        std::vector<FValue> _vals;
                        f_values(_vals, n);
                        f_string_assign(n_str, f_format(std::string("(i20.2)"), _vals), 40);
                    }
                    // modf_mt.F90:137
                    f_string_assign(file_name, f_concat(f_concat(std::string("./mntr/mnt."), f_trim(f_adjustl(n_str))), std::string(".csv")), 40);
                    // modf_mt.F90:139
                    uomn = (2000 + n);
                    // modf_mt.F90:141
                    if (((irun == 0) || (irun == 2))) {
                        // modf_mt.F90:142
                        f_open(uomn, file_name, std::string("replace"), std::string("formatted"), std::string("asis"));
                        // modf_mt.F90:143
                        {
                            std::vector<FValue> _vals;
                            f_values(_vals, std::string("t, tp, u, v, w"));
                            f_write(uomn, std::string("(a)"), _vals);
                        }
                        // modf_mt.F90:145
                    } else {
                        // modf_mt.F90:146
                        alive = std::filesystem::exists(f_trim(file_name));
                        // modf_mt.F90:148
                        if (alive) {
                            // modf_mt.F90:149
                            f_open(uomn, file_name, std::string("old"), std::string("formatted"), std::string("append"));
                            // modf_mt.F90:151
                        } else {
                            // modf_mt.F90:152
                            f_open(uomn, file_name, std::string("replace"), std::string("formatted"), std::string("asis"));
                            // modf_mt.F90:153
                            {
                                std::vector<FValue> _vals;
                                f_values(_vals, std::string("t, tp, u, v, w"));
                                f_write(uomn, std::string("(a)"), _vals);
                            }
                            // modf_mt.F90:155
                        }
                        // modf_mt.F90:156
                    }
                    // modf_mt.F90:157
                }
                // modf_mt.F90:158
            }
            // modf_mt.F90:159
        } else if ((ichc == 1)) {
            // modf_mt.F90:160
            for (n = 1; n <= nmp; n += 1) {
                // modf_mt.F90:161
                if ((open_fmnt(n) == 1)) {
                    // modf_mt.F90:162
                    i = imp(1, n);
                    // modf_mt.F90:162
                    j = imp(2, n);
                    // modf_mt.F90:162
                    k = imp(3, n);
                    // modf_mt.F90:164
                    tp_mnt = tp(i, j, k);
                    // modf_mt.F90:165
                    ux_mnt = ux(i, j, k);
                    // modf_mt.F90:166
                    vy_mnt = vy(i, j, k);
                    // modf_mt.F90:167
                    wz_mnt = wz(i, j, k);
                    // modf_mt.F90:169
                    uomn = (2000 + n);
                    // modf_mt.F90:170
                    {
                        std::vector<FValue> _vals;
                        f_values(_vals, tot_time);
                        f_values(_vals, std::string(", "));
                        f_values(_vals, tp_mnt);
                        f_values(_vals, std::string(", "));
                        f_values(_vals, ux_mnt);
                        f_values(_vals, std::string(", "));
                        f_values(_vals, vy_mnt);
                        f_values(_vals, std::string(", "));
                        f_values(_vals, wz_mnt);
                        f_write(uomn, "(e16.8e3,a,e16.8e3,a,e16.8e3,a,e16.8e3,a,e16.8e3)", _vals);
                    }
                    // modf_mt.F90:172
                }
                // modf_mt.F90:173
            }
            // modf_mt.F90:174
        } else if ((ichc == 2)) {
            // modf_mt.F90:175
            for (n = 1; n <= nmp; n += 1) {
                // modf_mt.F90:176
                if ((open_fmnt(n) == 1)) {
                    // modf_mt.F90:177
                    uomn = (2000 + n);
                    // modf_mt.F90:178
                    f_close(uomn);
                    // modf_mt.F90:179
                }
                // modf_mt.F90:180
            }
            // modf_mt.F90:181
        } else {
            // modf_mt.F90:182
            if ((myid == 0)) {
                // modf_mt.F90:183
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  ichc in subrout wmnt() is 0/1/2"));
                    f_write(uinf, std::string("(a)"), _vals);
                }
                // modf_mt.F90:184
            }
            // modf_mt.F90:186
            ierr = MPI_Finalize();
            // modf_mt.F90:187
            std::exit(0);
            // modf_mt.F90:188
        }
        // modf_mt.F90:190
        return ;
    }
    void rsec() {
        int i{};
        int j{};
        int k{};
        int ni{};
        int nj{};
        int nk{};
        int nkl{};
        int nil{};
        int njl{};
        // modf_mt.F90:211
        ni = nx;
        // modf_mt.F90:212
        nj = ny;
        // modf_mt.F90:213
        nk = nz;
        // modf_mt.F90:215
        nil = nxl;
        // modf_mt.F90:216
        njl = nyl;
        // modf_mt.F90:217
        nkl = nzl;
        // modf_mt.F90:219
        if ((myid == 0)) {
            // modf_mt.F90:221
            f_open(usec, fsec, std::string("old"), std::string("formatted"), std::string("asis"));
            // modf_mt.F90:222
            f_read_namelist(usec, "sec", {{"r_sec_z", nml_target(r_sec_z)}, {"r_sec_x", nml_target(r_sec_x)}, {"r_sec_y", nml_target(r_sec_y)}});
            // modf_mt.F90:223
            f_close(usec);
            // modf_mt.F90:224
        }
        // modf_mt.F90:226
        ierr = MPI_Bcast(f_ptr(r_sec_z), n_sec_z, MPI_DOUBLE, 0, comm3d);
        // modf_mt.F90:227
        ierr = MPI_Bcast(f_ptr(r_sec_x), n_sec_x, MPI_DOUBLE, 0, comm3d);
        // modf_mt.F90:228
        ierr = MPI_Bcast(f_ptr(r_sec_y), n_sec_y, MPI_DOUBLE, 0, comm3d);
        // modf_mt.F90:230
        for (i = 1; i <= n_sec_z; i += 1) {
            // modf_mt.F90:231
            if (((r_sec_z(i) < 0.e0) || (r_sec_z(i) > lz))) {
                // modf_mt.F90:232
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  r_sec_z(i) out-bound."));
                    f_write(uinf, std::string("*"), _vals);
                }
                // modf_mt.F90:234
                ierr = MPI_Finalize();
                // modf_mt.F90:235
                std::exit(0);
                // modf_mt.F90:236
            }
            // modf_mt.F90:237
        }
        // modf_mt.F90:239
        for (i = 1; i <= n_sec_x; i += 1) {
            // modf_mt.F90:240
            if (((r_sec_x(i) < 0.e0) || (r_sec_x(i) > lx))) {
                // modf_mt.F90:241
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  r_sec_x(i) out-bound"));
                    f_write(uinf, std::string("*"), _vals);
                }
                // modf_mt.F90:243
                ierr = MPI_Finalize();
                // modf_mt.F90:244
                std::exit(0);
                // modf_mt.F90:245
            }
            // modf_mt.F90:246
        }
        // modf_mt.F90:248
        for (i = 1; i <= n_sec_y; i += 1) {
            // modf_mt.F90:249
            if (((r_sec_y(i) < 0.e0) || (r_sec_y(i) > ly))) {
                // modf_mt.F90:250
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  r_sec_y(i) out-bound"));
                    f_write(uinf, std::string("*"), _vals);
                }
                // modf_mt.F90:252
                ierr = MPI_Finalize();
                // modf_mt.F90:253
                std::exit(0);
                // modf_mt.F90:254
            }
            // modf_mt.F90:255
        }
        // modf_mt.F90:257
        if ((myid == 0)) {
            // modf_mt.F90:258
            for (i = 1; i <= n_sec_z; i += 1) {
                // modf_mt.F90:259
                findi(1, (nk + 1), z, r_sec_z(i), i_sec_z(i));
                // modf_mt.F90:261
                ip_sec_z(i) = (i_sec_z(i) / nkl);
                // modf_mt.F90:262
                i_sec_z(i) = (i_sec_z(i) - (nkl * ip_sec_z(i)));
                // modf_mt.F90:264
                if ((i_sec_z(i) == 0)) {
                    // modf_mt.F90:265
                    i_sec_z(i) = nkl;
                    // modf_mt.F90:266
                    ip_sec_z(i) = (ip_sec_z(i) - 1);
                    // modf_mt.F90:267
                }
                // modf_mt.F90:268
            }
            // modf_mt.F90:270
            for (i = 1; i <= n_sec_x; i += 1) {
                // modf_mt.F90:271
                findi(1, (ni + 1), x, r_sec_x(i), i_sec_x(i));
                // modf_mt.F90:273
                ip_sec_x(i) = (i_sec_x(i) / nil);
                // modf_mt.F90:274
                i_sec_x(i) = (i_sec_x(i) - (nil * ip_sec_x(i)));
                // modf_mt.F90:276
                if ((i_sec_x(i) == 0)) {
                    // modf_mt.F90:277
                    i_sec_x(i) = nil;
                    // modf_mt.F90:278
                    ip_sec_x(i) = (ip_sec_x(i) - 1);
                    // modf_mt.F90:279
                }
                // modf_mt.F90:280
            }
            // modf_mt.F90:282
            for (i = 1; i <= n_sec_y; i += 1) {
                // modf_mt.F90:283
                findi(1, (nj + 1), y, r_sec_y(i), i_sec_y(i));
                // modf_mt.F90:285
                ip_sec_y(i) = (i_sec_y(i) / njl);
                // modf_mt.F90:286
                i_sec_y(i) = (i_sec_y(i) - (njl * ip_sec_y(i)));
                // modf_mt.F90:288
                if ((i_sec_y(i) == 0)) {
                    // modf_mt.F90:289
                    i_sec_y(i) = njl;
                    // modf_mt.F90:290
                    ip_sec_y(i) = (ip_sec_y(i) - 1);
                    // modf_mt.F90:291
                }
                // modf_mt.F90:292
            }
            // modf_mt.F90:293
        }
        // modf_mt.F90:295
        ierr = MPI_Bcast(f_ptr(i_sec_z), n_sec_z, MPI_INT, 0, comm3d);
        // modf_mt.F90:296
        ierr = MPI_Bcast(f_ptr(ip_sec_z), n_sec_z, MPI_INT, 0, comm3d);
        // modf_mt.F90:298
        ierr = MPI_Bcast(f_ptr(i_sec_x), n_sec_x, MPI_INT, 0, comm3d);
        // modf_mt.F90:299
        ierr = MPI_Bcast(f_ptr(ip_sec_x), n_sec_x, MPI_INT, 0, comm3d);
        // modf_mt.F90:301
        ierr = MPI_Bcast(f_ptr(i_sec_y), n_sec_y, MPI_INT, 0, comm3d);
        // modf_mt.F90:302
        ierr = MPI_Bcast(f_ptr(ip_sec_y), n_sec_y, MPI_INT, 0, comm3d);
        // modf_mt.F90:304
        return ;
    }
    void wsec() {
        int i{};
        int j{};
        int k{};
        int ii{};
        int jj{};
        int kk{};
        int m{};
        int n{};
        int id_1st{};
        int ip{};
        int jp{};
        int kp{};
        int id_any{};
        int ni{};
        int nj{};
        int nk{};
        int len_msg{};
        int nil{};
        int njl{};
        int nkl{};
        int itag{};
        constexpr int nv = 4;
        MPI_Status stat{};
        std::string no_str = std::string(40, ' ');
        std::string od_str = std::string(40, ' ');
        std::string fsz = std::string(40, ' ');
        std::string fscz = std::string(40, ' ');
        std::string fsx = std::string(40, ' ');
        std::string fscx = std::string(40, ' ');
        std::string fsy = std::string(40, ' ');
        std::string fscy = std::string(40, ' ');
        FArray<double, 3> zqsecl({{{1, nxl}, {1, nyl}, {1, nv}}});
        FArray<double, 3> xqsecl({{{1, nyl}, {1, nzl}, {1, nv}}});
        FArray<double, 3> yqsecl({{{1, nzl}, {1, nxl}, {1, nv}}});
        FArray<double, 3> zqsecg({{{1, nx}, {1, ny}, {1, nv}}});
        FArray<double, 3> xqsecg({{{1, ny}, {1, nz}, {1, nv}}});
        FArray<double, 3> yqsecg({{{1, nz}, {1, nx}, {1, nv}}});
        FArray<vtr_file_handle, 1> fdz({{{1, n_sec_z}}});
        FArray<vtr_file_handle, 1> fdx({{{1, n_sec_x}}});
        FArray<vtr_file_handle, 1> fdy({{{1, n_sec_y}}});
        FArray<double, 5> zqsec_recv({{{1, nxl}, {1, nyl}, {1, nv}, {0, (npx - 1)}, {0, (npy - 1)}}});
        FArray<double, 5> xqsec_recv({{{1, nyl}, {1, nzl}, {1, nv}, {0, (npy - 1)}, {0, (npz - 1)}}});
        FArray<double, 5> yqsec_recv({{{1, nzl}, {1, nxl}, {1, nv}, {0, (npz - 1)}, {0, (npx - 1)}}});
        // modf_mt.F90:333
        ni = nx;
        // modf_mt.F90:333
        nj = ny;
        // modf_mt.F90:333
        nk = nz;
        // modf_mt.F90:334
        nil = nxl;
        // modf_mt.F90:334
        njl = nyl;
        // modf_mt.F90:334
        nkl = nzl;
        // modf_mt.F90:336
        {
            std::vector<FValue> _vals;
            f_values(_vals, static_cast<int>(((tot_time * 1000.e0) + 0.5e0)));
            f_string_assign(no_str, f_format(std::string("(i12.8)"), _vals), 40);
        }
        // modf_mt.F90:340
        if ((nefsc == 3)) {
            // modf_mt.F90:341
            f_string_assign(fsz, f_concat(f_concat(std::string("./sect/sz"), no_str.substr((5) - 1, (6) - (5) + 1)), std::string("000000")), 40);
            // modf_mt.F90:342
            f_string_assign(fsx, f_concat(f_concat(std::string("./sect/sx"), no_str.substr((5) - 1, (6) - (5) + 1)), std::string("000000")), 40);
            // modf_mt.F90:343
            f_string_assign(fsy, f_concat(f_concat(std::string("./sect/sy"), no_str.substr((5) - 1, (6) - (5) + 1)), std::string("000000")), 40);
            // modf_mt.F90:344
        } else if ((nefsc == 2)) {
            // modf_mt.F90:345
            f_string_assign(fsz, f_concat(f_concat(std::string("./sect/sz"), no_str.substr((5) - 1, (7) - (5) + 1)), std::string("00000")), 40);
            // modf_mt.F90:346
            f_string_assign(fsx, f_concat(f_concat(std::string("./sect/sx"), no_str.substr((5) - 1, (7) - (5) + 1)), std::string("00000")), 40);
            // modf_mt.F90:347
            f_string_assign(fsy, f_concat(f_concat(std::string("./sect/sy"), no_str.substr((5) - 1, (7) - (5) + 1)), std::string("00000")), 40);
            // modf_mt.F90:348
        } else if ((nefsc == 1)) {
            // modf_mt.F90:349
            f_string_assign(fsz, f_concat(f_concat(std::string("./sect/sz"), no_str.substr((5) - 1, (8) - (5) + 1)), std::string("0000")), 40);
            // modf_mt.F90:350
            f_string_assign(fsx, f_concat(f_concat(std::string("./sect/sx"), no_str.substr((5) - 1, (8) - (5) + 1)), std::string("0000")), 40);
            // modf_mt.F90:351
            f_string_assign(fsy, f_concat(f_concat(std::string("./sect/sy"), no_str.substr((5) - 1, (8) - (5) + 1)), std::string("0000")), 40);
            // modf_mt.F90:352
        } else if ((nefsc == 0)) {
            // modf_mt.F90:353
            f_string_assign(fsz, f_concat(f_concat(std::string("./sect/sz"), no_str.substr((5) - 1, (9) - (5) + 1)), std::string("000")), 40);
            // modf_mt.F90:354
            f_string_assign(fsx, f_concat(f_concat(std::string("./sect/sx"), no_str.substr((5) - 1, (9) - (5) + 1)), std::string("000")), 40);
            // modf_mt.F90:355
            f_string_assign(fsy, f_concat(f_concat(std::string("./sect/sy"), no_str.substr((5) - 1, (9) - (5) + 1)), std::string("000")), 40);
            // modf_mt.F90:356
        } else if ((nefsc == (-1))) {
            // modf_mt.F90:358
            f_string_assign(fsz, f_concat(f_concat(std::string("./sect/sz"), no_str.substr((5) - 1, (10) - (5) + 1)), std::string("00")), 40);
            // modf_mt.F90:359
            f_string_assign(fsx, f_concat(f_concat(std::string("./sect/sx"), no_str.substr((5) - 1, (10) - (5) + 1)), std::string("00")), 40);
            // modf_mt.F90:360
            f_string_assign(fsy, f_concat(f_concat(std::string("./sect/sy"), no_str.substr((5) - 1, (10) - (5) + 1)), std::string("00")), 40);
            // modf_mt.F90:361
        } else if ((nefsc == (-2))) {
            // modf_mt.F90:363
            f_string_assign(fsz, f_concat(f_concat(std::string("./sect/sz"), no_str.substr((5) - 1, (11) - (5) + 1)), std::string("0")), 40);
            // modf_mt.F90:364
            f_string_assign(fsx, f_concat(f_concat(std::string("./sect/sx"), no_str.substr((5) - 1, (11) - (5) + 1)), std::string("0")), 40);
            // modf_mt.F90:365
            f_string_assign(fsy, f_concat(f_concat(std::string("./sect/sy"), no_str.substr((5) - 1, (11) - (5) + 1)), std::string("0")), 40);
            // modf_mt.F90:366
        } else if ((nefsc == (-3))) {
            // modf_mt.F90:370
            f_string_assign(fsz, f_concat(std::string("./sect/sz"), no_str.substr((5) - 1, (12) - (5) + 1)), 40);
            // modf_mt.F90:371
            f_string_assign(fsx, f_concat(std::string("./sect/sx"), no_str.substr((5) - 1, (12) - (5) + 1)), 40);
            // modf_mt.F90:372
            f_string_assign(fsy, f_concat(std::string("./sect/sy"), no_str.substr((5) - 1, (12) - (5) + 1)), 40);
            // modf_mt.F90:373
        }
        // modf_mt.F90:376
        for (m = 1; m <= n_sec_z; m += 1) {
            // modf_mt.F90:378
            id_1st = ip_sec_z(m);
            // modf_mt.F90:380
            kp = ip_sec_z(m);
            // modf_mt.F90:382
            if (((kpz == kp) && (myid != id_1st))) {
                // modf_mt.F90:384
                f_assign(zqsecl.section(Range(1, nil), Range(1, njl), 1), [&](std::size_t _i) { return tp.section(Range(1, nil), Range(1, njl), i_sec_z(m)).flat(_i); });
                // modf_mt.F90:385
                f_assign(zqsecl.section(Range(1, nil), Range(1, njl), 2), [&](std::size_t _i) { return ux.section(Range(1, nil), Range(1, njl), i_sec_z(m)).flat(_i); });
                // modf_mt.F90:386
                f_assign(zqsecl.section(Range(1, nil), Range(1, njl), 3), [&](std::size_t _i) { return vy.section(Range(1, nil), Range(1, njl), i_sec_z(m)).flat(_i); });
                // modf_mt.F90:387
                f_assign(zqsecl.section(Range(1, nil), Range(1, njl), 4), [&](std::size_t _i) { return wz.section(Range(1, nil), Range(1, njl), i_sec_z(m)).flat(_i); });
                // modf_mt.F90:389
                len_msg = ((nil * njl) * nv);
                // modf_mt.F90:390
                itag = (myid + id_1st);
                // modf_mt.F90:392
                ierr = f_mpi_send(zqsecl, len_msg, MPI_DOUBLE, id_1st, itag, comm3d);
                // modf_mt.F90:393
            }
            // modf_mt.F90:395
            if ((myid == id_1st)) {
                // modf_mt.F90:397
                for (ip = 0; ip <= (npx - 1); ip += 1) {
                    // modf_mt.F90:398
                    for (jp = 0; jp <= (npy - 1); jp += 1) {
                        // modf_mt.F90:399
                        id_any = ((((ip * npy) * npz) + (jp * npz)) + kp);
                        // modf_mt.F90:401
                        if ((id_any == id_1st)) {
                            // modf_mt.F90:402
                            f_assign(zqsecl.section(Range(1, nil), Range(1, njl), 1), [&](std::size_t _i) { return tp.section(Range(1, nil), Range(1, njl), i_sec_z(m)).flat(_i); });
                            // modf_mt.F90:403
                            f_assign(zqsecl.section(Range(1, nil), Range(1, njl), 2), [&](std::size_t _i) { return ux.section(Range(1, nil), Range(1, njl), i_sec_z(m)).flat(_i); });
                            // modf_mt.F90:404
                            f_assign(zqsecl.section(Range(1, nil), Range(1, njl), 3), [&](std::size_t _i) { return vy.section(Range(1, nil), Range(1, njl), i_sec_z(m)).flat(_i); });
                            // modf_mt.F90:405
                            f_assign(zqsecl.section(Range(1, nil), Range(1, njl), 4), [&](std::size_t _i) { return wz.section(Range(1, nil), Range(1, njl), i_sec_z(m)).flat(_i); });
                            // modf_mt.F90:407
                            f_assign(zqsec_recv.section(Range(1, nil), Range(1, njl), Range(1, nv), 0, 0), [&](std::size_t _i) { return zqsecl.section(Range(1, nil), Range(1, njl), Range(1, nv)).flat(_i); });
                            // modf_mt.F90:408
                            continue;
                            // modf_mt.F90:409
                        } else {
                            // modf_mt.F90:410
                            len_msg = ((nil * njl) * nv);
                            // modf_mt.F90:411
                            itag = (id_any + myid);
                            // modf_mt.F90:413
                            ierr = f_mpi_recv(zqsec_recv.section(Range(1, nil), Range(1, njl), Range(1, nv), ip, jp), len_msg, MPI_DOUBLE, id_any, itag, comm3d, stat);
                            // modf_mt.F90:415
                        }
                        // modf_mt.F90:416
                    }
                    // modf_mt.F90:417
                }
                // modf_mt.F90:418
            }
            // modf_mt.F90:421
            if ((myid == id_1st)) {
                // modf_mt.F90:422
                for (jp = 0; jp <= (npy - 1); jp += 1) {
                    // modf_mt.F90:423
                    for (ip = 0; ip <= (npx - 1); ip += 1) {
                        // modf_mt.F90:424
                        for (j = 1; j <= njl; j += 1) {
                            // modf_mt.F90:425
                            for (i = 1; i <= nil; i += 1) {
                                // modf_mt.F90:426
                                ii = (i + (ip * nil));
                                // modf_mt.F90:427
                                jj = (j + (jp * njl));
                                // modf_mt.F90:429
                                f_assign(zqsecg.section(ii, jj, Range(1, nv)), [&](std::size_t _i) { return zqsec_recv.section(i, j, Range(1, nv), ip, jp).flat(_i); });
                                // modf_mt.F90:430
                            }
                            // modf_mt.F90:431
                        }
                        // modf_mt.F90:432
                    }
                    // modf_mt.F90:433
                }
                // modf_mt.F90:435
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, m);
                    f_string_assign(od_str, f_format(std::string("(i12.3)"), _vals), 40);
                }
                // modf_mt.F90:436
                f_string_assign(fscz, f_concat(f_concat(f_trim(f_adjustl(fsz)), std::string(".")), f_trim(f_adjustl(od_str))), 40);
                // modf_mt.F90:438
                vtr_open_file(f_trim(fscz), fdz(m));
                // modf_mt.F90:439
                vtr_write_mesh(fdz(m), x.section(Range(1, ni)), y.section(Range(1, nj)));
                // modf_mt.F90:440
                vtr_write_var(fdz(m), std::string("tp"), zqsecg.section(Range(default_bound, default_bound), Range(default_bound, default_bound), 1));
                // modf_mt.F90:441
                vtr_write_var(fdz(m), std::string("vel"), zqsecg.section(Range(default_bound, default_bound), Range(default_bound, default_bound), 2), zqsecg.section(Range(default_bound, default_bound), Range(default_bound, default_bound), 3));
                // modf_mt.F90:442
                vtr_write_var(fdz(m), std::string("wz"), zqsecg.section(Range(default_bound, default_bound), Range(default_bound, default_bound), 4));
                // modf_mt.F90:443
                vtr_close_file(fdz(m));
                // modf_mt.F90:444
                vtr_collect_file(fdz(m));
                // modf_mt.F90:445
            }
            // modf_mt.F90:446
        }
        // modf_mt.F90:448
        ierr = MPI_Barrier(comm3d);
        // modf_mt.F90:451
        for (m = 1; m <= n_sec_x; m += 1) {
            // modf_mt.F90:453
            id_1st = ((ip_sec_x(m) * npy) * npz);
            // modf_mt.F90:455
            ip = ip_sec_x(m);
            // modf_mt.F90:457
            if (((ipx == ip) && (myid != id_1st))) {
                // modf_mt.F90:459
                f_assign(xqsecl.section(Range(1, njl), Range(1, nkl), 1), [&](std::size_t _i) { return tp.section(i_sec_x(m), Range(1, njl), Range(1, nkl)).flat(_i); });
                // modf_mt.F90:460
                f_assign(xqsecl.section(Range(1, njl), Range(1, nkl), 2), [&](std::size_t _i) { return ux.section(i_sec_x(m), Range(1, njl), Range(1, nkl)).flat(_i); });
                // modf_mt.F90:461
                f_assign(xqsecl.section(Range(1, njl), Range(1, nkl), 3), [&](std::size_t _i) { return vy.section(i_sec_x(m), Range(1, njl), Range(1, nkl)).flat(_i); });
                // modf_mt.F90:462
                f_assign(xqsecl.section(Range(1, njl), Range(1, nkl), 4), [&](std::size_t _i) { return wz.section(i_sec_x(m), Range(1, njl), Range(1, nkl)).flat(_i); });
                // modf_mt.F90:464
                len_msg = ((njl * nkl) * nv);
                // modf_mt.F90:465
                itag = (myid + id_1st);
                // modf_mt.F90:467
                ierr = f_mpi_send(xqsecl, len_msg, MPI_DOUBLE, id_1st, itag, comm3d);
                // modf_mt.F90:468
            }
            // modf_mt.F90:470
            if ((myid == id_1st)) {
                // modf_mt.F90:472
                for (kp = 0; kp <= (npz - 1); kp += 1) {
                    // modf_mt.F90:473
                    for (jp = 0; jp <= (npy - 1); jp += 1) {
                        // modf_mt.F90:474
                        id_any = ((((ip * npy) * npz) + (jp * npz)) + kp);
                        // modf_mt.F90:476
                        if ((id_any == id_1st)) {
                            // modf_mt.F90:477
                            f_assign(xqsecl.section(Range(1, njl), Range(1, nkl), 1), [&](std::size_t _i) { return tp.section(i_sec_x(m), Range(1, njl), Range(1, nkl)).flat(_i); });
                            // modf_mt.F90:478
                            f_assign(xqsecl.section(Range(1, njl), Range(1, nkl), 2), [&](std::size_t _i) { return ux.section(i_sec_x(m), Range(1, njl), Range(1, nkl)).flat(_i); });
                            // modf_mt.F90:479
                            f_assign(xqsecl.section(Range(1, njl), Range(1, nkl), 3), [&](std::size_t _i) { return vy.section(i_sec_x(m), Range(1, njl), Range(1, nkl)).flat(_i); });
                            // modf_mt.F90:480
                            f_assign(xqsecl.section(Range(1, njl), Range(1, nkl), 4), [&](std::size_t _i) { return wz.section(i_sec_x(m), Range(1, njl), Range(1, nkl)).flat(_i); });
                            // modf_mt.F90:482
                            f_assign(xqsec_recv.section(Range(1, njl), Range(1, nkl), Range(1, nv), 0, 0), [&](std::size_t _i) { return xqsecl.section(Range(1, njl), Range(1, nkl), Range(1, nv)).flat(_i); });
                            // modf_mt.F90:483
                            continue;
                            // modf_mt.F90:484
                        } else {
                            // modf_mt.F90:485
                            len_msg = ((njl * nkl) * nv);
                            // modf_mt.F90:486
                            itag = (id_any + myid);
                            // modf_mt.F90:488
                            ierr = f_mpi_recv(xqsec_recv.section(Range(1, njl), Range(1, nkl), Range(1, nv), jp, kp), len_msg, MPI_DOUBLE, id_any, itag, comm3d, stat);
                            // modf_mt.F90:490
                        }
                        // modf_mt.F90:491
                    }
                    // modf_mt.F90:492
                }
                // modf_mt.F90:493
            }
            // modf_mt.F90:496
            if ((myid == id_1st)) {
                // modf_mt.F90:497
                for (kp = 0; kp <= (npz - 1); kp += 1) {
                    // modf_mt.F90:498
                    for (jp = 0; jp <= (npy - 1); jp += 1) {
                        // modf_mt.F90:499
                        for (k = 1; k <= nkl; k += 1) {
                            // modf_mt.F90:500
                            for (j = 1; j <= njl; j += 1) {
                                // modf_mt.F90:501
                                jj = (j + (jp * njl));
                                // modf_mt.F90:502
                                kk = (k + (kp * nkl));
                                // modf_mt.F90:504
                                f_assign(xqsecg.section(jj, kk, Range(1, nv)), [&](std::size_t _i) { return xqsec_recv.section(j, k, Range(1, nv), jp, kp).flat(_i); });
                                // modf_mt.F90:505
                            }
                            // modf_mt.F90:506
                        }
                        // modf_mt.F90:507
                    }
                    // modf_mt.F90:508
                }
                // modf_mt.F90:510
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, m);
                    f_string_assign(od_str, f_format(std::string("(i12.3)"), _vals), 40);
                }
                // modf_mt.F90:511
                f_string_assign(fscx, f_concat(f_concat(f_trim(f_adjustl(fsx)), std::string(".")), f_trim(f_adjustl(od_str))), 40);
                // modf_mt.F90:513
                vtr_open_file(f_trim(fscx), fdx(m));
                // modf_mt.F90:514
                vtr_write_mesh(fdx(m), y.section(Range(1, nj)), z.section(Range(1, nk)));
                // modf_mt.F90:515
                vtr_write_var(fdx(m), std::string("tp"), xqsecg.section(Range(default_bound, default_bound), Range(default_bound, default_bound), 1));
                // modf_mt.F90:516
                vtr_write_var(fdx(m), std::string("vl"), xqsecg.section(Range(default_bound, default_bound), Range(default_bound, default_bound), 3), xqsecg.section(Range(default_bound, default_bound), Range(default_bound, default_bound), 4));
                // modf_mt.F90:517
                vtr_write_var(fdx(m), std::string("ux"), xqsecg.section(Range(default_bound, default_bound), Range(default_bound, default_bound), 2));
                // modf_mt.F90:518
                vtr_close_file(fdx(m));
                // modf_mt.F90:519
                vtr_collect_file(fdx(m));
                // modf_mt.F90:520
            }
            // modf_mt.F90:521
        }
        // modf_mt.F90:523
        ierr = MPI_Barrier(comm3d);
        // modf_mt.F90:526
        for (m = 1; m <= n_sec_y; m += 1) {
            // modf_mt.F90:528
            id_1st = (ip_sec_y(m) * npz);
            // modf_mt.F90:530
            jp = ip_sec_y(m);
            // modf_mt.F90:532
            if (((jpy == jp) && (myid != id_1st))) {
                // modf_mt.F90:534
                for (i = 1; i <= nil; i += 1) {
                    // modf_mt.F90:535
                    for (k = 1; k <= nkl; k += 1) {
                        // modf_mt.F90:536
                        yqsecl(k, i, 1) = tp(i, i_sec_y(m), k);
                        // modf_mt.F90:537
                        yqsecl(k, i, 2) = ux(i, i_sec_y(m), k);
                        // modf_mt.F90:538
                        yqsecl(k, i, 3) = vy(i, i_sec_y(m), k);
                        // modf_mt.F90:539
                        yqsecl(k, i, 4) = wz(i, i_sec_y(m), k);
                        // modf_mt.F90:540
                    }
                    // modf_mt.F90:541
                }
                // modf_mt.F90:543
                len_msg = ((nkl * nil) * nv);
                // modf_mt.F90:544
                itag = (myid + id_1st);
                // modf_mt.F90:546
                ierr = f_mpi_send(yqsecl, len_msg, MPI_DOUBLE, id_1st, itag, comm3d);
                // modf_mt.F90:547
            }
            // modf_mt.F90:549
            if ((myid == id_1st)) {
                // modf_mt.F90:551
                for (ip = 0; ip <= (npx - 1); ip += 1) {
                    // modf_mt.F90:552
                    for (kp = 0; kp <= (npz - 1); kp += 1) {
                        // modf_mt.F90:553
                        id_any = ((((ip * npy) * npz) + (jp * npz)) + kp);
                        // modf_mt.F90:555
                        if ((id_any == id_1st)) {
                            // modf_mt.F90:556
                            for (i = 1; i <= nil; i += 1) {
                                // modf_mt.F90:557
                                for (k = 1; k <= nkl; k += 1) {
                                    // modf_mt.F90:558
                                    yqsecl(k, i, 1) = tp(i, i_sec_y(m), k);
                                    // modf_mt.F90:559
                                    yqsecl(k, i, 2) = ux(i, i_sec_y(m), k);
                                    // modf_mt.F90:560
                                    yqsecl(k, i, 3) = vy(i, i_sec_y(m), k);
                                    // modf_mt.F90:561
                                    yqsecl(k, i, 4) = wz(i, i_sec_y(m), k);
                                    // modf_mt.F90:562
                                }
                                // modf_mt.F90:563
                            }
                            // modf_mt.F90:565
                            f_assign(yqsec_recv.section(Range(1, nkl), Range(1, nil), Range(1, nv), 0, 0), [&](std::size_t _i) { return yqsecl.section(Range(1, nkl), Range(1, nil), Range(1, nv)).flat(_i); });
                            // modf_mt.F90:566
                            continue;
                            // modf_mt.F90:567
                        } else {
                            // modf_mt.F90:568
                            len_msg = ((nkl * nil) * nv);
                            // modf_mt.F90:569
                            itag = (id_any + myid);
                            // modf_mt.F90:571
                            ierr = f_mpi_recv(yqsec_recv.section(Range(1, nkl), Range(1, nil), Range(1, nv), kp, ip), len_msg, MPI_DOUBLE, id_any, itag, comm3d, stat);
                            // modf_mt.F90:573
                        }
                        // modf_mt.F90:574
                    }
                    // modf_mt.F90:575
                }
                // modf_mt.F90:576
            }
            // modf_mt.F90:579
            if ((myid == id_1st)) {
                // modf_mt.F90:580
                for (ip = 0; ip <= (npx - 1); ip += 1) {
                    // modf_mt.F90:581
                    for (kp = 0; kp <= (npz - 1); kp += 1) {
                        // modf_mt.F90:582
                        for (i = 1; i <= nil; i += 1) {
                            // modf_mt.F90:583
                            for (k = 1; k <= nkl; k += 1) {
                                // modf_mt.F90:584
                                kk = (k + (kp * nkl));
                                // modf_mt.F90:585
                                ii = (i + (ip * nil));
                                // modf_mt.F90:587
                                f_assign(yqsecg.section(kk, ii, Range(1, nv)), [&](std::size_t _i) { return yqsec_recv.section(k, i, Range(1, nv), kp, ip).flat(_i); });
                                // modf_mt.F90:588
                            }
                            // modf_mt.F90:589
                        }
                        // modf_mt.F90:590
                    }
                    // modf_mt.F90:591
                }
                // modf_mt.F90:593
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, m);
                    f_string_assign(od_str, f_format(std::string("(i12.3)"), _vals), 40);
                }
                // modf_mt.F90:594
                f_string_assign(fscy, f_concat(f_concat(f_trim(f_adjustl(fsy)), std::string(".")), f_trim(f_adjustl(od_str))), 40);
                // modf_mt.F90:596
                vtr_open_file(f_trim(fscy), fdy(m));
                // modf_mt.F90:597
                vtr_write_mesh(fdy(m), z.section(Range(1, nk)), x.section(Range(1, ni)));
                // modf_mt.F90:598
                vtr_write_var(fdy(m), std::string("tp"), yqsecg.section(Range(default_bound, default_bound), Range(default_bound, default_bound), 1));
                // modf_mt.F90:599
                vtr_write_var(fdy(m), std::string("vl"), yqsecg.section(Range(default_bound, default_bound), Range(default_bound, default_bound), 4), yqsecg.section(Range(default_bound, default_bound), Range(default_bound, default_bound), 2));
                // modf_mt.F90:600
                vtr_write_var(fdy(m), std::string("vy"), yqsecg.section(Range(default_bound, default_bound), Range(default_bound, default_bound), 3));
                // modf_mt.F90:601
                vtr_close_file(fdy(m));
                // modf_mt.F90:602
                vtr_collect_file(fdy(m));
                // modf_mt.F90:603
            }
            // modf_mt.F90:604
        }
        // modf_mt.F90:606
        return ;
    }
}
