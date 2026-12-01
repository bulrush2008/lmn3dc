// C++17 translation of lmn3d/src/updwzb.F90.
#include "field_boundary.hpp"
void updwzb() {
    double c1{};
    double c2{};
    static FArray<double, 2> zrmsgm({{{1, nxl}, {1, nyl}}});
    static FArray<double, 2> zrmsgp({{{1, nxl}, {1, nyl}}});
    static FArray<double, 2> xrmsgm({{{1, nyl}, {1, nzl}}});
    static FArray<double, 2> xrmsgp({{{1, nyl}, {1, nzl}}});
    static FArray<double, 2> yrmsgm({{{1, nxl}, {1, nzl}}});
    static FArray<double, 2> yrmsgp({{{1, nxl}, {1, nzl}}});
    // updwzb.F90:27
    c1 = (-2.e0);
    // updwzb.F90:28
    c2 = (1.e0 / 3.e0);
    // updwzb.F90:30
    boundary::exchange_faces<2>(wz, zrmsgm, zrmsgp);
    // updwzb.F90:64
    if ((my_south == MPI_PROC_NULL)) {
        // updwzb.F90:66
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (1) + _a1, 1) = 0.e0;
                }
            }
        }
        // updwzb.F90:67
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (1) + _a1, 0) = (-wz((1) + _a0, (1) + _a1, 2));
                }
            }
        }
        // updwzb.F90:68
    } else {
        // updwzb.F90:69
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (1) + _a1, 0) = zrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updwzb.F90:70
    }
    // updwzb.F90:72
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, (1) + _a1, (-1)) = 0.e0;
            }
        }
    }
    // updwzb.F90:74
    if ((my_north == MPI_PROC_NULL)) {
        // updwzb.F90:75
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (1) + _a1, (nzl + 1)) = 0.e0;
                }
            }
        }
        // updwzb.F90:76
    } else {
        // updwzb.F90:77
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (1) + _a1, (nzl + 1)) = zrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updwzb.F90:78
    }
    // updwzb.F90:80
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, (1) + _a1, (nzl + 2)) = 0.e0;
            }
        }
    }
    // updwzb.F90:81
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, (1) + _a1, (nzl + 3)) = 0.e0;
            }
        }
    }
    // updwzb.F90:83
    boundary::exchange_faces<0>(wz, xrmsgm, xrmsgp);
    // updwzb.F90:115
    if ((my_back == MPI_PROC_NULL)) {
        // updwzb.F90:116
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz(0, (1) + _a0, (1) + _a1) = ((c1 * wz(1, (1) + _a0, (1) + _a1)) + (c2 * wz(2, (1) + _a0, (1) + _a1)));
                }
            }
        }
        // updwzb.F90:117
    } else {
        // updwzb.F90:118
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz(0, (1) + _a0, (1) + _a1) = xrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updwzb.F90:119
    }
    // updwzb.F90:121
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((-1), (1) + _a0, (1) + _a1) = 0.e0;
            }
        }
    }
    // updwzb.F90:123
    if ((my_front == MPI_PROC_NULL)) {
        // updwzb.F90:124
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((nxl + 1), (1) + _a0, (1) + _a1) = ((c1 * wz(nxl, (1) + _a0, (1) + _a1)) + (c2 * wz((nxl - 1), (1) + _a0, (1) + _a1)));
                }
            }
        }
        // updwzb.F90:125
    } else {
        // updwzb.F90:126
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((nxl + 1), (1) + _a0, (1) + _a1) = xrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updwzb.F90:127
    }
    // updwzb.F90:129
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((nxl + 2), (1) + _a0, (1) + _a1) = 0.e0;
            }
        }
    }
    // updwzb.F90:132
    boundary::exchange_faces<1>(wz, yrmsgm, yrmsgp);
    // updwzb.F90:165
    if ((my_west == MPI_PROC_NULL)) {
        // updwzb.F90:166
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, 0, (1) + _a1) = ((c1 * wz((1) + _a0, 1, (1) + _a1)) + (c2 * wz((1) + _a0, 2, (1) + _a1)));
                }
            }
        }
        // updwzb.F90:167
    } else {
        // updwzb.F90:168
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, 0, (1) + _a1) = yrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updwzb.F90:169
    }
    // updwzb.F90:171
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, (-1), (1) + _a1) = 0.e0;
            }
        }
    }
    // updwzb.F90:173
    if ((my_east == MPI_PROC_NULL)) {
        // updwzb.F90:174
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (nyl + 1), (1) + _a1) = ((c1 * wz((1) + _a0, nyl, (1) + _a1)) + (c2 * wz((1) + _a0, (nyl - 1), (1) + _a1)));
                }
            }
        }
        // updwzb.F90:175
    } else {
        // updwzb.F90:176
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    wz((1) + _a0, (nyl + 1), (1) + _a1) = yrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updwzb.F90:177
    }
    // updwzb.F90:179
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                wz((1) + _a0, (nyl + 2), (1) + _a1) = 0.e0;
            }
        }
    }
    boundary::fill_edges<3>(wz);
}
