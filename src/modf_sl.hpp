#pragma once
#include "fortran_compat.hpp"
#include "modc_al.hpp"
#include "modv_al.hpp"
namespace modf_sl {
    void btdma_fw(int n1, int n2, FArray<double, 2> a, FArray<double, 2> b, FArray<double, 2> c, FArray<double, 2> f, int my_lower, int my_upper);
    void btdma_bw(int n1, int n2, FArray<double, 2> a, FArray<double, 2> c, FArray<double, 2> f, FArray<double, 2> q, int my_lower, int my_upper);
    void btdma_fw_p(int n1, int n2, FArray<double, 2> a, FArray<double, 2> b, FArray<double, 2> c, FArray<double, 2> f1, FArray<double, 2> f2, int my_lower, int my_upper);
    void btdma_bw_p(int n1, int n2, FArray<double, 2> a, FArray<double, 2> c, FArray<double, 2> f1, FArray<double, 2> f2, FArray<double, 2> q1, FArray<double, 2> q2, int my_lower, int my_upper);
}
