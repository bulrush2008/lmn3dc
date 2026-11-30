// C++17 translation of lmn3d/src/modf_gd.F90.
#include "lmn3d.hpp"
namespace modf_gd {
    void gridfunc(int no, int mi, double lo, double li, double ai, double di, double xcmpt, double& xphys) {
        constexpr int rkind = 8;
        double rmi{};
        double rno{};
        // modf_gd.F90:20
        rmi = static_cast<double>(mi);
        // modf_gd.F90:21
        rno = static_cast<double>(no);
        // modf_gd.F90:23
        if ((xcmpt <= rmi)) {
            // modf_gd.F90:24
            xphys = ((di * ((std::pow(ai, xcmpt) - 1.e0))) / ((ai - 1.e0)));
            // modf_gd.F90:25
        } else if ((xcmpt >= (rno - rmi))) {
            // modf_gd.F90:28
            xphys = (lo - ((di * ((std::pow(ai, ((rno - xcmpt))) - 1.e0))) / ((ai - 1.e0))));
            // modf_gd.F90:29
        } else {
            // modf_gd.F90:30
            xphys = (((di * ((std::pow(ai, rmi) - 1.e0))) / ((ai - 1.e0))) + ((di * std::pow(ai, rmi)) * ((xcmpt - rmi))));
            // modf_gd.F90:32
        }
        // modf_gd.F90:34
        return ;
    }
    void jgrid(int no, int mi, double lo, double li, double ai, double di, double xcmpt, double& jcb) {
        constexpr int rkind = 8;
        double rmi{};
        double rno{};
        // modf_gd.F90:47
        rmi = static_cast<double>(mi);
        // modf_gd.F90:48
        rno = static_cast<double>(no);
        // modf_gd.F90:50
        if ((xcmpt <= rmi)) {
            // modf_gd.F90:51
            jcb = (((di / ((ai - 1.e0))) * std::log(ai)) * std::pow(ai, xcmpt));
            // modf_gd.F90:52
        } else if ((xcmpt >= (rno - rmi))) {
            // modf_gd.F90:53
            jcb = (((di / ((ai - 1.e0))) * std::log(ai)) * std::pow(ai, ((rno - xcmpt))));
            // modf_gd.F90:54
        } else {
            // modf_gd.F90:55
            jcb = (di * std::pow(ai, rmi));
            // modf_gd.F90:56
        }
        // modf_gd.F90:58
        return ;
    }
    void a_and_d(int no, int mi, double lo, double li, double& ai, double& di) {
        constexpr int rkind = 8;
        double al{};
        double ar{};
        double fl{};
        double fr{};
        double f{};
        // modf_gd.F90:84
        al = 1.001e0;
        // modf_gd.F90:85
        ar = 2.e0;
        // modf_gd.F90:87
        fl = func(no, mi, lo, li, al);
        // modf_gd.F90:88
        fr = func(no, mi, lo, li, ar);
        // modf_gd.F90:91
        while (true) {
            // modf_gd.F90:92
            ai = (0.5e0 * ((al + ar)));
            // modf_gd.F90:93
            f = func(no, mi, lo, li, ai);
            // modf_gd.F90:95
            if (((f * fl) > 0.e0)) {
                // modf_gd.F90:96
                al = ai;
                // modf_gd.F90:97
            } else {
                // modf_gd.F90:98
                ar = ai;
                // modf_gd.F90:99
            }
            // modf_gd.F90:101
            if ((std::abs((ar - al)) < 1.e-10)) {
                break;
            }
            // modf_gd.F90:102
        }
        // modf_gd.F90:104
        di = func2(no, mi, lo, li, ai);
        // modf_gd.F90:106
        return ;
    }
    double func(int no, int mi, double lo, double li, double ai) {
        constexpr int rkind = 8;
        double f{};
        // modf_gd.F90:129
        f = ((std::pow(ai, static_cast<double>(mi)) * ((((((lo - (2.e0 * li))) / static_cast<double>((no - (2 * mi)))) + li) - (li * ai)))) - (((lo - (2.e0 * li))) / static_cast<double>((no - (2 * mi)))));
        // modf_gd.F90:132
        return f;
    }
    double func2(int no, int mi, double lo, double li, double& ai) {
        constexpr int rkind = 8;
        double di{};
        // modf_gd.F90:144
        di = (((((lo - (2.e0 * li))) / static_cast<double>((no - (2 * mi)))) + li) - (li * ai));
        // modf_gd.F90:146
        return di;
    }
}
