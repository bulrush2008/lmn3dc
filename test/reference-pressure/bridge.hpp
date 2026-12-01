#pragma once
#include "stage_faces.hpp"

extern "C" void reference_pressure_init(MPI_Fint, int, int, double, const double *, const double *,
    const double *, const double *, const double *, const double *, const double *);
extern "C" void reference_pressure_solve(int, double, double, const double *, const double *,
    const double *, const double *, const double *, double *, int *, double *);

inline void reference_pressure(const FArray<double, 3> &rhs, const StageFaces &faces, int stage) {
    static const bool initialized = [] {
        const char *mode = std::getenv("LMN_REFERENCE_PRESSURE");
        if (inob != 1 || !mode || (std::string(mode) != "5" && std::string(mode) != "6"))
            throw std::runtime_error("Expected a variable-density case and reference mode 5 or 6");
        const double lengths[] = {lx, ly};
        reference_pressure_init(MPI_Comm_c2f(comm3d), std::atoi(mode), maxv, rerp, lengths,
            hxi.data(), het.data(), hze.data(), hxil.data(), hetl.data(), hzel.data());
        return true;
    }();
    (void)initialized;
    double norms[2];
    reference_pressure_solve(stage, tot_time, pt, tp.data(), faces.inverse_density[0].data(),
        faces.inverse_density[1].data(), faces.inverse_density[2].data(), rhs.data(), fi.data(),
        &vlp, norms);
    rsdi = norms[0];
    rsdf = norms[1];
}
