// C++17 translation of lmn3d/src/divergt.F90.
#include "lmn3d.hpp"
void divergt(FArray<double, 3> div) {
    div.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
    int i{};
    int j{};
    int k{};
    double thx{};
    double the{};
    double thz{};
    double tkc{};
    double y0{};
    double y1{};
    double y2{};
    double k0{};
    double k1{};
    double dv{};
    double diffbar{};
    double diffbarl{};
    double cf{};
    double jac{};
    FArray<double, 3> diff({{{1, nxl}, {1, nyl}, {1, nzl}}});
    // divergt.F90:22
    for (k = 1; k <= nzl; k += 1) {
        // divergt.F90:23
        for (j = 1; j <= nyl; j += 1) {
            // divergt.F90:24
            for (i = 1; i <= nxl; i += 1) {
                // divergt.F90:25
                diff(i, j, k) = 0.e0;
                // divergt.F90:27
                y0 = tp((i - 1), j, k);
                // divergt.F90:28
                y1 = tp(i, j, k);
                // divergt.F90:29
                y2 = tp((i + 1), j, k);
                // divergt.F90:31
                the = hetl((2 * j));
                // divergt.F90:32
                thz = hzel((2 * k));
                // divergt.F90:34
                thx = hxil(((2 * i) - 1));
                // divergt.F90:35
                tkc = (0.5e0 * ((kc((i - 1), j, k) + kc(i, j, k))));
                // divergt.F90:36
                k0 = (((the * thz) / thx) * tkc);
                // divergt.F90:38
                thx = hxil(((2 * i) + 1));
                // divergt.F90:39
                tkc = (0.5e0 * ((kc(i, j, k) + kc((i + 1), j, k))));
                // divergt.F90:40
                k1 = (((the * thz) / thx) * tkc);
                // divergt.F90:42
                secderv(y0, y1, y2, k0, k1, 1.e0, dv);
                // divergt.F90:44
                diff(i, j, k) = (diff(i, j, k) + dv);
                // divergt.F90:46
                y0 = tp(i, (j - 1), k);
                // divergt.F90:47
                y1 = tp(i, j, k);
                // divergt.F90:48
                y2 = tp(i, (j + 1), k);
                // divergt.F90:50
                thz = hzel((2 * k));
                // divergt.F90:51
                thx = hxil((2 * i));
                // divergt.F90:53
                the = hetl(((2 * j) - 1));
                // divergt.F90:54
                tkc = (0.5e0 * ((kc(i, (j - 1), k) + kc(i, j, k))));
                // divergt.F90:55
                k0 = (((thz * thx) / the) * tkc);
                // divergt.F90:57
                the = hetl(((2 * j) + 1));
                // divergt.F90:58
                tkc = (0.5e0 * ((kc(i, j, k) + kc(i, (j + 1), k))));
                // divergt.F90:59
                k1 = (((thz * thx) / the) * tkc);
                // divergt.F90:61
                secderv(y0, y1, y2, k0, k1, 1.e0, dv);
                // divergt.F90:63
                diff(i, j, k) = (diff(i, j, k) + dv);
                // divergt.F90:65
                y0 = tp(i, j, (k - 1));
                // divergt.F90:66
                y1 = tp(i, j, k);
                // divergt.F90:67
                y2 = tp(i, j, (k + 1));
                // divergt.F90:69
                thx = hxil((2 * i));
                // divergt.F90:70
                the = hetl((2 * j));
                // divergt.F90:72
                thz = hzel(((2 * k) - 1));
                // divergt.F90:73
                tkc = (0.5e0 * ((kc(i, j, (k - 1)) + kc(i, j, k))));
                // divergt.F90:74
                k0 = (((thx * the) / thz) * tkc);
                // divergt.F90:76
                thz = hzel(((2 * k) + 1));
                // divergt.F90:77
                tkc = (0.5e0 * ((kc(i, j, k) + kc(i, j, (k + 1)))));
                // divergt.F90:78
                k1 = (((thx * the) / thz) * tkc);
                // divergt.F90:80
                secderv(y0, y1, y2, k0, k1, 1.e0, dv);
                // divergt.F90:82
                jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel((2 * k)));
                // divergt.F90:84
                diff(i, j, k) = (diff(i, j, k) + dv);
                // divergt.F90:85
                diff(i, j, k) = (diff(i, j, k) / jac);
                // divergt.F90:86
            }
            // divergt.F90:87
        }
        // divergt.F90:88
    }
    // divergt.F90:90
    diffbarl = 0.e0;
    // divergt.F90:92
    for (k = 1; k <= nzl; k += 1) {
        // divergt.F90:93
        for (j = 1; j <= nyl; j += 1) {
            // divergt.F90:94
            for (i = 1; i <= nxl; i += 1) {
                // divergt.F90:95
                jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel((2 * k)));
                // divergt.F90:97
                diffbarl = (diffbarl + (diff(i, j, k) * jac));
                // divergt.F90:98
            }
            // divergt.F90:99
        }
        // divergt.F90:100
    }
    // divergt.F90:102
    ierr = MPI_Allreduce(f_ptr(diffbarl), f_ptr(diffbar), 1, MPI_DOUBLE, MPI_SUM, comm3d);
    // divergt.F90:104
    diffbar = (diffbar / vl);
    // divergt.F90:105
    cf = (1.e0 / (((re * pr) * pt)));
    // divergt.F90:107
    for (k = 1; k <= nzl; k += 1) {
        // divergt.F90:108
        for (j = 1; j <= nyl; j += 1) {
            // divergt.F90:109
            for (i = 1; i <= nxl; i += 1) {
                // divergt.F90:110
                div(i, j, k) = (((diff(i, j, k) - diffbar)) * cf);
                // divergt.F90:111
            }
            // divergt.F90:112
        }
        // divergt.F90:113
    }
    // divergt.F90:115
    return ;
}
