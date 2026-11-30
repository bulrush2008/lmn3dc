// C++17 translation of lmn3d/src/jacob.F90.
#include "lmn3d.hpp"
void jacob() {
    int i{};
    int j{};
    int k{};
    int ii{};
    int jj{};
    int kk{};
    int ig{};
    int jg{};
    int kg{};
    int no_of_vars{};
    double ri{};
    double rj{};
    double rk{};
    // jacob.F90:17
    if ((myid == 0)) {
        // jacob.F90:18
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string("> jacob.F90"));
            f_write(uinf, std::string("(a11)"), _vals);
        }
        // jacob.F90:19
    }
    // jacob.F90:21
    if ((myid == 0)) {
        // jacob.F90:23
        if ((ipd(3) == 0)) {
            // jacob.F90:27
            for (k = 1; k <= nz; k += 1) {
                // jacob.F90:28
                kk = (2 * k);
                // jacob.F90:29
                hze(kk) = (z((k + 1)) - z(k));
                // jacob.F90:30
            }
            // jacob.F90:33
            for (k = 2; k <= nz; k += 1) {
                // jacob.F90:34
                kk = ((2 * k) - 1);
                // jacob.F90:35
                hze(kk) = (((hze((kk + 1)) + hze((kk - 1)))) * 0.5e0);
                // jacob.F90:36
            }
            // jacob.F90:38
            hze(1) = ((2.e0 * hze(2)) - hze(3));
            // jacob.F90:39
            f_assign(hze.section(Range((-3), 0)), [&](std::size_t _i) { return hze(1); });
            // jacob.F90:40
            hze(((2 * nz) + 1)) = ((2.e0 * hze((2 * nz))) - hze(((2 * nz) - 1)));
            // jacob.F90:41
            f_assign(hze.section(Range(((2 * nz) + 2), ((2 * nz) + 5))), [&](std::size_t _i) { return hze(((2 * nz) + 1)); });
            // jacob.F90:42
        } else {
            // jacob.F90:43
            f_assign(hze.section(Range(default_bound, default_bound)), [&](std::size_t _i) { return (lz / static_cast<double>(nz)); });
            // jacob.F90:44
        }
        // jacob.F90:46
        if ((ipd(2) == 0)) {
            // jacob.F90:50
            for (j = 1; j <= ny; j += 1) {
                // jacob.F90:51
                jj = (2 * j);
                // jacob.F90:52
                het(jj) = (y((j + 1)) - y(j));
                // jacob.F90:53
            }
            // jacob.F90:56
            for (j = 2; j <= ny; j += 1) {
                // jacob.F90:57
                jj = ((2 * j) - 1);
                // jacob.F90:58
                het(jj) = (((het((jj + 1)) + het((jj - 1)))) * 0.5e0);
                // jacob.F90:59
            }
            // jacob.F90:61
            het(1) = ((2.e0 * het(2)) - het(3));
            // jacob.F90:62
            f_assign(het.section(Range((-3), 0)), [&](std::size_t _i) { return het(1); });
            // jacob.F90:63
            het(((2 * ny) + 1)) = ((2.e0 * het((2 * ny))) - het(((2 * ny) - 1)));
            // jacob.F90:64
            f_assign(het.section(Range(((2 * ny) + 2), ((2 * ny) + 5))), [&](std::size_t _i) { return het(((2 * ny) + 1)); });
            // jacob.F90:65
        } else {
            // jacob.F90:66
            f_assign(het.section(Range(default_bound, default_bound)), [&](std::size_t _i) { return (ly / static_cast<double>(ny)); });
            // jacob.F90:67
        }
        // jacob.F90:69
        if ((ipd(1) == 0)) {
            // jacob.F90:73
            for (i = 1; i <= nx; i += 1) {
                // jacob.F90:74
                ii = (2 * i);
                // jacob.F90:75
                hxi(ii) = (x((i + 1)) - x(i));
                // jacob.F90:76
            }
            // jacob.F90:79
            for (i = 2; i <= nx; i += 1) {
                // jacob.F90:80
                ii = ((2 * i) - 1);
                // jacob.F90:81
                hxi(ii) = (((hxi((ii + 1)) + hxi((ii - 1)))) * 0.5e0);
                // jacob.F90:82
            }
            // jacob.F90:84
            hxi(1) = ((2.e0 * hxi(2)) - hxi(3));
            // jacob.F90:85
            f_assign(hxi.section(Range((-3), 0)), [&](std::size_t _i) { return hxi(1); });
            // jacob.F90:86
            hxi(((2 * nx) + 1)) = ((2.e0 * hxi((2 * nx))) - hxi(((2 * nx) - 1)));
            // jacob.F90:87
            f_assign(hxi.section(Range(((2 * nx) + 2), ((2 * nx) + 5))), [&](std::size_t _i) { return hxi(((2 * nx) + 1)); });
            // jacob.F90:88
        } else {
            // jacob.F90:89
            f_assign(hxi.section(Range(default_bound, default_bound)), [&](std::size_t _i) { return (lx / static_cast<double>(nx)); });
            // jacob.F90:90
        }
        // jacob.F90:91
    }
    // jacob.F90:93
    no_of_vars = ((2 * nz) + 9);
    // jacob.F90:94
    ierr = MPI_Bcast(f_ptr(hze), no_of_vars, MPI_DOUBLE, 0, comm3d);
    // jacob.F90:96
    no_of_vars = ((2 * ny) + 9);
    // jacob.F90:97
    ierr = MPI_Bcast(f_ptr(het), no_of_vars, MPI_DOUBLE, 0, comm3d);
    // jacob.F90:99
    no_of_vars = ((2 * nx) + 9);
    // jacob.F90:100
    ierr = MPI_Bcast(f_ptr(hxi), no_of_vars, MPI_DOUBLE, 0, comm3d);
    // jacob.F90:102
    for (k = (-3); k <= ((2 * nzl) + 5); k += 1) {
        // jacob.F90:103
        kg = (k + (kpz * ((2 * nzl))));
        // jacob.F90:104
        hzel(k) = hze(kg);
        // jacob.F90:105
    }
    // jacob.F90:107
    for (j = (-3); j <= ((2 * nyl) + 5); j += 1) {
        // jacob.F90:108
        jg = (j + (jpy * ((2 * nyl))));
        // jacob.F90:109
        hetl(j) = het(jg);
        // jacob.F90:110
    }
    // jacob.F90:112
    for (i = (-3); i <= ((2 * nxl) + 5); i += 1) {
        // jacob.F90:113
        ig = (i + (ipx * ((2 * nxl))));
        // jacob.F90:114
        hxil(i) = hxi(ig);
        // jacob.F90:115
    }
    // jacob.F90:117
    return ;
}
