// C++17 translation of lmn3d/src/main.F90.
#include "lmn3d.hpp"
int main() {
    int ihour{};
    int iminu{};
    int iseco{};
    int ns{};
    int iinf{};
    double ts{};
    double time0{};
    double time1{};
    double tssub{};
    double t0sub{};
    double t1sub{};
    double xcfl{};
    int alive{};
    std::string pinfo = std::string(100, ' ');
    std::string shell_script = std::string(100, ' ');
    // main.F90:21
    ierr = MPI_Init(nullptr, nullptr);
    // main.F90:23
    pinit();
    // main.F90:25
    if ((myid == 0)) {
        // main.F90:27
        f_open(uinf, finf, std::string("replace"), std::string("formatted"), std::string("asis"));
        // main.F90:29
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string("> main.F90, lmn 3d v7.13"));
            f_write(uinf, std::string("(a24)    "), _vals);
        }
        // main.F90:30
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string("  nx/y/z = "));
            f_values(_vals, nx);
            f_values(_vals, ny);
            f_values(_vals, nz);
            f_write(uinf, std::string("(a11,3i6)"), _vals);
        }
        // main.F90:31
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string("  nprocs = "));
            f_values(_vals, nprocs);
            f_write(uinf, std::string("(a11,i6) "), _vals);
        }
        // main.F90:33
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string("  npx/y/z = "));
            f_values(_vals, npx);
            f_values(_vals, npy);
            f_values(_vals, npz);
            f_write(uinf, std::string("(a12,3i4)"), _vals);
        }
        // main.F90:35
        if ((ipd(1) == 0)) {
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  non-periodic in x-"));
                f_write(uinf, std::string("(a20)"), _vals);
            }
        }
        // main.F90:36
        if ((ipd(2) == 0)) {
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  non-periodic in y-"));
                f_write(uinf, std::string("(a20)"), _vals);
            }
        }
        // main.F90:37
        if ((ipd(3) == 0)) {
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  non-periodic in z-"));
                f_write(uinf, std::string("(a20)"), _vals);
            }
        }
        // main.F90:39
        if ((ipd(1) == 1)) {
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  periodic in x-"));
                f_write(uinf, std::string("(a16)"), _vals);
            }
        }
        // main.F90:40
        if ((ipd(2) == 1)) {
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  periodic in y-"));
                f_write(uinf, std::string("(a16)"), _vals);
            }
        }
        // main.F90:41
        if ((ipd(3) == 1)) {
            {
                std::vector<FValue> _vals;
                f_values(_vals, std::string("  periodic in z-"));
                f_write(uinf, std::string("(a16)"), _vals);
            }
        }
        // main.F90:42
    }
    // main.F90:44
    if ((myid == 0)) {
        time0 = double(std::clock()) / CLOCKS_PER_SEC;
    }
    // main.F90:46
    if ((myid == 0)) {
        // main.F90:48
        f_string_assign(shell_script, std::string("shell=/bin/bash; if [ ! -d './flow/' ]; then mkdir ./flow/; fi"), 100);
        // main.F90:49
        std::system((f_trim(shell_script)).c_str());
        // main.F90:51
        f_string_assign(shell_script, std::string("shell=/bin/bash; if [ ! -d './rstt/' ]; then mkdir ./rstt/; fi"), 100);
        // main.F90:52
        std::system((f_trim(shell_script)).c_str());
        // main.F90:54
        f_string_assign(shell_script, std::string("shell=/bin/bash; if [ ! -d './mntr/' ]; then mkdir ./mntr/; fi"), 100);
        // main.F90:55
        std::system((f_trim(shell_script)).c_str());
        // main.F90:57
        f_string_assign(shell_script, std::string("shell=/bin/bash; if [ ! -d './favg/' ]; then mkdir ./favg/; fi"), 100);
        // main.F90:58
        std::system((f_trim(shell_script)).c_str());
        // main.F90:60
        f_string_assign(shell_script, std::string("shell=/bin/bash; if [ ! -d './sect/' ]; then mkdir ./sect/; fi"), 100);
        // main.F90:61
        std::system((f_trim(shell_script)).c_str());
        // main.F90:62
    }
    // main.F90:64
    ierr = MPI_Barrier(comm3d);
    // main.F90:66
    rinp();
    // main.F90:68
    grid();
    // main.F90:71
    sine_heat();
    // main.F90:73
    mg_alloc(0);
    // main.F90:75
    jacob();
    // main.F90:78
    if ((inob == 0)) {
        coef_ob_mg(ncmgif(1), ncmgif(2), ncmgif(3));
    }
    // main.F90:80
    if ((irun == 0)) {
        // main.F90:81
        initfq();
        // main.F90:82
    } else if ((irun == 1)) {
        // main.F90:83
        restart();
        // main.F90:84
    } else if ((irun == 2)) {
        // main.F90:85
        initfl();
        // main.F90:86
    }
    // main.F90:88
    updtpb();
    // main.F90:89
    upduxb();
    // main.F90:90
    updvyb();
    // main.F90:91
    updwzb();
    // main.F90:93
    if ((inob == 0)) {
        // main.F90:94
        f_assign(kc, [&](std::size_t _i) { return 1.e0; });
        // main.F90:95
        f_assign(mu, [&](std::size_t _i) { return 1.e0; });
        // main.F90:96
        pt = 1.e0;
        // main.F90:97
        f_assign(ro, [&](std::size_t _i) { return 1.e0; });
        // main.F90:98
    } else if ((inob == 1)) {
        // main.F90:99
        kcf();
        // main.F90:100
        muf();
        // main.F90:101
        thmp();
        // main.F90:103
        f_assign(ro, [&](std::size_t _i) { return (pt / tp.flat(_i)); });
        // main.F90:104
    }
    // main.F90:106
    file_open_close(1);
    // main.F90:108
    if ((mt_dt > 0.e0)) {
        rmnt();
    }
    // main.F90:109
    if ((mt_dt > 0.e0)) {
        wmnt(0);
    }
    // main.F90:111
    if ((savg < etime)) {
        favg_ic(0);
    }
    // main.F90:113
    if ((isec == 1)) {
        rsec();
    }
    // main.F90:116
    ns = 0;
    // main.F90:117
    tot_time = stime;
    // main.F90:119
    iinf = 1;
    // main.F90:120
    while (true) {
        // main.F90:121
        if ((myid == 0)) {
            t0sub = double(std::clock()) / CLOCKS_PER_SEC;
        }
        // main.F90:123
        ns = (ns + 1);
        // main.F90:125
        dt_cfl();
        // main.F90:127
        if ((ht > ht0)) {
            ht = ht0;
        }
        // main.F90:129
        if ((ht <= (0.01e0 * std::abs((x(2) - x(1)))))) {
            // main.F90:130
            if ((myid == 0)) {
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, std::string("> flow diverges"));
                    f_write(uinf, std::string("(a15)"), _vals);
                }
            }
            // main.F90:131
            ierr = MPI_Finalize();
            // main.F90:132
            std::exit(0);
            // main.F90:133
        }
        // main.F90:135
        tot_time = (tot_time + ht);
        // main.F90:137
        if ((myid == 0)) {
            // main.F90:138
            f_substring_assign(pinfo, 1, 9, std::string(">   step "));
            // main.F90:139
            {
                std::vector<FValue> _vals;
                f_values(_vals, ns);
                f_substring_assign(pinfo, 10, 17, f_format(std::string("(i8)"), _vals));
            }
            // main.F90:140
            f_substring_assign(pinfo, 18, 25, std::string("  ctime "));
            // main.F90:141
            {
                std::vector<FValue> _vals;
                f_values(_vals, tot_time);
                f_substring_assign(pinfo, 26, 35, f_format(std::string("(f10.3)"), _vals));
            }
            // main.F90:142
            f_substring_assign(pinfo, 36, 42, std::string("  dt "));
            // main.F90:143
            {
                std::vector<FValue> _vals;
                f_values(_vals, ht);
                f_substring_assign(pinfo, 43, 52, f_format(std::string("(e10.3)"), _vals));
            }
            // main.F90:144
        }
        // main.F90:146
        rk3();
        // main.F90:148
        if ((tot_time > savg)) {
            favg_ic(1);
        }
        // main.F90:150
        if ((((isec == 1) && (tot_time > xsta_sec)) && (tot_time < xend_sec))) {
            // main.F90:151
            if ((f_mod(tot_time, xsep_sec) < ht)) {
                // main.F90:152
                wsec();
                // main.F90:153
            }
            // main.F90:155
            ierr = MPI_Barrier(comm3d);
            // main.F90:156
        }
        // main.F90:158
        if ((((myid == 0) && (rd_dt > 0.e0)) && (f_mod(tot_time, rd_dt) < ht))) {
            // main.F90:159
            {
                std::vector<FValue> _vals;
                f_values(_vals, tot_time);
                f_values(_vals, std::string(", "));
                f_values(_vals, rsdi);
                f_values(_vals, std::string(", "));
                f_values(_vals, rsdf);
                f_values(_vals, std::string(", "));
                f_values(_vals, ht);
                f_write(ursd, "(e16.8e3,a,e16.8e3,a,e16.8e3,a,e16.8e3)", _vals);
            }
            // main.F90:161
        }
        // main.F90:163
        if (((mt_dt > 0.e0) && (f_mod(tot_time, mt_dt) < ht))) {
            wmnt(1);
        }
        // main.F90:165
        if ((f_mod(tot_time, eot1) < ht)) {
            // main.F90:166
            if ((igrid == 0)) {
                half_pltflow();
            }
            // main.F90:167
            if ((igrid == 1)) {
                full_pltflow();
            }
            // main.F90:168
        }
        // main.F90:170
        if ((f_mod(tot_time, eot2) < ht)) {
            // main.F90:171
            outstart();
            // main.F90:173
            if ((tot_time > savg)) {
                // main.F90:174
                favg_w();
                // main.F90:175
                if ((igrid == 0)) {
                    half_pltavgflow();
                }
                // main.F90:176
                if ((igrid == 1)) {
                    full_pltavgflow();
                }
                // main.F90:177
            }
            // main.F90:178
        }
        // main.F90:180
        if (((nu_dt > 0.e0) && (f_mod(tot_time, nu_dt) < ht))) {
            nusselt();
        }
        // main.F90:181
        if (((re_dt > 0.e0) && (f_mod(tot_time, re_dt) < ht))) {
            re_ans();
        }
        // main.F90:182
        if (((am_dt > 0.e0) && (f_mod(tot_time, am_dt) < ht))) {
            gamx();
        }
        // main.F90:184
        if (((((inob == 1) && (myid == 0)) && (pt_dt > 0.e0)) && (f_mod(tot_time, pt_dt) < ht))) {
            // main.F90:185
            {
                std::vector<FValue> _vals;
                f_values(_vals, tot_time);
                f_values(_vals, std::string(", "));
                f_values(_vals, pt);
                f_write(upth, "(e16.8e3,a,e16.8e3)", _vals);
            }
            // main.F90:186
        }
        // main.F90:189
        if ((myid == 0)) {
            // main.F90:190
            t1sub = double(std::clock()) / CLOCKS_PER_SEC;
            // main.F90:191
            tssub = (t1sub - t0sub);
            // main.F90:193
            f_substring_assign(pinfo, 53, 59, std::string("wtime/s"));
            // main.F90:194
            {
                std::vector<FValue> _vals;
                f_values(_vals, tssub);
                f_substring_assign(pinfo, 60, 65, f_format(std::string("(f6.2)"), _vals));
            }
            // main.F90:196
            f_substring_assign(pinfo, 66, 71, std::string("  vlps"));
            // main.F90:197
            {
                std::vector<FValue> _vals;
                f_values(_vals, vlps.section(Range(1, 3)));
                f_substring_assign(pinfo, 72, 80, f_format(std::string("(3i3)"), _vals));
            }
            // main.F90:199
            if (((iinf == 1) || (f_mod(iinf, 30) == 1))) {
                // main.F90:200
                {
                    std::vector<FValue> _vals;
                    f_values(_vals, pinfo.substr((1) - 1, (9) - (1) + 1));
                    f_values(_vals, pinfo.substr((18) - 1, (25) - (18) + 1));
                    f_values(_vals, pinfo.substr((36) - 1, (42) - (36) + 1));
                    f_values(_vals, pinfo.substr((53) - 1, (59) - (53) + 1));
                    f_values(_vals, pinfo.substr((66) - 1, (71) - (66) + 1));
                    f_write(uinf, std::string("(a9,a10,a12,a7,a10)"), _vals);
                }
                // main.F90:201
            }
            // main.F90:203
            {
                std::vector<FValue> _vals;
                f_values(_vals, pinfo.substr((10) - 1, (17) - (10) + 1));
                f_values(_vals, pinfo.substr((26) - 1, (35) - (26) + 1));
                f_values(_vals, pinfo.substr((43) - 1, (52) - (43) + 1));
                f_values(_vals, pinfo.substr((60) - 1, (65) - (60) + 1));
                f_values(_vals, pinfo.substr((72) - 1, (80) - (72) + 1));
                f_write(uinf, std::string("(a8,a10,a10,a10,a10)"), _vals);
            }
            // main.F90:205
            iinf = (iinf + 1);
            // main.F90:206
        }
        // main.F90:208
        if ((tot_time > etime)) {
            // main.F90:209
            outstart();
            // main.F90:210
            if ((igrid == 0)) {
                half_pltflow();
            }
            // main.F90:211
            if ((igrid == 1)) {
                full_pltflow();
            }
            // main.F90:213
            if ((tot_time > savg)) {
                // main.F90:214
                favg_w();
                // main.F90:215
                if ((igrid == 0)) {
                    half_pltavgflow();
                }
                // main.F90:216
                if ((igrid == 1)) {
                    full_pltavgflow();
                }
                // main.F90:217
            }
            // main.F90:219
            break;
            // main.F90:220
        }
        // main.F90:221
    }
    // main.F90:224
    file_open_close((-1));
    // main.F90:226
    if ((mt_dt > 0.e0)) {
        wmnt(2);
    }
    // main.F90:228
    if ((myid == 0)) {
        // main.F90:229
        time1 = double(std::clock()) / CLOCKS_PER_SEC;
        // main.F90:231
        ts = (time1 - time0);
        // main.F90:233
        ihour = (static_cast<int>(ts) / 3600);
        // main.F90:234
        iminu = (((static_cast<int>(ts) - (ihour * 3600))) / 60);
        // main.F90:235
        iseco = ((static_cast<int>(ts) - (ihour * 3600)) - (iminu * 60));
        // main.F90:237
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string(" ************************************************"));
            f_write(uinf, "(a50)", _vals);
        }
        // main.F90:238
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string("                "));
            f_values(_vals, ihour);
            f_values(_vals, std::string(" hours  "));
            f_write(uinf, "(a15,i6,a8)", _vals);
        }
        // main.F90:239
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string("                "));
            f_values(_vals, iminu);
            f_values(_vals, std::string(" minutes"));
            f_write(uinf, "(a15,i6,a8)", _vals);
        }
        // main.F90:240
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string("                "));
            f_values(_vals, iseco);
            f_values(_vals, std::string(" seconds"));
            f_write(uinf, "(a15,i6,a8)", _vals);
        }
        // main.F90:241
        {
            std::vector<FValue> _vals;
            f_values(_vals, std::string(" ************************************************"));
            f_write(uinf, "(a50)", _vals);
        }
        // main.F90:245
        f_close(uinf);
        // main.F90:246
    }
    // main.F90:248
    mg_alloc(1);
    // main.F90:250
    ierr = MPI_Finalize();
    // main.F90:252
    std::exit(0);
}
