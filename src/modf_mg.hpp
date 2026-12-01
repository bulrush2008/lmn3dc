#pragma once
#include "fortran_compat.hpp"
#include "modc_al.hpp"
#include "modv_al.hpp"
struct StageFaces;
namespace modf_mg {
    void mgs(FArray<double, 3> rhsp, bool zero_initial = false);
    bool mg_converged(int cycle, double initial, double final);
    void mg_alloc(int ista);
    void coef_ob_mg(int nfx, int nfy, int nfz);
    void coef_nob_mg(int nfx,int nfy,int nfz,const StageFaces* faces=nullptr);
    void lgs_mg(int ni, int nj, int nk, int ndi, int ndj, int ndk, int ilev, int nloop);
    void srj2_mg(int is, int ie, int il, int nloop);
    void srj3_mg(int is, int ie, int il, int nloop);
    void pgs_mg(int ilev, int nloop);
    void rstr_mg(int il);
    void itpl_mg(int il);
    void ghost_bc(int il, int ni, int nj, int nk);
}
