// C++17 translation of lmn3d/src/grid.F90.
#include "lmn3d.hpp"
void grid() {
    int i{};
    int j{};
    int k{};
    int ii{};
    int jj{};
    int kk{};
    int ip{};
    int jp{};
    int kp{};
    int ks{};
    int ke{};
    int js{};
    int je{};
    int is{};
    int ie{};
    int ugrd{};
    double delt{};
    double ri{};
    double rj{};
    double rk{};
    double x_phys{};
    std::string dsetname = std::string(80, ' ');
    std::string fgrd = std::string(80, ' ');
    // grid.F90:19
    if ((myid == 0)) {
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string("> grid.F90"));
            f_write(uinf, std::string("(a10)"), _vals);
        }
    }
    // grid.F90:21
    if ((myid == 0)) {
        // grid.F90:23
        if ((ipd(1) == 0)) {
            // grid.F90:25
            a_and_d(nx, nx_stret, lx, x_stret, ax_stret, dx_stret);
            // grid.F90:26
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  ax & dx in stret "));
                f_values(_vals, ax_stret);
                f_values(_vals, dx_stret);
                f_write(uinf, std::string("(a19,2f12.5)"), _vals);
            }
            // grid.F90:28
            for (i = 1; i <= (nx + 1); i += 1) {
                // grid.F90:29
                ri = static_cast<double>((i - 1));
                // grid.F90:30
                gridfunc(nx, nx_stret, lx, x_stret, ax_stret, dx_stret, ri, x(i));
                // grid.F90:31
            }
            // grid.F90:33
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  max dx and ratio "));
                f_values(_vals, (dx_stret * std::pow(ax_stret, static_cast<double>(nx_stret))));
                f_values(_vals, std::pow(ax_stret, static_cast<double>(nx_stret)));
                f_write(uinf, std::string("(a19,2f12.5)"), _vals);
            }
            // grid.F90:36
        } else {
            // grid.F90:37
            delt = (lx / static_cast<double>(nx));
            // grid.F90:39
            for (i = 1; i <= (nx + 1); i += 1) {
                // grid.F90:40
                x(i) = (delt * static_cast<double>((i - 1)));
                // grid.F90:41
            }
            // grid.F90:42
        }
        // grid.F90:44
        if ((ipd(2) == 0)) {
            // grid.F90:46
            a_and_d(ny, ny_stret, ly, y_stret, ay_stret, dy_stret);
            // grid.F90:47
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  ay & dy in stret "));
                f_values(_vals, ay_stret);
                f_values(_vals, dy_stret);
                f_write(uinf, std::string("(a19,2f12.5)"), _vals);
            }
            // grid.F90:49
            for (j = 1; j <= (ny + 1); j += 1) {
                // grid.F90:50
                rj = static_cast<double>((j - 1));
                // grid.F90:51
                gridfunc(ny, ny_stret, ly, y_stret, ay_stret, dy_stret, rj, y(j));
                // grid.F90:52
            }
            // grid.F90:54
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  max dy and ratio "));
                f_values(_vals, (dy_stret * std::pow(ay_stret, static_cast<double>(ny_stret))));
                f_values(_vals, std::pow(ay_stret, static_cast<double>(ny_stret)));
                f_write(uinf, std::string("(a19,2f12.5)"), _vals);
            }
            // grid.F90:57
        } else {
            // grid.F90:58
            delt = (ly / static_cast<double>(ny));
            // grid.F90:60
            for (j = 1; j <= (ny + 1); j += 1) {
                // grid.F90:61
                y(j) = (delt * static_cast<double>((j - 1)));
                // grid.F90:62
            }
            // grid.F90:63
        }
        // grid.F90:65
        if ((ipd(3) == 0)) {
            // grid.F90:67
            a_and_d(nz, nz_stret, lz, z_stret, az_stret, dz_stret);
            // grid.F90:68
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  az & dz in stret "));
                f_values(_vals, az_stret);
                f_values(_vals, dz_stret);
                f_write(uinf, std::string("(a19,2f12.5)"), _vals);
            }
            // grid.F90:70
            for (k = 1; k <= (nz + 1); k += 1) {
                // grid.F90:71
                rk = static_cast<double>((k - 1));
                // grid.F90:72
                gridfunc(nz, nz_stret, lz, z_stret, az_stret, dz_stret, rk, z(k));
                // grid.F90:73
            }
            // grid.F90:75
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  max dz and ratio "));
                f_values(_vals, (dz_stret * std::pow(az_stret, static_cast<double>(nz_stret))));
                f_values(_vals, std::pow(az_stret, static_cast<double>(nz_stret)));
                f_write(uinf, std::string("(a19,2f12.5)"), _vals);
            }
            // grid.F90:78
        } else {
            // grid.F90:79
            delt = (lz / static_cast<double>(nz));
            // grid.F90:81
            for (k = 1; k <= (nz + 1); k += 1) {
                // grid.F90:82
                z(k) = (delt * static_cast<double>((k - 1)));
                // grid.F90:83
            }
            // grid.F90:84
        }
        // grid.F90:85
    }
    // grid.F90:88
    ierr = MPI_Bcast(f_ptr(ax_stret), 1, MPI_DOUBLE, 0, comm3d);
    // grid.F90:89
    ierr = MPI_Bcast(f_ptr(ay_stret), 1, MPI_DOUBLE, 0, comm3d);
    // grid.F90:90
    ierr = MPI_Bcast(f_ptr(az_stret), 1, MPI_DOUBLE, 0, comm3d);
    // grid.F90:91
    ierr = MPI_Bcast(f_ptr(dx_stret), 1, MPI_DOUBLE, 0, comm3d);
    // grid.F90:92
    ierr = MPI_Bcast(f_ptr(dy_stret), 1, MPI_DOUBLE, 0, comm3d);
    // grid.F90:93
    ierr = MPI_Bcast(f_ptr(dz_stret), 1, MPI_DOUBLE, 0, comm3d);
    // grid.F90:95
    ierr = MPI_Bcast(f_ptr(x), (nx + 1), MPI_DOUBLE, 0, comm3d);
    // grid.F90:96
    ierr = MPI_Bcast(f_ptr(y), (ny + 1), MPI_DOUBLE, 0, comm3d);
    // grid.F90:97
    ierr = MPI_Bcast(f_ptr(z), (nz + 1), MPI_DOUBLE, 0, comm3d);
    // grid.F90:99
    for (i = 1; i <= (nxl + 1); i += 1) {
        // grid.F90:100
        ii = (i + (ipx * nxl));
        // grid.F90:101
        xl(i) = x(ii);
        // grid.F90:102
    }
    // grid.F90:104
    for (j = 1; j <= (nyl + 1); j += 1) {
        // grid.F90:105
        jj = (j + (jpy * nyl));
        // grid.F90:106
        yl(j) = y(jj);
        // grid.F90:107
    }
    // grid.F90:109
    for (k = 1; k <= (nzl + 1); k += 1) {
        // grid.F90:110
        kk = (k + (kpz * nzl));
        // grid.F90:111
        zl(k) = z(kk);
        // grid.F90:112
    }
    // grid.F90:114
    if ((myid == 0)) {
        // grid.F90:116
        if ((igrid == 0)) {
            // grid.F90:118
            ugrd = 0101;
            // grid.F90:119
            f_string_assign(fgrd, std::string("./flow/fl.xyz"), 80);
            // grid.F90:120
            f_open(ugrd, fgrd, std::string("replace"), std::string("unformatted"), std::string("asis"));
            // grid.F90:122
            {
                BinaryRecord _record(ugrd, true);
                _record.write(((nx / 2) + 1));
                _record.write(((ny / 2) + 1));
                _record.write(((nz / 2) + 1));
            }
            // grid.F90:123
            is = 1;
            // grid.F90:123
            ie = (nx + 1);
            // grid.F90:124
            js = 1;
            // grid.F90:124
            je = (ny + 1);
            // grid.F90:125
            ks = 1;
            // grid.F90:125
            ke = (nz + 1);
            // grid.F90:127
            {
                BinaryRecord _record(ugrd, true);
                for (k = ks; k <= ke; k += 2) {
                    for (j = js; j <= je; j += 2) {
                        for (i = is; i <= ie; i += 2) {
                            _record.write(x(i));
                        }
                    }
                }
                for (k = ks; k <= ke; k += 2) {
                    for (j = js; j <= je; j += 2) {
                        for (i = is; i <= ie; i += 2) {
                            _record.write(y(j));
                        }
                    }
                }
                for (k = ks; k <= ke; k += 2) {
                    for (j = js; j <= je; j += 2) {
                        for (i = is; i <= ie; i += 2) {
                            _record.write(z(k));
                        }
                    }
                }
            }
            // grid.F90:130
            f_close(ugrd);
            // grid.F90:132
            ugrd = 0102;
            // grid.F90:133
            f_string_assign(fgrd, std::string("./favg/afl.xyz"), 80);
            // grid.F90:134
            f_open(ugrd, fgrd, std::string("replace"), std::string("unformatted"), std::string("asis"));
            // grid.F90:136
            {
                BinaryRecord _record(ugrd, true);
                _record.write((nx / 2));
                _record.write((ny / 2));
                _record.write((nz / 2));
            }
            // grid.F90:137
            {
                BinaryRecord _record(ugrd, true);
                for (k = 1; k <= nz; k += 2) {
                    for (j = 1; j <= ny; j += 2) {
                        for (i = 1; i <= nx; i += 2) {
                            _record.write(x(i));
                        }
                    }
                }
                for (k = 1; k <= nz; k += 2) {
                    for (j = 1; j <= ny; j += 2) {
                        for (i = 1; i <= nx; i += 2) {
                            _record.write(y(j));
                        }
                    }
                }
                for (k = 1; k <= nz; k += 2) {
                    for (j = 1; j <= ny; j += 2) {
                        for (i = 1; i <= nx; i += 2) {
                            _record.write(z(k));
                        }
                    }
                }
            }
            // grid.F90:140
            f_close(ugrd);
            // grid.F90:143
        } else {
            // grid.F90:145
            ugrd = 0101;
            // grid.F90:146
            f_string_assign(fgrd, std::string("./flow/fl.xyz"), 80);
            // grid.F90:147
            f_open(ugrd, fgrd, std::string("replace"), std::string("unformatted"), std::string("asis"));
            // grid.F90:149
            {
                BinaryRecord _record(ugrd, true);
                _record.write((nx + 1));
                _record.write((ny + 1));
                _record.write((nz + 1));
            }
            // grid.F90:150
            is = 1;
            // grid.F90:150
            ie = (nx + 1);
            // grid.F90:151
            js = 1;
            // grid.F90:151
            je = (ny + 1);
            // grid.F90:152
            ks = 1;
            // grid.F90:152
            ke = (nz + 1);
            // grid.F90:154
            {
                BinaryRecord _record(ugrd, true);
                for (k = ks; k <= ke; k += 1) {
                    for (j = js; j <= je; j += 1) {
                        for (i = is; i <= ie; i += 1) {
                            _record.write(x(i));
                        }
                    }
                }
                for (k = ks; k <= ke; k += 1) {
                    for (j = js; j <= je; j += 1) {
                        for (i = is; i <= ie; i += 1) {
                            _record.write(y(j));
                        }
                    }
                }
                for (k = ks; k <= ke; k += 1) {
                    for (j = js; j <= je; j += 1) {
                        for (i = is; i <= ie; i += 1) {
                            _record.write(z(k));
                        }
                    }
                }
            }
            // grid.F90:157
            f_close(ugrd);
            // grid.F90:159
            ugrd = 0102;
            // grid.F90:160
            f_string_assign(fgrd, std::string("./favg/afl.xyz"), 80);
            // grid.F90:161
            f_open(ugrd, fgrd, std::string("replace"), std::string("unformatted"), std::string("asis"));
            // grid.F90:163
            {
                BinaryRecord _record(ugrd, true);
                _record.write(nx);
                _record.write(ny);
                _record.write(nz);
            }
            // grid.F90:164
            {
                BinaryRecord _record(ugrd, true);
                for (k = 1; k <= nz; k += 1) {
                    for (j = 1; j <= ny; j += 1) {
                        for (i = 1; i <= nx; i += 1) {
                            _record.write(x(i));
                        }
                    }
                }
                for (k = 1; k <= nz; k += 1) {
                    for (j = 1; j <= ny; j += 1) {
                        for (i = 1; i <= nx; i += 1) {
                            _record.write(y(j));
                        }
                    }
                }
                for (k = 1; k <= nz; k += 1) {
                    for (j = 1; j <= ny; j += 1) {
                        for (i = 1; i <= nx; i += 1) {
                            _record.write(z(k));
                        }
                    }
                }
            }
            // grid.F90:167
            f_close(ugrd);
            // grid.F90:168
        }
        // grid.F90:169
    }
    // grid.F90:171
    return ;
}
