#pragma once
#include "fortran_compat.hpp"

struct StageFaces;
enum class AdiField { temperature, u, v, w };

// Batched non-periodic ADI with the material properties of the current stage.
void advance_adi(AdiField field, int stage, FArray<double, 3> &state, FArray<double, 3> &current,
    const FArray<double, 3> &previous, double dpdt = 0., double dpdt0 = 0.,
    const StageFaces *faces = nullptr, const double *heat = nullptr);

void release_adi();
