// Three-stage Runge-Kutta / Crank-Nicolson time integration.
#include "adi.hpp"
#include "lmn3d.hpp"
#include "provisional_velocity.hpp"
#include "stage_faces.hpp"

void rk3(bool continuing) {
    using Field = FArray<double, 3>;
    const std::array<std::array<int, 2>, 3> bounds{{{1, nxl}, {1, nyl}, {1, nzl}}};
    static Field cur[4]{Field(bounds), Field(bounds), Field(bounds), Field(bounds)};
    static Field prev[4]{Field(bounds), Field(bounds), Field(bounds), Field(bounds)};
    static StageFaces faces;
    static Field diffusion(bounds), div2(bounds), rhs(bounds);
    for (auto &field : prev)
        field.fill(0.);
    const int ndi = nxl - (ipd(1) && ipx == npx - 1);
    const int ndj = nyl - (ipd(2) && jpy == npy - 1);
    const int ndk = nzl - (ipd(3) && kpz == npz - 1);
    const bool nonperiodic = !ipd(1) && !ipd(2) && !ipd(3);
    double dpdt = 0., dpdt0 = 0.;
    for (int ks = 1; ks <= 3; ++ks) {
        if (inob == 1)
            dervthmp(dpdt);
        if (nonperiodic) {
            // The preceding projection used this same temperature and conductivity.
            const bool have_heat = inob == 1 && (ks > 1 || continuing);
            advance_adi(AdiField::temperature, ks, tp, cur[0], prev[0], dpdt, dpdt0, nullptr,
                have_heat ? div2.data() : nullptr);
        } else {
            nlrener(cur[0]);
            lnrener(diffusion);
            advtp(nxl, nyl, nzl, ndi, ndj, ndk, ks, dpdt0, dpdt, diffusion, prev[0], cur[0]);
        }
        updtpb();
        if (inob == 1) {
            update_thermal_state();
            faces.refresh();
        }

        if (nonperiodic)
            advance_adi(AdiField::w, ks, wz, cur[3], prev[3], 0., 0., &faces);
        else {
            explmmtz(cur[3]);
            implmmtz(diffusion);
            advwh(nxl, nyl, nzl, ndi, ndj, ndk, ks, cur[3], prev[3], diffusion);
        }
        if (nonperiodic && inob == 1)
            boundary::provisional_velocity<2>(wz);
        else
            updwzb();
        if (nonperiodic)
            advance_adi(AdiField::v, ks, vy, cur[2], prev[2], 0., 0., &faces);
        else {
            explmmty(cur[2]);
            implmmty(diffusion);
            advvh(nxl, nyl, nzl, ndi, ndj, ndk, ks, cur[2], prev[2], diffusion);
        }
        if (nonperiodic && inob == 1)
            boundary::provisional_velocity<1>(vy);
        else
            updvyb();
        if (nonperiodic)
            advance_adi(AdiField::u, ks, ux, cur[1], prev[1], 0., 0., &faces);
        else {
            explmmtx(cur[1]);
            implmmtx(diffusion);
            advuh(nxl, nyl, nzl, ndi, ndj, ndk, ks, cur[1], prev[1], diffusion);
        }
        if (nonperiodic && inob == 1)
            boundary::provisional_velocity<0>(ux);
        else
            upduxb();

        const double stage_dt = (alph_rk(ks) + beta_rk(ks)) * ht;
        pressure_rhs(rhs, div2, stage_dt);
        if (inob == 1)
            coef_nob_mg(ncmgif(1), ncmgif(2), ncmgif(3), &faces);
        mgs(rhs, true);
        vlps(ks) = vlp;
        advvl(ks, true, inob == 1 ? &faces : nullptr);
        upduxb();
        updvyb();
        updwzb();
        dpdt0 = dpdt;
        std::swap(cur, prev);
    }
}
