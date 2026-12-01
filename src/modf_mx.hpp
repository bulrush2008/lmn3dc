#pragma once
#include "fortran_compat.hpp"
#include "modc_al.hpp"
#include "modv_al.hpp"
namespace modf_mx {
    void intpl2(double dl_in, double dr_in, double yl_in, double yr_in, double& y_out);
    void intpl4(double dlx, double drx, double dly, double dry, double f00, double f10, double f01, double f11, double& fnd);
    void diff_quot_2nd(double x0_in, double x1_in, double x2_in, double y0_in, double y1_in, double y2_in, double& dq_2nd_out);
    void diff_quot_3rd(double x0_in, double x1_in, double x2_in, double x3_in, double y0_in, double y1_in, double y2_in, double y3_in, double& dq_3rd_out);
    inline void fstderv(double y0, double y1, double dx, double& derv) {
        derv = (y1 - y0) / dx;
    }
    inline void secderv(double y0, double y1, double y2, double k0, double k1, double dx, double& derv) {
        derv = ((k0*y0 - (k0+k1)*y1) + k1*y2)/(dx*dx);
    }
    void itpl_b_3rd(double x0, double x1, double x2, double x3, double& f0, double f1, double f2, double f3);
    void findi(int is, int ie, FArray<double, 1> x, double x0, int& i0);
    void dssp_rate_u(FArray<double, 3> eu);
    void dssp_rate_t(FArray<double, 3> et);
    void sine_heat();
}
