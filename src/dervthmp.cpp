// C++17 translation of lmn3d/src/dervthmp.F90.
#include "lmn3d.hpp"
void dervthmp(double& dpdt) {
    int i{};
    int j{};
    int k{};
    double dpdt_x0{};
    double dpdt_x1{};
    double dpdt_y0{};
    double dpdt_y1{};
    double dpdt_z0{};
    double dpdt_z1{};
    double dpdt_x0_tot{};
    double dpdt_x1_tot{};
    double dpdt_y0_tot{};
    double dpdt_y1_tot{};
    double dpdt_z0_tot{};
    double dpdt_z1_tot{};
    double tb{};
    double kb{};
    double cf{};
    double ab{};
    double a1{};
    double a2{};
    double t1{};
    double t2{};
    // dervthmp.F90:21
    ab = ((-8.e0) / 3.e0);
    // dervthmp.F90:22
    a1 = 3.e0;
    // dervthmp.F90:23
    a2 = ((-1.e0) / 3.e0);
    // dervthmp.F90:25
    dpdt_x0 = 0.e0;
    // dervthmp.F90:26
    dpdt_x1 = 0.e0;
    // dervthmp.F90:28
    dpdt_y0 = 0.e0;
    // dervthmp.F90:29
    dpdt_y1 = 0.e0;
    // dervthmp.F90:31
    dpdt_z0 = 0.e0;
    // dervthmp.F90:32
    dpdt_z1 = 0.e0;
    // dervthmp.F90:34
    if ((my_back == MPI_PROC_NULL)) {
        // dervthmp.F90:35
        if ((ibc(1, 1) == 1)) {
            // dervthmp.F90:36
            dpdt_x0 = 0.e0;
            // dervthmp.F90:37
            tb = xbc(1, 1);
            // dervthmp.F90:39
            for (k = 1; k <= nzl; k += 1) {
                // dervthmp.F90:40
                for (j = 1; j <= nyl; j += 1) {
                    // dervthmp.F90:41
                    t1 = tp(1, j, k);
                    // dervthmp.F90:42
                    t2 = tp(2, j, k);
                    // dervthmp.F90:43
                    kb = ((std::pow(tb, 1.5e0) * ((1.e0 + skc))) / ((tb + skc)));
                    // dervthmp.F90:45
                    dpdt_x0 = (dpdt_x0 + (((kb * ((((ab * tb) + (a1 * t1)) + (a2 * t2)))) * hzel((2 * k))) * hetl((2 * j))));
                    // dervthmp.F90:46
                }
                // dervthmp.F90:47
            }
            // dervthmp.F90:49
            dpdt_x0 = ((dpdt_x0 / hxil(1)) * ((-1.e0)));
            // dervthmp.F90:50
        }
        // dervthmp.F90:51
    }
    // dervthmp.F90:53
    if ((my_front == MPI_PROC_NULL)) {
        // dervthmp.F90:54
        if ((ibc(2, 1) == 1)) {
            // dervthmp.F90:55
            dpdt_x1 = 0.e0;
            // dervthmp.F90:56
            tb = xbc(2, 1);
            // dervthmp.F90:58
            for (k = 1; k <= nzl; k += 1) {
                // dervthmp.F90:59
                for (j = 1; j <= nyl; j += 1) {
                    // dervthmp.F90:60
                    t1 = tp(nxl, j, k);
                    // dervthmp.F90:61
                    t2 = tp((nxl - 1), j, k);
                    // dervthmp.F90:62
                    kb = ((std::pow(tb, 1.5e0) * ((1.e0 + skc))) / ((tb + skc)));
                    // dervthmp.F90:64
                    dpdt_x1 = (dpdt_x1 - (((kb * ((((ab * tb) + (a1 * t1)) + (a2 * t2)))) * hzel((2 * k))) * hetl((2 * j))));
                    // dervthmp.F90:65
                }
                // dervthmp.F90:66
            }
            // dervthmp.F90:68
            dpdt_x1 = (dpdt_x1 / hxil(((2 * nxl) + 1)));
            // dervthmp.F90:69
        }
        // dervthmp.F90:70
    }
    // dervthmp.F90:72
    if ((my_west == MPI_PROC_NULL)) {
        // dervthmp.F90:73
        if ((ibc(3, 1) == 1)) {
            // dervthmp.F90:74
            dpdt_y0 = 0.e0;
            // dervthmp.F90:75
            tb = xbc(3, 1);
            // dervthmp.F90:77
            for (k = 1; k <= nzl; k += 1) {
                // dervthmp.F90:78
                for (i = 1; i <= nxl; i += 1) {
                    // dervthmp.F90:79
                    t1 = tp(i, 1, k);
                    // dervthmp.F90:80
                    t2 = tp(i, 2, k);
                    // dervthmp.F90:81
                    kb = ((std::pow(tb, 1.5e0) * ((1.e0 + skc))) / ((tb + skc)));
                    // dervthmp.F90:83
                    dpdt_y0 = (dpdt_y0 + (((kb * ((((ab * tb) + (a1 * t1)) + (a2 * t2)))) * hzel((2 * k))) * hxil((2 * i))));
                    // dervthmp.F90:84
                }
                // dervthmp.F90:85
            }
            // dervthmp.F90:87
            dpdt_y0 = ((dpdt_y0 / hetl(1)) * ((-1.e0)));
            // dervthmp.F90:88
        }
        // dervthmp.F90:89
    }
    // dervthmp.F90:91
    if ((my_east == MPI_PROC_NULL)) {
        // dervthmp.F90:92
        if ((ibc(4, 1) == 1)) {
            // dervthmp.F90:93
            dpdt_y1 = 0.e0;
            // dervthmp.F90:94
            tb = xbc(4, 1);
            // dervthmp.F90:96
            for (k = 1; k <= nzl; k += 1) {
                // dervthmp.F90:97
                for (i = 1; i <= nxl; i += 1) {
                    // dervthmp.F90:98
                    t1 = tp(i, nyl, k);
                    // dervthmp.F90:99
                    t2 = tp(i, (nyl - 1), k);
                    // dervthmp.F90:100
                    kb = ((std::pow(tb, 1.5e0) * ((1.e0 + skc))) / ((tb + skc)));
                    // dervthmp.F90:102
                    dpdt_y1 = (dpdt_y1 - (((kb * ((((ab * tb) + (a1 * t1)) + (a2 * t2)))) * hzel((2 * k))) * hxil((2 * i))));
                    // dervthmp.F90:103
                }
                // dervthmp.F90:104
            }
            // dervthmp.F90:106
            dpdt_y1 = (dpdt_y1 / hetl(((2 * nyl) + 1)));
            // dervthmp.F90:107
        }
        // dervthmp.F90:108
    }
    // dervthmp.F90:110
    if ((my_south == MPI_PROC_NULL)) {
        // dervthmp.F90:111
        if ((ibc(5, 1) == 1)) {
            // dervthmp.F90:112
            dpdt_z0 = 0.e0;
            // dervthmp.F90:114
            for (j = 1; j <= nyl; j += 1) {
                // dervthmp.F90:115
                tb = (xbc(5, 1) + tbz0(j));
                // dervthmp.F90:116
                for (i = 1; i <= nxl; i += 1) {
                    // dervthmp.F90:117
                    t1 = tp(i, j, 1);
                    // dervthmp.F90:118
                    t2 = tp(i, j, 2);
                    // dervthmp.F90:120
                    kb = ((std::pow(tb, 1.5e0) * ((1.e0 + skc))) / ((tb + skc)));
                    // dervthmp.F90:122
                    dpdt_z0 = (dpdt_z0 + (((kb * ((((ab * tb) + (a1 * t1)) + (a2 * t2)))) * hetl((2 * j))) * hxil((2 * i))));
                    // dervthmp.F90:123
                }
                // dervthmp.F90:124
            }
            // dervthmp.F90:126
            dpdt_z0 = ((dpdt_z0 / hzel(1)) * ((-1.e0)));
            // dervthmp.F90:127
        }
        // dervthmp.F90:128
    }
    // dervthmp.F90:130
    if ((my_north == MPI_PROC_NULL)) {
        // dervthmp.F90:131
        if ((ibc(6, 1) == 1)) {
            // dervthmp.F90:132
            dpdt_z1 = 0.e0;
            // dervthmp.F90:134
            for (j = 1; j <= nyl; j += 1) {
                // dervthmp.F90:135
                tb = (xbc(6, 1) + tbz1(j));
                // dervthmp.F90:136
                for (i = 1; i <= nxl; i += 1) {
                    // dervthmp.F90:137
                    t1 = tp(i, j, nzl);
                    // dervthmp.F90:138
                    t2 = tp(i, j, (nzl - 1));
                    // dervthmp.F90:140
                    kb = ((std::pow(tb, 1.5e0) * ((1.e0 + skc))) / ((tb + skc)));
                    // dervthmp.F90:142
                    dpdt_z1 = (dpdt_z1 - (((kb * ((((ab * tb) + (a1 * t1)) + (a2 * t2)))) * hetl((2 * j))) * hxil((2 * i))));
                    // dervthmp.F90:143
                }
                // dervthmp.F90:144
            }
            // dervthmp.F90:146
            dpdt_z1 = (dpdt_z1 / hzel(((2 * nzl) + 1)));
            // dervthmp.F90:147
        }
        // dervthmp.F90:148
    }
    // dervthmp.F90:150
    ierr = MPI_Reduce(f_ptr(dpdt_x0), f_ptr(dpdt_x0_tot), 1, MPI_DOUBLE, MPI_SUM, 0, comm3d);
    // dervthmp.F90:151
    ierr = MPI_Reduce(f_ptr(dpdt_x1), f_ptr(dpdt_x1_tot), 1, MPI_DOUBLE, MPI_SUM, 0, comm3d);
    // dervthmp.F90:152
    ierr = MPI_Reduce(f_ptr(dpdt_y0), f_ptr(dpdt_y0_tot), 1, MPI_DOUBLE, MPI_SUM, 0, comm3d);
    // dervthmp.F90:153
    ierr = MPI_Reduce(f_ptr(dpdt_y1), f_ptr(dpdt_y1_tot), 1, MPI_DOUBLE, MPI_SUM, 0, comm3d);
    // dervthmp.F90:154
    ierr = MPI_Reduce(f_ptr(dpdt_z0), f_ptr(dpdt_z0_tot), 1, MPI_DOUBLE, MPI_SUM, 0, comm3d);
    // dervthmp.F90:155
    ierr = MPI_Reduce(f_ptr(dpdt_z1), f_ptr(dpdt_z1_tot), 1, MPI_DOUBLE, MPI_SUM, 0, comm3d);
    // dervthmp.F90:157
    if ((myid == 0)) {
        // dervthmp.F90:158
        cf = ((gamm / vl) / ((re * pr)));
        // dervthmp.F90:160
        dpdt = (((((((dpdt_x0_tot + dpdt_x1_tot) + dpdt_y0_tot) + dpdt_y1_tot) + dpdt_z0_tot) + dpdt_z1_tot)) * cf);
        // dervthmp.F90:163
    }
    // dervthmp.F90:165
    ierr = MPI_Bcast(f_ptr(dpdt), 1, MPI_DOUBLE, 0, comm3d);
    // dervthmp.F90:167
    return ;
}
