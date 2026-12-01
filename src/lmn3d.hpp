#pragma once
#include "modc_al.hpp"
#include "modf_gd.hpp"
#include "modf_io.hpp"
#include "modf_mg.hpp"
#include "modf_mt.hpp"
#include "modf_mx.hpp"
#include "modf_sl.hpp"
#include "modv_al.hpp"
#include "modf_pv.hpp"
using namespace cglobal;
using namespace modf_gd;
using namespace modf_io;
using namespace modf_mg;
using namespace modf_mt;
using namespace modf_mx;
using namespace modf_sl;
using namespace vglobal;
using namespace modf_pv;
void advgp();
void advtp(int ni, int nj, int nk, int ndi, int ndj, int ndk, int ks, double dpdt0, double dpdt, FArray<double, 3> diff, FArray<double, 3> scal0, FArray<double, 3> scal);
void advuh(int ni, int nj, int nk, int ndi, int ndj, int ndk, int ks, FArray<double, 3> expl, FArray<double, 3> expl0, FArray<double, 3> impl);
void advvh(int ni, int nj, int nk, int ndi, int ndj, int ndk, int ks, FArray<double, 3> expl, FArray<double, 3> expl0, FArray<double, 3> impl);
struct StageFaces;
void advvl(int ks,bool gradient=false,const StageFaces* faces=nullptr);
void advwh(int ni, int nj, int nk, int ndi, int ndj, int ndk, int ks, FArray<double, 3> expl, FArray<double, 3> expl0, FArray<double, 3> impl);
void dervthmp(double& dpdt);
void divergt(FArray<double, 3> div);
void divergv(FArray<double, 3> divv);
void pressure_rhs(FArray<double, 3> &rhs, FArray<double, 3> &thermal, double stage_dt);
void explmmtx(FArray<double, 3> expl);
void explmmty(FArray<double, 3> expl);
void explmmtz(FArray<double, 3> expl);
void grid();
void implmmtx(FArray<double, 3> impl);
void implmmty(FArray<double, 3> impl);
void implmmtz(FArray<double, 3> impl);
void initfl();
void initfq();
void jacob();
void kcf();
void update_thermal_state();
void lnrener(FArray<double, 3> ltv);
void muf();
void nlrener(FArray<double, 3> nov);
void pinit();
void rk3(bool continuing = false);
void thmp();
void updtpb();
void upduxb();
void updvyb();
void updwzb();
