#pragma once
#include "fortran_compat.hpp"
#include "modc_al.hpp"
#include "modv_al.hpp"
namespace modf_gd {
    void gridfunc(int no, int mi, double lo, double li, double ai, double di, double xcmpt, double& xphys);
    void jgrid(int no, int mi, double lo, double li, double ai, double di, double xcmpt, double& jcb);
    void a_and_d(int no, int mi, double lo, double li, double& ai, double& di);
    double func(int no, int mi, double lo, double li, double ai);
    double func2(int no, int mi, double lo, double li, double& ai);
}
