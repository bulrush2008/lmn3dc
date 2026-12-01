#pragma once
#include "fortran_compat.hpp"

struct StageFaces;

namespace modf_mg {
    inline bool spectral_pressure(int mode) {
        return mode == 5 || mode == 6;
    }
    void solve_stage_pressure(const FArray<double, 3> &rhs, const StageFaces &faces, int stage);
    void release_spectral_pressure();
} // namespace modf_mg
