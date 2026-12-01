#pragma once
#include "lmn3d.hpp"
#include "stage_faces.hpp"

namespace {
    // Dividing the finite-volume flux balance by the cell volume leaves only
    // the two distances in its own coordinate direction, even on a stretched mesh.
    template <int n> struct FluxSpacing {
        std::array<double, n> inverse, minus, plus, cell_inverse;
        FluxSpacing(const FArray<double, 1> &h, bool staggered) {
            for (int i = 0; i < n; ++i) {
                int center = 2 * (i + 1) - staggered;
                inverse[i] = 1. / h(center);
                minus[i] = inverse[i] / h(center - 1);
                plus[i] = inverse[i] / h(center + 1);
                cell_inverse[i] = 1. / h(2 * (i + 1));
            }
        }
    };

    template <int field, int axis>
    const double *lower_viscosity(int j, int k, const StageFaces &faces) {
        if constexpr (field == axis + 1)
            return &mu(1 - (axis == 0), j - (axis == 1), k - (axis == 2));
        else
            return faces.edge_viscosity[field + axis - 2].data() + StageFaces::row(j, k);
    }

    template <int field>
    void transport_flux(int stage, const FArray<double, 3> &state, double *__restrict__ current,
        const double *__restrict__ previous, double *__restrict__ delta,
        double *__restrict__ cell_scale, double bdt, double dpdt, double dpdt0,
        const StageFaces *faces, const double *heat) {
        static const FluxSpacing<nxl> x(hxil, field == 1);
        static const FluxSpacing<nyl> y(hetl, field == 2);
        static const FluxSpacing<nzl> z(hzel, field == 3);
        constexpr int row = nxl + 4, plane = row * (nyl + 4);
        constexpr int uy = nxl + 5, uz = uy * (nyl + 4), vz = row * (nyl + 5);
        constexpr int qy = field == 1 ? uy : row;
        constexpr int qz = field == 1 ? uz : field == 2 ? vz : plane;
        constexpr int offset = field == 1 ? 1 : field == 2 ? row : plane;
        constexpr int edge_y = StageFaces::pitch, edge_z = StageFaces::plane;
        constexpr int bulk_offset = field == 1 ? 1 : field == 2 ? edge_y : edge_z;
        static std::vector<double> bulk;
        if constexpr (field != 0) {
            bulk.resize(StageFaces::cells);
            // The normal viscous cross stress uses the divergence of the two
            // transverse velocities at the cell centers on either side of the face.
            for (int k = 1 - (field == 3); k <= nzl; ++k)
                for (int j = 1 - (field == 2); j <= nyl; ++j) {
                    const double *u = &ux(1, j, k), *v = &vy(1, j, k), *w = &wz(1, j, k);
                    const double *m = &mu(1, j, k);
                    double *out = bulk.data() + k * edge_z + j * edge_y;
#pragma omp simd
                    for (int i = 1 - (field == 1); i <= nxl; ++i) {
                        int a = i - 1;
                        double div = 0.;
                        if constexpr (field != 1)
                            div += (u[a + 1] - u[a]) * x.cell_inverse[a];
                        if constexpr (field != 2)
                            div += (v[a + row] - v[a]) * y.cell_inverse[j - 1];
                        if constexpr (field != 3)
                            div += (w[a + plane] - w[a]) * z.cell_inverse[k - 1];
                        out[i] = m[a] * div;
                    }
                }
        }
        const double ab = ht * (alph_rk(stage) + beta_rk(stage));
        const double ga = ht * gamm_rk(stage), si = ht * sigm_rk(stage);
        const double viscosity = field == 0 ? 1. / (re * pr) : 1. / re;
        const double angle = (tangl / 180.) * std::acos(-1.);
        const double gravity = -(field == 2 ? std::sin(angle) : std::cos(angle)) / fr;
        const double bgam = (gamm - 1.) / gamm;
        for (int k = 1; k <= nzl; ++k)
            for (int j = 1; j <= nyl; ++j) {
                const double *u = &ux(1, j, k), *v = &vy(1, j, k), *w = &wz(1, j, k);
                const double *q = &state(1, j, k), *rho = &ro(1, j, k);
                const double *mx = nullptr, *my = nullptr, *mz = nullptr;
                const double *inv = nullptr, *normal_stress = nullptr, *pressure = nullptr;
                if constexpr (field != 0) {
                    mx = lower_viscosity<field, 0>(j, k, *faces);
                    my = lower_viscosity<field, 1>(j, k, *faces);
                    mz = lower_viscosity<field, 2>(j, k, *faces);
                    inv = faces->inverse_density[field - 1].data() + StageFaces::row(j, k);
                    normal_stress = bulk.data() + k * edge_z + j * edge_y + 1;
                    pressure = field == 1 ? &px(1, j, k) : field == 2 ? &py(1, j, k) : &pz(1, j, k);
                }
                const double *kap = &kc(1, j, k);
                const int start = ((k - 1) * nyl + j - 1) * nxl;
                const double iy = y.inverse[j - 1], iz = z.inverse[k - 1];
#pragma omp simd
                for (int i = 0; i < nxl; ++i) {
                    int p = start + i;
                    double ix = x.inverse[i],
                           mass = field == 0 ? rho[i] : 0.5 * (rho[i] + rho[i - offset]);
                    double inverse_mass = field == 0 ? 1. / mass : inv[i];
                    cell_scale[p] = bdt * inverse_mass;
                    double vx, vyc, vzc;
                    if constexpr (field == 0) {
                        vx = 0.5 * (u[i] + u[i + 1]);
                        vyc = 0.5 * (v[i] + v[i + row]);
                        vzc = 0.5 * (w[i] + w[i + plane]);
                    } else if constexpr (field == 1) {
                        vx = u[i];
                        vyc = 0.25 * (v[i + row] + v[i - 1 + row] + v[i] + v[i - 1]);
                        vzc = 0.25 * (w[i + plane] + w[i - 1 + plane] + w[i] + w[i - 1]);
                    } else if constexpr (field == 2) {
                        vx = 0.25 * (u[i + 1] + u[i] + u[i + 1 - uy] + u[i - uy]);
                        vyc = v[i];
                        vzc = 0.25 * (w[i + plane] + w[i - row + plane] + w[i] + w[i - row]);
                    } else {
                        vx = 0.25 * (u[i + 1] + u[i] + u[i + 1 - uz] + u[i - uz]);
                        vyc = 0.25 * (v[i + row] + v[i] + v[i + row - vz] + v[i - vz]);
                        vzc = w[i];
                    }
                    double adv = 0.5 * mass *
                        (vx * ix * (q[i + 1] - q[i - 1]) + vyc * iy * (q[i + qy] - q[i - qy]) +
                            vzc * iz * (q[i + qz] - q[i - qz]));
                    double lap = 0., cross = 0.;
                    if constexpr (field == 0) {
                        if (heat)
                            lap = heat[p];
                        else {
                            auto flux = [&](int d, double lo, double hi) {
                                return 0.5 *
                                    ((kap[i] + kap[i + d]) * hi * (q[i + d] - q[i]) -
                                        (kap[i] + kap[i - d]) * lo * (q[i] - q[i - d]));
                            };
                            lap = flux(1, x.minus[i], x.plus[i]) +
                                flux(row, y.minus[j - 1], y.plus[j - 1]) +
                                flux(plane, z.minus[k - 1], z.plus[k - 1]);
                        }
                        current[p] = adv;
                        delta[p] = (ab * viscosity * lap + ga * (-adv + bgam * dpdt) +
                                       si * (-previous[p] + bgam * dpdt0)) *
                            inverse_mass;
                    } else {
                        double ml = mx[i], mr = mx[i + 1];
                        double mb = my[i], mt = my[i + (field == 2 ? row : edge_y)];
                        double ms = mz[i], mn = mz[i + (field == 3 ? plane : edge_z)];
                        double normal_inv = field == 1 ? ix : field == 2 ? iy : iz;
                        cross = (-2. / 3.) * (normal_stress[i] - normal_stress[i - bulk_offset]);
                        if constexpr (field != 1) {
                            constexpr int d = field == 2 ? uy : uz;
                            cross += ix * (mr * (u[i + 1] - u[i + 1 - d]) - ml * (u[i] - u[i - d]));
                        }
                        if constexpr (field != 2) {
                            constexpr int d = field == 1 ? 1 : vz;
                            cross +=
                                iy * (mt * (v[i + row] - v[i + row - d]) - mb * (v[i] - v[i - d]));
                        }
                        if constexpr (field != 3) {
                            constexpr int d = field == 1 ? 1 : row;
                            cross += iz *
                                (mn * (w[i + plane] - w[i + plane - d]) - ms * (w[i] - w[i - d]));
                        }
                        if constexpr (field == 1) {
                            ml *= 4. / 3.;
                            mr *= 4. / 3.;
                        }
                        if constexpr (field == 2) {
                            mb *= 4. / 3.;
                            mt *= 4. / 3.;
                        }
                        if constexpr (field == 3) {
                            ms *= 4. / 3.;
                            mn *= 4. / 3.;
                        }
                        auto flux = [&](int stride, double lower, double upper) {
                            return std::fma(
                                upper, q[i + stride] - q[i], -lower * (q[i] - q[i - stride]));
                        };
                        lap = flux(1, ml * x.minus[i], mr * x.plus[i]) +
                            flux(qy, mb * y.minus[j - 1], mt * y.plus[j - 1]) +
                            flux(qz, ms * z.minus[k - 1], mn * z.plus[k - 1]);
                        double expl = cross * normal_inv * viscosity - adv;
                        if constexpr (field != 1)
                            expl += gravity * (mass - 1.);
                        if constexpr (field == 1)
                            expl += rrn * mass * vyc;
                        if constexpr (field == 2)
                            expl -= rrn * mass * vx;
                        current[p] = expl;
                        delta[p] = (ga * expl + si * previous[p] +
                                       ab * (viscosity * lap - pressure[i] * normal_inv)) *
                            inverse_mass;
                    }
                }
            }
    }
} // namespace
