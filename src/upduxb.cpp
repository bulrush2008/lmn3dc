// C++17 translation of lmn3d/src/upduxb.F90.
#include "field_boundary.hpp"
void upduxb() {
    double c1{};
    double c2{};
    static FArray<double, 2> xrmsgm({{{1, nyl}, {1, nzl}}});
    static FArray<double, 2> xrmsgp({{{1, nyl}, {1, nzl}}});
    static FArray<double, 2> yrmsgm({{{1, nxl}, {1, nzl}}});
    static FArray<double, 2> yrmsgp({{{1, nxl}, {1, nzl}}});
    static FArray<double, 2> zrmsgm({{{1, nxl}, {1, nyl}}});
    static FArray<double, 2> zrmsgp({{{1, nxl}, {1, nyl}}});
    // upduxb.F90:28
    c1 = (-2.e0);
    // upduxb.F90:29
    c2 = (1.e0 / 3.e0);
    // upduxb.F90:31
    boundary::exchange_faces<0>(ux, xrmsgm, xrmsgp);
    // upduxb.F90:67
    if ((my_back == MPI_PROC_NULL)) {
        // upduxb.F90:69
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux(1, (1) + _a0, (1) + _a1) = 0.e0;
                }
            }
        }
        // upduxb.F90:70
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux(0, (1) + _a0, (1) + _a1) = (-ux(2, (1) + _a0, (1) + _a1));
                }
            }
        }
        // upduxb.F90:71
    } else {
        // upduxb.F90:72
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux(0, (1) + _a0, (1) + _a1) = xrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // upduxb.F90:73
    }
    // upduxb.F90:75
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((-1), (1) + _a0, (1) + _a1) = 0.e0;
            }
        }
    }
    // upduxb.F90:77
    if ((my_front == MPI_PROC_NULL)) {
        // upduxb.F90:78
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((nxl + 1), (1) + _a0, (1) + _a1) = 0.e0;
                }
            }
        }
        // upduxb.F90:79
    } else {
        // upduxb.F90:80
        {
            const int _n0 = (nyl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((nxl + 1), (1) + _a0, (1) + _a1) = xrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // upduxb.F90:81
    }
    // upduxb.F90:83
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((nxl + 2), (1) + _a0, (1) + _a1) = 0.e0;
            }
        }
    }
    // upduxb.F90:84
    {
        const int _n0 = (nyl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((nxl + 3), (1) + _a0, (1) + _a1) = 0.e0;
            }
        }
    }
    // upduxb.F90:86
    boundary::exchange_faces<1>(ux, yrmsgm, yrmsgp);
    // upduxb.F90:123
    if ((my_west == MPI_PROC_NULL)) {
        // upduxb.F90:124
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, 0, (1) + _a1) = ((c1 * ux((1) + _a0, 1, (1) + _a1)) + (c2 * ux((1) + _a0, 2, (1) + _a1)));
                }
            }
        }
        // upduxb.F90:126
    } else {
        // upduxb.F90:127
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, 0, (1) + _a1) = yrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // upduxb.F90:128
    }
    // upduxb.F90:130
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, (-1), (1) + _a1) = ux((1) + _a0, 0, (1) + _a1);
            }
        }
    }
    // upduxb.F90:133
    if ((my_east == MPI_PROC_NULL)) {
        // upduxb.F90:134
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, (nyl + 1), (1) + _a1) = ((c1 * ux((1) + _a0, nyl, (1) + _a1)) + (c2 * ux((1) + _a0, (nyl - 1), (1) + _a1)));
                }
            }
        }
        // upduxb.F90:135
    } else {
        // upduxb.F90:136
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nzl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, (nyl + 1), (1) + _a1) = yrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // upduxb.F90:137
    }
    // upduxb.F90:139
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nzl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, (nyl + 2), (1) + _a1) = ux((1) + _a0, (nyl + 1), (1) + _a1);
            }
        }
    }
    // upduxb.F90:141
    boundary::exchange_faces<2>(ux, zrmsgm, zrmsgp);
    // upduxb.F90:179
    if ((my_south == MPI_PROC_NULL)) {
        // upduxb.F90:180
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, (1) + _a1, 0) = ((c1 * ux((1) + _a0, (1) + _a1, 1)) + (c2 * ux((1) + _a0, (1) + _a1, 2)));
                }
            }
        }
        // upduxb.F90:181
    } else {
        // upduxb.F90:182
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, (1) + _a1, 0) = zrmsgm((1) + _a0, (1) + _a1);
                }
            }
        }
        // upduxb.F90:183
    }
    // upduxb.F90:185
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, (1) + _a1, (-1)) = ux((1) + _a0, (1) + _a1, 0);
            }
        }
    }
    // upduxb.F90:188
    if ((my_north == MPI_PROC_NULL)) {
        // upduxb.F90:189
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, (1) + _a1, (nzl + 1)) = ((c1 * ux((1) + _a0, (1) + _a1, nzl)) + (c2 * ux((1) + _a0, (1) + _a1, (nzl - 1))));
                }
            }
        }
        // upduxb.F90:190
    } else {
        // upduxb.F90:191
        {
            const int _n0 = (nxl) - (1) + 1;
            const int _n1 = (nyl) - (1) + 1;
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    ux((1) + _a0, (1) + _a1, (nzl + 1)) = zrmsgp((1) + _a0, (1) + _a1);
                }
            }
        }
        // upduxb.F90:192
    }
    // upduxb.F90:194
    {
        const int _n0 = (nxl) - (1) + 1;
        const int _n1 = (nyl) - (1) + 1;
        for (int _a1 = 0; _a1 < _n1; ++_a1) {
            for (int _a0 = 0; _a0 < _n0; ++_a0) {
                ux((1) + _a0, (1) + _a1, (nzl + 2)) = ux((1) + _a0, (1) + _a1, (nzl + 1));
            }
        }
    }
    boundary::fill_edges<1>(ux);
}
