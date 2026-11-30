// C++17 translation of lmn3d/src/divergv.F90.
#include "lmn3d.hpp"
void divergv(FArray<double, 3> divv) {
    divv.rebase({{{1, nxl}, {1, nyl}, {1, nzl}}});
    int i{};
    int j{};
    int k{};
    double thx{};
    double the{};
    double thz{};
    double jac{};
    double y0{};
    double y1{};
    double dv{};
    double tux{};
    double tvy{};
    double twz{};
    // divergv.F90:20
    for (k = 1; k <= nzl; k += 1) {
        // divergv.F90:21
        for (j = 1; j <= nyl; j += 1) {
            // divergv.F90:22
            for (i = 1; i <= nxl; i += 1) {
                // divergv.F90:23
                divv(i, j, k) = 0.e0;
                // divergv.F90:25
                tux = ux(i, j, k);
                // divergv.F90:26
                the = hetl((2 * j));
                // divergv.F90:27
                thz = hzel((2 * k));
                // divergv.F90:28
                y0 = ((tux * the) * thz);
                // divergv.F90:30
                tux = ux((i + 1), j, k);
                // divergv.F90:31
                the = hetl((2 * j));
                // divergv.F90:32
                thz = hzel((2 * k));
                // divergv.F90:33
                y1 = ((tux * the) * thz);
                // divergv.F90:35
                fstderv(y0, y1, 1.e0, dv);
                // divergv.F90:37
                divv(i, j, k) = (divv(i, j, k) + dv);
                // divergv.F90:39
                tvy = vy(i, j, k);
                // divergv.F90:40
                thz = hzel((2 * k));
                // divergv.F90:41
                thx = hxil((2 * i));
                // divergv.F90:42
                y0 = ((tvy * thz) * thx);
                // divergv.F90:44
                tvy = vy(i, (j + 1), k);
                // divergv.F90:45
                thz = hzel((2 * k));
                // divergv.F90:46
                thx = hxil((2 * i));
                // divergv.F90:47
                y1 = ((tvy * thz) * thx);
                // divergv.F90:49
                fstderv(y0, y1, 1.e0, dv);
                // divergv.F90:51
                divv(i, j, k) = (divv(i, j, k) + dv);
                // divergv.F90:53
                twz = wz(i, j, k);
                // divergv.F90:54
                thx = hxil((2 * i));
                // divergv.F90:55
                the = hetl((2 * j));
                // divergv.F90:56
                y0 = ((twz * thx) * the);
                // divergv.F90:58
                twz = wz(i, j, (k + 1));
                // divergv.F90:59
                thx = hxil((2 * i));
                // divergv.F90:60
                the = hetl((2 * j));
                // divergv.F90:61
                y1 = ((twz * thx) * the);
                // divergv.F90:63
                fstderv(y0, y1, 1.e0, dv);
                // divergv.F90:65
                divv(i, j, k) = (divv(i, j, k) + dv);
                // divergv.F90:67
                jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel((2 * k)));
                // divergv.F90:69
                divv(i, j, k) = (divv(i, j, k) / jac);
                // divergv.F90:70
            }
            // divergv.F90:71
        }
        // divergv.F90:72
    }
    // divergv.F90:74
    return ;
}
