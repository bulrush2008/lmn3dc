#include "adi.hpp"
#include "grid_metrics.hpp"
#include "lmn3d.hpp"
#include "stage_faces.hpp"
#include "variable_sweep.hpp"

namespace {
    // Lay independent lines next to one another for SIMD. The first index is already
    // contiguous during y/z sweeps; only the x sweep needs a local transpose.
    template <int axis> class LineSweep {
        static constexpr int lane_axis = axis == 0 ? 1 : 0;
        static constexpr int slab_axis = axis == 2 ? 1 : 2;
        static constexpr int sizes[3] = {nxl, nyl, nzl};
        static constexpr int global_sizes[3] = {nx, ny, nz};
        static constexpr int width = sizes[lane_axis], length = sizes[axis],
                             slabs = sizes[slab_axis];
        static constexpr int line_stride = axis == 2 ? nxl * nyl : width;
        static constexpr int groups = slabs < 4 ? slabs : 4;
        using Row = std::array<double, width>;
        struct Coefficients {
            Row lower, diag, upper;
        };
        struct Family {
            double spacing;
            std::array<std::vector<Coefficients>, 3> factors;
        };
        std::vector<Family> families;
        std::array<int, slabs> family_id{};
        std::array<double, 3> cached_bdt{};
        std::array<bool, 3> factored{};
        std::vector<double> transposed;
        std::array<Row, slabs> forward_face{};
        std::array<Row, slabs> backward_face{};

        static const FArray<double, 1> &metric(int d, bool global) {
            if (global)
                return d == 0 ? hxi : d == 1 ? het : hze;
            return d == 0 ? hxil : d == 1 ? hetl : hzel;
        }

        void prepare(int variable) {
            std::map<double, int> index;
            for (int s = 0; s < slabs; ++s) {
                double h = metric(slab_axis, false)(2 * (s + 1) - (variable == slab_axis + 1));
                auto entry = index.emplace(h, int(families.size()));
                if (entry.second)
                    families.push_back({h, {}});
                family_id[s] = entry.first->second;
            }
            if constexpr (axis == 0)
                transposed.resize(nxl * nyl * nzl);
        }

        static void boundary(int l, int variable, int low_bc, int high_bc, double &lower,
            double &diag, double &upper) {
            bool normal = axis == variable - 1;
            if (l == 1 && low_bc == 1) {
                if (normal) {
                    diag = 1.;
                    upper = 0.;
                } else {
                    diag += lower * -2.;
                    upper += lower * (1. / 3.);
                }
                lower = 0.;
            } else if (l == 1 && variable == 0 && low_bc == 2) {
                diag += lower;
                lower = 0.;
            }
            if (l == 2 && normal && low_bc == 1)
                lower = 0.;
            if (l == global_sizes[axis] && high_bc == 1) {
                if (!normal) {
                    diag += upper * -2.;
                    lower += upper * (1. / 3.);
                }
                upper = 0.;
            } else if (l == global_sizes[axis] && variable == 0 && high_bc == 2) {
                diag += upper;
                upper = 0.;
            }
        }

        void factor(int stage, int variable, double bdt) {
            const int coord[] = {ipx, jpy, kpz};
            const int start = coord[axis] * length;
            const bool normal = axis == variable - 1;
            const int low_bc = ibc(2 * axis + 1, variable + 1);
            const int high_bc = ibc(2 * axis + 2, variable + 1);
            const auto &along = metric(axis, true);
            Row lane_width;
            for (int v = 0; v < width; ++v)
                lane_width[v] = metric(lane_axis, false)(2 * (v + 1) - (variable == lane_axis + 1));
            for (auto &family : families) {
                auto &factors = family.factors[stage];
                factors.resize(length);
                Row prev_diag{}, prev_upper{};
                for (int l = 1; l <= start + length; ++l) {
                    int c = 2 * l - normal;
                    for (int v = 0; v < width; ++v) {
                        double h[3];
                        h[axis] = along(c);
                        h[lane_axis] = lane_width[v];
                        h[slab_axis] = family.spacing;
                        double area = h[(axis + 1) % 3] * h[(axis + 2) % 3];
                        double left = area / along(c - 1);
                        double right = area / along(c + 1);
                        double scale = bdt / ((h[0] * h[1]) * h[2]);
                        double lower = -scale * left, upper = -scale * right;
                        double diag = 1. + scale * (left + right);
                        boundary(l, variable, low_bc, high_bc, lower, diag, upper);
                        double multiplier = 0.;
                        if (l > 1) {
                            multiplier = lower / prev_diag[v];
                            diag -= multiplier * prev_upper[v];
                        }
                        if (l > start) {
                            auto &row = factors[l - start - 1];
                            row.lower[v] = multiplier;
                            row.diag[v] = diag;
                            row.upper[v] = upper;
                        }
                        prev_diag[v] = diag;
                        prev_upper[v] = upper;
                    }
                }
            }
            cached_bdt[stage] = bdt;
            factored[stage] = true;
        }

        static double *slab(double *data, int s) {
            return data + s * (axis == 2 ? width : length * width);
        }

        public:
        void solve(int variable, int stage, double bdt, double *delta) {
            if (families.empty())
                prepare(variable);
            if (!factored[stage] || bdt != cached_bdt[stage])
                factor(stage, variable, bdt);
            const int low[] = {my_back, my_west, my_south};
            const int high[] = {my_front, my_east, my_north};
            const bool first = low[axis] == MPI_PROC_NULL, last = high[axis] == MPI_PROC_NULL;
            bool fixed = first && axis == variable - 1 && ibc(2 * axis + 1, variable + 1) == 1;
            double *data = delta;
            if constexpr (axis == 0) {
                data = transposed.data();
                for (int k = 0; k < nzl; ++k)
                    for (int i = 0; i < nxl; ++i)
                        for (int j = 0; j < nyl; ++j)
                            data[(k * nxl + i) * nyl + j] = delta[(k * nyl + j) * nxl + i];
            }

            MPI_Request incoming[2][groups], outgoing[2 * groups];
            int sent = 0;
            for (int g = 0; g < groups; ++g) {
                int begin = g * slabs / groups, count = ((g + 1) * slabs / groups - begin) * width;
                if (!first)
                    MPI_Irecv(forward_face[begin].data(), count, MPI_DOUBLE, low[axis], 0, comm3d,
                        &incoming[0][g]);
                if (!last)
                    MPI_Irecv(backward_face[begin].data(), count, MPI_DOUBLE, high[axis], 1, comm3d,
                        &incoming[1][g]);
            }
            // Pipeline groups of independent transverse planes through the process chain.
            for (int g = 0; g < groups; ++g) {
                int begin = g * slabs / groups, end = (g + 1) * slabs / groups;
                if (!first)
                    MPI_Wait(&incoming[0][g], MPI_STATUS_IGNORE);
                for (int s = begin; s < end; ++s) {
                    double *line = slab(data, s);
                    const auto *f = families[family_id[s]].factors[stage].data();
                    if (!first) {
                        for (int v = 0; v < width; ++v) {
                            line[v] -= f[0].lower[v] * forward_face[s][v];
                        }
                    } else if (fixed) {
                        std::fill_n(line, width, 0.);
                    }
                    for (int l = 1; l < length; ++l) {
                        double *row = line + l * line_stride;
                        for (int v = 0; v < width; ++v) {
                            row[v] -= f[l].lower[v] * row[v - line_stride];
                        }
                    }
                    if (!last) {
                        std::copy_n(
                            line + (length - 1) * line_stride, width, forward_face[s].data());
                    }
                }
                if (!last)
                    MPI_Isend(forward_face[begin].data(), (end - begin) * width, MPI_DOUBLE,
                        high[axis], 0, comm3d, &outgoing[sent++]);
            }
            for (int g = 0; g < groups; ++g) {
                int begin = g * slabs / groups, end = (g + 1) * slabs / groups;
                if (!last)
                    MPI_Wait(&incoming[1][g], MPI_STATUS_IGNORE);
                for (int s = begin; s < end; ++s) {
                    double *line = slab(data, s);
                    const auto *f = families[family_id[s]].factors[stage].data();
                    double *row = line + (length - 1) * line_stride;
                    for (int v = 0; v < width; ++v) {
                        if (!last)
                            row[v] -= f[length - 1].upper[v] * backward_face[s][v];
                        row[v] /= f[length - 1].diag[v];
                    }
                    for (int l = length - 2; l >= 0; --l) {
                        row = line + l * line_stride;
                        for (int v = 0; v < width; ++v)
                            row[v] = (row[v] - f[l].upper[v] * row[v + line_stride]) / f[l].diag[v];
                    }
                    if (!first)
                        std::copy_n(line, width, backward_face[s].data());
                }
                if (!first)
                    MPI_Isend(backward_face[begin].data(), (end - begin) * width, MPI_DOUBLE,
                        low[axis], 1, comm3d, &outgoing[sent++]);
            }
            MPI_Waitall(sent, outgoing, MPI_STATUSES_IGNORE);
            if constexpr (axis == 0) {
                for (int k = 0; k < nzl; ++k)
                    for (int j = 0; j < nyl; ++j)
                        for (int i = 0; i < nxl; ++i)
                            delta[(k * nyl + j) * nxl + i] = data[(k * nxl + i) * nyl + j];
            }
        }
    };
    template <int field>
    void assemble(int stage, const FArray<double, 3> &state, double *__restrict__ current,
        const double *__restrict__ previous, double *__restrict__ delta) {
        const auto &metrics = grid_geometry::grid_metrics<field>();
        const double ab = ht * (alph_rk(stage) + beta_rk(stage));
        const double gamma = ht * gamm_rk(stage), sigma = ht * sigm_rk(stage);
        const double angle = (tangl / 180.) * std::acos(-1.);
        const double gravity = field == 2 ? std::sin(angle) : std::cos(angle);
        // Ghost extents differ by one in the normal direction of each velocity.
        constexpr int uy = nxl + 5, uz = uy * (nyl + 4), vy_stride = nxl + 4,
                      vz = vy_stride * (nyl + 5);
        constexpr int wy = nxl + 4, wz_stride = wy * (nyl + 4), ty = nxl + 4, tz = ty * (nyl + 4);
        constexpr int row = field == 1 ? uy : ty, plane = field == 1 ? uz : field == 2 ? vz : tz;
        for (int k = 1; k <= nzl; ++k) {
            for (int j = 1; j <= nyl; ++j) {
                const auto &m = metrics.row(j, k);
                const double *u = &ux(1, j, k), *v = &vy(1, j, k), *w = &wz(1, j, k),
                             *t = &tp(1, j, k);
                const double *q = &state(1, j, k);
                const double *p = field == 1 ? &px(1, j, k)
                    : field == 2             ? &py(1, j, k)
                                             : &pz(1, j, k);
                const int base = ((k - 1) * nyl + j - 1) * nxl;
#pragma omp simd
                for (int i = 0; i < nxl; ++i) {
                    double hx = m.dx[i], hy = m.dy, hz = m.dz;
                    double xm = 0.5 * (q[i - 1] + q[i]), xp = 0.5 * (q[i] + q[i + 1]);
                    double ym = 0.5 * (q[i - row] + q[i]), yp = 0.5 * (q[i] + q[i + row]);
                    double zm = 0.5 * (q[i - plane] + q[i]), zp = 0.5 * (q[i] + q[i + plane]);
                    double dx = m.east[i] * (q[i + 1] - q[i]) - m.west[i] * (q[i] - q[i - 1]);
                    double dy = m.north[i] * (q[i + row] - q[i]) - m.south[i] * (q[i] - q[i - row]);
                    double dz =
                        m.top[i] * (q[i + plane] - q[i]) - m.bottom[i] * (q[i] - q[i - plane]);
                    double expl, diffusion;
                    if constexpr (field == 0) {
                        double cx = 0.5 * (u[i] + u[i + 1]) * ((xp * hy) * hz - (xm * hy) * hz);
                        double cy =
                            0.5 * (v[i] + v[i + vy_stride]) * ((yp * hz) * hx - (ym * hz) * hx);
                        double cz =
                            0.5 * (w[i] + w[i + wz_stride]) * ((zp * hx) * hy - (zm * hx) * hy);
                        expl = (((0. + cx) + cy) + cz) / m.volume[i];
                        diffusion = ((((0. + dx) + dy) + dz) / m.volume[i]) / (re * pr);
                        delta[base + i] = ab * diffusion + gamma * (-expl + 0.) +
                            sigma * (-previous[base + i] + 0.);
                    } else {
                        double vu, vv, vw;
                        if constexpr (field == 1) {
                            vu = q[i];
                            vv = 0.25 * (v[i + vy_stride] + v[i - 1 + vy_stride] + v[i] + v[i - 1]);
                            vw = 0.25 * (w[i + wz_stride] + w[i - 1 + wz_stride] + w[i] + w[i - 1]);
                        } else if constexpr (field == 2) {
                            vv = q[i];
                            vw = 0.25 *
                                (w[i + wz_stride] + w[i - wy + wz_stride] + w[i] + w[i - wy]);
                            vu = 0.25 * (u[i + 1] + u[i] + u[i + 1 - uy] + u[i - uy]);
                        } else {
                            vw = q[i];
                            vu = 0.25 * (u[i + 1] + u[i] + u[i + 1 - uz] + u[i - uz]);
                            vv = 0.25 *
                                (v[i + vy_stride] + v[i] + v[i + vy_stride - vz] + v[i - vz]);
                        }
                        double cx = (((xp - xm) * vu) * hy) * hz;
                        double cy = (((yp - ym) * vv) * hz) * hx;
                        double cz = (((zp - zm) * vw) * hx) * hy;
                        if constexpr (field == 1) {
                            expl = -(((0. + cx) + cy) + cz) / m.volume[i] + rrn * vv;
                            diffusion = ((((0. + dx) + dy) + dz) / m.volume[i]) / re - p[i] / hx;
                        } else if constexpr (field == 2) {
                            double buoyancy = (gravity * (0.5 * (t[i - ty] + t[i]) - 1.)) / fr;
                            expl = (-(((0. + cy) + cz) + cx) / m.volume[i] + buoyancy) - rrn * vu;
                            diffusion = ((((0. + dy) + dz) + dx) / m.volume[i]) / re - p[i] / hy;
                        } else {
                            double buoyancy = (gravity * (0.5 * (t[i - tz] + t[i]) - 1.)) / fr;
                            expl = -(((0. + cz) + cx) + cy) / m.volume[i] + buoyancy;
                            diffusion = ((((0. + dz) + dx) + dy) / m.volume[i]) / re - p[i] / hz;
                        }
                        delta[base + i] =
                            gamma * expl + sigma * previous[base + i] + ab * diffusion;
                    }
                    current[base + i] = expl;
                }
            }
        }
    }
    // A face is shared by adjoining control volumes. Keep two z planes and two y
    // rows of face fluxes so their material evaluations can be used on both sides.
    struct FaceFlux {
        std::array<double, nxl + 1> diffusion, shear, conductance;
    };

    constexpr int scalar_stride[] = {1, nxl + 4, (nxl + 4) * (nyl + 4)};
    constexpr int velocity_stride[3][3] = {{1, nxl + 5, (nxl + 5) * (nyl + 4)},
        {1, nxl + 4, (nxl + 4) * (nyl + 5)}, {1, nxl + 4, (nxl + 4) * (nyl + 4)}};

    template <int field, int axis> class FaceGeometry {
        static constexpr int rows_y = nyl + (axis == 1), rows_z = nzl + (axis == 2);
        using Row = std::array<double, nxl + 1>;
        std::vector<Row> face_area;
        std::array<int, rows_y * rows_z> lookup{};

        public:
        Row dx, x_gap;
        FaceGeometry() {
            for (int i = 0; i <= nxl; ++i) {
                int cx = 2 * (i + 1) - (field == 1);
                dx[i] = hxil(cx);
                x_gap[i] = hxil(cx - 1);
            }
            {
                std::map<std::array<double, 3>, int> known;
                for (int k = 1; k <= rows_z; ++k)
                    for (int j = 1; j <= rows_y; ++j) {
                        int cy = 2 * j - (field == 2), cz = 2 * k - (field == 3);
                        double hy = hetl(cy), hz = hzel(cz);
                        double gap = axis == 1 ? hetl(cy - 1) : axis == 2 ? hzel(cz - 1) : 1.;
                        std::array<double, 3> key{axis == 1 ? 0. : hy, axis == 2 ? 0. : hz, gap};
                        auto entry = known.emplace(key, int(face_area.size()));
                        lookup[(k - 1) * rows_y + j - 1] = entry.first->second;
                        if (!entry.second)
                            continue;
                        auto &g = face_area.emplace_back();
                        for (int i = 0; i <= nxl; ++i) {
                            if constexpr (axis == 0)
                                g[i] = (hy * hz) / x_gap[i];
                            if constexpr (axis == 1)
                                g[i] = (hz * dx[i]) / gap;
                            if constexpr (axis == 2)
                                g[i] = (dx[i] * hy) / gap;
                        }
                    }
            }
        }
        const double *area(int j, int k) const {
            return face_area[lookup[(k - 1) * rows_y + j - 1]].data();
        }
    };

    template <int field, int axis>
    void face_flux(
        const FArray<double, 3> &state, int j, int k, FaceFlux &flux, const StageFaces *faces) {
        static const FaceGeometry<field, axis> geometry;
        const double *area = geometry.area(j, k);
        constexpr bool normal = field == axis + 1;
        constexpr int step = scalar_stride[axis];
        constexpr int dq = field == 0 ? step : velocity_stride[field - 1][axis];
        constexpr int n = axis == 0 ? nxl + 1 : nxl;
        const double *edge = nullptr;
        if constexpr (field != 0 && !normal)
            edge = faces->edge_viscosity[field - 1 + axis - 1].data() + StageFaces::row(j, k);
        const double *q = &state(1, j, k), *material = field == 0 ? &kc(1, j, k) : &mu(1, j, k);
        const double *u = &ux(1, j, k), *v = &vy(1, j, k), *w = &wz(1, j, k);
        const int cy = 2 * j - (field == 2), cz = 2 * k - (field == 3);
        const double hy = hetl(cy), hz = hzel(cz);
#pragma omp simd
        for (int i = 0; i < n; ++i) {
            double hx = geometry.dx[i];
            double m;
            if constexpr (field == 0)
                m = 0.5 * (material[i - step] + material[i]);
            else if constexpr (normal)
                m = material[i - step];
            else
                m = edge[i];
            double conductance = m * area[i];
            flux.diffusion[i] = conductance * (q[i] - q[i - dq]);
            flux.conductance[i] = conductance;
            if constexpr (field != 0) {
                if constexpr (normal) {
                    if constexpr (axis == 0)
                        flux.shear[i] = (m * hz) * (v[i - 1 + velocity_stride[1][1]] - v[i - 1]) +
                            (m * hy) * (w[i - 1 + velocity_stride[2][2]] - w[i - 1]);
                    if constexpr (axis == 1)
                        flux.shear[i] = (m * hz) *
                                (u[i - velocity_stride[0][1] + 1] - u[i - velocity_stride[0][1]]) +
                            (m * hx) *
                                (w[i - velocity_stride[2][1] + velocity_stride[2][2]] -
                                    w[i - velocity_stride[2][1]]);
                    if constexpr (axis == 2)
                        flux.shear[i] = (m * hy) *
                                (u[i - velocity_stride[0][2] + 1] - u[i - velocity_stride[0][2]]) +
                            (m * hx) *
                                (v[i - velocity_stride[1][2] + velocity_stride[1][1]] -
                                    v[i - velocity_stride[1][2]]);
                } else {
                    constexpr int across = velocity_stride[axis][field - 1];
                    const double *other = axis == 0 ? u : axis == 1 ? v : w;
                    constexpr int third = 3 - axis - (field - 1);
                    double h = third == 0 ? hx : third == 1 ? hy : hz;
                    flux.shear[i] = (m * h) * (other[i] - other[i - across]);
                }
            }
        }
    }

    template <int field>
    void assemble_variable(int stage, const FArray<double, 3> &state, double *__restrict__ current,
        const double *__restrict__ previous, double *__restrict__ delta, double dpdt, double dpdt0,
        double bdt, const StageFaces *faces, VariableSweep<0> &x, VariableSweep<1> &y,
        VariableSweep<2> &z) {
        x.prepare_variable();
        y.prepare_variable();
        z.prepare_variable();
        const auto &metrics = grid_geometry::grid_metrics<field>();
        static std::array<std::array<FaceFlux, nyl>, 2> zfaces;
        const double ab = ht * (alph_rk(stage) + beta_rk(stage)), gamma = ht * gamm_rk(stage),
                     sigma = ht * sigm_rk(stage);
        const double inv_re = 1. / re, inv_re_pr = 1. / (re * pr), inv_fr = 1. / fr;
        const double bgam = (gamm - 1.) / gamm;
        const double angle = (tangl / 180.) * std::acos(-1.);
        const double gravity = field == 2 ? std::sin(angle) : std::cos(angle);
        constexpr int uy = velocity_stride[0][1], uz = velocity_stride[0][2],
                      vy_stride = velocity_stride[1][1], vz = velocity_stride[1][2];
        constexpr int wy = velocity_stride[2][1], wz_stride = velocity_stride[2][2],
                      ty = scalar_stride[1], tz = scalar_stride[2];
        constexpr int row = field == 1 ? uy : ty, plane = field == 1 ? uz : field == 2 ? vz : tz;
        constexpr int shift = field == 0 ? 0 : scalar_stride[field - 1];
        std::array<FaceFlux, 2> yfaces;
        FaceFlux xface;
        double *cell_scale = adi_workspace().data(myid, 1);
        for (int j = 1; j <= nyl; ++j)
            face_flux<field, 2>(state, j, 1, zfaces[1][j - 1], faces);
        for (int k = 1; k <= nzl; ++k) {
            face_flux<field, 1>(state, 1, k, yfaces[1], faces);
            for (int j = 1; j <= nyl; ++j) {
                auto &ymface = yfaces[j & 1];
                auto &ypface = yfaces[(j + 1) & 1];
                auto &zmface = zfaces[k & 1][j - 1];
                auto &zpface = zfaces[(k + 1) & 1][j - 1];
                face_flux<field, 0>(state, j, k, xface, faces);
                face_flux<field, 1>(state, j + 1, k, ypface, faces);
                face_flux<field, 2>(state, j, k + 1, zpface, faces);
                const auto &m = metrics.row(j, k);
                const double *u = &ux(1, j, k), *v = &vy(1, j, k), *w = &wz(1, j, k),
                             *rho = &ro(1, j, k), *q = &state(1, j, k);
                const double *p = field == 1 ? &px(1, j, k)
                    : field == 2             ? &py(1, j, k)
                                             : &pz(1, j, k);
                const double *ri = nullptr;
                if constexpr (field != 0)
                    ri = faces->inverse_density[field - 1].data() + StageFaces::row(j, k);
                int base = ((k - 1) * nyl + j - 1) * nxl;
#pragma omp simd
                for (int i = 0; i < nxl; ++i) {
                    // Subtracting adjacent centered face values cancels the cell center.
                    // Divide by each local staggered spacing before adding the three fluxes.
                    double gx = (q[i + 1] - q[i - 1]) * (0.5 * m.inv_dx[i]);
                    double gy = (q[i + row] - q[i - row]) * (0.5 * m.inv_dy);
                    double gz = (q[i + plane] - q[i - plane]) * (0.5 * m.inv_dz);
                    double dx = xface.diffusion[i + 1] - xface.diffusion[i];
                    double dy = ypface.diffusion[i] - ymface.diffusion[i];
                    double dz = zpface.diffusion[i] - zmface.diffusion[i];
                    double expl, diff;
                    double density = field == 0 ? rho[i] : 0.5 * (rho[i - shift] + rho[i]);
                    double inv_density = field == 0 ? 1. / density : ri[i];
                    const double scale = bdt * inv_density * m.inv_volume[i];
                    cell_scale[base + i] = scale;
                    if constexpr (field == 0) {
                        double cx = (0.5 * (u[i] + u[i + 1])) * gx;
                        double cy = (0.5 * (v[i] + v[i + vy_stride])) * gy;
                        double cz = (0.5 * (w[i] + w[i + wz_stride])) * gz;
                        expl = (cx + cy + cz) * rho[i];
                        diff = ((dx + dy) + dz) * (m.inv_volume[i] * inv_re_pr);
                        delta[base + i] = (ab * diff + gamma * (-expl + bgam * dpdt) +
                                              sigma * (-previous[base + i] + bgam * dpdt0)) *
                            inv_density;
                    } else {
                        double vu, vv, vw;
                        if constexpr (field == 1) {
                            vu = q[i];
                            vv = 0.25 * (v[i + vy_stride] + v[i - 1 + vy_stride] + v[i] + v[i - 1]);
                            vw = 0.25 * (w[i + wz_stride] + w[i - 1 + wz_stride] + w[i] + w[i - 1]);
                        } else if constexpr (field == 2) {
                            vu = 0.25 * (u[i + 1] + u[i] + u[i + 1 - uy] + u[i - uy]);
                            vv = q[i];
                            vw = 0.25 *
                                (w[i + wz_stride] + w[i - wy + wz_stride] + w[i] + w[i - wy]);
                        } else {
                            vu = 0.25 * (u[i + 1] + u[i] + u[i + 1 - uz] + u[i - uz]);
                            vv = 0.25 *
                                (v[i + vy_stride] + v[i] + v[i + vy_stride - vz] + v[i - vz]);
                            vw = q[i];
                        }
                        double cx = vu * gx, cy = vv * gy, cz = vw * gz;
                        double sx = xface.shear[i + 1] - xface.shear[i];
                        double sy = ypface.shear[i] - ymface.shear[i];
                        double sz = zpface.shear[i] - zmface.shear[i];
                        double advection, cross, laplacian, forcing;
                        if constexpr (field == 1) {
                            advection = (((0. + cx) + cy) + cz) * density;
                            cross = (((0. + sx * (-2. / 3.)) + sy) + sz) * inv_re;
                            laplacian = ((0. + (4. / 3.) * dx) + dy) + dz;
                            forcing = p[i] * m.inv_dx[i];
                        } else if constexpr (field == 2) {
                            advection = (((0. + cy) + cz) + cx) * density;
                            cross = (((0. + sy * (-2. / 3.)) + sz) + sx) * inv_re;
                            laplacian = ((0. + (4. / 3.) * dy) + dz) + dx;
                            forcing = p[i] * m.inv_dy;
                        } else {
                            advection = (((0. + cz) + cx) + cy) * density;
                            cross = (((0. + sz * (-2. / 3.)) + sx) + sy) * inv_re;
                            laplacian = ((0. + (4. / 3.) * dz) + dx) + dy;
                            forcing = p[i] * m.inv_dz;
                        }
                        diff = (laplacian * m.inv_volume[i]) * inv_re - forcing;
                        expl = cross * m.inv_volume[i] - advection;
                        if constexpr (field != 1)
                            expl += (-(gravity * (density - 1.))) * inv_fr;
                        if constexpr (field == 1)
                            expl += (rrn * vv) * density;
                        if constexpr (field == 2)
                            expl += (-(rrn * vu)) * density;
                        delta[base + i] =
                            (gamma * expl + sigma * previous[base + i] + ab * diff) * inv_density;
                    }
                    current[base + i] = expl;
                }
                x.faces(j, k, xface.conductance.data(), xface.conductance.data() + 1);
                y.faces(j, k, ymface.conductance.data(), ypface.conductance.data());
                z.faces(j, k, zmface.conductance.data(), zpface.conductance.data());
                if constexpr (field <= 1 && npx == 1)
                    x.finish_x_rows(j, k, field, delta);
            }
        }
    }
    template <bool dynamic>
    void advance_field(AdiField field, int stage, FArray<double, 3> &state,
        FArray<double, 3> &current, const FArray<double, 3> &previous, double dpdt, double dpdt0,
        const StageFaces *faces) {
        double *delta;
        if constexpr (dynamic) {
            auto &workspace = adi_workspace();
            workspace.prepare();
            delta = workspace.data(myid, 0);
        } else {
            static std::vector<double> scratch(nxl * nyl * nzl);
            delta = scratch.data();
        }
        const int variable = static_cast<int>(field);
        double bdt = (ht * beta_rk(stage)) / (variable == 0 ? re * pr : re);
        if constexpr (dynamic) {
            auto &x = variable_sweep<0>();
            auto &y = variable_sweep<1>();
            auto &z = variable_sweep<2>();
            switch (field) {
            case AdiField::temperature:
                assemble_variable<0>(stage, state, current.data(), previous.data(), delta, dpdt,
                    dpdt0, bdt, faces, x, y, z);
                break;
            case AdiField::u:
                assemble_variable<1>(stage, state, current.data(), previous.data(), delta, dpdt,
                    dpdt0, bdt, faces, x, y, z);
                break;
            case AdiField::v:
                assemble_variable<2>(stage, state, current.data(), previous.data(), delta, dpdt,
                    dpdt0, bdt, faces, x, y, z);
                break;
            case AdiField::w:
                assemble_variable<3>(stage, state, current.data(), previous.data(), delta, dpdt,
                    dpdt0, bdt, faces, x, y, z);
                break;
            }
        } else {
            switch (field) {
            case AdiField::temperature:
                assemble<0>(stage, state, current.data(), previous.data(), delta);
                break;
            case AdiField::u:
                assemble<1>(stage, state, current.data(), previous.data(), delta);
                break;
            case AdiField::v:
                assemble<2>(stage, state, current.data(), previous.data(), delta);
                break;
            case AdiField::w:
                assemble<3>(stage, state, current.data(), previous.data(), delta);
                break;
            }
        }
        const int first = variable == 0 ? 0 : variable - 1;
        const int start_pass = dynamic && npx == 1 && variable <= 1 ? 1 : 0;
        for (int pass = start_pass; pass < 3; ++pass) {
            int axis = (first + pass) % 3;
            if constexpr (dynamic) {
                if (axis == 0)
                    variable_sweep<0>().solve(variable, delta);
                if (axis == 1)
                    variable_sweep<1>().solve(variable, delta);
                if (axis == 2)
                    variable_sweep<2>().solve(variable, delta);
            } else {
                static std::array<LineSweep<0>, 4> x;
                static std::array<LineSweep<1>, 4> y;
                static std::array<LineSweep<2>, 4> z;
                if (axis == 0)
                    x[variable].solve(variable, stage - 1, bdt, delta);
                if (axis == 1)
                    y[variable].solve(variable, stage - 1, bdt, delta);
                if (axis == 2)
                    z[variable].solve(variable, stage - 1, bdt, delta);
            }
        }
        for (int k = 1; k <= nzl; ++k)
            for (int j = 1; j <= nyl; ++j)
                for (int i = 1; i <= nxl; ++i)
                    state(i, j, k) += delta[(k - 1) * nxl * nyl + (j - 1) * nxl + i - 1];
    }
} // namespace

void advance_adi(AdiField field, int stage, FArray<double, 3> &state, FArray<double, 3> &current,
    const FArray<double, 3> &previous, double dpdt, double dpdt0, const StageFaces *faces) {
    static StageFaces standalone;
    if (inob == 1 && field != AdiField::temperature && !faces) {
        standalone.refresh();
        faces = &standalone;
    }
    if (inob == 1)
        advance_field<true>(field, stage, state, current, previous, dpdt, dpdt0, faces);
    else
        advance_field<false>(field, stage, state, current, previous, dpdt, dpdt0, faces);
}

void release_adi() {
    variable_sweep<0>().release();
    variable_sweep<1>().release();
    variable_sweep<2>().release();
    adi_workspace().release();
}
