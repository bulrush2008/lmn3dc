// C++17 translation of lmn3d/src/nlrener.F90.
#include "lmn3d.hpp"
void nlrener(FArray<double, 3> nov) {
    nov.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
    int i{};
    int j{};
    int k{};
    double tfv{};
    double thx{};
    double the{};
    double thz{};
    double jac{};
    double dv{};
    FArray<double, 3> tf_x_e({{{1, (nxl + 1)}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> tf_y_e({{{1, nxl}, {1, (nyl + 1)}, {1, nzl}}});
    FArray<double, 3> tf_z_e({{{1, nxl}, {1, nyl}, {1, (nzl + 1)}}});
    // nlrener.F90:23
    for (k = 1; k <= nzl; k += 1) {
        // nlrener.F90:24
        for (j = 1; j <= nyl; j += 1) {
            // nlrener.F90:25
            for (i = 1; i <= (nxl + 1); i += 1) {
                // nlrener.F90:26
                tfv = (0.5e0 * ((tp((i - 1), j, k) + tp(i, j, k))));
                // nlrener.F90:27
                the = hetl((2 * j));
                // nlrener.F90:28
                thz = hzel((2 * k));
                // nlrener.F90:30
                tf_x_e(i, j, k) = ((tfv * the) * thz);
                // nlrener.F90:31
            }
            // nlrener.F90:32
        }
        // nlrener.F90:33
    }
    // nlrener.F90:35
    for (k = 1; k <= nzl; k += 1) {
        // nlrener.F90:36
        for (j = 1; j <= (nyl + 1); j += 1) {
            // nlrener.F90:37
            for (i = 1; i <= nxl; i += 1) {
                // nlrener.F90:38
                tfv = (0.5e0 * ((tp(i, (j - 1), k) + tp(i, j, k))));
                // nlrener.F90:39
                thz = hzel((2 * k));
                // nlrener.F90:40
                thx = hxil((2 * i));
                // nlrener.F90:42
                tf_y_e(i, j, k) = ((tfv * thz) * thx);
                // nlrener.F90:43
            }
            // nlrener.F90:44
        }
        // nlrener.F90:45
    }
    // nlrener.F90:47
    for (k = 1; k <= (nzl + 1); k += 1) {
        // nlrener.F90:48
        for (j = 1; j <= nyl; j += 1) {
            // nlrener.F90:49
            for (i = 1; i <= nxl; i += 1) {
                // nlrener.F90:50
                tfv = (0.5e0 * ((tp(i, j, (k - 1)) + tp(i, j, k))));
                // nlrener.F90:51
                thx = hxil((2 * i));
                // nlrener.F90:52
                the = hetl((2 * j));
                // nlrener.F90:54
                tf_z_e(i, j, k) = ((tfv * thx) * the);
                // nlrener.F90:55
            }
            // nlrener.F90:56
        }
        // nlrener.F90:57
    }
    // nlrener.F90:59
    for (k = 1; k <= nzl; k += 1) {
        // nlrener.F90:60
        for (j = 1; j <= nyl; j += 1) {
            // nlrener.F90:61
            for (i = 1; i <= nxl; i += 1) {
                // nlrener.F90:62
                nov(i, j, k) = 0.e0;
                // nlrener.F90:64
                dv = (tf_x_e((i + 1), j, k) - tf_x_e(i, j, k));
                // nlrener.F90:65
                tfv = (0.5e0 * ((ux(i, j, k) + ux((i + 1), j, k))));
                // nlrener.F90:66
                nov(i, j, k) = (nov(i, j, k) + (tfv * dv));
                // nlrener.F90:68
                dv = (tf_y_e(i, (j + 1), k) - tf_y_e(i, j, k));
                // nlrener.F90:69
                tfv = (0.5e0 * ((vy(i, j, k) + vy(i, (j + 1), k))));
                // nlrener.F90:70
                nov(i, j, k) = (nov(i, j, k) + (tfv * dv));
                // nlrener.F90:72
                dv = (tf_z_e(i, j, (k + 1)) - tf_z_e(i, j, k));
                // nlrener.F90:73
                tfv = (0.5e0 * ((wz(i, j, k) + wz(i, j, (k + 1)))));
                // nlrener.F90:74
                nov(i, j, k) = (nov(i, j, k) + (tfv * dv));
                // nlrener.F90:76
                jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel((2 * k)));
                // nlrener.F90:77
                nov(i, j, k) = (nov(i, j, k) / jac);
                // nlrener.F90:78
            }
            // nlrener.F90:79
        }
        // nlrener.F90:80
    }
    // nlrener.F90:82
    if ((inob == 1)) {
        // nlrener.F90:83
        f_assign(nov.section(Range(1, nxl), Range(1, nyl), Range(1, nzl)), [&](std::size_t _i) { return (nov.section(Range(1, nxl), Range(1, nyl), Range(1, nzl)).flat(_i) * ro.section(Range(1, nxl), Range(1, nyl), Range(1, nzl)).flat(_i)); });
        // nlrener.F90:84
    }
    // nlrener.F90:86
    return ;
}
