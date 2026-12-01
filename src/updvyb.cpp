// C++17 translation of lmn3d/src/updvyb.F90.
#include "field_boundary.hpp"
void updvyb() {
    double c1{};
    double c2{};
    static FArray<double, 2> yrmsgm({{{1, nxl}, {1, nzl}}});
    static FArray<double, 2> yrmsgp({{{1, nxl}, {1, nzl}}});
    static FArray<double, 2> zrmsgm({{{1, nxl}, {1, nyl}}});
    static FArray<double, 2> zrmsgp({{{1, nxl}, {1, nyl}}});
    static FArray<double, 2> xrmsgm({{{1, nyl}, {1, nzl}}});
    static FArray<double, 2> xrmsgp({{{1, nyl}, {1, nzl}}});
    // updvyb.F90:27
    c1 = (-2.e0);
    // updvyb.F90:28
    c2 = (1.e0 / 3.e0);
    // updvyb.F90:30
    boundary::exchange_faces<1>(vy, yrmsgm, yrmsgp);
    // updvyb.F90:68
    if ((my_west == MPI_PROC_NULL)) {
        // updvyb.F90:70
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, 1, (1) + _a1) = 0.e0;
                }
            }
        }
        // updvyb.F90:71
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, 0, (1) + _a1) = (-vy((1) + _a0, 2, (1) + _a1));
                }
            }
        }
        // updvyb.F90:72
    } else {
        // updvyb.F90:73
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, 0, (1) + _a1) = yrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updvyb.F90:74
    }
    // updvyb.F90:76
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, (-1), (1) + _a1) = 0.e0;
            }
        }
    }
    // updvyb.F90:79
    if ((my_east == MPI_PROC_NULL)) {
        // updvyb.F90:80
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, (nyl + 1), (1) + _a1) = 0.e0;
                }
            }
        }
        // updvyb.F90:81
    } else {
        // updvyb.F90:82
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, (nyl + 1), (1) + _a1) = yrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updvyb.F90:83
    }
    // updvyb.F90:85
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, (nyl + 2), (1) + _a1) = 0.e0;
            }
        }
    }
    // updvyb.F90:86
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, (nyl + 3), (1) + _a1) = 0.e0;
            }
        }
    }
    // updvyb.F90:88
    boundary::exchange_faces<2>(vy, zrmsgm, zrmsgp);
    // updvyb.F90:126
    if ((my_south == MPI_PROC_NULL)) {
        // updvyb.F90:127
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, (1) + _a1, 0) = ((c1 * vy((1) + _a0, (1) + _a1, 1)) + (c2 * vy((1) + _a0, (1) + _a1, 2)));
                }
            }
        }
        // updvyb.F90:128
    } else {
        // updvyb.F90:129
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, (1) + _a1, 0) = zrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updvyb.F90:130
    }
    // updvyb.F90:132
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, (1) + _a1, (-1)) = 0.e0;
            }
        }
    }
    // updvyb.F90:135
    if ((my_north == MPI_PROC_NULL)) {
        // updvyb.F90:136
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, (1) + _a1, (nzl + 1)) = ((c1 * vy((1) + _a0, (1) + _a1, nzl)) + (c2 * vy((1) + _a0, (1) + _a1, (nzl - 1))));
                }
            }
        }
        // updvyb.F90:137
    } else {
        // updvyb.F90:138
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((1) + _a0, (1) + _a1, (nzl + 1)) = zrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updvyb.F90:139
    }
    // updvyb.F90:141
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((1) + _a0, (1) + _a1, (nzl + 2)) = 0.e0;
            }
        }
    }
    // updvyb.F90:143
    boundary::exchange_faces<0>(vy, xrmsgm, xrmsgp);
    // updvyb.F90:181
    if ((my_back == MPI_PROC_NULL)) {
        // updvyb.F90:182
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy(0, (1) + _a0, (1) + _a1) = ((c1 * vy(1, (1) + _a0, (1) + _a1)) + (c2 * vy(2, (1) + _a0, (1) + _a1)));
                }
            }
        }
        // updvyb.F90:183
    } else {
        // updvyb.F90:184
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy(0, (1) + _a0, (1) + _a1) = xrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // updvyb.F90:185
    }
    // updvyb.F90:187
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((-1), (1) + _a0, (1) + _a1) = 0.e0;
            }
        }
    }
    // updvyb.F90:190
    if ((my_front == MPI_PROC_NULL)) {
        // updvyb.F90:191
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((nxl + 1), (1) + _a0, (1) + _a1) = ((c1 * vy(nxl, (1) + _a0, (1) + _a1)) + (c2 * vy((nxl - 1), (1) + _a0, (1) + _a1)));
                }
            }
        }
        // updvyb.F90:192
    } else {
        // updvyb.F90:193
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    vy((nxl + 1), (1) + _a0, (1) + _a1) = xrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // updvyb.F90:194
    }
    // updvyb.F90:196
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                vy((nxl + 2), (1) + _a0, (1) + _a1) = 0.e0;
            }
        }
    }
    boundary::fill_edges<2>(vy);
}
