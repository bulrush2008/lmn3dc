#pragma once
#include "lmn3d.hpp"

namespace grid_geometry {
    struct CellMetrics {
        std::array<double, nxl> dx, volume, inv_volume, inv_dx, west, east, south, north, bottom,
            top;
        double dy, dz, inv_dy, inv_dz;
    };

    // Equal transverse grid metrics can share the geometry of a full x row.
    template <int field> class DiffusionMetrics {
        std::vector<CellMetrics> rows;
        std::array<int, nyl * nzl> index{};

        public:
        DiffusionMetrics() {
            std::map<std::array<double, 6>, int> known;
            for (int k = 1; k <= nzl; ++k) {
                for (int j = 1; j <= nyl; ++j) {
                    int cy = 2 * j - (field == 2), cz = 2 * k - (field == 3);
                    std::array<double, 6> transverse{
                        hetl(cy - 1), hetl(cy), hetl(cy + 1), hzel(cz - 1), hzel(cz), hzel(cz + 1)};
                    auto entry = known.emplace(transverse, int(rows.size()));
                    index[(k - 1) * nyl + j - 1] = entry.first->second;
                    if (!entry.second)
                        continue;
                    auto &m = rows.emplace_back();
                    m.dy = hetl(cy);
                    m.dz = hzel(cz);
                    m.inv_dy = 1. / m.dy;
                    m.inv_dz = 1. / m.dz;
                    for (int i = 0; i < nxl; ++i) {
                        int cx = 2 * (i + 1) - (field == 1);
                        double x = hxil(cx);
                        m.dx[i] = x;
                        m.volume[i] = (x * m.dy) * m.dz;
                        m.inv_dx[i] = 1. / x;
                        m.inv_volume[i] = 1. / m.volume[i];
                        m.west[i] = (m.dy * m.dz) / hxil(cx - 1);
                        m.east[i] = (m.dy * m.dz) / hxil(cx + 1);
                        m.south[i] = (m.dz * x) / hetl(cy - 1);
                        m.north[i] = (m.dz * x) / hetl(cy + 1);
                        m.bottom[i] = (x * m.dy) / hzel(cz - 1);
                        m.top[i] = (x * m.dy) / hzel(cz + 1);
                    }
                }
            }
        }
        const CellMetrics &row(int j, int k) const {
            return rows[index[(k - 1) * nyl + j - 1]];
        }
    };

    template <int field> const DiffusionMetrics<field> &grid_metrics() {
        static const DiffusionMetrics<field> metrics;
        return metrics;
    }
} // namespace grid_geometry
