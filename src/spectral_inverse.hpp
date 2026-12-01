#pragma once
#include "fortran_compat.hpp"

struct StageFaces;

namespace modf_mg {
    // Basis of the one-dimensional finite-volume Neumann operator. A rank owns
    // both a slab of physical cells and a slab (or parity) of spectral modes.
    class PressureBasis {
        int local, parts, coordinate;
        bool symmetric;
        MPI_Comm comm = MPI_COMM_NULL;
        std::vector<float> forward, backward;
        std::vector<double> eigenvalues;

        public:
        explicit PressureBasis(int axis);
        ~PressureBasis();
        PressureBasis(const PressureBasis &) = delete;
        PressureBasis &operator=(const PressureBasis &) = delete;
        double eigenvalue(int i) const;
        void apply(const float *input, float *output, int width, int blocks, bool to_modes,
            float *scratch) const;
    };

    // Variable density: transform x/y, then solve stratified lines along z.
    // Constant density: transform y/z, then solve the exact lines along x.
    class PressureInverse {
        const bool variable;
        PressureBasis first, second;
        const int length, planes, offset, parts, lower_rank, upper_rank;
        const bool has_zero_mode;
        std::vector<double> shift, last_profile;
        std::vector<float> multiplier, diagonal, upper, response, bridge;
        std::vector<float> a, b, values, scratch, send, receive;
        void factor(const std::vector<double> &profile);
        void solve_lines();

        public:
        explicit PressureInverse(bool variable_density);
        void update(const StageFaces &faces);
        void apply(const double *input, double *output);
    };
} // namespace modf_mg
