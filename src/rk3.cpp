// C++17 translation of lmn3d/src/rk3.F90.
#include "lmn3d.hpp"
void rk3() {
    int ks{};
    int i{};
    int j{};
    int k{};
    int ni{};
    int nj{};
    int nk{};
    int ndi{};
    int ndj{};
    int ndk{};
    double dptdt_rk{};
    double dptdt_rk0{};
    double jac{};
    FArray<double, 3> explt_rk({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> explt_rk0({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> diff({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> div1({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> div2({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> rhsfi({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> explx_rk({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> implx({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> explx_rk0({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> exply_rk({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> imply({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> exply_rk0({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> explz_rk({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> implz({{{1, nxl}, {1, nyl}, {1, nzl}}});
    FArray<double, 3> explz_rk0({{{1, nxl}, {1, nyl}, {1, nzl}}});
    // rk3.F90:21
    ni = nxl;
    // rk3.F90:22
    nj = nyl;
    // rk3.F90:23
    nk = nzl;
    // rk3.F90:25
    ndi = ni;
    // rk3.F90:26
    ndj = nj;
    // rk3.F90:27
    ndk = nk;
    // rk3.F90:29
    if (((ipd(1) == 1) && (ipx == (npx - 1)))) {
        ndi = (ni - 1);
    }
    // rk3.F90:30
    if (((ipd(2) == 1) && (jpy == (npy - 1)))) {
        ndj = (nj - 1);
    }
    // rk3.F90:31
    if (((ipd(3) == 1) && (kpz == (npz - 1)))) {
        ndk = (nk - 1);
    }
    // rk3.F90:33
    dptdt_rk0 = 0.e0;
    // rk3.F90:34
    {
        const int _n0 = (explt_rk0.upper(0)) - (explt_rk0.lower(0)) + 1;
        const int _n1 = (explt_rk0.upper(1)) - (explt_rk0.lower(1)) + 1;
        const int _n2 = (explt_rk0.upper(2)) - (explt_rk0.lower(2)) + 1;
        for (int _a2 = 0; _a2 < _n2; ++_a2) {
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    explt_rk0((explt_rk0.lower(0)) + _a0, (explt_rk0.lower(1)) + _a1, (explt_rk0.lower(2)) + _a2) = 0.e0;
                }
            }
        }
    }
    // rk3.F90:35
    {
        const int _n0 = (explx_rk0.upper(0)) - (explx_rk0.lower(0)) + 1;
        const int _n1 = (explx_rk0.upper(1)) - (explx_rk0.lower(1)) + 1;
        const int _n2 = (explx_rk0.upper(2)) - (explx_rk0.lower(2)) + 1;
        for (int _a2 = 0; _a2 < _n2; ++_a2) {
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    explx_rk0((explx_rk0.lower(0)) + _a0, (explx_rk0.lower(1)) + _a1, (explx_rk0.lower(2)) + _a2) = 0.e0;
                }
            }
        }
    }
    // rk3.F90:36
    {
        const int _n0 = (exply_rk0.upper(0)) - (exply_rk0.lower(0)) + 1;
        const int _n1 = (exply_rk0.upper(1)) - (exply_rk0.lower(1)) + 1;
        const int _n2 = (exply_rk0.upper(2)) - (exply_rk0.lower(2)) + 1;
        for (int _a2 = 0; _a2 < _n2; ++_a2) {
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    exply_rk0((exply_rk0.lower(0)) + _a0, (exply_rk0.lower(1)) + _a1, (exply_rk0.lower(2)) + _a2) = 0.e0;
                }
            }
        }
    }
    // rk3.F90:37
    {
        const int _n0 = (explz_rk0.upper(0)) - (explz_rk0.lower(0)) + 1;
        const int _n1 = (explz_rk0.upper(1)) - (explz_rk0.lower(1)) + 1;
        const int _n2 = (explz_rk0.upper(2)) - (explz_rk0.lower(2)) + 1;
        for (int _a2 = 0; _a2 < _n2; ++_a2) {
            for (int _a1 = 0; _a1 < _n1; ++_a1) {
                for (int _a0 = 0; _a0 < _n0; ++_a0) {
                    explz_rk0((explz_rk0.lower(0)) + _a0, (explz_rk0.lower(1)) + _a1, (explz_rk0.lower(2)) + _a2) = 0.e0;
                }
            }
        }
    }
    // rk3.F90:39
    for (ks = 1; ks <= 3; ks += 1) {
        // rk3.F90:41
        nlrener(explt_rk);
        // rk3.F90:42
        lnrener(diff);
        // rk3.F90:44
        if ((inob == 0)) {
            // rk3.F90:45
            dptdt_rk = 0.e0;
            // rk3.F90:46
        } else if ((inob == 1)) {
            // rk3.F90:47
            dervthmp(dptdt_rk);
            // rk3.F90:48
        }
        // rk3.F90:50
        advtp(ni, nj, nk, ndi, ndj, ndk, ks, dptdt_rk0, dptdt_rk, diff, explt_rk0, explt_rk);
        // rk3.F90:51
        updtpb();
        // rk3.F90:53
        if ((inob == 0)) {
            // rk3.F90:54
            {
                const int _n0 = (ro.upper(0)) - (ro.lower(0)) + 1;
                const int _n1 = (ro.upper(1)) - (ro.lower(1)) + 1;
                const int _n2 = (ro.upper(2)) - (ro.lower(2)) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ro((ro.lower(0)) + _a0, (ro.lower(1)) + _a1, (ro.lower(2)) + _a2) = 1.e0;
                        }
                    }
                }
            }
            // rk3.F90:55
            {
                const int _n0 = (mu.upper(0)) - (mu.lower(0)) + 1;
                const int _n1 = (mu.upper(1)) - (mu.lower(1)) + 1;
                const int _n2 = (mu.upper(2)) - (mu.lower(2)) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            mu((mu.lower(0)) + _a0, (mu.lower(1)) + _a1, (mu.lower(2)) + _a2) = 1.e0;
                        }
                    }
                }
            }
            // rk3.F90:56
            {
                const int _n0 = (kc.upper(0)) - (kc.lower(0)) + 1;
                const int _n1 = (kc.upper(1)) - (kc.lower(1)) + 1;
                const int _n2 = (kc.upper(2)) - (kc.lower(2)) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            kc((kc.lower(0)) + _a0, (kc.lower(1)) + _a1, (kc.lower(2)) + _a2) = 1.e0;
                        }
                    }
                }
            }
            // rk3.F90:57
            pt = 1.e0;
            // rk3.F90:58
        } else if ((inob == 1)) {
            // rk3.F90:59
            muf();
            // rk3.F90:60
            kcf();
            // rk3.F90:61
            thmp();
            // rk3.F90:63
            {
                const int _n0 = (ro.upper(0)) - (ro.lower(0)) + 1;
                const int _n1 = (ro.upper(1)) - (ro.lower(1)) + 1;
                const int _n2 = (ro.upper(2)) - (ro.lower(2)) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            ro((ro.lower(0)) + _a0, (ro.lower(1)) + _a1, (ro.lower(2)) + _a2) = (pt / tp((tp.lower(0)) + _a0, (tp.lower(1)) + _a1, (tp.lower(2)) + _a2));
                        }
                    }
                }
            }
            // rk3.F90:64
        }
        // rk3.F90:67
        explmmtz(explz_rk);
        // rk3.F90:68
        implmmtz(implz);
        // rk3.F90:70
        advwh(ni, nj, nk, ndi, ndj, ndk, ks, explz_rk, explz_rk0, implz);
        // rk3.F90:71
        updwzb();
        // rk3.F90:73
        explmmty(exply_rk);
        // rk3.F90:74
        implmmty(imply);
        // rk3.F90:76
        advvh(ni, nj, nk, ndi, ndj, ndk, ks, exply_rk, exply_rk0, imply);
        // rk3.F90:77
        updvyb();
        // rk3.F90:79
        explmmtx(explx_rk);
        // rk3.F90:80
        implmmtx(implx);
        // rk3.F90:82
        advuh(ni, nj, nk, ndi, ndj, ndk, ks, explx_rk, explx_rk0, implx);
        // rk3.F90:83
        upduxb();
        // rk3.F90:86
        divergv(div1);
        // rk3.F90:88
        if ((inob == 0)) {
            // rk3.F90:89
            {
                const int _n0 = (div2.upper(0)) - (div2.lower(0)) + 1;
                const int _n1 = (div2.upper(1)) - (div2.lower(1)) + 1;
                const int _n2 = (div2.upper(2)) - (div2.lower(2)) + 1;
                for (int _a2 = 0; _a2 < _n2; ++_a2) {
                    for (int _a1 = 0; _a1 < _n1; ++_a1) {
                        for (int _a0 = 0; _a0 < _n0; ++_a0) {
                            div2((div2.lower(0)) + _a0, (div2.lower(1)) + _a1, (div2.lower(2)) + _a2) = 0.e0;
                        }
                    }
                }
            }
            // rk3.F90:90
        } else if ((inob == 1)) {
            // rk3.F90:91
            divergt(div2);
            // rk3.F90:92
        }
        // rk3.F90:95
        {
            const int _n0 = (rhsfi.upper(0)) - (rhsfi.lower(0)) + 1;
            const int _n1 = (rhsfi.upper(1)) - (rhsfi.lower(1)) + 1;
            const int _n2 = (rhsfi.upper(2)) - (rhsfi.lower(2)) + 1;
            for (int _a2 = 0; _a2 < _n2; ++_a2) {
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        rhsfi((rhsfi.lower(0)) + _a0, (rhsfi.lower(1)) + _a1, (rhsfi.lower(2)) + _a2) = (((div2((div2.lower(0)) + _a0, (div2.lower(1)) + _a1, (div2.lower(2)) + _a2) - div1((div1.lower(0)) + _a0, (div1.lower(1)) + _a1, (div1.lower(2)) + _a2))) / ((((alph_rk(ks) + beta_rk(ks))) * ht)));
                    }
                }
            }
        }
        // rk3.F90:97
        for (k = 1; k <= nzl; k += 1) {
            // rk3.F90:98
            for (j = 1; j <= nyl; j += 1) {
                // rk3.F90:99
                for (i = 1; i <= nxl; i += 1) {
                    // rk3.F90:100
                    jac = ((hxil((2 * i)) * hetl((2 * j))) * hzel((2 * k)));
                    // rk3.F90:101
                    rhsfi(i, j, k) = (rhsfi(i, j, k) * jac);
                    // rk3.F90:102
                }
                // rk3.F90:103
            }
            // rk3.F90:104
        }
        // rk3.F90:106
        if ((inob == 1)) {
            coef_nob_mg(ncmgif(1), ncmgif(2), ncmgif(3));
        }
        // rk3.F90:108
        {
            const int _n0 = (fi.upper(0)) - (fi.lower(0)) + 1;
            const int _n1 = (fi.upper(1)) - (fi.lower(1)) + 1;
            const int _n2 = (fi.upper(2)) - (fi.lower(2)) + 1;
            for (int _a2 = 0; _a2 < _n2; ++_a2) {
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        fi((fi.lower(0)) + _a0, (fi.lower(1)) + _a1, (fi.lower(2)) + _a2) = 0.e0;
                    }
                }
            }
        }
        // rk3.F90:109
        mgs(rhsfi);
        // rk3.F90:111
        vlps(ks) = vlp;
        // rk3.F90:113
        advvl(ks);
        // rk3.F90:115
        upduxb();
        // rk3.F90:116
        updvyb();
        // rk3.F90:117
        updwzb();
        // rk3.F90:119
        advgp();
        // rk3.F90:121
        dptdt_rk0 = dptdt_rk;
        // rk3.F90:123
        {
            const int _n0 = (explt_rk0.upper(0)) - (explt_rk0.lower(0)) + 1;
            const int _n1 = (explt_rk0.upper(1)) - (explt_rk0.lower(1)) + 1;
            const int _n2 = (explt_rk0.upper(2)) - (explt_rk0.lower(2)) + 1;
            for (int _a2 = 0; _a2 < _n2; ++_a2) {
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        explt_rk0((explt_rk0.lower(0)) + _a0, (explt_rk0.lower(1)) + _a1, (explt_rk0.lower(2)) + _a2) = explt_rk((explt_rk.lower(0)) + _a0, (explt_rk.lower(1)) + _a1, (explt_rk.lower(2)) + _a2);
                    }
                }
            }
        }
        // rk3.F90:124
        {
            const int _n0 = (explx_rk0.upper(0)) - (explx_rk0.lower(0)) + 1;
            const int _n1 = (explx_rk0.upper(1)) - (explx_rk0.lower(1)) + 1;
            const int _n2 = (explx_rk0.upper(2)) - (explx_rk0.lower(2)) + 1;
            for (int _a2 = 0; _a2 < _n2; ++_a2) {
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        explx_rk0((explx_rk0.lower(0)) + _a0, (explx_rk0.lower(1)) + _a1, (explx_rk0.lower(2)) + _a2) = explx_rk((explx_rk.lower(0)) + _a0, (explx_rk.lower(1)) + _a1, (explx_rk.lower(2)) + _a2);
                    }
                }
            }
        }
        // rk3.F90:125
        {
            const int _n0 = (exply_rk0.upper(0)) - (exply_rk0.lower(0)) + 1;
            const int _n1 = (exply_rk0.upper(1)) - (exply_rk0.lower(1)) + 1;
            const int _n2 = (exply_rk0.upper(2)) - (exply_rk0.lower(2)) + 1;
            for (int _a2 = 0; _a2 < _n2; ++_a2) {
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        exply_rk0((exply_rk0.lower(0)) + _a0, (exply_rk0.lower(1)) + _a1, (exply_rk0.lower(2)) + _a2) = exply_rk((exply_rk.lower(0)) + _a0, (exply_rk.lower(1)) + _a1, (exply_rk.lower(2)) + _a2);
                    }
                }
            }
        }
        // rk3.F90:126
        {
            const int _n0 = (explz_rk0.upper(0)) - (explz_rk0.lower(0)) + 1;
            const int _n1 = (explz_rk0.upper(1)) - (explz_rk0.lower(1)) + 1;
            const int _n2 = (explz_rk0.upper(2)) - (explz_rk0.lower(2)) + 1;
            for (int _a2 = 0; _a2 < _n2; ++_a2) {
                for (int _a1 = 0; _a1 < _n1; ++_a1) {
                    for (int _a0 = 0; _a0 < _n0; ++_a0) {
                        explz_rk0((explz_rk0.lower(0)) + _a0, (explz_rk0.lower(1)) + _a1, (explz_rk0.lower(2)) + _a2) = explz_rk((explz_rk.lower(0)) + _a0, (explz_rk.lower(1)) + _a1, (explz_rk.lower(2)) + _a2);
                    }
                }
            }
        }
        // rk3.F90:127
    }
    // rk3.F90:129
    return ;
}
