#pragma once
#include "fortran_compat.hpp"

namespace modf_mg {
    struct PressureFaces;
    void prepare_nob_pgs(const PressureFaces &);
    bool use_packed_pgs();
    void prepare_pgs();
    void release_pgs();
    void solve_pgs(const FArray<double, 3> &source);
} // namespace modf_mg
