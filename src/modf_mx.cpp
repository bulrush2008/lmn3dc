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
        static FArray<double, 3> xy({{{1, nxl + 1}, {1, nyl + 1}, {1, nzl}}});
        static FArray<double, 3> xz({{{1, nxl + 1}, {1, nyl}, {1, nzl + 1}}});
        static FArray<double, 3> yz({{{1, nxl}, {1, nyl + 1}, {1, nzl + 1}}});
        for (int k = 1; k <= nzl; ++k)
            for (int j = 1; j <= nyl + 1; ++j)
                for (int i = 1; i <= nxl + 1; ++i)
                    xy(i, j, k) = ((vy(i, j, k) - vy(i - 1, j, k)) / hxil(2 * i - 1) +
                                      (ux(i, j, k) - ux(i, j - 1, k)) / hetl(2 * j - 1)) *
                        0.5;
        for (int k = 1; k <= nzl + 1; ++k)
            for (int j = 1; j <= nyl; ++j)
                for (int i = 1; i <= nxl + 1; ++i)
                    xz(i, j, k) = ((wz(i, j, k) - wz(i - 1, j, k)) / hxil(2 * i - 1) +
                                      (ux(i, j, k) - ux(i, j, k - 1)) / hzel(2 * k - 1)) *
                        0.5;
        for (int k = 1; k <= nzl + 1; ++k)
            for (int j = 1; j <= nyl + 1; ++j)
                for (int i = 1; i <= nxl; ++i)
                    yz(i, j, k) = ((wz(i, j, k) - wz(i, j - 1, k)) / hetl(2 * j - 1) +
                                      (vy(i, j, k) - vy(i, j, k - 1)) / hzel(2 * k - 1)) *
                        0.5;
        double scale = std::pow(pr / ra, 0.5);
        for (int k = 1; k <= nzl; ++k)
            for (int j = 1; j <= nyl; ++j) {
#pragma omp simd
                for (int i = 1; i <= nxl; ++i) {
                    double xx = (ux(i + 1, j, k) - ux(i, j, k)) / hxil(2 * i);
                    double yy = (vy(i, j + 1, k) - vy(i, j, k)) / hetl(2 * j);
                    double zz = (wz(i, j, k + 1) - wz(i, j, k)) / hzel(2 * k);
                    double a =
                        (xy(i, j, k) + xy(i + 1, j, k) + xy(i, j + 1, k) + xy(i + 1, j + 1, k)) *
                        0.25;
                    double b =
                        (xz(i, j, k) + xz(i + 1, j, k) + xz(i, j, k + 1) + xz(i + 1, j, k + 1)) *
                        0.25;
                    double c =
                        (yz(i, j, k) + yz(i, j + 1, k) + yz(i, j, k + 1) + yz(i, j + 1, k + 1)) *
                        0.25;
                    double trace = xx + yy + zz;
                    double strain = 2. *
                            (xx * xx + yy * yy + zz * zz + (a * a) * 2. + (b * b) * 2. +
                                (c * c) * 2.) -
                        (trace * trace) * (2. / 3.);
                    eu(i, j, k) = (mu(i, j, k) * strain) * scale;
                }
            }
    }

    void dssp_rate_t(FArray<double, 3> et) {
        et.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
        double scale = std::pow(pr * ra, -0.5);
        for (int k = 1; k <= nzl; ++k)
            for (int j = 1; j <= nyl; ++j) {
#pragma omp simd
                for (int i = 1; i <= nxl; ++i) {
                    double t = tp(i, j, k);
                    double x = ((t - tp(i - 1, j, k)) / hxil(2 * i - 1) +
                                   (tp(i + 1, j, k) - t) / hxil(2 * i + 1)) *
                        0.5;
                    double y = ((t - tp(i, j - 1, k)) / hetl(2 * j - 1) +
                                   (tp(i, j + 1, k) - t) / hetl(2 * j + 1)) *
                        0.5;
                    double z = ((t - tp(i, j, k - 1)) / hzel(2 * k - 1) +
                                   (tp(i, j, k + 1) - t) / hzel(2 * k + 1)) *
                        0.5;
                    et(i, j, k) = (kc(i, j, k) * (x * x + y * y + z * z)) * scale;
                }
            }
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
