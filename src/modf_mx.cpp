// C++17 translation of lmn3d/src/modf_mx.F90.
#include "lmn3d.hpp"
namespace modf_mx {
    void intpl2(double dl_in, double dr_in, double yl_in, double yr_in, double& y_out) {
        // modf_mx.F90:35
        y_out = ((((dr_in * yl_in) + (dl_in * yr_in))) / ((dl_in + dr_in)));
        // modf_mx.F90:37
        return ;
    }
    void intpl4(double dlx, double drx, double dly, double dry, double f00, double f10, double f01, double f11, double& fnd) {
        double dxy{};
        double fx1{};
        double fx2{};
        // modf_mx.F90:63
        dxy = (((dlx + drx)) * ((dly + dry)));
        // modf_mx.F90:65
        fx1 = ((drx * f00) + (dlx * f10));
        // modf_mx.F90:66
        fx2 = ((drx * f01) + (dlx * f11));
        // modf_mx.F90:68
        fnd = ((((dry * fx1) + (dly * fx2))) / dxy);
        // modf_mx.F90:70
        return ;
    }
    void diff_quot_2nd(double x0_in, double x1_in, double x2_in, double y0_in, double y1_in, double y2_in, double& dq_2nd_out) {
        double x0{};
        double x1{};
        double x2{};
        double y0{};
        double y1{};
        double y2{};
        double xm{};
        double xn{};
        double xp{};
        // modf_mx.F90:91
        x0 = (x0_in - x0_in);
        // modf_mx.F90:92
        x1 = (x1_in - x0_in);
        // modf_mx.F90:93
        x2 = (x2_in - x0_in);
        // modf_mx.F90:95
        y0 = y0_in;
        // modf_mx.F90:96
        y1 = y1_in;
        // modf_mx.F90:97
        y2 = y2_in;
        // modf_mx.F90:99
        xm = (((y2 - y0)) * std::pow(x1, 2.e0));
        // modf_mx.F90:100
        xn = (((y1 - y0)) * std::pow(x2, 2.e0));
        // modf_mx.F90:101
        xp = ((x1 * x2) * ((x1 - x2)));
        // modf_mx.F90:103
        dq_2nd_out = (((xm - xn)) / xp);
        // modf_mx.F90:105
        return ;
    }
    void diff_quot_3rd(double x0_in, double x1_in, double x2_in, double x3_in, double y0_in, double y1_in, double y2_in, double y3_in, double& dq_3rd_out) {
        double x0{};
        double x1{};
        double x2{};
        double x3{};
        double y0{};
        double y1{};
        double y2{};
        double y3{};
        double xm{};
        double xn{};
        double xp{};
        double xq{};
        // modf_mx.F90:126
        x0 = (x0_in - x0_in);
        // modf_mx.F90:127
        x1 = (x1_in - x0_in);
        // modf_mx.F90:128
        x2 = (x2_in - x0_in);
        // modf_mx.F90:129
        x3 = (x3_in - x0_in);
        // modf_mx.F90:131
        y0 = y0_in;
        // modf_mx.F90:132
        y1 = y1_in;
        // modf_mx.F90:133
        y2 = y2_in;
        // modf_mx.F90:134
        y3 = y3_in;
        // modf_mx.F90:136
        xm = ((((x1 * x2) * x3) * ((x1 - x2))) * ((x1 - x3)));
        // modf_mx.F90:137
        xm = (1.e0 / xm);
        // modf_mx.F90:139
        xn = ((((x1 + x2)) * x3) - (((x1 + x3)) * x2));
        // modf_mx.F90:140
        xn = (1.e0 / xn);
        // modf_mx.F90:142
        xp = ((((x1 - x3)) * std::pow(x3, 2.e0)) * (((((y2 - y0)) * std::pow(x1, 3.e0)) - (((y1 - y0)) * std::pow(x2, 3.e0)))));
        // modf_mx.F90:143
        xq = ((((x1 - x2)) * std::pow(x2, 2.e0)) * (((((y3 - y0)) * std::pow(x1, 3.e0)) - (((y1 - y0)) * std::pow(x3, 3.e0)))));
        // modf_mx.F90:145
        dq_3rd_out = ((xm * xn) * ((xp - xq)));
        // modf_mx.F90:147
        return ;
    }
    void fstderv(double y0, double y1, double dx, double& derv) {
        // modf_mx.F90:167
        derv = (((y1 - y0)) / dx);
        // modf_mx.F90:169
        return ;
    }
    void secderv(double y0, double y1, double y2, double k0, double k1, double dx, double& derv) {
        // modf_mx.F90:189
        derv = (((((k0 * y0) - (((k0 + k1)) * y1)) + (k1 * y2))) / ((dx * dx)));
        // modf_mx.F90:191
        return ;
    }
    void itpl_b_3rd(double x0, double x1, double x2, double x3, double& f0, double f1, double f2, double f3) {
        double a1{};
        double a2{};
        double a3{};
        // modf_mx.F90:213
        a1 = ((((x0 - x2)) * ((x0 - x3))) / ((((x1 - x2)) * ((x1 - x3)))));
        // modf_mx.F90:214
        a2 = ((((x0 - x1)) * ((x0 - x3))) / ((((x2 - x1)) * ((x2 - x3)))));
        // modf_mx.F90:215
        a3 = ((((x0 - x1)) * ((x0 - x2))) / ((((x3 - x1)) * ((x3 - x2)))));
        // modf_mx.F90:217
        f0 = (((a1 * f1) + (a2 * f2)) + (a3 * f3));
        // modf_mx.F90:219
        return ;
    }
    void findi(int is, int ie, FArray<double, 1> x, double x0, int& i0) {
        x.rebase({{{is, ie}}});
        constexpr int db = 8;
        int im{};
        int il{};
        int ir{};
        // modf_mx.F90:243
        im = (((is + ie)) / 2);
        // modf_mx.F90:244
        il = is;
        // modf_mx.F90:245
        ir = ie;
        // modf_mx.F90:247
        while (true) {
            // modf_mx.F90:248
            if (((ir - il) == 1)) {
                break;
            }
            // modf_mx.F90:250
            if ((x0 < x(im))) {
                // modf_mx.F90:251
                ir = im;
                // modf_mx.F90:252
            } else {
                // modf_mx.F90:253
                il = im;
                // modf_mx.F90:254
            }
            // modf_mx.F90:256
            im = (((il + ir)) / 2);
            // modf_mx.F90:257
        }
        // modf_mx.F90:259
        i0 = il;
        // modf_mx.F90:261
        return ;
    }
    void dssp_rate_u(FArray<double, 3> eu) {
        eu.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
        int i{};
        int j{};
        int k{};
        int ni{};
        int nj{};
        int nk{};
        FArray<double, 3> s11({{{1, nxl}, {1, nyl}, {1, nzl}}});
        FArray<double, 3> s12({{{1, nxl}, {1, nyl}, {1, nzl}}});
        FArray<double, 3> s13({{{1, nxl}, {1, nyl}, {1, nzl}}});
        FArray<double, 3> s22({{{1, nxl}, {1, nyl}, {1, nzl}}});
        FArray<double, 3> s23({{{1, nxl}, {1, nyl}, {1, nzl}}});
        FArray<double, 3> s33({{{1, nxl}, {1, nyl}, {1, nzl}}});
        FArray<double, 3> mar12({{{1, (nxl + 1)}, {1, (nyl + 1)}, {1, nzl}}});
        FArray<double, 3> mar13({{{1, (nxl + 1)}, {1, nyl}, {1, (nzl + 1)}}});
        FArray<double, 3> mar23({{{1, nxl}, {1, (nyl + 1)}, {1, (nzl + 1)}}});
        // modf_mx.F90:280
        ni = nxl;
        // modf_mx.F90:281
        nj = nyl;
        // modf_mx.F90:282
        nk = nzl;
        // modf_mx.F90:284
        for (i = 1; i <= ni; i += 1) {
            // modf_mx.F90:285
            {
                const int _n0 = (nj) - (1) + 1;
                const int _n1 = (nk) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        s11(i, (1) + _a0, (1) + _a1) = (((ux((i + 1), (1) + _a0, (1) + _a1) - ux(i, (1) + _a0, (1) + _a1))) / hxil((2 * i)));
                    }
                }
            }
            // modf_mx.F90:286
        }
        // modf_mx.F90:288
        for (j = 1; j <= nj; j += 1) {
            // modf_mx.F90:289
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nk) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        s22((1) + _a0, j, (1) + _a1) = (((vy((1) + _a0, (j + 1), (1) + _a1) - vy((1) + _a0, j, (1) + _a1))) / hetl((2 * j)));
                    }
                }
            }
            // modf_mx.F90:290
        }
        // modf_mx.F90:292
        for (k = 1; k <= nk; k += 1) {
            // modf_mx.F90:293
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nj) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        s33((1) + _a0, (1) + _a1, k) = (((wz((1) + _a0, (1) + _a1, (k + 1)) - wz((1) + _a0, (1) + _a1, k))) / hzel((2 * k)));
                    }
                }
            }
            // modf_mx.F90:294
        }
        // modf_mx.F90:296
        for (j = 1; j <= (nj + 1); j += 1) {
            // modf_mx.F90:297
            for (i = 1; i <= (ni + 1); i += 1) {
                // modf_mx.F90:298
                {
                    const int _n0 = (nk) - (1) + 1;
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        mar12(i, j, (1) + _a0) = ((((((vy(i, j, (1) + _a0) - vy((i - 1), j, (1) + _a0))) / hxil(((2 * i) - 1))) + (((ux(i, j, (1) + _a0) - ux(i, (j - 1), (1) + _a0))) / hetl(((2 * j) - 1))))) * 0.5e0);
                    }
                }
                // modf_mx.F90:300
            }
            // modf_mx.F90:301
        }
        // modf_mx.F90:303
        for (j = 1; j <= nj; j += 1) {
            // modf_mx.F90:304
            for (i = 1; i <= ni; i += 1) {
                // modf_mx.F90:305
                {
                    const int _n0 = (nk) - (1) + 1;
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        s12(i, j, (1) + _a0) = (((((mar12(i, j, (1) + _a0) + mar12((i + 1), j, (1) + _a0)) + mar12(i, (j + 1), (1) + _a0)) + mar12((i + 1), (j + 1), (1) + _a0))) * 0.25e0);
                    }
                }
                // modf_mx.F90:307
            }
            // modf_mx.F90:308
        }
        // modf_mx.F90:310
        for (k = 1; k <= (nk + 1); k += 1) {
            // modf_mx.F90:311
            for (i = 1; i <= (ni + 1); i += 1) {
                // modf_mx.F90:312
                {
                    const int _n0 = (nj) - (1) + 1;
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        mar13(i, (1) + _a0, k) = ((((((wz(i, (1) + _a0, k) - wz((i - 1), (1) + _a0, k))) / hxil(((2 * i) - 1))) + (((ux(i, (1) + _a0, k) - ux(i, (1) + _a0, (k - 1)))) / hzel(((2 * k) - 1))))) * 0.5e0);
                    }
                }
                // modf_mx.F90:314
            }
            // modf_mx.F90:315
        }
        // modf_mx.F90:317
        for (k = 1; k <= nk; k += 1) {
            // modf_mx.F90:318
            for (i = 1; i <= ni; i += 1) {
                // modf_mx.F90:319
                {
                    const int _n0 = (nj) - (1) + 1;
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        s13(i, (1) + _a0, k) = (((((mar13(i, (1) + _a0, k) + mar13((i + 1), (1) + _a0, k)) + mar13(i, (1) + _a0, (k + 1))) + mar13((i + 1), (1) + _a0, (k + 1)))) * 0.25e0);
                    }
                }
                // modf_mx.F90:321
            }
            // modf_mx.F90:322
        }
        // modf_mx.F90:324
        for (k = 1; k <= (nk + 1); k += 1) {
            // modf_mx.F90:325
            for (j = 1; j <= (nj + 1); j += 1) {
                // modf_mx.F90:326
                {
                    const int _n0 = (ni) - (1) + 1;
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        mar23((1) + _a0, j, k) = ((((((wz((1) + _a0, j, k) - wz((1) + _a0, (j - 1), k))) / hetl(((2 * j) - 1))) + (((vy((1) + _a0, j, k) - vy((1) + _a0, j, (k - 1)))) / hzel(((2 * k) - 1))))) * 0.5e0);
                    }
                }
                // modf_mx.F90:328
            }
            // modf_mx.F90:329
        }
        // modf_mx.F90:331
        for (k = 1; k <= nk; k += 1) {
            // modf_mx.F90:332
            for (j = 1; j <= nj; j += 1) {
                // modf_mx.F90:333
                {
                    const int _n0 = (ni) - (1) + 1;
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        s23((1) + _a0, j, k) = (((((mar23((1) + _a0, j, k) + mar23((1) + _a0, (j + 1), k)) + mar23((1) + _a0, j, (k + 1))) + mar23((1) + _a0, (j + 1), (k + 1)))) * 0.25e0);
                    }
                }
                // modf_mx.F90:335
            }
            // modf_mx.F90:336
        }
        // modf_mx.F90:338
        {
            const int _n0 = (ni) - (1) + 1;
            const int _n1 = (nj) - (1) + 1;
            const int _n2 = (nk) - (1) + 1;
            for (int _a2 = 0; _a2 < _n2; ++_a2) {
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        eu((1) + _a0, (1) + _a1, (1) + _a2) = (((((((((s11((1) + _a0, (1) + _a1, (1) + _a2) * s11((1) + _a0, (1) + _a1, (1) + _a2)) + (s22((1) + _a0, (1) + _a1, (1) + _a2) * s22((1) + _a0, (1) + _a1, (1) + _a2))) + (s33((1) + _a0, (1) + _a1, (1) + _a2) * s33((1) + _a0, (1) + _a1, (1) + _a2))) + ((s12((1) + _a0, (1) + _a1, (1) + _a2) * s12((1) + _a0, (1) + _a1, (1) + _a2)) * 2.e0)) + ((s13((1) + _a0, (1) + _a1, (1) + _a2) * s13((1) + _a0, (1) + _a1, (1) + _a2)) * 2.e0)) + ((s23((1) + _a0, (1) + _a1, (1) + _a2) * s23((1) + _a0, (1) + _a1, (1) + _a2)) * 2.e0))) * 2.e0) - (((((s11((1) + _a0, (1) + _a1, (1) + _a2) + s22((1) + _a0, (1) + _a1, (1) + _a2)) + s33((1) + _a0, (1) + _a1, (1) + _a2))) * (((s11((1) + _a0, (1) + _a1, (1) + _a2) + s22((1) + _a0, (1) + _a1, (1) + _a2)) + s33((1) + _a0, (1) + _a1, (1) + _a2)))) * ((2.e0 / 3.e0))));
                    }
                }
            }
        }
        // modf_mx.F90:351
        {
            const int _n0 = (ni) - (1) + 1;
            const int _n1 = (nj) - (1) + 1;
            const int _n2 = (nk) - (1) + 1;
            for (int _a2 = 0; _a2 < _n2; ++_a2) {
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        eu((1) + _a0, (1) + _a1, (1) + _a2) = ((mu((1) + _a0, (1) + _a1, (1) + _a2) * eu((1) + _a0, (1) + _a1, (1) + _a2)) * std::pow(((pr / ra)), 0.5e0));
                    }
                }
            }
        }
        // modf_mx.F90:353
        return ;
    }
    void dssp_rate_t(FArray<double, 3> et) {
        et.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
        int i{};
        int j{};
        int k{};
        int ni{};
        int nj{};
        int nk{};
        FArray<double, 3> tx({{{1, nxl}, {1, nyl}, {1, nzl}}});
        FArray<double, 3> ty({{{1, nxl}, {1, nyl}, {1, nzl}}});
        FArray<double, 3> tz({{{1, nxl}, {1, nyl}, {1, nzl}}});
        FArray<double, 3> xmar({{{1, (nxl + 1)}, {1, nyl}, {1, nzl}}});
        FArray<double, 3> ymar({{{1, nxl}, {1, (nyl + 1)}, {1, nzl}}});
        FArray<double, 3> zmar({{{1, nxl}, {1, nyl}, {1, (nzl + 1)}}});
        // modf_mx.F90:372
        ni = nxl;
        // modf_mx.F90:373
        nj = nyl;
        // modf_mx.F90:374
        nk = nzl;
        // modf_mx.F90:376
        for (i = 1; i <= (ni + 1); i += 1) {
            // modf_mx.F90:377
            {
                const int _n0 = (nj) - (1) + 1;
                const int _n1 = (nk) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        xmar(i, (1) + _a0, (1) + _a1) = (((tp(i, (1) + _a0, (1) + _a1) - tp((i - 1), (1) + _a0, (1) + _a1))) / hxil(((2 * i) - 1)));
                    }
                }
            }
            // modf_mx.F90:378
        }
        // modf_mx.F90:380
        for (i = 1; i <= ni; i += 1) {
            // modf_mx.F90:381
            {
                const int _n0 = (nj) - (1) + 1;
                const int _n1 = (nk) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        tx(i, (1) + _a0, (1) + _a1) = (((xmar(i, (1) + _a0, (1) + _a1) + xmar((i + 1), (1) + _a0, (1) + _a1))) * 0.5e0);
                    }
                }
            }
            // modf_mx.F90:382
        }
        // modf_mx.F90:384
        for (j = 1; j <= (nj + 1); j += 1) {
            // modf_mx.F90:385
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nk) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ymar((1) + _a0, j, (1) + _a1) = (((tp((1) + _a0, j, (1) + _a1) - tp((1) + _a0, (j - 1), (1) + _a1))) / hetl(((2 * j) - 1)));
                    }
                }
            }
            // modf_mx.F90:386
        }
        // modf_mx.F90:388
        for (j = 1; j <= nj; j += 1) {
            // modf_mx.F90:389
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nk) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        ty((1) + _a0, j, (1) + _a1) = (((ymar((1) + _a0, j, (1) + _a1) + ymar((1) + _a0, (j + 1), (1) + _a1))) * 0.5e0);
                    }
                }
            }
            // modf_mx.F90:390
        }
        // modf_mx.F90:392
        for (k = 1; k <= (nk + 1); k += 1) {
            // modf_mx.F90:393
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nj) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        zmar((1) + _a0, (1) + _a1, k) = (((tp((1) + _a0, (1) + _a1, k) - tp((1) + _a0, (1) + _a1, (k - 1)))) / hzel(((2 * k) - 1)));
                    }
                }
            }
            // modf_mx.F90:394
        }
        // modf_mx.F90:396
        for (k = 1; k <= nk; k += 1) {
            // modf_mx.F90:397
            {
                const int _n0 = (ni) - (1) + 1;
                const int _n1 = (nj) - (1) + 1;
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        tz((1) + _a0, (1) + _a1, k) = (((zmar((1) + _a0, (1) + _a1, k) + zmar((1) + _a0, (1) + _a1, (k + 1)))) * 0.5e0);
                    }
                }
            }
            // modf_mx.F90:398
        }
        // modf_mx.F90:400
        {
            const int _n0 = (ni) - (1) + 1;
            const int _n1 = (nj) - (1) + 1;
            const int _n2 = (nk) - (1) + 1;
            for (int _a2 = 0; _a2 < _n2; ++_a2) {
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        et((1) + _a0, (1) + _a1, (1) + _a2) = (((tx((1) + _a0, (1) + _a1, (1) + _a2) * tx((1) + _a0, (1) + _a1, (1) + _a2)) + (ty((1) + _a0, (1) + _a1, (1) + _a2) * ty((1) + _a0, (1) + _a1, (1) + _a2))) + (tz((1) + _a0, (1) + _a1, (1) + _a2) * tz((1) + _a0, (1) + _a1, (1) + _a2)));
                    }
                }
            }
        }
        // modf_mx.F90:404
        {
            const int _n0 = (ni) - (1) + 1;
            const int _n1 = (nj) - (1) + 1;
            const int _n2 = (nk) - (1) + 1;
            for (int _a2 = 0; _a2 < _n2; ++_a2) {
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        et((1) + _a0, (1) + _a1, (1) + _a2) = ((kc((1) + _a0, (1) + _a1, (1) + _a2) * et((1) + _a0, (1) + _a1, (1) + _a2)) * std::pow(((pr * ra)), ((-0.5e0))));
                    }
                }
            }
        }
        // modf_mx.F90:406
        return ;
    }
    void sine_heat() {
        int j{};
        double nlz0{};
        double nlz1{};
        double yt{};
        double pi{};
        double apz0{};
        double apz1{};
        // modf_mx.F90:424
        if ((ihomo(5) == 1)) {
            // modf_mx.F90:425
            nlz0 = 2.e0;
            // modf_mx.F90:426
            apz0 = (0.5e0 * ep);
            // modf_mx.F90:428
            pi = std::acos((-1.e0));
            // modf_mx.F90:430
            for (j = 1; j <= nyl; j += 1) {
                // modf_mx.F90:431
                yt = (0.5e0 * ((yl(j) + yl((j + 1)))));
                // modf_mx.F90:432
                tbz0(j) = (apz0 * std::sin((((2.e0 * pi) * ((yt + (0.5e0 * ly)))) / ((nlz0 * ly)))));
                // modf_mx.F90:433
            }
            // modf_mx.F90:434
        }
        // modf_mx.F90:436
        if ((ihomo(6) == 1)) {
            // modf_mx.F90:437
            nlz1 = 2.e0;
            // modf_mx.F90:438
            apz1 = (0.5e0 * ep);
            // modf_mx.F90:440
            pi = std::acos((-1.e0));
            // modf_mx.F90:442
            for (j = 1; j <= nyl; j += 1) {
                // modf_mx.F90:443
                yt = (0.5e0 * ((yl(j) + yl((j + 1)))));
                // modf_mx.F90:444
                tbz1(j) = (apz1 * std::sin((((2.e0 * pi) * ((yt + (0.5e0 * ly)))) / ((nlz1 * ly)))));
                // modf_mx.F90:445
            }
            // modf_mx.F90:446
        }
        // modf_mx.F90:448
        return ;
    }
}
