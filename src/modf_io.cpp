// C++17 translation of lmn3d/src/modf_io.F90.
#include "lmn3d.hpp"
namespace modf_io {
    void rinp() {
        int i{};
        int j{};
        int yes{};
        // modf_io.F90:79
        if ((myid == 0)) {
            // modf_io.F90:80
            f_open(uinp, finp, std::string("old"), std::string("formatted"), std::string("asis"));
            // modf_io.F90:81
            f_read_namelist(uinp, "vinp", {{"irun", nml_target(irun)}, {"stime", nml_target(stime)}, {"etime", nml_target(etime)}, {"ht0", nml_target(ht0)}, {"cfl", nml_target(cfl)}, {"eot1", nml_target(eot1)}, {"eot2", nml_target(eot2)}, {"igrid", nml_target(igrid)}, {"savg", nml_target(savg)}, {"lx", nml_target(lx)}, {"ly", nml_target(ly)}, {"lz", nml_target(lz)}, {"nx_stret", nml_target(nx_stret)}, {"ny_stret", nml_target(ny_stret)}, {"nz_stret", nml_target(nz_stret)}, {"x_stret", nml_target(x_stret)}, {"y_stret", nml_target(y_stret)}, {"z_stret", nml_target(z_stret)}, {"inob", nml_target(inob)}, {"ep", nml_target(ep)}, {"ra", nml_target(ra)}, {"pr", nml_target(pr)}, {"rn", nml_target(rn)}, {"tangl", nml_target(tangl)}, {"re_dt", nml_target(re_dt)}, {"am_dt", nml_target(am_dt)}, {"rd_dt", nml_target(rd_dt)}, {"nu_dt", nml_target(nu_dt)}, {"mt_dt", nml_target(mt_dt)}, {"pt_dt", nml_target(pt_dt)}, {"smth", nml_target(smth)}, {"nud", nml_target(nud)}, {"nuu", nml_target(nuu)}, {"maxv", nml_target(maxv)}, {"rerp", nml_target(rerp)}, {"isec", nml_target(isec)}, {"xsta_sec", nml_target(xsta_sec)}, {"xend_sec", nml_target(xend_sec)}, {"xsep_sec", nml_target(xsep_sec)}, {"ibc", nml_target(ibc)}, {"xbc", nml_target(xbc)}});
            // modf_io.F90:82
            f_close(uinp);
            // modf_io.F90:83
        }
        // modf_io.F90:85
        ierr = MPI_Bcast(f_ptr(irun), 1, MPI_INT, 0, comm3d);
        // modf_io.F90:86
        ierr = MPI_Bcast(f_ptr(stime), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:87
        ierr = MPI_Bcast(f_ptr(etime), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:88
        ierr = MPI_Bcast(f_ptr(ht0), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:89
        ierr = MPI_Bcast(f_ptr(cfl), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:90
        ierr = MPI_Bcast(f_ptr(eot1), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:91
        ierr = MPI_Bcast(f_ptr(eot2), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:92
        ierr = MPI_Bcast(f_ptr(igrid), 1, MPI_INT, 0, comm3d);
        // modf_io.F90:94
        ierr = MPI_Bcast(f_ptr(savg), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:96
        ierr = MPI_Bcast(f_ptr(lx), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:97
        ierr = MPI_Bcast(f_ptr(ly), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:98
        ierr = MPI_Bcast(f_ptr(lz), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:99
        ierr = MPI_Bcast(f_ptr(nx_stret), 1, MPI_INT, 0, comm3d);
        // modf_io.F90:100
        ierr = MPI_Bcast(f_ptr(ny_stret), 1, MPI_INT, 0, comm3d);
        // modf_io.F90:101
        ierr = MPI_Bcast(f_ptr(nz_stret), 1, MPI_INT, 0, comm3d);
        // modf_io.F90:102
        ierr = MPI_Bcast(f_ptr(x_stret), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:103
        ierr = MPI_Bcast(f_ptr(y_stret), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:104
        ierr = MPI_Bcast(f_ptr(z_stret), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:106
        ierr = MPI_Bcast(f_ptr(inob), 1, MPI_INT, 0, comm3d);
        // modf_io.F90:107
        ierr = MPI_Bcast(f_ptr(ep), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:108
        ierr = MPI_Bcast(f_ptr(ra), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:109
        ierr = MPI_Bcast(f_ptr(pr), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:110
        ierr = MPI_Bcast(f_ptr(rn), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:111
        ierr = MPI_Bcast(f_ptr(tangl), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:113
        ierr = MPI_Bcast(f_ptr(re_dt), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:114
        ierr = MPI_Bcast(f_ptr(am_dt), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:115
        ierr = MPI_Bcast(f_ptr(rd_dt), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:116
        ierr = MPI_Bcast(f_ptr(nu_dt), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:117
        ierr = MPI_Bcast(f_ptr(mt_dt), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:118
        ierr = MPI_Bcast(f_ptr(pt_dt), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:120
        ierr = MPI_Bcast(f_ptr(smth), 1, MPI_INT, 0, comm3d);
        // modf_io.F90:121
        ierr = MPI_Bcast(f_ptr(nud), 1, MPI_INT, 0, comm3d);
        // modf_io.F90:122
        ierr = MPI_Bcast(f_ptr(nuu), 1, MPI_INT, 0, comm3d);
        // modf_io.F90:123
        ierr = MPI_Bcast(f_ptr(maxv), 1, MPI_INT, 0, comm3d);
        // modf_io.F90:124
        ierr = MPI_Bcast(f_ptr(rerp), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:126
        ierr = MPI_Bcast(f_ptr(isec), 1, MPI_INT, 0, comm3d);
        // modf_io.F90:127
        ierr = MPI_Bcast(f_ptr(xsta_sec), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:128
        ierr = MPI_Bcast(f_ptr(xend_sec), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:129
        ierr = MPI_Bcast(f_ptr(xsep_sec), 1, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:131
        ierr = MPI_Bcast(f_ptr(ibc.section(Range(1, 6), 1)), 6, MPI_INT, 0, comm3d);
        // modf_io.F90:132
        ierr = MPI_Bcast(f_ptr(xbc.section(Range(1, 6), 1)), 6, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:133
        ierr = MPI_Bcast(f_ptr(ibc.section(Range(1, 6), 2)), 6, MPI_INT, 0, comm3d);
        // modf_io.F90:134
        ierr = MPI_Bcast(f_ptr(xbc.section(Range(1, 6), 2)), 6, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:135
        ierr = MPI_Bcast(f_ptr(ibc.section(Range(1, 6), 3)), 6, MPI_INT, 0, comm3d);
        // modf_io.F90:136
        ierr = MPI_Bcast(f_ptr(xbc.section(Range(1, 6), 3)), 6, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:137
        ierr = MPI_Bcast(f_ptr(ibc.section(Range(1, 6), 4)), 6, MPI_INT, 0, comm3d);
        // modf_io.F90:138
        ierr = MPI_Bcast(f_ptr(xbc.section(Range(1, 6), 4)), 6, MPI_DOUBLE, 0, comm3d);
        // modf_io.F90:140
        if ((irun == 0)) {
            // modf_io.F90:141
            if ((myid == 0)) {
                // modf_io.F90:142
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  initfq used"));
                    f_write(uinf, std::string("(a13     )"), _vals);
                }
                // modf_io.F90:143
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  start time = "));
                    f_values(_vals, stime);
                    f_write(uinf, std::string("(a15,f9.2)"), _vals);
                }
                // modf_io.F90:144
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  end   time = "));
                    f_values(_vals, etime);
                    f_write(uinf, std::string("(a15,f9.2)"), _vals);
                }
                // modf_io.F90:146
                if ((stime > 0.e0)) {
                    {
                        std::vector<FValue> _vals;
                        f_values(_vals, std::string("  stime is reset to 0"));
                        f_write(uinf, std::string("(a21)"), _vals);
                    }
                }
                // modf_io.F90:147
            }
            // modf_io.F90:148
            stime = 0.e0;
            // modf_io.F90:149
        } else if ((irun == 1)) {
            // modf_io.F90:150
            if ((myid == 0)) {
                // modf_io.F90:151
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  run restarts"));
                    f_write(uinf, std::string("(a14     )"), _vals);
                }
                // modf_io.F90:152
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  start time = "));
                    f_values(_vals, stime);
                    f_write(uinf, std::string("(a15,f9.2)"), _vals);
                }
                // modf_io.F90:153
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  end   time = "));
                    f_values(_vals, etime);
                    f_write(uinf, std::string("(a15,f9.2)"), _vals);
                }
                // modf_io.F90:154
            }
            // modf_io.F90:155
        } else if ((irun == 2)) {
            // modf_io.F90:156
            if ((myid == 0)) {
                // modf_io.F90:157
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  linear temerat distr used to init"));
                    f_write(uinf, std::string("(a35     )"), _vals);
                }
                // modf_io.F90:158
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  start time = "));
                    f_values(_vals, stime);
                    f_write(uinf, std::string("(a15,f9.2)"), _vals);
                }
                // modf_io.F90:159
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  end   time = "));
                    f_values(_vals, etime);
                    f_write(uinf, std::string("(a15,f9.2)"), _vals);
                }
                // modf_io.F90:161
                if ((stime > 0.e0)) {
                    {
                        std::vector<FValue> _vals;
                        f_values(_vals, std::string("  stime is reset to 0"));
                        f_write(uinf, std::string("(a21)"), _vals);
                    }
                }
                // modf_io.F90:162
            }
            // modf_io.F90:163
            stime = 0.e0;
            // modf_io.F90:164
        } else {
            // modf_io.F90:165
            if ((myid == 0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  irun beyond"));
                    f_write(uinf, std::string("(a13)"), _vals);
                }
            }
            // modf_io.F90:166
            ierr = MPI_Finalize();
            // modf_io.F90:167
            std::exit(0);
            // modf_io.F90:168
        }
        // modf_io.F90:170
        if ((myid == 0)) {
            // modf_io.F90:171
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  upper limit is"));
                f_values(_vals, ht0);
                f_write(uinf, std::string("(a16,f9.2)"), _vals);
            }
            // modf_io.F90:172
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  cfl = "));
                f_values(_vals, cfl);
                f_write(uinf, std::string("(a8, f9.2)"), _vals);
            }
            // modf_io.F90:174
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  time intervals to print flow field "));
                f_values(_vals, eot1);
                f_write(uinf, std::string("(a37,f9.2)"), _vals);
            }
            // modf_io.F90:175
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  time intervals to print time-averaged and restarted files "));
                f_values(_vals, eot2);
                f_write(uinf, std::string("(a60,f9.2)"), _vals);
            }
            // modf_io.F90:177
            if ((igrid == 0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  print flow fileds with half grid"));
                    f_write(uinf, std::string("(a34)"), _vals);
                }
            }
            // modf_io.F90:178
            if ((igrid == 1)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  print flow fileds with full grid"));
                    f_write(uinf, std::string("(a34)"), _vals);
                }
            }
            // modf_io.F90:180
            if ((savg < etime)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  print time-averaged flow from time "));
                    f_write(uinf, std::string("(a37)"), _vals);
                }
            }
            // modf_io.F90:181
        }
        // modf_io.F90:183
        vl = ((lx * ly) * lz);
        // modf_io.F90:184
        mass = (vl * 1.e0);
        // modf_io.F90:185
        if ((myid == 0)) {
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  lx/y/z = "));
                f_values(_vals, lx);
                f_values(_vals, ly);
                f_values(_vals, lz);
                f_write(uinf, std::string("(a11,3f10.3)"), _vals);
            }
        }
        // modf_io.F90:187
        if ((myid == 0)) {
            // modf_io.F90:188
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  strech in x- "));
                f_values(_vals, x_stret);
                f_values(_vals, std::string(" include "));
                f_values(_vals, nx_stret);
                f_values(_vals, std::string(" pts"));
                f_write(uinf, std::string("(a15,f9.2,a9,i4,a4)"), _vals);
            }
            // modf_io.F90:189
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  strech in y- "));
                f_values(_vals, y_stret);
                f_values(_vals, std::string(" include "));
                f_values(_vals, ny_stret);
                f_values(_vals, std::string(" pts"));
                f_write(uinf, std::string("(a15,f9.2,a9,i4,a4)"), _vals);
            }
            // modf_io.F90:190
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  strech in z- "));
                f_values(_vals, z_stret);
                f_values(_vals, std::string(" include "));
                f_values(_vals, nz_stret);
                f_values(_vals, std::string(" pts"));
                f_write(uinf, std::string("(a15,f9.2,a9,i4,a4)"), _vals);
            }
            // modf_io.F90:191
        }
        // modf_io.F90:193
        if ((myid == 0)) {
            // modf_io.F90:194
            if ((inob == 0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  OB approx"));
                    f_write(uinf, std::string("(a11)"), _vals);
                }
            }
            // modf_io.F90:195
            if ((inob == 1)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  nOB approx"));
                    f_write(uinf, std::string("(a12)"), _vals);
                }
            }
            // modf_io.F90:196
        }
        // modf_io.F90:198
        if ((!(((inob == 0) || (inob == 1))))) {
            // modf_io.F90:199
            if ((myid == 0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  inob beyond"));
                    f_write(uinf, std::string("(a13)"), _vals);
                }
            }
            // modf_io.F90:200
            ierr = MPI_Finalize();
            // modf_io.F90:201
            std::exit(0);
            // modf_io.F90:202
        }
        // modf_io.F90:204
        if ((inob == 0)) {
            // modf_io.F90:205
            if ((std::abs((ep - 0.005e0)) > 1.e-6)) {
                // modf_io.F90:206
                if ((myid == 0)) {
                    // modf_io.F90:207
                    {
                        std::vector<FValue> _vals;
                        f_values(_vals, std::string("  ep=0.005 for OB"));
                        f_write(uinf, std::string("(a17)"), _vals);
                    }
                    // modf_io.F90:208
                }
                // modf_io.F90:209
                ierr = MPI_Finalize();
                // modf_io.F90:210
                std::exit(0);
                // modf_io.F90:211
            }
            // modf_io.F90:212
        }
        // modf_io.F90:214
        fr = (2.e0 * ep);
        // modf_io.F90:215
        re = std::sqrt((ra / pr));
        // modf_io.F90:216
        if ((myid == 0)) {
            // modf_io.F90:217
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  Rayleigh number = "));
                f_values(_vals, ra);
                f_write(uinf, std::string("(a20, e10.3)"), _vals);
            }
            // modf_io.F90:218
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  Prandtl  number = "));
                f_values(_vals, pr);
                f_write(uinf, std::string("(a20, f10.3)"), _vals);
            }
            // modf_io.F90:219
        }
        // modf_io.F90:221
        if ((std::abs(rn) < static_cast<double>(1.e-8f))) {
            // modf_io.F90:222
            if ((myid == 0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  Rossby number \\= 0"));
                    f_write(uinf, std::string("(a20)"), _vals);
                }
            }
            // modf_io.F90:223
            ierr = MPI_Finalize();
            // modf_io.F90:224
            std::exit(0);
            // modf_io.F90:225
        }
        // modf_io.F90:227
        if ((rn < 0.e0)) {
            // modf_io.F90:228
            if ((myid == 0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  RBc: no rotating"));
                    f_write(uinf, std::string("(a18)"), _vals);
                }
            }
            // modf_io.F90:229
            rrn = 0.e0;
            // modf_io.F90:230
        } else {
            // modf_io.F90:231
            if ((myid == 0)) {
                // modf_io.F90:232
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  rotating RBc"));
                    f_write(uinf, std::string("(a14      )"), _vals);
                }
                // modf_io.F90:233
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  Rossby no = "));
                    f_values(_vals, rn);
                    f_write(uinf, std::string("(a14,f10.3)"), _vals);
                }
                // modf_io.F90:234
            }
            // modf_io.F90:236
            rrn = (1.e0 / rn);
            // modf_io.F90:237
        }
        // modf_io.F90:239
        if ((myid == 0)) {
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  tilting angle = "));
                f_values(_vals, tangl);
                f_write(uinf, std::string("(a18,f10.3)"), _vals);
            }
        }
        // modf_io.F90:241
        if (((std::abs(tangl) > 0.e0) && (rn > 0.e0))) {
            // modf_io.F90:242
            if ((myid == 0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  prohibit tilting for rRBc"));
                    f_write(uinf, std::string("(a28)"), _vals);
                }
            }
            // modf_io.F90:243
            ierr = MPI_Finalize();
            // modf_io.F90:244
            std::exit(0);
            // modf_io.F90:245
        }
        // modf_io.F90:247
        if ((myid == 0)) {
            // modf_io.F90:248
            if ((re_dt > 0.e0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  print re"));
                    f_write(uinf, std::string("(a10)"), _vals);
                }
            }
            // modf_io.F90:249
            if ((am_dt > 0.e0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  print angular momentum"));
                    f_write(uinf, std::string("(a24)"), _vals);
                }
            }
            // modf_io.F90:250
            if ((nu_dt > 0.e0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  print nu"));
                    f_write(uinf, std::string("(a10)"), _vals);
                }
            }
            // modf_io.F90:251
            if ((rd_dt > 0.e0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  print residual"));
                    f_write(uinf, std::string("(a16)"), _vals);
                }
            }
            // modf_io.F90:252
            if ((mt_dt > 0.e0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  print monit files"));
                    f_write(uinf, std::string("(a19)"), _vals);
                }
            }
            // modf_io.F90:254
            if (((pt_dt > 0.e0) && (inob == 1))) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  print thermo-pressure"));
                    f_write(uinf, std::string("(a23)"), _vals);
                }
            }
            // modf_io.F90:255
        }
        // modf_io.F90:257
        if ((myid == 0)) {
            // modf_io.F90:258
            if ((smth == 1)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  lgs in mg"));
                    f_write(uinf, std::string("(a11)"), _vals);
                }
            }
            // modf_io.F90:259
            if ((smth == 2)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  pgs in mg"));
                    f_write(uinf, std::string("(a11)"), _vals);
                }
            }
            // modf_io.F90:260
            if ((smth == 3)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  srj2 in mg"));
                    f_write(uinf, std::string("(a12)"), _vals);
                }
            }
            // modf_io.F90:261
            if ((smth == 4)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  srj3 in mg"));
                    f_write(uinf, std::string("(a12)"), _vals);
                }
            }
            // modf_io.F90:262
        }
        // modf_io.F90:264
        if ((!(((((smth == 1) || (smth == 2)) || (smth == 3)) || (smth == 4))))) {
            // modf_io.F90:265
            if ((myid == 0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  smth beyond"));
                    f_write(uinf, std::string("(a13)"), _vals);
                }
            }
            // modf_io.F90:266
            ierr = MPI_Finalize();
            // modf_io.F90:267
            std::exit(0);
            // modf_io.F90:268
        }
        // modf_io.F90:270
        if ((myid == 0)) {
            // modf_io.F90:271
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  in mg, nlev/nud/nuu = "));
                f_values(_vals, nlev);
                f_values(_vals, nuu);
                f_values(_vals, nud);
                f_write(uinf, std::string("(a24,3i4 )"), _vals);
            }
            // modf_io.F90:272
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("         maxv = "));
                f_values(_vals, maxv);
                f_write(uinf, std::string("(a16, i4 )"), _vals);
            }
            // modf_io.F90:273
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("         rerp = "));
                f_values(_vals, rerp);
                f_write(uinf, std::string("(a16,e9.2)"), _vals);
            }
            // modf_io.F90:274
        }
        // modf_io.F90:276
        if ((isec == 1)) {
            // modf_io.F90:277
            if ((myid == 0)) {
                // modf_io.F90:278
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  print sections"));
                    f_write(uinf, std::string("(a16)"), _vals);
                }
                // modf_io.F90:279
            }
            // modf_io.F90:281
            if ((f_mod(static_cast<int>((xsep_sec * 1000.e0)), 10) != 0)) {
                // modf_io.F90:283
                nefsc = (-3);
                // modf_io.F90:284
            } else {
                // modf_io.F90:285
                if ((f_mod(static_cast<int>((xsep_sec * 100.e0)), 10) != 0)) {
                    // modf_io.F90:287
                    nefsc = (-2);
                    // modf_io.F90:288
                } else {
                    // modf_io.F90:289
                    if ((f_mod(static_cast<int>((xsep_sec * 10.e0)), 10) != 0)) {
                        // modf_io.F90:291
                        nefsc = (-1);
                        // modf_io.F90:292
                    } else {
                        // modf_io.F90:293
                        if ((f_mod(static_cast<int>(xsep_sec), 10) != 0)) {
                            // modf_io.F90:295
                            nefsc = 0;
                            // modf_io.F90:296
                        } else {
                            // modf_io.F90:297
                            if ((f_mod(static_cast<int>(xsep_sec), 100) != 0)) {
                                // modf_io.F90:299
                                nefsc = 1;
                                // modf_io.F90:300
                            } else {
                                // modf_io.F90:301
                                if ((f_mod(static_cast<int>(xsep_sec), 1000) != 0)) {
                                    // modf_io.F90:303
                                    nefsc = 2;
                                    // modf_io.F90:304
                                } else {
                                    // modf_io.F90:306
                                    nefsc = 3;
                                    // modf_io.F90:307
                                }
                                // modf_io.F90:308
                            }
                            // modf_io.F90:309
                        }
                        // modf_io.F90:310
                    }
                    // modf_io.F90:311
                }
                // modf_io.F90:312
            }
            // modf_io.F90:313
        }
        // modf_io.F90:315
        if (((isec == 1) && (xsta_sec > xend_sec))) {
            // modf_io.F90:316
            if ((myid == 0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  if isec=1, xsta < xend"));
                    f_write(uinf, std::string("(a24)"), _vals);
                }
            }
            // modf_io.F90:317
            ierr = MPI_Finalize();
            // modf_io.F90:318
            std::exit(0);
            // modf_io.F90:319
        }
        // modf_io.F90:322
        for (i = 1; i <= 6; i += 1) {
            // modf_io.F90:323
            yes = ((((ibc(i, 1) == 0) || (ibc(i, 1) == 1)) || (ibc(i, 1) == 2)));
            // modf_io.F90:325
            if ((!yes)) {
                // modf_io.F90:326
                if ((myid == 0)) {
                    // modf_io.F90:327
                    {
                        std::vector<FValue> _vals;
                        f_values(_vals, std::string("  tp: ibc = 0,1,2"));
                        f_write(uinf, std::string("(a17)"), _vals);
                    }
                    // modf_io.F90:328
                }
                // modf_io.F90:330
                ierr = MPI_Finalize();
                // modf_io.F90:331
                std::exit(0);
                // modf_io.F90:332
            }
            // modf_io.F90:333
        }
        // modf_io.F90:335
        for (j = 2; j <= 4; j += 1) {
            // modf_io.F90:336
            for (i = 1; i <= 6; i += 1) {
                // modf_io.F90:337
                yes = (((ibc(i, j) == 0) || (ibc(i, j) == 1)));
                // modf_io.F90:339
                if ((!yes)) {
                    // modf_io.F90:340
                    if ((myid == 0)) {
                        // modf_io.F90:341
                        {
                            std::vector<FValue> _vals;
                            f_values(_vals, std::string("  vel: ibc = 0,1"));
                            f_write(uinf, std::string("(a16)"), _vals);
                        }
                        // modf_io.F90:342
                    }
                    // modf_io.F90:344
                    ierr = MPI_Finalize();
                    // modf_io.F90:345
                    std::exit(0);
                    // modf_io.F90:346
                }
                // modf_io.F90:347
            }
            // modf_io.F90:348
        }
        // modf_io.F90:350
        if ((ipd(1) == 1)) {
            // modf_io.F90:351
            for (j = 1; j <= 4; j += 1) {
                // modf_io.F90:352
                for (i = 1; i <= 2; i += 1) {
                    // modf_io.F90:353
                    if ((ibc(i, j) != 0)) {
                        // modf_io.F90:354
                        if ((myid == 0)) {
                            // modf_io.F90:355
                            {
                                std::vector<FValue> _vals;
                                f_values(_vals, std::string("  ibc(1:2,:) = 0 for ipd(1)"));
                                f_write(uinf, std::string("(a27)"), _vals);
                            }
                            // modf_io.F90:356
                        }
                        // modf_io.F90:358
                        ierr = MPI_Finalize();
                        // modf_io.F90:359
                        std::exit(0);
                        // modf_io.F90:360
                    }
                    // modf_io.F90:361
                }
                // modf_io.F90:362
            }
            // modf_io.F90:363
        }
        // modf_io.F90:365
        if ((ipd(2) == 1)) {
            // modf_io.F90:366
            for (j = 1; j <= 4; j += 1) {
                // modf_io.F90:367
                for (i = 3; i <= 4; i += 1) {
                    // modf_io.F90:368
                    if ((ibc(i, j) != 0)) {
                        // modf_io.F90:369
                        if ((myid == 0)) {
                            // modf_io.F90:370
                            {
                                std::vector<FValue> _vals;
                                f_values(_vals, std::string("  ibc(3:4,:) = 0 for ipd(2)"));
                                f_write(uinf, std::string("(a27)"), _vals);
                            }
                            // modf_io.F90:371
                        }
                        // modf_io.F90:373
                        ierr = MPI_Finalize();
                        // modf_io.F90:374
                        std::exit(0);
                        // modf_io.F90:375
                    }
                    // modf_io.F90:376
                }
                // modf_io.F90:377
            }
            // modf_io.F90:378
        }
        // modf_io.F90:380
        if ((ipd(3) == 1)) {
            // modf_io.F90:381
            for (j = 1; j <= 4; j += 1) {
                // modf_io.F90:382
                for (i = 5; i <= 6; i += 1) {
                    // modf_io.F90:383
                    if ((ibc(i, j) != 0)) {
                        // modf_io.F90:384
                        if ((myid == 0)) {
                            // modf_io.F90:385
                            {
                                std::vector<FValue> _vals;
                                f_values(_vals, std::string("  ibc(5:6,:) = 0 for ipd(3)"));
                                f_write(uinf, std::string("(a27)"), _vals);
                            }
                            // modf_io.F90:386
                        }
                        // modf_io.F90:388
                        ierr = MPI_Finalize();
                        // modf_io.F90:389
                        std::exit(0);
                        // modf_io.F90:390
                    }
                    // modf_io.F90:391
                }
                // modf_io.F90:392
            }
            // modf_io.F90:393
        }
        // modf_io.F90:395
        if ((myid == 0)) {
            // modf_io.F90:396
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  ibc for tp: "));
                for (i = 1; i <= 6; i += 1) {
                    f_values(_vals, ibc(i, 1));
                }
                f_write(uinf, std::string("(a14,6i7  )"), _vals);
            }
            // modf_io.F90:397
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  xbc for tp: "));
                for (i = 1; i <= 6; i += 1) {
                    f_values(_vals, xbc(i, 1));
                }
                f_write(uinf, std::string("(a14,6f7.3)"), _vals);
            }
            // modf_io.F90:399
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  ibc for ux: "));
                for (i = 1; i <= 6; i += 1) {
                    f_values(_vals, ibc(i, 2));
                }
                f_write(uinf, std::string("(a14,6i7  )"), _vals);
            }
            // modf_io.F90:400
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  xbc for ux: "));
                for (i = 1; i <= 6; i += 1) {
                    f_values(_vals, xbc(i, 2));
                }
                f_write(uinf, std::string("(a14,6f7.3)"), _vals);
            }
            // modf_io.F90:402
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  ibc for vy: "));
                for (i = 1; i <= 6; i += 1) {
                    f_values(_vals, ibc(i, 3));
                }
                f_write(uinf, std::string("(a14,6i7  )"), _vals);
            }
            // modf_io.F90:403
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  xbc for vy: "));
                for (i = 1; i <= 6; i += 1) {
                    f_values(_vals, xbc(i, 3));
                }
                f_write(uinf, std::string("(a14,6f7.3)"), _vals);
            }
            // modf_io.F90:405
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  ibc for wz: "));
                for (i = 1; i <= 6; i += 1) {
                    f_values(_vals, ibc(i, 4));
                }
                f_write(uinf, std::string("(a14,6i7  )"), _vals);
            }
            // modf_io.F90:406
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  xbc for wz: "));
                for (i = 1; i <= 6; i += 1) {
                    f_values(_vals, xbc(i, 4));
                }
                f_write(uinf, std::string("(a14,6f7.3)"), _vals);
            }
            // modf_io.F90:407
        }
        // modf_io.F90:409
        return ;
    }
    void restart() {
        int i{};
        int j{};
        int k{};
        int id{};
        int nxl_in{};
        int nyl_in{};
        int nzl_in{};
        int alive{};
        double pert{};
        std::string id_str = std::string(50, ' ');
        std::string rstt_str = std::string(50, ' ');
        // modf_io.F90:430
        pert = 0.e0;
        // modf_io.F90:432
        if ((myid == 0)) {
            // modf_io.F90:433
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("> restart.F90"));
                f_write(uinf, std::string("(a13)"), _vals);
            }
            // modf_io.F90:434
        }
        // modf_io.F90:436
        if ((myid == 0)) {
            // modf_io.F90:437
            for (id = 0; id <= (nprocs - 1); id += 1) {
                // modf_io.F90:438
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, id);
                    f_string_assign(id_str, f_format(std::string("(i20.4)"), _vals), 50);
                }
                // modf_io.F90:439
                f_string_assign(rstt_str, f_concat(f_concat(std::string("./rstt/rstt."), f_trim(f_adjustl(id_str))), std::string(".bin")), 50);
                // modf_io.F90:441
                alive = std::filesystem::exists(f_trim(rstt_str));
                // modf_io.F90:442
                if ((!alive)) {
                    break;
                }
                // modf_io.F90:443
            }
            // modf_io.F90:444
        }
        // modf_io.F90:446
        ierr = MPI_Bcast(f_ptr(alive), 1, MPI_INT, 0, comm3d);
        // modf_io.F90:448
        if ((!alive)) {
            // modf_io.F90:449
            if ((myid == 0)) {
                // modf_io.F90:450
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  "));
                    f_values(_vals, rstt_str);
                    f_values(_vals, std::string("not exist."));
                    f_write(uinf, std::string("*"), _vals);
                }
                // modf_io.F90:451
            }
            // modf_io.F90:453
            ierr = MPI_Finalize();
            // modf_io.F90:454
            std::exit(0);
            // modf_io.F90:455
        }
        // modf_io.F90:457
        {
            std::vector<FValue> _vals;
            f_values(_vals, myid);
            f_string_assign(id_str, f_format(std::string("(i20.4)"), _vals), 50);
        }
        // modf_io.F90:458
        f_string_assign(rstt_str, f_concat(f_concat(std::string("./rstt/rstt."), f_trim(f_adjustl(id_str))), std::string(".bin")), 50);
        // modf_io.F90:460
        f_open(urst, rstt_str, std::string("old"), std::string("unformatted"), std::string("asis"));
        // modf_io.F90:462
        {
            BinaryRecord _record(urst, false);
            _record.read(nxl_in);
            _record.read(nyl_in);
            _record.read(nzl_in);
        }
        // modf_io.F90:464
        if ((((nxl_in != nxl) || (nyl_in != nyl)) || (nzl_in != nzl))) {
            // modf_io.F90:465
            if ((myid == 0)) {
                // modf_io.F90:466
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("nxl/nyl/nzl in "));
                    f_values(_vals, rstt_str);
                    f_values(_vals, std::string(" wrong."));
                    f_write(uinf, std::string("*"), _vals);
                }
                // modf_io.F90:467
            }
            // modf_io.F90:469
            ierr = MPI_Finalize();
            // modf_io.F90:470
            std::exit(0);
            // modf_io.F90:471
        }
        // modf_io.F90:473
        {
            BinaryRecord _record(urst, false);
            for (k = 1; k <= nzl; k += 1) {
                for (j = 1; j <= nyl; j += 1) {
                    for (i = 1; i <= nxl; i += 1) {
                        _record.read(ux(i, j, k));
                    }
                }
            }
            for (k = 1; k <= nzl; k += 1) {
                for (j = 1; j <= nyl; j += 1) {
                    for (i = 1; i <= nxl; i += 1) {
                        _record.read(px(i, j, k));
                    }
                }
            }
            for (k = 1; k <= nzl; k += 1) {
                for (j = 1; j <= nyl; j += 1) {
                    for (i = 1; i <= nxl; i += 1) {
                        _record.read(vy(i, j, k));
                    }
                }
            }
            for (k = 1; k <= nzl; k += 1) {
                for (j = 1; j <= nyl; j += 1) {
                    for (i = 1; i <= nxl; i += 1) {
                        _record.read(py(i, j, k));
                    }
                }
            }
            for (k = 1; k <= nzl; k += 1) {
                for (j = 1; j <= nyl; j += 1) {
                    for (i = 1; i <= nxl; i += 1) {
                        _record.read(wz(i, j, k));
                    }
                }
            }
            for (k = 1; k <= nzl; k += 1) {
                for (j = 1; j <= nyl; j += 1) {
                    for (i = 1; i <= nxl; i += 1) {
                        _record.read(pz(i, j, k));
                    }
                }
            }
            for (k = 1; k <= nzl; k += 1) {
                for (j = 1; j <= nyl; j += 1) {
                    for (i = 1; i <= nxl; i += 1) {
                        _record.read(tp(i, j, k));
                    }
                }
            }
        }
        // modf_io.F90:481
        f_close(urst);
        // modf_io.F90:483
        if ((inob == 0)) {
            // modf_io.F90:484
            f_assign(tp, [&](std::size_t _i) { return (tp.flat(_i) + pert); });
            // modf_io.F90:485
            pt = 1.e0;
            // modf_io.F90:486
            f_assign(ro, [&](std::size_t _i) { return 1.e0; });
            // modf_io.F90:487
        } else if ((inob == 1)) {
            // modf_io.F90:488
            thmp();
            // modf_io.F90:489
            f_assign(ro, [&](std::size_t _i) { return (pt / tp.flat(_i)); });
            // modf_io.F90:490
        }
        // modf_io.F90:492
        return ;
    }
    void nusselt() {
        int i{};
        int j{};
        int k{};
        double tw{};
        double kw{};
        double nu_jmin{};
        double nu_jmax{};
        double nu_kmin{};
        double nu_kmax{};
        double nul{};
        double dx{};
        double dz{};
        double dy{};
        double ds{};
        double tx0{};
        double tx1{};
        double tx2{};
        double tx3{};
        double ty0{};
        double ty1{};
        double ty2{};
        double ty3{};
        FArray<double, 2> ydiff_quot({{{1, nxl}, {1, nzl}}});
        FArray<double, 2> zdiff_quot({{{1, nxl}, {1, nyl}}});
        // modf_io.F90:516
        nu_jmin = 0.e0;
        // modf_io.F90:517
        nu_jmax = 0.e0;
        // modf_io.F90:518
        nu_kmin = 0.e0;
        // modf_io.F90:519
        nu_kmax = 0.e0;
        // modf_io.F90:521
        if ((ibc(5, 1) == 1)) {
            // modf_io.F90:522
            if ((my_south == MPI_PROC_NULL)) {
                // modf_io.F90:523
                f_assign(zdiff_quot, [&](std::size_t _i) { return 0.e0; });
                // modf_io.F90:525
                tx0 = 0.e0;
                // modf_io.F90:526
                gridfunc(nz, nz_stret, lz, z_stret, az_stret, dz_stret, 0.5e0, tx1);
                // modf_io.F90:527
                gridfunc(nz, nz_stret, lz, z_stret, az_stret, dz_stret, 1.5e0, tx2);
                // modf_io.F90:528
                gridfunc(nz, nz_stret, lz, z_stret, az_stret, dz_stret, 2.5e0, tx3);
                // modf_io.F90:530
                for (j = 1; j <= nyl; j += 1) {
                    // modf_io.F90:531
                    tw = (xbc(5, 1) + tbz0(j));
                    // modf_io.F90:532
                    kw = ((std::pow(tw, (1.5e0)) * ((1.e0 + skc))) / ((tw + skc)));
                    // modf_io.F90:533
                    if ((inob == 0)) {
                        kw = 1.e0;
                    }
                    // modf_io.F90:535
                    dy = (yl((j + 1)) - yl(j));
                    // modf_io.F90:536
                    for (i = 1; i <= nxl; i += 1) {
                        // modf_io.F90:537
                        ty0 = tw;
                        // modf_io.F90:538
                        ty1 = tp(i, j, 1);
                        // modf_io.F90:539
                        ty2 = tp(i, j, 2);
                        // modf_io.F90:540
                        ty3 = tp(i, j, 3);
                        // modf_io.F90:542
                        diff_quot_3rd(tx0, tx1, tx2, tx3, ty0, ty1, ty2, ty3, zdiff_quot(i, j));
                        // modf_io.F90:544
                        dx = (xl((i + 1)) - xl(i));
                        // modf_io.F90:545
                        ds = (dx * dy);
                        // modf_io.F90:547
                        nu_kmin = (nu_kmin + ((zdiff_quot(i, j) * kw) * ds));
                        // modf_io.F90:548
                    }
                    // modf_io.F90:549
                }
                // modf_io.F90:550
            }
            // modf_io.F90:552
            nul = nu_kmin;
            // modf_io.F90:553
            ierr = MPI_Reduce(f_ptr(nul), f_ptr(nu_kmin), 1, MPI_DOUBLE, MPI_SUM, 0, comm3d);
            // modf_io.F90:555
            if ((myid == 0)) {
                // modf_io.F90:556
                nu_kmin = ((nu_kmin / ((2.e0 * ep))) / ((ly * lx)));
                // modf_io.F90:557
                nu_kmin = std::abs(nu_kmin);
                // modf_io.F90:559
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, tot_time);
                    f_values(_vals, std::string(", "));
                    f_values(_vals, nu_kmin);
                    f_write(unu5, std::string("(e16.8e3,a,e16.8e3)"), _vals);
                }
                // modf_io.F90:560
            }
            // modf_io.F90:561
        }
        // modf_io.F90:563
        if ((ibc(6, 1) == 1)) {
            // modf_io.F90:564
            if ((my_north == MPI_PROC_NULL)) {
                // modf_io.F90:565
                f_assign(zdiff_quot, [&](std::size_t _i) { return 0.e0; });
                // modf_io.F90:567
                tx0 = lz;
                // modf_io.F90:568
                gridfunc(nz, nz_stret, lz, z_stret, az_stret, dz_stret, (static_cast<double>(nz) - 0.5e0), tx1);
                // modf_io.F90:569
                gridfunc(nz, nz_stret, lz, z_stret, az_stret, dz_stret, (static_cast<double>(nz) - 1.5e0), tx2);
                // modf_io.F90:570
                gridfunc(nz, nz_stret, lz, z_stret, az_stret, dz_stret, (static_cast<double>(nz) - 2.5e0), tx3);
                // modf_io.F90:572
                tx3 = (tx3 - tx0);
                // modf_io.F90:573
                tx2 = (tx2 - tx0);
                // modf_io.F90:574
                tx1 = (tx1 - tx0);
                // modf_io.F90:575
                tx0 = (tx0 - tx0);
                // modf_io.F90:576
                for (j = 1; j <= nyl; j += 1) {
                    // modf_io.F90:577
                    tw = (xbc(6, 1) + tbz1(j));
                    // modf_io.F90:579
                    kw = ((std::pow(tw, (1.5e0)) * ((1.e0 + skc))) / ((tw + skc)));
                    // modf_io.F90:580
                    if ((inob == 0)) {
                        kw = 1.e0;
                    }
                    // modf_io.F90:582
                    dy = (yl((j + 1)) - yl(j));
                    // modf_io.F90:583
                    for (i = 1; i <= nxl; i += 1) {
                        // modf_io.F90:584
                        ty0 = tw;
                        // modf_io.F90:585
                        ty1 = tp(i, j, nzl);
                        // modf_io.F90:586
                        ty2 = tp(i, j, (nzl - 1));
                        // modf_io.F90:587
                        ty3 = tp(i, j, (nzl - 2));
                        // modf_io.F90:589
                        diff_quot_3rd(tx0, tx1, tx2, tx3, ty0, ty1, ty2, ty3, zdiff_quot(i, j));
                        // modf_io.F90:591
                        dx = (xl((i + 1)) - xl(i));
                        // modf_io.F90:592
                        ds = (dx * dy);
                        // modf_io.F90:594
                        nu_kmax = (nu_kmax + ((zdiff_quot(i, j) * kw) * ds));
                        // modf_io.F90:595
                    }
                    // modf_io.F90:596
                }
                // modf_io.F90:597
            }
            // modf_io.F90:599
            nul = nu_kmax;
            // modf_io.F90:601
            ierr = MPI_Reduce(f_ptr(nul), f_ptr(nu_kmax), 1, MPI_DOUBLE, MPI_SUM, 0, comm3d);
            // modf_io.F90:603
            if ((myid == 0)) {
                // modf_io.F90:604
                nu_kmax = ((nu_kmax / ((2.e0 * ep))) / ((ly * lx)));
                // modf_io.F90:605
                nu_kmax = std::abs(nu_kmax);
                // modf_io.F90:607
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, tot_time);
                    f_values(_vals, std::string(", "));
                    f_values(_vals, nu_kmax);
                    f_write(unu6, std::string("(e16.8e3,a,e16.8e3)"), _vals);
                }
                // modf_io.F90:608
            }
            // modf_io.F90:609
        }
        // modf_io.F90:611
        return ;
    }
    void re_ans() {
        int i{};
        int j{};
        int k{};
        double u2_aver{};
        double v2_aver{};
        double w2_aver{};
        double dv{};
        double lre{};
        double re_rsp{};
        // modf_io.F90:630
        u2_aver = 0.e0;
        // modf_io.F90:631
        v2_aver = 0.e0;
        // modf_io.F90:632
        w2_aver = 0.e0;
        // modf_io.F90:634
        for (i = 1; i <= nxl; i += 1) {
            // modf_io.F90:635
            for (j = 1; j <= nyl; j += 1) {
                // modf_io.F90:636
                for (k = 1; k <= nzl; k += 1) {
                    // modf_io.F90:637
                    dv = ((((xl((i + 1)) - xl(i))) * ((yl((j + 1)) - yl(j)))) * ((zl((k + 1)) - zl(k))));
                    // modf_io.F90:639
                    u2_aver = (u2_aver + ((std::pow(((ux(i, j, k) + ux((i + 1), j, k))), 2.e0) * dv) / 4.e0));
                    // modf_io.F90:640
                    v2_aver = (v2_aver + ((std::pow(((vy(i, j, k) + vy(i, (j + 1), k))), 2.e0) * dv) / 4.e0));
                    // modf_io.F90:641
                    w2_aver = (w2_aver + ((std::pow(((wz(i, j, k) + wz(i, j, (k + 1)))), 2.e0) * dv) / 4.e0));
                    // modf_io.F90:642
                }
                // modf_io.F90:643
            }
            // modf_io.F90:644
        }
        // modf_io.F90:646
        lre = ((u2_aver + v2_aver) + w2_aver);
        // modf_io.F90:648
        ierr = MPI_Reduce(f_ptr(lre), f_ptr(re_rsp), 1, MPI_DOUBLE, MPI_SUM, 0, comm3d);
        // modf_io.F90:650
        if ((myid == 0)) {
            // modf_io.F90:651
            re_rsp = ((re_rsp * ((ra / pr))) / vl);
            // modf_io.F90:652
            re_rsp = std::sqrt(re_rsp);
            // modf_io.F90:654
            {
                std::vector<FValue> _vals;
                f_values(_vals, tot_time);
                f_values(_vals, std::string(", "));
                f_values(_vals, re_rsp);
                f_write(uare, std::string("(e16.8e3,a,e16.8e3)"), _vals);
            }
            // modf_io.F90:655
        }
        // modf_io.F90:657
        return ;
    }
    void gamx() {
        int ni{};
        int nj{};
        int nk{};
        int i{};
        int j{};
        int k{};
        double x_{};
        double y_{};
        double z_{};
        double v_{};
        double w_{};
        double dv{};
        double amxl{};
        // modf_io.F90:675
        ni = nxl;
        // modf_io.F90:676
        nj = nyl;
        // modf_io.F90:677
        nk = nzl;
        // modf_io.F90:679
        amx = 0.e0;
        // modf_io.F90:681
        for (k = 1; k <= nk; k += 1) {
            // modf_io.F90:682
            for (j = 1; j <= nj; j += 1) {
                // modf_io.F90:683
                for (i = 1; i <= ni; i += 1) {
                    // modf_io.F90:685
                    y_ = ((0.5e0 * ((yl(j) + yl((j + 1))))) - (0.5e0 * ly));
                    // modf_io.F90:686
                    z_ = ((0.5e0 * ((zl(k) + zl((k + 1))))) - (0.5e0 * lz));
                    // modf_io.F90:688
                    v_ = (0.5e0 * ((vy(i, j, k) + vy(i, (j + 1), k))));
                    // modf_io.F90:689
                    w_ = (0.5e0 * ((wz(i, j, k) + wz(i, j, (k + 1)))));
                    // modf_io.F90:691
                    dv = ((((xl((i + 1)) - xl(i))) * ((yl((j + 1)) - yl(j)))) * ((zl((k + 1)) - zl(k))));
                    // modf_io.F90:692
                    amx = (amx + ((ro(i, j, k) * (((y_ * w_) - (z_ * v_)))) * dv));
                    // modf_io.F90:693
                }
                // modf_io.F90:694
            }
            // modf_io.F90:695
        }
        // modf_io.F90:697
        amxl = amx;
        // modf_io.F90:698
        ierr = MPI_Reduce(f_ptr(amxl), f_ptr(amx), 1, MPI_DOUBLE, MPI_SUM, 0, comm3d);
        // modf_io.F90:700
        if ((myid == 0)) {
            // modf_io.F90:701
            amx = (amx / mass);
            // modf_io.F90:703
            {
                std::vector<FValue> _vals;
                f_values(_vals, tot_time);
                f_values(_vals, std::string(", "));
                f_values(_vals, amx);
                f_write(uamx, "(e16.8e3,a,e16.8e3)", _vals);
            }
            // modf_io.F90:705
        }
        // modf_io.F90:707
        return ;
    }
    void dt_cfl() {
        int i{};
        int j{};
        int k{};
        int ni{};
        int nj{};
        int nk{};
        double vel{};
        double dt0{};
        double tdt{};
        // modf_io.F90:726
        ni = nxl;
        // modf_io.F90:727
        nj = nyl;
        // modf_io.F90:728
        nk = nzl;
        // modf_io.F90:730
        dt0 = 1.e0;
        // modf_io.F90:732
        for (k = 1; k <= nk; k += 1) {
            // modf_io.F90:733
            for (j = 1; j <= nj; j += 1) {
                // modf_io.F90:734
                for (i = 1; i <= ni; i += 1) {
                    // modf_io.F90:735
                    vel = (((ux(i, j, k) + ux((i + 1), j, k))) * 0.5e0);
                    // modf_io.F90:737
                    if ((std::abs(vel) < 1.e-8)) {
                        // modf_io.F90:738
                        tdt = 100.e0;
                        // modf_io.F90:739
                    } else {
                        // modf_io.F90:740
                        tdt = (((xl((i + 1)) - xl(i))) / vel);
                        // modf_io.F90:741
                    }
                    // modf_io.F90:743
                    dt0 = f_min(dt0, std::abs(tdt));
                    // modf_io.F90:745
                    vel = (((vy(i, j, k) + vy(i, (j + 1), k))) * 0.5e0);
                    // modf_io.F90:747
                    if ((std::abs(vel) < 1.e-8)) {
                        // modf_io.F90:748
                        tdt = 100.e0;
                        // modf_io.F90:749
                    } else {
                        // modf_io.F90:750
                        tdt = (((yl((j + 1)) - yl(j))) / vel);
                        // modf_io.F90:751
                    }
                    // modf_io.F90:753
                    dt0 = f_min(dt0, std::abs(tdt));
                    // modf_io.F90:755
                    vel = (((wz(i, j, k) + wz(i, j, (k + 1)))) * 0.5e0);
                    // modf_io.F90:757
                    if ((std::abs(vel) < 1.e-8)) {
                        // modf_io.F90:758
                        tdt = 100.e0;
                        // modf_io.F90:759
                    } else {
                        // modf_io.F90:760
                        tdt = (((zl((k + 1)) - zl(k))) / vel);
                        // modf_io.F90:761
                    }
                    // modf_io.F90:763
                    dt0 = f_min(dt0, std::abs(tdt));
                    // modf_io.F90:764
                }
                // modf_io.F90:765
            }
            // modf_io.F90:766
        }
        // modf_io.F90:768
        dt0 = (dt0 * cfl);
        // modf_io.F90:770
        ierr = MPI_Allreduce(f_ptr(dt0), f_ptr(ht), 1, MPI_DOUBLE, MPI_MIN, comm3d);
        // modf_io.F90:772
        return ;
    }
    void outstart() {
        int i{};
        int j{};
        int k{};
        std::string id_str = std::string(50, ' ');
        std::string rstt_str = std::string(50, ' ');
        // modf_io.F90:788
        if ((myid == 0)) {
            // modf_io.F90:789
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("> outstart.F90"));
                f_write(uinf, std::string("(a14)"), _vals);
            }
            // modf_io.F90:790
        }
        // modf_io.F90:792
        {
            std::vector<FValue> _vals;
            f_values(_vals, myid);
            f_string_assign(id_str, f_format(std::string("(i20.4)"), _vals), 50);
        }
        // modf_io.F90:793
        f_string_assign(rstt_str, f_concat(f_concat(std::string("rstt/rstt."), f_trim(f_adjustl(id_str))), std::string(".bin")), 50);
        // modf_io.F90:795
        f_open(urst, rstt_str, std::string("replace"), std::string("unformatted"), std::string("asis"));
        // modf_io.F90:797
        {
            BinaryRecord _record(urst, true);
            _record.write(nxl);
            _record.write(nyl);
            _record.write(nzl);
        }
        // modf_io.F90:798
        {
            BinaryRecord _record(urst, true);
            for (k = 1; k <= nzl; k += 1) {
                for (j = 1; j <= nyl; j += 1) {
                    for (i = 1; i <= nxl; i += 1) {
                        _record.write(ux(i, j, k));
                    }
                }
            }
            for (k = 1; k <= nzl; k += 1) {
                for (j = 1; j <= nyl; j += 1) {
                    for (i = 1; i <= nxl; i += 1) {
                        _record.write(px(i, j, k));
                    }
                }
            }
            for (k = 1; k <= nzl; k += 1) {
                for (j = 1; j <= nyl; j += 1) {
                    for (i = 1; i <= nxl; i += 1) {
                        _record.write(vy(i, j, k));
                    }
                }
            }
            for (k = 1; k <= nzl; k += 1) {
                for (j = 1; j <= nyl; j += 1) {
                    for (i = 1; i <= nxl; i += 1) {
                        _record.write(py(i, j, k));
                    }
                }
            }
            for (k = 1; k <= nzl; k += 1) {
                for (j = 1; j <= nyl; j += 1) {
                    for (i = 1; i <= nxl; i += 1) {
                        _record.write(wz(i, j, k));
                    }
                }
            }
            for (k = 1; k <= nzl; k += 1) {
                for (j = 1; j <= nyl; j += 1) {
                    for (i = 1; i <= nxl; i += 1) {
                        _record.write(pz(i, j, k));
                    }
                }
            }
            for (k = 1; k <= nzl; k += 1) {
                for (j = 1; j <= nyl; j += 1) {
                    for (i = 1; i <= nxl; i += 1) {
                        _record.write(tp(i, j, k));
                    }
                }
            }
        }
        // modf_io.F90:806
        f_close(urst);
        // modf_io.F90:808
        return ;
    }
    void favg_ic(int ichc) {
        int i{};
        int j{};
        int k{};
        int ni{};
        int nj{};
        int nk{};
        int id{};
        int alive{};
        std::string favg = std::string(40, ' ');
        std::string id_str = std::string(40, ' ');
        double mtu{};
        double mtv{};
        double mtw{};
        double mt{};
        double mr{};
        double mk{};
        double mq{};
        double tlen_avg{};
        FArray<double, 3> ex({{{1, nxl}, {1, nyl}, {1, nzl}}});
        // modf_io.F90:831
        ni = nxl;
        // modf_io.F90:832
        nj = nyl;
        // modf_io.F90:833
        nk = nzl;
        // modf_io.F90:835
        if ((ichc == 0)) {
            // modf_io.F90:836
            if (((irun == 0) || (irun == 2))) {
                // modf_io.F90:837
                {
                    const int _n0 = (aux.upper(0)) - (aux.lower(0)) + 1;
                    const int _n1 = (aux.upper(1)) - (aux.lower(1)) + 1;
                    const int _n2 = (aux.upper(2)) - (aux.lower(2)) + 1;
                    for (int _a2 = 0; _a2 < _n2; ++_a2) {
                        for (int _a1 = 0; _a1 < _n1; ++_a1) {
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                aux((aux.lower(0)) + _a0, (aux.lower(1)) + _a1, (aux.lower(2)) + _a2) = 0.e0;
                            }
                        }
                    }
                }
                // modf_io.F90:837
                {
                    const int _n0 = (avy.upper(0)) - (avy.lower(0)) + 1;
                    const int _n1 = (avy.upper(1)) - (avy.lower(1)) + 1;
                    const int _n2 = (avy.upper(2)) - (avy.lower(2)) + 1;
                    for (int _a2 = 0; _a2 < _n2; ++_a2) {
                        for (int _a1 = 0; _a1 < _n1; ++_a1) {
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                avy((avy.lower(0)) + _a0, (avy.lower(1)) + _a1, (avy.lower(2)) + _a2) = 0.e0;
                            }
                        }
                    }
                }
                // modf_io.F90:837
                {
                    const int _n0 = (awz.upper(0)) - (awz.lower(0)) + 1;
                    const int _n1 = (awz.upper(1)) - (awz.lower(1)) + 1;
                    const int _n2 = (awz.upper(2)) - (awz.lower(2)) + 1;
                    for (int _a2 = 0; _a2 < _n2; ++_a2) {
                        for (int _a1 = 0; _a1 < _n1; ++_a1) {
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                awz((awz.lower(0)) + _a0, (awz.lower(1)) + _a1, (awz.lower(2)) + _a2) = 0.e0;
                            }
                        }
                    }
                }
                // modf_io.F90:837
                {
                    const int _n0 = (atp.upper(0)) - (atp.lower(0)) + 1;
                    const int _n1 = (atp.upper(1)) - (atp.lower(1)) + 1;
                    const int _n2 = (atp.upper(2)) - (atp.lower(2)) + 1;
                    for (int _a2 = 0; _a2 < _n2; ++_a2) {
                        for (int _a1 = 0; _a1 < _n1; ++_a1) {
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                atp((atp.lower(0)) + _a0, (atp.lower(1)) + _a1, (atp.lower(2)) + _a2) = 0.e0;
                            }
                        }
                    }
                }
                // modf_io.F90:838
                {
                    const int _n0 = (au2.upper(0)) - (au2.lower(0)) + 1;
                    const int _n1 = (au2.upper(1)) - (au2.lower(1)) + 1;
                    const int _n2 = (au2.upper(2)) - (au2.lower(2)) + 1;
                    for (int _a2 = 0; _a2 < _n2; ++_a2) {
                        for (int _a1 = 0; _a1 < _n1; ++_a1) {
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                au2((au2.lower(0)) + _a0, (au2.lower(1)) + _a1, (au2.lower(2)) + _a2) = 0.e0;
                            }
                        }
                    }
                }
                // modf_io.F90:838
                {
                    const int _n0 = (av2.upper(0)) - (av2.lower(0)) + 1;
                    const int _n1 = (av2.upper(1)) - (av2.lower(1)) + 1;
                    const int _n2 = (av2.upper(2)) - (av2.lower(2)) + 1;
                    for (int _a2 = 0; _a2 < _n2; ++_a2) {
                        for (int _a1 = 0; _a1 < _n1; ++_a1) {
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                av2((av2.lower(0)) + _a0, (av2.lower(1)) + _a1, (av2.lower(2)) + _a2) = 0.e0;
                            }
                        }
                    }
                }
                // modf_io.F90:838
                {
                    const int _n0 = (aw2.upper(0)) - (aw2.lower(0)) + 1;
                    const int _n1 = (aw2.upper(1)) - (aw2.lower(1)) + 1;
                    const int _n2 = (aw2.upper(2)) - (aw2.lower(2)) + 1;
                    for (int _a2 = 0; _a2 < _n2; ++_a2) {
                        for (int _a1 = 0; _a1 < _n1; ++_a1) {
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                aw2((aw2.lower(0)) + _a0, (aw2.lower(1)) + _a1, (aw2.lower(2)) + _a2) = 0.e0;
                            }
                        }
                    }
                }
                // modf_io.F90:838
                {
                    const int _n0 = (at2.upper(0)) - (at2.lower(0)) + 1;
                    const int _n1 = (at2.upper(1)) - (at2.lower(1)) + 1;
                    const int _n2 = (at2.upper(2)) - (at2.lower(2)) + 1;
                    for (int _a2 = 0; _a2 < _n2; ++_a2) {
                        for (int _a1 = 0; _a1 < _n1; ++_a1) {
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                at2((at2.lower(0)) + _a0, (at2.lower(1)) + _a1, (at2.lower(2)) + _a2) = 0.e0;
                            }
                        }
                    }
                }
                // modf_io.F90:839
                {
                    const int _n0 = (aut.upper(0)) - (aut.lower(0)) + 1;
                    const int _n1 = (aut.upper(1)) - (aut.lower(1)) + 1;
                    const int _n2 = (aut.upper(2)) - (aut.lower(2)) + 1;
                    for (int _a2 = 0; _a2 < _n2; ++_a2) {
                        for (int _a1 = 0; _a1 < _n1; ++_a1) {
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                aut((aut.lower(0)) + _a0, (aut.lower(1)) + _a1, (aut.lower(2)) + _a2) = 0.e0;
                            }
                        }
                    }
                }
                // modf_io.F90:839
                {
                    const int _n0 = (avt.upper(0)) - (avt.lower(0)) + 1;
                    const int _n1 = (avt.upper(1)) - (avt.lower(1)) + 1;
                    const int _n2 = (avt.upper(2)) - (avt.lower(2)) + 1;
                    for (int _a2 = 0; _a2 < _n2; ++_a2) {
                        for (int _a1 = 0; _a1 < _n1; ++_a1) {
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                avt((avt.lower(0)) + _a0, (avt.lower(1)) + _a1, (avt.lower(2)) + _a2) = 0.e0;
                            }
                        }
                    }
                }
                // modf_io.F90:839
                {
                    const int _n0 = (awt.upper(0)) - (awt.lower(0)) + 1;
                    const int _n1 = (awt.upper(1)) - (awt.lower(1)) + 1;
                    const int _n2 = (awt.upper(2)) - (awt.lower(2)) + 1;
                    for (int _a2 = 0; _a2 < _n2; ++_a2) {
                        for (int _a1 = 0; _a1 < _n1; ++_a1) {
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                awt((awt.lower(0)) + _a0, (awt.lower(1)) + _a1, (awt.lower(2)) + _a2) = 0.e0;
                            }
                        }
                    }
                }
                // modf_io.F90:839
                {
                    const int _n0 = (anu.upper(0)) - (anu.lower(0)) + 1;
                    const int _n1 = (anu.upper(1)) - (anu.lower(1)) + 1;
                    const int _n2 = (anu.upper(2)) - (anu.lower(2)) + 1;
                    for (int _a2 = 0; _a2 < _n2; ++_a2) {
                        for (int _a1 = 0; _a1 < _n1; ++_a1) {
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                anu((anu.lower(0)) + _a0, (anu.lower(1)) + _a1, (anu.lower(2)) + _a2) = 0.e0;
                            }
                        }
                    }
                }
                // modf_io.F90:840
                {
                    const int _n0 = (aeu.upper(0)) - (aeu.lower(0)) + 1;
                    const int _n1 = (aeu.upper(1)) - (aeu.lower(1)) + 1;
                    const int _n2 = (aeu.upper(2)) - (aeu.lower(2)) + 1;
                    for (int _a2 = 0; _a2 < _n2; ++_a2) {
                        for (int _a1 = 0; _a1 < _n1; ++_a1) {
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                aeu((aeu.lower(0)) + _a0, (aeu.lower(1)) + _a1, (aeu.lower(2)) + _a2) = 0.e0;
                            }
                        }
                    }
                }
                // modf_io.F90:840
                {
                    const int _n0 = (aet.upper(0)) - (aet.lower(0)) + 1;
                    const int _n1 = (aet.upper(1)) - (aet.lower(1)) + 1;
                    const int _n2 = (aet.upper(2)) - (aet.lower(2)) + 1;
                    for (int _a2 = 0; _a2 < _n2; ++_a2) {
                        for (int _a1 = 0; _a1 < _n1; ++_a1) {
                            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                aet((aet.lower(0)) + _a0, (aet.lower(1)) + _a1, (aet.lower(2)) + _a2) = 0.e0;
                            }
                        }
                    }
                }
                // modf_io.F90:841
            } else if ((irun == 1)) {
                // modf_io.F90:842
                if ((myid == 0)) {
                    // modf_io.F90:843
                    for (id = 0; id <= (nprocs - 1); id += 1) {
                        // modf_io.F90:844
                        {
                            std::vector<FValue> _vals;
                            f_values(_vals, id);
                            f_string_assign(id_str, f_format(std::string("(i20.4)"), _vals), 40);
                        }
                        // modf_io.F90:845
                        f_string_assign(favg, f_concat(f_concat(std::string("./favg/favg."), f_trim(f_adjustl(id_str))), std::string(".bin")), 40);
                        // modf_io.F90:847
                        alive = std::filesystem::exists(f_trim(favg));
                        // modf_io.F90:848
                        if ((!alive)) {
                            break;
                        }
                        // modf_io.F90:849
                    }
                    // modf_io.F90:850
                }
                // modf_io.F90:852
                ierr = MPI_Bcast(f_ptr(alive), 1, MPI_INT, 0, comm3d);
                // modf_io.F90:854
                if (alive) {
                    // modf_io.F90:855
                    {
                        std::vector<FValue> _vals;
                        f_values(_vals, myid);
                        f_string_assign(id_str, f_format(std::string("(i20.4)"), _vals), 40);
                    }
                    // modf_io.F90:856
                    f_string_assign(favg, f_concat(f_concat(std::string("./favg/favg."), f_trim(f_adjustl(id_str))), std::string(".bin")), 40);
                    // modf_io.F90:858
                    f_open(uavg, favg, std::string("old"), std::string("unformatted"), std::string("asis"));
                    // modf_io.F90:860
                    {
                        BinaryRecord _record(uavg, false);
                        _record.read(tlen_avg);
                    }
                    // modf_io.F90:861
                    {
                        BinaryRecord _record(uavg, false);
                        for (k = 1; k <= nk; k += 1) {
                            for (j = 1; j <= nj; j += 1) {
                                for (i = 1; i <= ni; i += 1) {
                                    _record.read(aux(i, j, k));
                                }
                            }
                        }
                        for (k = 1; k <= nk; k += 1) {
                            for (j = 1; j <= nj; j += 1) {
                                for (i = 1; i <= ni; i += 1) {
                                    _record.read(avy(i, j, k));
                                }
                            }
                        }
                        for (k = 1; k <= nk; k += 1) {
                            for (j = 1; j <= nj; j += 1) {
                                for (i = 1; i <= ni; i += 1) {
                                    _record.read(awz(i, j, k));
                                }
                            }
                        }
                        for (k = 1; k <= nk; k += 1) {
                            for (j = 1; j <= nj; j += 1) {
                                for (i = 1; i <= ni; i += 1) {
                                    _record.read(atp(i, j, k));
                                }
                            }
                        }
                        for (k = 1; k <= nk; k += 1) {
                            for (j = 1; j <= nj; j += 1) {
                                for (i = 1; i <= ni; i += 1) {
                                    _record.read(au2(i, j, k));
                                }
                            }
                        }
                        for (k = 1; k <= nk; k += 1) {
                            for (j = 1; j <= nj; j += 1) {
                                for (i = 1; i <= ni; i += 1) {
                                    _record.read(av2(i, j, k));
                                }
                            }
                        }
                        for (k = 1; k <= nk; k += 1) {
                            for (j = 1; j <= nj; j += 1) {
                                for (i = 1; i <= ni; i += 1) {
                                    _record.read(aw2(i, j, k));
                                }
                            }
                        }
                        for (k = 1; k <= nk; k += 1) {
                            for (j = 1; j <= nj; j += 1) {
                                for (i = 1; i <= ni; i += 1) {
                                    _record.read(at2(i, j, k));
                                }
                            }
                        }
                        for (k = 1; k <= nk; k += 1) {
                            for (j = 1; j <= nj; j += 1) {
                                for (i = 1; i <= ni; i += 1) {
                                    _record.read(aut(i, j, k));
                                }
                            }
                        }
                        for (k = 1; k <= nk; k += 1) {
                            for (j = 1; j <= nj; j += 1) {
                                for (i = 1; i <= ni; i += 1) {
                                    _record.read(avt(i, j, k));
                                }
                            }
                        }
                        for (k = 1; k <= nk; k += 1) {
                            for (j = 1; j <= nj; j += 1) {
                                for (i = 1; i <= ni; i += 1) {
                                    _record.read(awt(i, j, k));
                                }
                            }
                        }
                        for (k = 1; k <= nk; k += 1) {
                            for (j = 1; j <= nj; j += 1) {
                                for (i = 1; i <= ni; i += 1) {
                                    _record.read(anu(i, j, k));
                                }
                            }
                        }
                        for (k = 1; k <= nk; k += 1) {
                            for (j = 1; j <= nj; j += 1) {
                                for (i = 1; i <= ni; i += 1) {
                                    _record.read(aeu(i, j, k));
                                }
                            }
                        }
                        for (k = 1; k <= nk; k += 1) {
                            for (j = 1; j <= nj; j += 1) {
                                for (i = 1; i <= ni; i += 1) {
                                    _record.read(aet(i, j, k));
                                }
                            }
                        }
                    }
                    // modf_io.F90:876
                    {
                        const int _n0 = (ni) - (1) + 1;
                        const int _n1 = (nj) - (1) + 1;
                        const int _n2 = (nk) - (1) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    aux((1) + _a0, (1) + _a1, (1) + _a2) = (aux((1) + _a0, (1) + _a1, (1) + _a2) * tlen_avg);
                                }
                            }
                        }
                    }
                    // modf_io.F90:877
                    {
                        const int _n0 = (ni) - (1) + 1;
                        const int _n1 = (nj) - (1) + 1;
                        const int _n2 = (nk) - (1) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    avy((1) + _a0, (1) + _a1, (1) + _a2) = (avy((1) + _a0, (1) + _a1, (1) + _a2) * tlen_avg);
                                }
                            }
                        }
                    }
                    // modf_io.F90:878
                    {
                        const int _n0 = (ni) - (1) + 1;
                        const int _n1 = (nj) - (1) + 1;
                        const int _n2 = (nk) - (1) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    awz((1) + _a0, (1) + _a1, (1) + _a2) = (awz((1) + _a0, (1) + _a1, (1) + _a2) * tlen_avg);
                                }
                            }
                        }
                    }
                    // modf_io.F90:879
                    {
                        const int _n0 = (ni) - (1) + 1;
                        const int _n1 = (nj) - (1) + 1;
                        const int _n2 = (nk) - (1) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    atp((1) + _a0, (1) + _a1, (1) + _a2) = (atp((1) + _a0, (1) + _a1, (1) + _a2) * tlen_avg);
                                }
                            }
                        }
                    }
                    // modf_io.F90:881
                    {
                        const int _n0 = (ni) - (1) + 1;
                        const int _n1 = (nj) - (1) + 1;
                        const int _n2 = (nk) - (1) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    au2((1) + _a0, (1) + _a1, (1) + _a2) = (au2((1) + _a0, (1) + _a1, (1) + _a2) * tlen_avg);
                                }
                            }
                        }
                    }
                    // modf_io.F90:882
                    {
                        const int _n0 = (ni) - (1) + 1;
                        const int _n1 = (nj) - (1) + 1;
                        const int _n2 = (nk) - (1) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    av2((1) + _a0, (1) + _a1, (1) + _a2) = (av2((1) + _a0, (1) + _a1, (1) + _a2) * tlen_avg);
                                }
                            }
                        }
                    }
                    // modf_io.F90:883
                    {
                        const int _n0 = (ni) - (1) + 1;
                        const int _n1 = (nj) - (1) + 1;
                        const int _n2 = (nk) - (1) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    aw2((1) + _a0, (1) + _a1, (1) + _a2) = (aw2((1) + _a0, (1) + _a1, (1) + _a2) * tlen_avg);
                                }
                            }
                        }
                    }
                    // modf_io.F90:884
                    {
                        const int _n0 = (ni) - (1) + 1;
                        const int _n1 = (nj) - (1) + 1;
                        const int _n2 = (nk) - (1) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    at2((1) + _a0, (1) + _a1, (1) + _a2) = (at2((1) + _a0, (1) + _a1, (1) + _a2) * tlen_avg);
                                }
                            }
                        }
                    }
                    // modf_io.F90:886
                    {
                        const int _n0 = (ni) - (1) + 1;
                        const int _n1 = (nj) - (1) + 1;
                        const int _n2 = (nk) - (1) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    aut((1) + _a0, (1) + _a1, (1) + _a2) = (aut((1) + _a0, (1) + _a1, (1) + _a2) * tlen_avg);
                                }
                            }
                        }
                    }
                    // modf_io.F90:887
                    {
                        const int _n0 = (ni) - (1) + 1;
                        const int _n1 = (nj) - (1) + 1;
                        const int _n2 = (nk) - (1) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    avt((1) + _a0, (1) + _a1, (1) + _a2) = (avt((1) + _a0, (1) + _a1, (1) + _a2) * tlen_avg);
                                }
                            }
                        }
                    }
                    // modf_io.F90:888
                    {
                        const int _n0 = (ni) - (1) + 1;
                        const int _n1 = (nj) - (1) + 1;
                        const int _n2 = (nk) - (1) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    awt((1) + _a0, (1) + _a1, (1) + _a2) = (awt((1) + _a0, (1) + _a1, (1) + _a2) * tlen_avg);
                                }
                            }
                        }
                    }
                    // modf_io.F90:889
                    {
                        const int _n0 = (ni) - (1) + 1;
                        const int _n1 = (nj) - (1) + 1;
                        const int _n2 = (nk) - (1) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    anu((1) + _a0, (1) + _a1, (1) + _a2) = (anu((1) + _a0, (1) + _a1, (1) + _a2) * tlen_avg);
                                }
                            }
                        }
                    }
                    // modf_io.F90:891
                    {
                        const int _n0 = (ni) - (1) + 1;
                        const int _n1 = (nj) - (1) + 1;
                        const int _n2 = (nk) - (1) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    aeu((1) + _a0, (1) + _a1, (1) + _a2) = (aeu((1) + _a0, (1) + _a1, (1) + _a2) * tlen_avg);
                                }
                            }
                        }
                    }
                    // modf_io.F90:892
                    {
                        const int _n0 = (ni) - (1) + 1;
                        const int _n1 = (nj) - (1) + 1;
                        const int _n2 = (nk) - (1) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    aet((1) + _a0, (1) + _a1, (1) + _a2) = (aet((1) + _a0, (1) + _a1, (1) + _a2) * tlen_avg);
                                }
                            }
                        }
                    }
                    // modf_io.F90:894
                    f_close(uavg);
                    // modf_io.F90:895
                } else {
                    // modf_io.F90:897
                    if ((savg < stime)) {
                        // modf_io.F90:898
                        savg = stime;
                        // modf_io.F90:900
                        if ((myid == 0)) {
                            // modf_io.F90:901
                            {
                                std::vector<FValue> _vals;
                                f_values(_vals, std::string("  savg reset to "));
                                f_values(_vals, savg);
                                f_write(uinf, std::string("(a16,d12.4)"), _vals);
                            }
                            // modf_io.F90:902
                            {
                                std::vector<FValue> _vals;
                                f_values(_vals, std::string("  for some favg.bin not exist"));
                                f_write(uinf, std::string("(a29      )"), _vals);
                            }
                            // modf_io.F90:903
                        }
                        // modf_io.F90:904
                    }
                    // modf_io.F90:906
                    {
                        const int _n0 = (aux.upper(0)) - (aux.lower(0)) + 1;
                        const int _n1 = (aux.upper(1)) - (aux.lower(1)) + 1;
                        const int _n2 = (aux.upper(2)) - (aux.lower(2)) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    aux((aux.lower(0)) + _a0, (aux.lower(1)) + _a1, (aux.lower(2)) + _a2) = 0.e0;
                                }
                            }
                        }
                    }
                    // modf_io.F90:906
                    {
                        const int _n0 = (avy.upper(0)) - (avy.lower(0)) + 1;
                        const int _n1 = (avy.upper(1)) - (avy.lower(1)) + 1;
                        const int _n2 = (avy.upper(2)) - (avy.lower(2)) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    avy((avy.lower(0)) + _a0, (avy.lower(1)) + _a1, (avy.lower(2)) + _a2) = 0.e0;
                                }
                            }
                        }
                    }
                    // modf_io.F90:906
                    {
                        const int _n0 = (awz.upper(0)) - (awz.lower(0)) + 1;
                        const int _n1 = (awz.upper(1)) - (awz.lower(1)) + 1;
                        const int _n2 = (awz.upper(2)) - (awz.lower(2)) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    awz((awz.lower(0)) + _a0, (awz.lower(1)) + _a1, (awz.lower(2)) + _a2) = 0.e0;
                                }
                            }
                        }
                    }
                    // modf_io.F90:906
                    {
                        const int _n0 = (atp.upper(0)) - (atp.lower(0)) + 1;
                        const int _n1 = (atp.upper(1)) - (atp.lower(1)) + 1;
                        const int _n2 = (atp.upper(2)) - (atp.lower(2)) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    atp((atp.lower(0)) + _a0, (atp.lower(1)) + _a1, (atp.lower(2)) + _a2) = 0.e0;
                                }
                            }
                        }
                    }
                    // modf_io.F90:907
                    {
                        const int _n0 = (au2.upper(0)) - (au2.lower(0)) + 1;
                        const int _n1 = (au2.upper(1)) - (au2.lower(1)) + 1;
                        const int _n2 = (au2.upper(2)) - (au2.lower(2)) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    au2((au2.lower(0)) + _a0, (au2.lower(1)) + _a1, (au2.lower(2)) + _a2) = 0.e0;
                                }
                            }
                        }
                    }
                    // modf_io.F90:907
                    {
                        const int _n0 = (av2.upper(0)) - (av2.lower(0)) + 1;
                        const int _n1 = (av2.upper(1)) - (av2.lower(1)) + 1;
                        const int _n2 = (av2.upper(2)) - (av2.lower(2)) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    av2((av2.lower(0)) + _a0, (av2.lower(1)) + _a1, (av2.lower(2)) + _a2) = 0.e0;
                                }
                            }
                        }
                    }
                    // modf_io.F90:907
                    {
                        const int _n0 = (aw2.upper(0)) - (aw2.lower(0)) + 1;
                        const int _n1 = (aw2.upper(1)) - (aw2.lower(1)) + 1;
                        const int _n2 = (aw2.upper(2)) - (aw2.lower(2)) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    aw2((aw2.lower(0)) + _a0, (aw2.lower(1)) + _a1, (aw2.lower(2)) + _a2) = 0.e0;
                                }
                            }
                        }
                    }
                    // modf_io.F90:907
                    {
                        const int _n0 = (at2.upper(0)) - (at2.lower(0)) + 1;
                        const int _n1 = (at2.upper(1)) - (at2.lower(1)) + 1;
                        const int _n2 = (at2.upper(2)) - (at2.lower(2)) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    at2((at2.lower(0)) + _a0, (at2.lower(1)) + _a1, (at2.lower(2)) + _a2) = 0.e0;
                                }
                            }
                        }
                    }
                    // modf_io.F90:908
                    {
                        const int _n0 = (aut.upper(0)) - (aut.lower(0)) + 1;
                        const int _n1 = (aut.upper(1)) - (aut.lower(1)) + 1;
                        const int _n2 = (aut.upper(2)) - (aut.lower(2)) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    aut((aut.lower(0)) + _a0, (aut.lower(1)) + _a1, (aut.lower(2)) + _a2) = 0.e0;
                                }
                            }
                        }
                    }
                    // modf_io.F90:908
                    {
                        const int _n0 = (avt.upper(0)) - (avt.lower(0)) + 1;
                        const int _n1 = (avt.upper(1)) - (avt.lower(1)) + 1;
                        const int _n2 = (avt.upper(2)) - (avt.lower(2)) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    avt((avt.lower(0)) + _a0, (avt.lower(1)) + _a1, (avt.lower(2)) + _a2) = 0.e0;
                                }
                            }
                        }
                    }
                    // modf_io.F90:908
                    {
                        const int _n0 = (awt.upper(0)) - (awt.lower(0)) + 1;
                        const int _n1 = (awt.upper(1)) - (awt.lower(1)) + 1;
                        const int _n2 = (awt.upper(2)) - (awt.lower(2)) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    awt((awt.lower(0)) + _a0, (awt.lower(1)) + _a1, (awt.lower(2)) + _a2) = 0.e0;
                                }
                            }
                        }
                    }
                    // modf_io.F90:908
                    {
                        const int _n0 = (anu.upper(0)) - (anu.lower(0)) + 1;
                        const int _n1 = (anu.upper(1)) - (anu.lower(1)) + 1;
                        const int _n2 = (anu.upper(2)) - (anu.lower(2)) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    anu((anu.lower(0)) + _a0, (anu.lower(1)) + _a1, (anu.lower(2)) + _a2) = 0.e0;
                                }
                            }
                        }
                    }
                    // modf_io.F90:909
                    {
                        const int _n0 = (aeu.upper(0)) - (aeu.lower(0)) + 1;
                        const int _n1 = (aeu.upper(1)) - (aeu.lower(1)) + 1;
                        const int _n2 = (aeu.upper(2)) - (aeu.lower(2)) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    aeu((aeu.lower(0)) + _a0, (aeu.lower(1)) + _a1, (aeu.lower(2)) + _a2) = 0.e0;
                                }
                            }
                        }
                    }
                    // modf_io.F90:909
                    {
                        const int _n0 = (aet.upper(0)) - (aet.lower(0)) + 1;
                        const int _n1 = (aet.upper(1)) - (aet.lower(1)) + 1;
                        const int _n2 = (aet.upper(2)) - (aet.lower(2)) + 1;
                        for (int _a2 = 0; _a2 < _n2; ++_a2) {
                            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                                    aet((aet.lower(0)) + _a0, (aet.lower(1)) + _a1, (aet.lower(2)) + _a2) = 0.e0;
                                }
                            }
                        }
                    }
                    // modf_io.F90:910
                }
                // modf_io.F90:911
            }
            // modf_io.F90:913
        } else if ((ichc == 1)) {
            // modf_io.F90:915
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nj) - (1) + 1;
                const int _n2 = (nk) - (1) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            aux((1) + _a0, (1) + _a1, (1) + _a2) = (aux((1) + _a0, (1) + _a1, (1) + _a2) + (ux((1) + _a0, (1) + _a1, (1) + _a2) * ht));
                        }
                    }
                }
            }
            // modf_io.F90:916
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nj) - (1) + 1;
                const int _n2 = (nk) - (1) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            avy((1) + _a0, (1) + _a1, (1) + _a2) = (avy((1) + _a0, (1) + _a1, (1) + _a2) + (vy((1) + _a0, (1) + _a1, (1) + _a2) * ht));
                        }
                    }
                }
            }
            // modf_io.F90:917
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nj) - (1) + 1;
                const int _n2 = (nk) - (1) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            awz((1) + _a0, (1) + _a1, (1) + _a2) = (awz((1) + _a0, (1) + _a1, (1) + _a2) + (wz((1) + _a0, (1) + _a1, (1) + _a2) * ht));
                        }
                    }
                }
            }
            // modf_io.F90:918
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nj) - (1) + 1;
                const int _n2 = (nk) - (1) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            atp((1) + _a0, (1) + _a1, (1) + _a2) = (atp((1) + _a0, (1) + _a1, (1) + _a2) + (tp((1) + _a0, (1) + _a1, (1) + _a2) * ht));
                        }
                    }
                }
            }
            // modf_io.F90:920
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nj) - (1) + 1;
                const int _n2 = (nk) - (1) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            au2((1) + _a0, (1) + _a1, (1) + _a2) = (au2((1) + _a0, (1) + _a1, (1) + _a2) + ((ux((1) + _a0, (1) + _a1, (1) + _a2) * ux((1) + _a0, (1) + _a1, (1) + _a2)) * ht));
                        }
                    }
                }
            }
            // modf_io.F90:922
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nj) - (1) + 1;
                const int _n2 = (nk) - (1) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            av2((1) + _a0, (1) + _a1, (1) + _a2) = (av2((1) + _a0, (1) + _a1, (1) + _a2) + ((vy((1) + _a0, (1) + _a1, (1) + _a2) * vy((1) + _a0, (1) + _a1, (1) + _a2)) * ht));
                        }
                    }
                }
            }
            // modf_io.F90:924
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nj) - (1) + 1;
                const int _n2 = (nk) - (1) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            aw2((1) + _a0, (1) + _a1, (1) + _a2) = (aw2((1) + _a0, (1) + _a1, (1) + _a2) + ((wz((1) + _a0, (1) + _a1, (1) + _a2) * wz((1) + _a0, (1) + _a1, (1) + _a2)) * ht));
                        }
                    }
                }
            }
            // modf_io.F90:926
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nj) - (1) + 1;
                const int _n2 = (nk) - (1) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            at2((1) + _a0, (1) + _a1, (1) + _a2) = (at2((1) + _a0, (1) + _a1, (1) + _a2) + ((tp((1) + _a0, (1) + _a1, (1) + _a2) * tp((1) + _a0, (1) + _a1, (1) + _a2)) * ht));
                        }
                    }
                }
            }
            // modf_io.F90:929
            for (k = 1; k <= nk; k += 1) {
                // modf_io.F90:930
                for (j = 1; j <= nj; j += 1) {
                    // modf_io.F90:931
                    for (i = 1; i <= ni; i += 1) {
                        // modf_io.F90:932
                        mtu = (((tp(i, j, k) + tp((i - 1), j, k))) * 0.5e0);
                        // modf_io.F90:933
                        aut(i, j, k) = (aut(i, j, k) + ((ux(i, j, k) * mtu) * ht));
                        // modf_io.F90:934
                    }
                    // modf_io.F90:935
                }
                // modf_io.F90:936
            }
            // modf_io.F90:938
            for (k = 1; k <= nk; k += 1) {
                // modf_io.F90:939
                for (j = 1; j <= nj; j += 1) {
                    // modf_io.F90:940
                    for (i = 1; i <= ni; i += 1) {
                        // modf_io.F90:941
                        mtv = (((tp(i, j, k) + tp(i, (j - 1), k))) * 0.5e0);
                        // modf_io.F90:942
                        avt(i, j, k) = (avt(i, j, k) + ((vy(i, j, k) * mtv) * ht));
                        // modf_io.F90:943
                    }
                    // modf_io.F90:944
                }
                // modf_io.F90:945
            }
            // modf_io.F90:947
            for (k = 1; k <= nk; k += 1) {
                // modf_io.F90:948
                for (j = 1; j <= nj; j += 1) {
                    // modf_io.F90:949
                    for (i = 1; i <= ni; i += 1) {
                        // modf_io.F90:950
                        mtw = (((tp(i, j, k) + tp(i, j, (k - 1)))) * 0.5e0);
                        // modf_io.F90:951
                        awt(i, j, k) = (awt(i, j, k) + ((wz(i, j, k) * mtw) * ht));
                        // modf_io.F90:952
                    }
                    // modf_io.F90:953
                }
                // modf_io.F90:954
            }
            // modf_io.F90:956
            for (k = 1; k <= nk; k += 1) {
                // modf_io.F90:957
                for (j = 1; j <= nj; j += 1) {
                    // modf_io.F90:958
                    for (i = 1; i <= ni; i += 1) {
                        // modf_io.F90:959
                        mt = (((tp(i, j, k) + tp(i, j, (k - 1)))) * 0.5e0);
                        // modf_io.F90:960
                        mr = (((ro(i, j, k) + ro(i, j, (k - 1)))) * 0.5e0);
                        // modf_io.F90:961
                        mk = (((kc(i, j, k) + kc(i, j, (k - 1)))) * 0.5e0);
                        // modf_io.F90:963
                        mq = ((((std::pow(((ra * pr)), 0.5e0) * mr) * wz(i, j, k)) * ((mt - 1.e0))) - ((mk * ((tp(i, j, k) - tp(i, j, (k - 1))))) / hzel(((2 * k) - 1))));
                        // modf_io.F90:966
                        mq = (mq / ((2.e0 * ep)));
                        // modf_io.F90:968
                        anu(i, j, k) = (anu(i, j, k) + (mq * ht));
                        // modf_io.F90:969
                    }
                    // modf_io.F90:970
                }
                // modf_io.F90:971
            }
            // modf_io.F90:973
            dssp_rate_u(ex);
            // modf_io.F90:975
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nj) - (1) + 1;
                const int _n2 = (nk) - (1) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            aeu((1) + _a0, (1) + _a1, (1) + _a2) = (aeu((1) + _a0, (1) + _a1, (1) + _a2) + (ex((1) + _a0, (1) + _a1, (1) + _a2) * ht));
                        }
                    }
                }
            }
            // modf_io.F90:977
            dssp_rate_t(ex);
            // modf_io.F90:979
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nj) - (1) + 1;
                const int _n2 = (nk) - (1) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            aet((1) + _a0, (1) + _a1, (1) + _a2) = (aet((1) + _a0, (1) + _a1, (1) + _a2) + (ex((1) + _a0, (1) + _a1, (1) + _a2) * ht));
                        }
                    }
                }
            }
            // modf_io.F90:980
        } else {
            // modf_io.F90:981
            if ((myid == 0)) {
                // modf_io.F90:982
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  ichc=0/1 in favg_ic(), modf_io.F90"));
                    f_write(uinf, std::string("*"), _vals);
                }
                // modf_io.F90:983
            }
            // modf_io.F90:985
            ierr = MPI_Finalize();
            // modf_io.F90:986
            std::exit(0);
            // modf_io.F90:987
        }
        // modf_io.F90:989
        return ;
    }
    void favg_w() {
        int i{};
        int j{};
        int k{};
        int ni{};
        int nj{};
        int nk{};
        std::string favg = std::string(40, ' ');
        std::string id_str = std::string(40, ' ');
        double olen{};
        // modf_io.F90:1007
        ni = nxl;
        // modf_io.F90:1008
        nj = nyl;
        // modf_io.F90:1009
        nk = nzl;
        // modf_io.F90:1011
        {
            std::vector<FValue> _vals;
            f_values(_vals, myid);
            f_string_assign(id_str, f_format(std::string("(i20.4)"), _vals), 40);
        }
        // modf_io.F90:1013
        f_string_assign(favg, f_concat(f_concat(std::string("./favg/favg."), f_trim(f_adjustl(id_str))), std::string(".bin")), 40);
        // modf_io.F90:1015
        f_open(uavg, favg, std::string("replace"), std::string("unformatted"), std::string("asis"));
        // modf_io.F90:1017
        olen = (1.e0 / ((tot_time - savg)));
        // modf_io.F90:1019
        {
            BinaryRecord _record(uavg, true);
            _record.write((tot_time - savg));
        }
        // modf_io.F90:1020
        {
            BinaryRecord _record(uavg, true);
            for (k = 1; k <= nk; k += 1) {
                for (j = 1; j <= nj; j += 1) {
                    for (i = 1; i <= ni; i += 1) {
                        _record.write((aux(i, j, k) * olen));
                    }
                }
            }
            for (k = 1; k <= nk; k += 1) {
                for (j = 1; j <= nj; j += 1) {
                    for (i = 1; i <= ni; i += 1) {
                        _record.write((avy(i, j, k) * olen));
                    }
                }
            }
            for (k = 1; k <= nk; k += 1) {
                for (j = 1; j <= nj; j += 1) {
                    for (i = 1; i <= ni; i += 1) {
                        _record.write((awz(i, j, k) * olen));
                    }
                }
            }
            for (k = 1; k <= nk; k += 1) {
                for (j = 1; j <= nj; j += 1) {
                    for (i = 1; i <= ni; i += 1) {
                        _record.write((atp(i, j, k) * olen));
                    }
                }
            }
            for (k = 1; k <= nk; k += 1) {
                for (j = 1; j <= nj; j += 1) {
                    for (i = 1; i <= ni; i += 1) {
                        _record.write((au2(i, j, k) * olen));
                    }
                }
            }
            for (k = 1; k <= nk; k += 1) {
                for (j = 1; j <= nj; j += 1) {
                    for (i = 1; i <= ni; i += 1) {
                        _record.write((av2(i, j, k) * olen));
                    }
                }
            }
            for (k = 1; k <= nk; k += 1) {
                for (j = 1; j <= nj; j += 1) {
                    for (i = 1; i <= ni; i += 1) {
                        _record.write((aw2(i, j, k) * olen));
                    }
                }
            }
            for (k = 1; k <= nk; k += 1) {
                for (j = 1; j <= nj; j += 1) {
                    for (i = 1; i <= ni; i += 1) {
                        _record.write((at2(i, j, k) * olen));
                    }
                }
            }
            for (k = 1; k <= nk; k += 1) {
                for (j = 1; j <= nj; j += 1) {
                    for (i = 1; i <= ni; i += 1) {
                        _record.write((aut(i, j, k) * olen));
                    }
                }
            }
            for (k = 1; k <= nk; k += 1) {
                for (j = 1; j <= nj; j += 1) {
                    for (i = 1; i <= ni; i += 1) {
                        _record.write((avt(i, j, k) * olen));
                    }
                }
            }
            for (k = 1; k <= nk; k += 1) {
                for (j = 1; j <= nj; j += 1) {
                    for (i = 1; i <= ni; i += 1) {
                        _record.write((awt(i, j, k) * olen));
                    }
                }
            }
            for (k = 1; k <= nk; k += 1) {
                for (j = 1; j <= nj; j += 1) {
                    for (i = 1; i <= ni; i += 1) {
                        _record.write((anu(i, j, k) * olen));
                    }
                }
            }
            for (k = 1; k <= nk; k += 1) {
                for (j = 1; j <= nj; j += 1) {
                    for (i = 1; i <= ni; i += 1) {
                        _record.write((aeu(i, j, k) * olen));
                    }
                }
            }
            for (k = 1; k <= nk; k += 1) {
                for (j = 1; j <= nj; j += 1) {
                    for (i = 1; i <= ni; i += 1) {
                        _record.write((aet(i, j, k) * olen));
                    }
                }
            }
        }
        // modf_io.F90:1035
        f_close(uavg);
        // modf_io.F90:1037
        return ;
    }
    void file_open_close(int ich) {
        int alive{};
        // modf_io.F90:1060
        if ((ich == 1)) {
            // modf_io.F90:1061
            if ((myid == 0)) {
                // modf_io.F90:1063
                if ((inob == 1)) {
                    // modf_io.F90:1064
                    if (((irun == 0) || (irun == 2))) {
                        // modf_io.F90:1065
                        f_open(upth, fpth, std::string("replace"), std::string("formatted"), std::string("asis"));
                        // modf_io.F90:1067
                        {
                            std::vector<FValue> _vals;
                            f_values(_vals, std::string("t, pt"));
                            f_write(upth, std::string("(a)"), _vals);
                        }
                        // modf_io.F90:1069
                    } else {
                        // modf_io.F90:1070
                        alive = std::filesystem::exists(f_trim(fpth));
                        // modf_io.F90:1072
                        if (alive) {
                            // modf_io.F90:1073
                            f_open(upth, fpth, std::string("old"), std::string("formatted"), std::string("append"));
                            // modf_io.F90:1076
                        } else {
                            // modf_io.F90:1077
                            f_open(upth, fpth, std::string("replace"), std::string("formatted"), std::string("asis"));
                            // modf_io.F90:1079
                            {
                                std::vector<FValue> _vals;
                                f_values(_vals, std::string("t, pt"));
                                f_write(upth, std::string("(a)"), _vals);
                            }
                            // modf_io.F90:1081
                        }
                        // modf_io.F90:1082
                    }
                    // modf_io.F90:1083
                }
                // modf_io.F90:1085
                if ((rd_dt > 0.e0)) {
                    // modf_io.F90:1086
                    if (((irun == 0) || (irun == 2))) {
                        // modf_io.F90:1087
                        f_open(ursd, frsd, std::string("replace"), std::string("formatted"), std::string("asis"));
                        // modf_io.F90:1089
                        {
                            std::vector<FValue> _vals;
                            f_values(_vals, std::string("t, rsi, rsf, dt"));
                            f_write(ursd, std::string("(a)"), _vals);
                        }
                        // modf_io.F90:1091
                    } else {
                        // modf_io.F90:1092
                        alive = std::filesystem::exists(f_trim(frsd));
                        // modf_io.F90:1094
                        if (alive) {
                            // modf_io.F90:1095
                            f_open(ursd, frsd, std::string("old"), std::string("formatted"), std::string("append"));
                            // modf_io.F90:1098
                        } else {
                            // modf_io.F90:1099
                            f_open(ursd, frsd, std::string("replace"), std::string("formatted"), std::string("asis"));
                            // modf_io.F90:1100
                            {
                                std::vector<FValue> _vals;
                                f_values(_vals, std::string("t, rsi, rsf, dt"));
                                f_write(ursd, std::string("(a)"), _vals);
                            }
                            // modf_io.F90:1102
                        }
                        // modf_io.F90:1103
                    }
                    // modf_io.F90:1104
                }
                // modf_io.F90:1106
                if ((nu_dt > 0.e0)) {
                    // modf_io.F90:1108
                    if ((ibc(5, 1) == 1)) {
                        // modf_io.F90:1109
                        if (((irun == 0) || (irun == 2))) {
                            // modf_io.F90:1110
                            f_open(unu5, fnu5, std::string("replace"), std::string("formatted"), std::string("asis"));
                            // modf_io.F90:1111
                            {
                                std::vector<FValue> _vals;
                                f_values(_vals, std::string("t, nu"));
                                f_write(unu5, std::string("(a)"), _vals);
                            }
                            // modf_io.F90:1113
                        } else {
                            // modf_io.F90:1114
                            alive = std::filesystem::exists(f_trim(fnu5));
                            // modf_io.F90:1116
                            if (alive) {
                                // modf_io.F90:1117
                                f_open(unu5, fnu5, std::string("old"), std::string("formatted"), std::string("append"));
                                // modf_io.F90:1120
                            } else {
                                // modf_io.F90:1121
                                f_open(unu5, fnu5, std::string("replace"), std::string("formatted"), std::string("asis"));
                                // modf_io.F90:1122
                                {
                                    std::vector<FValue> _vals;
                                    f_values(_vals, std::string("t, nu"));
                                    f_write(unu5, std::string("(a)"), _vals);
                                }
                                // modf_io.F90:1124
                            }
                            // modf_io.F90:1125
                        }
                        // modf_io.F90:1126
                    }
                    // modf_io.F90:1128
                    if ((ibc(6, 1) == 1)) {
                        // modf_io.F90:1129
                        if (((irun == 0) || (irun == 2))) {
                            // modf_io.F90:1130
                            f_open(unu6, fnu6, std::string("replace"), std::string("formatted"), std::string("asis"));
                            // modf_io.F90:1131
                            {
                                std::vector<FValue> _vals;
                                f_values(_vals, std::string("t, nu"));
                                f_write(unu6, std::string("(a)"), _vals);
                            }
                            // modf_io.F90:1133
                        } else {
                            // modf_io.F90:1134
                            alive = std::filesystem::exists(f_trim(fnu6));
                            // modf_io.F90:1136
                            if (alive) {
                                // modf_io.F90:1137
                                f_open(unu6, fnu6, std::string("old"), std::string("formatted"), std::string("append"));
                                // modf_io.F90:1140
                            } else {
                                // modf_io.F90:1141
                                f_open(unu6, fnu6, std::string("replace"), std::string("formatted"), std::string("asis"));
                                // modf_io.F90:1142
                                {
                                    std::vector<FValue> _vals;
                                    f_values(_vals, std::string("t, nu"));
                                    f_write(unu6, std::string("(a)"), _vals);
                                }
                                // modf_io.F90:1144
                            }
                            // modf_io.F90:1145
                        }
                        // modf_io.F90:1146
                    }
                    // modf_io.F90:1147
                }
                // modf_io.F90:1149
                if ((re_dt > 0.e0)) {
                    // modf_io.F90:1150
                    if (((irun == 0) || (irun == 2))) {
                        // modf_io.F90:1151
                        f_open(uare, fare, std::string("replace"), std::string("formatted"), std::string("asis"));
                        // modf_io.F90:1152
                        {
                            std::vector<FValue> _vals;
                            f_values(_vals, std::string("t, re"));
                            f_write(uare, std::string("(a)"), _vals);
                        }
                        // modf_io.F90:1154
                    } else {
                        // modf_io.F90:1155
                        alive = std::filesystem::exists(f_trim(fare));
                        // modf_io.F90:1157
                        if (alive) {
                            // modf_io.F90:1158
                            f_open(uare, fare, std::string("old"), std::string("formatted"), std::string("append"));
                            // modf_io.F90:1161
                        } else {
                            // modf_io.F90:1162
                            f_open(uare, fare, std::string("replace"), std::string("formatted"), std::string("asis"));
                            // modf_io.F90:1163
                            {
                                std::vector<FValue> _vals;
                                f_values(_vals, std::string("t, re"));
                                f_write(uare, std::string("(a)"), _vals);
                            }
                            // modf_io.F90:1165
                        }
                        // modf_io.F90:1166
                    }
                    // modf_io.F90:1167
                }
                // modf_io.F90:1169
                if ((am_dt > 0.e0)) {
                    // modf_io.F90:1170
                    if (((irun == 0) || (irun == 2))) {
                        // modf_io.F90:1171
                        f_open(uamx, famx, std::string("replace"), std::string("formatted"), std::string("asis"));
                        // modf_io.F90:1172
                        {
                            std::vector<FValue> _vals;
                            f_values(_vals, std::string("t, amx"));
                            f_write(uamx, std::string("(a)"), _vals);
                        }
                        // modf_io.F90:1174
                    } else {
                        // modf_io.F90:1175
                        alive = std::filesystem::exists(f_trim(famx));
                        // modf_io.F90:1177
                        if (alive) {
                            // modf_io.F90:1178
                            f_open(uamx, famx, std::string("old"), std::string("formatted"), std::string("append"));
                            // modf_io.F90:1180
                        } else {
                            // modf_io.F90:1181
                            f_open(uamx, famx, std::string("replace"), std::string("formatted"), std::string("asis"));
                            // modf_io.F90:1182
                            {
                                std::vector<FValue> _vals;
                                f_values(_vals, std::string("t, amx"));
                                f_write(uamx, std::string("(a)"), _vals);
                            }
                            // modf_io.F90:1184
                        }
                        // modf_io.F90:1185
                    }
                    // modf_io.F90:1186
                }
                // modf_io.F90:1187
            }
            // modf_io.F90:1188
        } else if ((ich == (-1))) {
            // modf_io.F90:1189
            if (((re_dt > 0.e0) && (myid == 0))) {
                f_close(uare);
            }
            // modf_io.F90:1190
            if (((am_dt > 0.e0) && (myid == 0))) {
                f_close(uamx);
            }
            // modf_io.F90:1192
            if (((nu_dt > 0.e0) && (myid == 0))) {
                // modf_io.F90:1193
                if ((ibc(5, 1) == 1)) {
                    f_close(unu5);
                }
                // modf_io.F90:1194
                if ((ibc(6, 1) == 1)) {
                    f_close(unu6);
                }
                // modf_io.F90:1195
            }
            // modf_io.F90:1197
            if (((rd_dt > 0.e0) && (myid == 0))) {
                f_close(ursd);
            }
            // modf_io.F90:1198
        } else {
            // modf_io.F90:1199
            if ((myid == 0)) {
                // modf_io.F90:1200
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("  in open_close_file(), ich=1 or -1"));
                    f_write(uinf, std::string("*"), _vals);
                }
                // modf_io.F90:1201
            }
            // modf_io.F90:1203
            ierr = MPI_Finalize();
            // modf_io.F90:1204
            std::exit(0);
            // modf_io.F90:1205
        }
        // modf_io.F90:1207
        return ;
    }
    void half_pltflow() {
        constexpr int nvars = 5;
        int ni{};
        int nj{};
        int nk{};
        int nil{};
        int njl{};
        int nkl{};
        int nih{};
        int njh{};
        int nkh{};
        int nilh{};
        int njlh{};
        int nklh{};
        int i{};
        int j{};
        int k{};
        int n{};
        int ii{};
        int jj{};
        int kk{};
        int id{};
        int uplt{};
        int itag{};
        int lmsg{};
        int iout{};
        int ip{};
        int jp{};
        int kp{};
        int is{};
        int ie{};
        int js{};
        int je{};
        int ks{};
        int ke{};
        MPI_Status stat{};
        std::string fplt = std::string(100, ' ');
        std::string ftim = std::string(100, ' ');
        double pmach{};
        double palph{};
        double preyn{};
        double ptime{};
        FArray<double, 4> ql({{{1, ((nxl / 2) + 1)}, {1, ((nyl / 2) + 1)}, {1, ((nzl / 2) + 1)}, {1, nvars}}});
        FArray<double, 4> qg({{{1, ((nx / 2) + 1)}, {1, ((ny / 2) + 1)}, {1, ((nz / 2) + 1)}, {1, nvars}}});
        // modf_io.F90:1238
        if ((myid == 0)) {
            // modf_io.F90:1239
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("> flow by plot3d with half grid"));
                f_write(uinf, std::string("(a31)"), _vals);
            }
            // modf_io.F90:1240
        }
        // modf_io.F90:1242
        ni = nx;
        // modf_io.F90:1242
        nj = ny;
        // modf_io.F90:1242
        nk = nz;
        // modf_io.F90:1243
        nil = nxl;
        // modf_io.F90:1243
        njl = nyl;
        // modf_io.F90:1243
        nkl = nzl;
        // modf_io.F90:1245
        nih = (ni / 2);
        // modf_io.F90:1245
        njh = (nj / 2);
        // modf_io.F90:1245
        nkh = (nk / 2);
        // modf_io.F90:1246
        nilh = (nil / 2);
        // modf_io.F90:1246
        njlh = (njl / 2);
        // modf_io.F90:1246
        nklh = (nkl / 2);
        // modf_io.F90:1248
        for (k = 1; k <= (nkl + 1); k += 2) {
            // modf_io.F90:1249
            for (j = 1; j <= (njl + 1); j += 2) {
                // modf_io.F90:1250
                for (i = 1; i <= (nil + 1); i += 2) {
                    // modf_io.F90:1251
                    ii = (((i + 1)) / 2);
                    // modf_io.F90:1252
                    jj = (((j + 1)) / 2);
                    // modf_io.F90:1253
                    kk = (((k + 1)) / 2);
                    // modf_io.F90:1255
                    ql(ii, jj, kk, 1) = (((((((((tp((i - 1), (j - 1), k) + tp((i - 1), j, k)) + tp(i, (j - 1), k)) + tp(i, j, k)) + tp((i - 1), (j - 1), (k - 1))) + tp((i - 1), j, (k - 1))) + tp(i, (j - 1), (k - 1))) + tp(i, j, (k - 1)))) * 0.125e0);
                    // modf_io.F90:1258
                    ql(ii, jj, kk, 2) = (((((ux(i, (j - 1), (k - 1)) + ux(i, (j - 1), k)) + ux(i, j, (k - 1))) + ux(i, j, k))) * 0.25e0);
                    // modf_io.F90:1259
                    ql(ii, jj, kk, 3) = (((((vy((i - 1), j, (k - 1)) + vy((i - 1), j, k)) + vy(i, j, (k - 1))) + vy(i, j, k))) * 0.25e0);
                    // modf_io.F90:1260
                    ql(ii, jj, kk, 4) = (((((wz((i - 1), (j - 1), k) + wz((i - 1), j, k)) + wz(i, (j - 1), k)) + wz(i, j, k))) * 0.25e0);
                    // modf_io.F90:1262
                    ql(ii, jj, kk, 5) = (((((((((ro((i - 1), (j - 1), k) + ro((i - 1), j, k)) + ro(i, (j - 1), k)) + ro(i, j, k)) + ro((i - 1), (j - 1), (k - 1))) + ro((i - 1), j, (k - 1))) + ro(i, (j - 1), (k - 1))) + ro(i, j, (k - 1)))) * 0.125e0);
                    // modf_io.F90:1264
                }
                // modf_io.F90:1265
            }
            // modf_io.F90:1266
        }
        // modf_io.F90:1268
        if ((myid != 0)) {
            // modf_io.F90:1269
            lmsg = (((((nilh + 1)) * ((njlh + 1))) * ((nklh + 1))) * nvars);
            // modf_io.F90:1270
            itag = (myid + 100);
            // modf_io.F90:1271
            ierr = f_mpi_send(ql, lmsg, MPI_DOUBLE, 0, itag, comm3d);
            // modf_io.F90:1272
        }
        // modf_io.F90:1274
        if ((myid == 0)) {
            // modf_io.F90:1276
            f_assign(qg.section(Range(1, (nilh + 1)), Range(1, (njlh + 1)), Range(1, (nklh + 1)), Range(default_bound, default_bound)), [&](std::size_t _i) { return ql.section(Range(1, (nilh + 1)), Range(1, (njlh + 1)), Range(1, (nklh + 1)), Range(default_bound, default_bound)).flat(_i); });
            // modf_io.F90:1278
            lmsg = (((((nilh + 1)) * ((njlh + 1))) * ((nklh + 1))) * nvars);
            // modf_io.F90:1279
            for (ip = 0; ip <= (npx - 1); ip += 1) {
                // modf_io.F90:1280
                is = ((ip * nilh) + 1);
                // modf_io.F90:1280
                ie = (is + nilh);
                // modf_io.F90:1281
                for (jp = 0; jp <= (npy - 1); jp += 1) {
                    // modf_io.F90:1282
                    js = ((jp * njlh) + 1);
                    // modf_io.F90:1282
                    je = (js + njlh);
                    // modf_io.F90:1283
                    for (kp = 0; kp <= (npz - 1); kp += 1) {
                        // modf_io.F90:1284
                        id = ((((ip * npy) * npz) + (jp * npz)) + kp);
                        // modf_io.F90:1285
                        if ((id == 0)) {
                            continue;
                        }
                        // modf_io.F90:1287
                        ks = ((kp * nklh) + 1);
                        // modf_io.F90:1287
                        ke = (ks + nklh);
                        // modf_io.F90:1289
                        itag = (id + 100);
                        // modf_io.F90:1290
                        ierr = f_mpi_recv(qg.section(Range(is, ie), Range(js, je), Range(ks, ke), Range(default_bound, default_bound)), lmsg, MPI_DOUBLE, id, itag, comm3d, stat);
                        // modf_io.F90:1291
                    }
                    // modf_io.F90:1292
                }
                // modf_io.F90:1293
            }
            // modf_io.F90:1295
            iout = static_cast<int>(((tot_time * 10.e0) + 0.5e0));
            // modf_io.F90:1296
            {
                std::vector<FValue> _vals;
                f_values(_vals, iout);
                f_string_assign(ftim, f_format(std::string("(i12.5)"), _vals), 100);
            }
            // modf_io.F90:1297
            f_string_assign(fplt, f_concat(f_concat(std::string("./flow/fl"), f_trim(f_adjustl(ftim))), std::string(".q")), 100);
            // modf_io.F90:1299
            uplt = 0201;
            // modf_io.F90:1300
            f_open(uplt, fplt, std::string("replace"), std::string("unformatted"), std::string("asis"));
            // modf_io.F90:1302
            {
                BinaryRecord _record(uplt, true);
                _record.write((nih + 1));
                _record.write((njh + 1));
                _record.write((nkh + 1));
            }
            // modf_io.F90:1305
            pmach = 0.1e0;
            // modf_io.F90:1305
            palph = 0.1e0;
            // modf_io.F90:1305
            preyn = 1.e6;
            // modf_io.F90:1305
            ptime = tot_time;
            // modf_io.F90:1306
            {
                BinaryRecord _record(uplt, true);
                _record.write(pmach);
                _record.write(palph);
                _record.write(preyn);
                _record.write(ptime);
            }
            // modf_io.F90:1307
            {
                BinaryRecord _record(uplt, true);
                for (n = 1; n <= nvars; n += 1) {
                    for (k = 1; k <= (nkh + 1); k += 1) {
                        for (j = 1; j <= (njh + 1); j += 1) {
                            for (i = 1; i <= (nih + 1); i += 1) {
                                _record.write(qg(i, j, k, n));
                            }
                        }
                    }
                }
            }
            // modf_io.F90:1309
            f_close(uplt);
            // modf_io.F90:1310
        }
        // modf_io.F90:1312
        return ;
    }
    void full_pltflow() {
        constexpr int nvars = 5;
        int ni{};
        int nj{};
        int nk{};
        int nil{};
        int njl{};
        int nkl{};
        int i{};
        int j{};
        int k{};
        int n{};
        int id{};
        int uplt{};
        int itag{};
        int lmsg{};
        int iout{};
        int ip{};
        int jp{};
        int kp{};
        int is{};
        int ie{};
        int js{};
        int je{};
        int ks{};
        int ke{};
        MPI_Status stat{};
        std::string fplt = std::string(100, ' ');
        std::string ftim = std::string(100, ' ');
        double pmach{};
        double palph{};
        double preyn{};
        double ptime{};
        FArray<double, 4> ql({{{1, (nxl + 1)}, {1, (nyl + 1)}, {1, (nzl + 1)}, {1, nvars}}});
        FArray<double, 4> qg({{{1, (nx + 1)}, {1, (ny + 1)}, {1, (nz + 1)}, {1, nvars}}});
        // modf_io.F90:1343
        if ((myid == 0)) {
            // modf_io.F90:1344
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("> flow by plot3d with full grid"));
                f_write(uinf, std::string("(a31)"), _vals);
            }
            // modf_io.F90:1345
        }
        // modf_io.F90:1347
        ni = nx;
        // modf_io.F90:1347
        nj = ny;
        // modf_io.F90:1347
        nk = nz;
        // modf_io.F90:1348
        nil = nxl;
        // modf_io.F90:1348
        njl = nyl;
        // modf_io.F90:1348
        nkl = nzl;
        // modf_io.F90:1350
        for (k = 1; k <= (nkl + 1); k += 1) {
            // modf_io.F90:1351
            for (j = 1; j <= (njl + 1); j += 1) {
                // modf_io.F90:1352
                for (i = 1; i <= (nil + 1); i += 1) {
                    // modf_io.F90:1354
                    ql(i, j, k, 1) = (((((((((tp((i - 1), (j - 1), k) + tp((i - 1), j, k)) + tp(i, (j - 1), k)) + tp(i, j, k)) + tp((i - 1), (j - 1), (k - 1))) + tp((i - 1), j, (k - 1))) + tp(i, (j - 1), (k - 1))) + tp(i, j, (k - 1)))) * 0.125e0);
                    // modf_io.F90:1357
                    ql(i, j, k, 2) = (((((ux(i, (j - 1), (k - 1)) + ux(i, (j - 1), k)) + ux(i, j, (k - 1))) + ux(i, j, k))) * 0.25e0);
                    // modf_io.F90:1358
                    ql(i, j, k, 3) = (((((vy((i - 1), j, (k - 1)) + vy((i - 1), j, k)) + vy(i, j, (k - 1))) + vy(i, j, k))) * 0.25e0);
                    // modf_io.F90:1359
                    ql(i, j, k, 4) = (((((wz((i - 1), (j - 1), k) + wz((i - 1), j, k)) + wz(i, (j - 1), k)) + wz(i, j, k))) * 0.25e0);
                    // modf_io.F90:1361
                    ql(i, j, k, 5) = (((((((((ro((i - 1), (j - 1), k) + ro((i - 1), j, k)) + ro(i, (j - 1), k)) + ro(i, j, k)) + ro((i - 1), (j - 1), (k - 1))) + ro((i - 1), j, (k - 1))) + ro(i, (j - 1), (k - 1))) + ro(i, j, (k - 1)))) * 0.125e0);
                    // modf_io.F90:1363
                }
                // modf_io.F90:1364
            }
            // modf_io.F90:1365
        }
        // modf_io.F90:1367
        if ((myid != 0)) {
            // modf_io.F90:1368
            lmsg = (((((nil + 1)) * ((njl + 1))) * ((nkl + 1))) * nvars);
            // modf_io.F90:1369
            itag = (myid + 100);
            // modf_io.F90:1370
            ierr = f_mpi_send(ql, lmsg, MPI_DOUBLE, 0, itag, comm3d);
            // modf_io.F90:1371
        }
        // modf_io.F90:1373
        if ((myid == 0)) {
            // modf_io.F90:1375
            f_assign(qg.section(Range(1, (nil + 1)), Range(1, (njl + 1)), Range(1, (nkl + 1)), Range(default_bound, default_bound)), [&](std::size_t _i) { return ql.section(Range(1, (nil + 1)), Range(1, (njl + 1)), Range(1, (nkl + 1)), Range(default_bound, default_bound)).flat(_i); });
            // modf_io.F90:1377
            lmsg = (((((nil + 1)) * ((njl + 1))) * ((nkl + 1))) * nvars);
            // modf_io.F90:1378
            for (ip = 0; ip <= (npx - 1); ip += 1) {
                // modf_io.F90:1379
                is = ((ip * nil) + 1);
                // modf_io.F90:1379
                ie = (is + nil);
                // modf_io.F90:1380
                for (jp = 0; jp <= (npy - 1); jp += 1) {
                    // modf_io.F90:1381
                    js = ((jp * njl) + 1);
                    // modf_io.F90:1381
                    je = (js + njl);
                    // modf_io.F90:1382
                    for (kp = 0; kp <= (npz - 1); kp += 1) {
                        // modf_io.F90:1383
                        id = ((((ip * npy) * npz) + (jp * npz)) + kp);
                        // modf_io.F90:1384
                        if ((id == 0)) {
                            continue;
                        }
                        // modf_io.F90:1386
                        ks = ((kp * nkl) + 1);
                        // modf_io.F90:1386
                        ke = (ks + nkl);
                        // modf_io.F90:1388
                        itag = (id + 100);
                        // modf_io.F90:1389
                        ierr = f_mpi_recv(qg.section(Range(is, ie), Range(js, je), Range(ks, ke), Range(default_bound, default_bound)), lmsg, MPI_DOUBLE, id, itag, comm3d, stat);
                        // modf_io.F90:1390
                    }
                    // modf_io.F90:1391
                }
                // modf_io.F90:1392
            }
            // modf_io.F90:1394
            iout = static_cast<int>(((tot_time * 10.e0) + 0.5e0));
            // modf_io.F90:1395
            {
                std::vector<FValue> _vals;
                f_values(_vals, iout);
                f_string_assign(ftim, f_format(std::string("(i12.5)"), _vals), 100);
            }
            // modf_io.F90:1396
            f_string_assign(fplt, f_concat(f_concat(std::string("./flow/fl"), f_trim(f_adjustl(ftim))), std::string(".q")), 100);
            // modf_io.F90:1398
            uplt = 0201;
            // modf_io.F90:1399
            f_open(uplt, fplt, std::string("replace"), std::string("unformatted"), std::string("asis"));
            // modf_io.F90:1401
            {
                BinaryRecord _record(uplt, true);
                _record.write((ni + 1));
                _record.write((nj + 1));
                _record.write((nk + 1));
            }
            // modf_io.F90:1404
            pmach = 0.1e0;
            // modf_io.F90:1404
            palph = 0.1e0;
            // modf_io.F90:1404
            preyn = 1.e6;
            // modf_io.F90:1404
            ptime = tot_time;
            // modf_io.F90:1405
            {
                BinaryRecord _record(uplt, true);
                _record.write(pmach);
                _record.write(palph);
                _record.write(preyn);
                _record.write(ptime);
            }
            // modf_io.F90:1406
            {
                BinaryRecord _record(uplt, true);
                for (n = 1; n <= nvars; n += 1) {
                    for (k = 1; k <= (nk + 1); k += 1) {
                        for (j = 1; j <= (nj + 1); j += 1) {
                            for (i = 1; i <= (ni + 1); i += 1) {
                                _record.write(qg(i, j, k, n));
                            }
                        }
                    }
                }
            }
            // modf_io.F90:1408
            f_close(uplt);
            // modf_io.F90:1409
        }
        // modf_io.F90:1411
        return ;
    }
    void half_pltavgflow() {
        constexpr int nvars = 5;
        int ni{};
        int nj{};
        int nk{};
        int nil{};
        int njl{};
        int nkl{};
        int nih{};
        int njh{};
        int nkh{};
        int nilh{};
        int njlh{};
        int nklh{};
        int i{};
        int j{};
        int k{};
        int m{};
        int n{};
        int ii{};
        int jj{};
        int kk{};
        int id{};
        int uplt{};
        int itag{};
        int lmsg{};
        int is{};
        int ie{};
        int js{};
        int je{};
        int ks{};
        int ke{};
        int ip{};
        int jp{};
        int kp{};
        MPI_Status stat{};
        std::string fplt = std::string(100, ' ');
        std::string ftim = std::string(100, ' ');
        double olen{};
        double pmach{};
        double palph{};
        double preyn{};
        double ptime{};
        FArray<double, 4> aql({{{1, (nxl / 2)}, {1, (nyl / 2)}, {1, (nzl / 2)}, {1, nvars}}});
        FArray<double, 4> aqg({{{1, (nx / 2)}, {1, (ny / 2)}, {1, (nz / 2)}, {1, nvars}}});
        // modf_io.F90:1441
        if ((myid == 0)) {
            // modf_io.F90:1442
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("> time-averaged flow by plot3d with half grid"));
                f_write(uinf, std::string("(a45)"), _vals);
            }
            // modf_io.F90:1443
        }
        // modf_io.F90:1445
        ni = nx;
        // modf_io.F90:1445
        nj = ny;
        // modf_io.F90:1445
        nk = nz;
        // modf_io.F90:1446
        nil = nxl;
        // modf_io.F90:1446
        njl = nyl;
        // modf_io.F90:1446
        nkl = nzl;
        // modf_io.F90:1448
        nih = (ni / 2);
        // modf_io.F90:1448
        njh = (nj / 2);
        // modf_io.F90:1448
        nkh = (nk / 2);
        // modf_io.F90:1449
        nilh = (nil / 2);
        // modf_io.F90:1449
        njlh = (njl / 2);
        // modf_io.F90:1449
        nklh = (nkl / 2);
        // modf_io.F90:1451
        olen = (1.e0 / ((tot_time - savg)));
        // modf_io.F90:1453
        for (k = 1; k <= nkl; k += 2) {
            // modf_io.F90:1454
            for (j = 1; j <= njl; j += 2) {
                // modf_io.F90:1455
                for (i = 1; i <= nil; i += 2) {
                    // modf_io.F90:1456
                    ii = (((i + 1)) / 2);
                    // modf_io.F90:1456
                    jj = (((j + 1)) / 2);
                    // modf_io.F90:1456
                    kk = (((k + 1)) / 2);
                    // modf_io.F90:1457
                    aql(ii, jj, kk, 1) = (atp(i, j, k) * olen);
                    // modf_io.F90:1458
                    aql(ii, jj, kk, 2) = (aux(i, j, k) * olen);
                    // modf_io.F90:1459
                    aql(ii, jj, kk, 3) = (avy(i, j, k) * olen);
                    // modf_io.F90:1460
                    aql(ii, jj, kk, 4) = (awz(i, j, k) * olen);
                    // modf_io.F90:1461
                    aql(ii, jj, kk, 5) = (anu(i, j, k) * olen);
                    // modf_io.F90:1462
                }
                // modf_io.F90:1463
            }
            // modf_io.F90:1464
        }
        // modf_io.F90:1466
        if ((myid != 0)) {
            // modf_io.F90:1467
            lmsg = (((nilh * njlh) * nklh) * nvars);
            // modf_io.F90:1468
            itag = (myid + 100);
            // modf_io.F90:1469
            ierr = f_mpi_send(aql, lmsg, MPI_DOUBLE, 0, itag, comm3d);
            // modf_io.F90:1470
        }
        // modf_io.F90:1472
        if ((myid == 0)) {
            // modf_io.F90:1474
            f_assign(aqg.section(Range(1, nilh), Range(1, njlh), Range(1, nklh), Range(default_bound, default_bound)), [&](std::size_t _i) { return aql.section(Range(1, nilh), Range(1, njlh), Range(1, nklh), Range(default_bound, default_bound)).flat(_i); });
            // modf_io.F90:1476
            lmsg = (((nilh * njlh) * nklh) * nvars);
            // modf_io.F90:1477
            for (ip = 0; ip <= (npx - 1); ip += 1) {
                // modf_io.F90:1478
                is = ((ip * nilh) + 1);
                // modf_io.F90:1478
                ie = ((is + nilh) - 1);
                // modf_io.F90:1479
                for (jp = 0; jp <= (npy - 1); jp += 1) {
                    // modf_io.F90:1480
                    js = ((jp * njlh) + 1);
                    // modf_io.F90:1480
                    je = ((js + njlh) - 1);
                    // modf_io.F90:1481
                    for (kp = 0; kp <= (npz - 1); kp += 1) {
                        // modf_io.F90:1482
                        id = ((((ip * npy) * npz) + (jp * npz)) + kp);
                        // modf_io.F90:1483
                        if ((id == 0)) {
                            continue;
                        }
                        // modf_io.F90:1485
                        ks = ((kp * nklh) + 1);
                        // modf_io.F90:1485
                        ke = ((ks + nklh) - 1);
                        // modf_io.F90:1487
                        itag = (id + 100);
                        // modf_io.F90:1488
                        ierr = f_mpi_recv(aqg.section(Range(is, ie), Range(js, je), Range(ks, ke), Range(default_bound, default_bound)), lmsg, MPI_DOUBLE, id, itag, comm3d, stat);
                        // modf_io.F90:1489
                    }
                    // modf_io.F90:1490
                }
                // modf_io.F90:1491
            }
            // modf_io.F90:1493
            uplt = 0701;
            // modf_io.F90:1493
            f_string_assign(fplt, std::string("./favg/afl.q"), 100);
            // modf_io.F90:1494
            f_open(uplt, fplt, std::string("replace"), std::string("unformatted"), std::string("asis"));
            // modf_io.F90:1496
            {
                BinaryRecord _record(uplt, true);
                _record.write(nih);
                _record.write(njh);
                _record.write(nkh);
            }
            // modf_io.F90:1498
            pmach = 0.1e0;
            // modf_io.F90:1498
            palph = 0.1e0;
            // modf_io.F90:1498
            preyn = 1.e6;
            // modf_io.F90:1498
            ptime = tot_time;
            // modf_io.F90:1499
            {
                BinaryRecord _record(uplt, true);
                _record.write(pmach);
                _record.write(palph);
                _record.write(preyn);
                _record.write(ptime);
            }
            // modf_io.F90:1500
            {
                BinaryRecord _record(uplt, true);
                for (n = 1; n <= nvars; n += 1) {
                    for (k = 1; k <= nkh; k += 1) {
                        for (j = 1; j <= njh; j += 1) {
                            for (i = 1; i <= nih; i += 1) {
                                _record.write(aqg(i, j, k, n));
                            }
                        }
                    }
                }
            }
            // modf_io.F90:1502
            f_close(uplt);
            // modf_io.F90:1503
        }
        // modf_io.F90:1505
        return ;
    }
    void full_pltavgflow() {
        constexpr int nvars = 5;
        int ni{};
        int nj{};
        int nk{};
        int nil{};
        int njl{};
        int nkl{};
        int i{};
        int j{};
        int k{};
        int m{};
        int n{};
        int id{};
        int uplt{};
        int itag{};
        int lmsg{};
        int is{};
        int ie{};
        int js{};
        int je{};
        int ks{};
        int ke{};
        int ip{};
        int jp{};
        int kp{};
        MPI_Status stat{};
        std::string fplt = std::string(100, ' ');
        std::string ftim = std::string(100, ' ');
        double olen{};
        double pmach{};
        double palph{};
        double preyn{};
        double ptime{};
        FArray<double, 4> aql({{{1, nxl}, {1, nyl}, {1, nzl}, {1, nvars}}});
        FArray<double, 4> aqg({{{1, nx}, {1, ny}, {1, nz}, {1, nvars}}});
        // modf_io.F90:1535
        if ((myid == 0)) {
            // modf_io.F90:1536
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("> time-averaged flow by plot3d with full grid"));
                f_write(uinf, std::string("(a45)"), _vals);
            }
            // modf_io.F90:1537
        }
        // modf_io.F90:1539
        ni = nx;
        // modf_io.F90:1539
        nj = ny;
        // modf_io.F90:1539
        nk = nz;
        // modf_io.F90:1540
        nil = nxl;
        // modf_io.F90:1540
        njl = nyl;
        // modf_io.F90:1540
        nkl = nzl;
        // modf_io.F90:1542
        olen = (1.e0 / ((tot_time - savg)));
        // modf_io.F90:1544
        for (k = 1; k <= nkl; k += 1) {
            // modf_io.F90:1545
            for (j = 1; j <= njl; j += 1) {
                // modf_io.F90:1546
                for (i = 1; i <= nil; i += 1) {
                    // modf_io.F90:1547
                    aql(i, j, k, 1) = (atp(i, j, k) * olen);
                    // modf_io.F90:1548
                    aql(i, j, k, 2) = (aux(i, j, k) * olen);
                    // modf_io.F90:1549
                    aql(i, j, k, 3) = (avy(i, j, k) * olen);
                    // modf_io.F90:1550
                    aql(i, j, k, 4) = (awz(i, j, k) * olen);
                    // modf_io.F90:1551
                    aql(i, j, k, 5) = (anu(i, j, k) * olen);
                    // modf_io.F90:1552
                }
                // modf_io.F90:1553
            }
            // modf_io.F90:1554
        }
        // modf_io.F90:1556
        if ((myid != 0)) {
            // modf_io.F90:1557
            lmsg = (((nil * njl) * nkl) * nvars);
            // modf_io.F90:1558
            itag = (myid + 100);
            // modf_io.F90:1559
            ierr = f_mpi_send(aql, lmsg, MPI_DOUBLE, 0, itag, comm3d);
            // modf_io.F90:1560
        }
        // modf_io.F90:1562
        if ((myid == 0)) {
            // modf_io.F90:1564
            f_assign(aqg.section(Range(1, nil), Range(1, njl), Range(1, nkl), Range(default_bound, default_bound)), [&](std::size_t _i) { return aql.section(Range(1, nil), Range(1, njl), Range(1, nkl), Range(default_bound, default_bound)).flat(_i); });
            // modf_io.F90:1566
            lmsg = (((nil * njl) * nkl) * nvars);
            // modf_io.F90:1567
            for (ip = 0; ip <= (npx - 1); ip += 1) {
                // modf_io.F90:1568
                is = ((ip * nil) + 1);
                // modf_io.F90:1568
                ie = ((is + nil) - 1);
                // modf_io.F90:1569
                for (jp = 0; jp <= (npy - 1); jp += 1) {
                    // modf_io.F90:1570
                    js = ((jp * njl) + 1);
                    // modf_io.F90:1570
                    je = ((js + njl) - 1);
                    // modf_io.F90:1571
                    for (kp = 0; kp <= (npz - 1); kp += 1) {
                        // modf_io.F90:1572
                        id = ((((ip * npy) * npz) + (jp * npz)) + kp);
                        // modf_io.F90:1573
                        if ((id == 0)) {
                            continue;
                        }
                        // modf_io.F90:1575
                        ks = ((kp * nkl) + 1);
                        // modf_io.F90:1575
                        ke = ((ks + nkl) - 1);
                        // modf_io.F90:1577
                        itag = (id + 100);
                        // modf_io.F90:1578
                        ierr = f_mpi_recv(aqg.section(Range(is, ie), Range(js, je), Range(ks, ke), Range(default_bound, default_bound)), lmsg, MPI_DOUBLE, id, itag, comm3d, stat);
                        // modf_io.F90:1579
                    }
                    // modf_io.F90:1580
                }
                // modf_io.F90:1581
            }
            // modf_io.F90:1583
            uplt = 0701;
            // modf_io.F90:1583
            f_string_assign(fplt, std::string("./favg/afl.q"), 100);
            // modf_io.F90:1584
            f_open(uplt, fplt, std::string("replace"), std::string("unformatted"), std::string("asis"));
            // modf_io.F90:1586
            {
                BinaryRecord _record(uplt, true);
                _record.write(ni);
                _record.write(nj);
                _record.write(nk);
            }
            // modf_io.F90:1588
            pmach = 0.1e0;
            // modf_io.F90:1588
            palph = 0.1e0;
            // modf_io.F90:1588
            preyn = 1.e6;
            // modf_io.F90:1588
            ptime = tot_time;
            // modf_io.F90:1589
            {
                BinaryRecord _record(uplt, true);
                _record.write(pmach);
                _record.write(palph);
                _record.write(preyn);
                _record.write(ptime);
            }
            // modf_io.F90:1590
            {
                BinaryRecord _record(uplt, true);
                for (n = 1; n <= nvars; n += 1) {
                    for (k = 1; k <= nk; k += 1) {
                        for (j = 1; j <= nj; j += 1) {
                            for (i = 1; i <= ni; i += 1) {
                                _record.write(aqg(i, j, k, n));
                            }
                        }
                    }
                }
            }
            // modf_io.F90:1592
            f_close(uplt);
            // modf_io.F90:1593
        }
        // modf_io.F90:1595
        return ;
    }
}
