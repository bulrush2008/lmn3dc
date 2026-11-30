#pragma once
#include "fortran_compat.hpp"
#include "modc_al.hpp"
#include "modv_al.hpp"
namespace modf_io {
    void rinp();
    void restart();
    void nusselt();
    void re_ans();
    void gamx();
    void dt_cfl();
    void outstart();
    void favg_ic(int ichc);
    void favg_w();
    void file_open_close(int ich);
    void half_pltflow();
    void full_pltflow();
    void half_pltavgflow();
    void full_pltavgflow();
}
