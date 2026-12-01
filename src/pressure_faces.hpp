#pragma once
#include "lmn3d.hpp"
#include "stage_faces.hpp"

namespace modf_mg {
    // Staggered face areas and widths depend only on the grid. The face
    // mobility and every coarse operator are rebuilt from the current rho.
    struct PressureFaces {
        std::array<std::vector<double>, 3> area_over_distance, mobility;

        template <int axis> void refresh(int count, const StageFaces *stage) {
            constexpr int ni = nxl + (axis == 0), nj = nyl + (axis == 1), nk = nzl + (axis == 2);
            auto &geom = area_over_distance[axis];
            if (geom.empty()) {
                geom.resize(ni * nj * nk);
                for (int k = 1; k <= nk; ++k)
                    for (int j = 1; j <= nj; ++j)
                        for (int i = 1; i <= ni; ++i) {
                            double g;
                            if constexpr (axis == 0)
                                g = (hetl(2 * j) * hzel(2 * k)) / hxil(2 * i - 1);
                            if constexpr (axis == 1)
                                g = (hzel(2 * k) * hxil(2 * i)) / hetl(2 * j - 1);
                            if constexpr (axis == 2)
                                g = (hxil(2 * i) * hetl(2 * j)) / hzel(2 * k - 1);
                            geom[((k - 1) * nj + j - 1) * ni + i - 1] = g;
                        }
            }
            auto &face = mobility[axis];
            face.resize(count);
            double *fine = face.data() + pmgif(nlev, axis + 1);
            for (int k = 1; k <= nk; ++k)
                for (int j = 1; j <= nj; ++j) {
                    const double *here = &ro(1, j, k);
                    const double *lower = &ro(1 - (axis == 0), j - (axis == 1), k - (axis == 2));
                    const double *inv = stage
                        ? stage->inverse_density[axis].data() + StageFaces::row(j, k)
                        : nullptr;
                    int first = ((k - 1) * nj + j - 1) * ni;
#pragma omp simd
                    for (int i = 0; i < ni; ++i)
                        fine[first + i] =
                            geom[first + i] * (stage ? inv[i] : 2. / (lower[i] + here[i]));
                }
            for (int level = nlev - 1; level >= 1; --level) {
                int x = nig(level) + (axis == 0), y = njg(level) + (axis == 1),
                    z = nkg(level) + (axis == 2);
                int fx = nig(level + 1) + (axis == 0), fy = njg(level + 1) + (axis == 1),
                    plane = fx * fy;
                const double *input = face.data() + pmgif(level + 1, axis + 1);
                double *output = face.data() + pmgif(level, axis + 1);
                int step1 = axis == 2 ? fx : plane, step2 = axis == 0 ? fx : 1;
                for (int k = 0; k < z; ++k)
                    for (int j = 0; j < y; ++j) {
                        int start = (2 * k + (axis != 2)) * plane + (2 * j + (axis != 1)) * fx +
                            (axis != 0);
#pragma omp simd
                        for (int i = 0; i < x; ++i) {
                            int p = start + 2 * i;
                            output[(k * y + j) * x + i] = 0.25 *
                                (input[p] + input[p - step1] + input[p - step2] +
                                    input[p - step1 - step2]);
                        }
                    }
            }
        }

        struct Level {
            const double *x, *y, *z;
            int ni, nj;
            double scale;
            void row(int j, int k, double *const out[7]) const {
                int ix = ((k - 1) * nj + j - 1) * (ni + 1), iy = ((k - 1) * (nj + 1) + j - 1) * ni,
                    iz = ((k - 1) * nj + j - 1) * ni;
#pragma omp simd
                for (int i = 0; i < ni; ++i) {
                    double xl = x[ix + i], xr = x[ix + i + 1], yl = y[iy + i], yr = y[iy + i + ni];
                    double zl = z[iz + i], zr = z[iz + i + ni * nj];
                    out[0][i] = -xl * scale;
                    out[1][i] = -xr * scale;
                    out[2][i] = -yl * scale;
                    out[3][i] = -yr * scale;
                    out[4][i] = -zl * scale;
                    out[5][i] = -zr * scale;
                    out[6][i] = (xl + xr) * scale + (yl + yr) * scale + (zl + zr) * scale;
                }
            }
        };
        Level at(int level) const {
            return {mobility[0].data() + pmgif(level, 1), mobility[1].data() + pmgif(level, 2),
                mobility[2].data() + pmgif(level, 3), nig(level), njg(level),
                std::ldexp(1., -2 * (nlev - level))};
        }
        void assemble() const {
            for (int level = 1; level <= nlev; ++level) {
                auto faces = at(level);
                int pos = pmg(level);
                for (int k = 1; k <= nkg(level); ++k)
                    for (int j = 1; j <= faces.nj; ++j) {
                        int p = pos + (k * (faces.nj + 2) + j) * (faces.ni + 2) + 1;
                        double *out[] = {lwx_mg.data() + p, upx_mg.data() + p, lwy_mg.data() + p,
                            upy_mg.data() + p, lwz_mg.data() + p, upz_mg.data() + p,
                            dig_mg.data() + p};
                        faces.row(j, k, out);
                    }
            }
        }
    };
} // namespace modf_mg
