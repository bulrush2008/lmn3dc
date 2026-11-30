#pragma once
#include "fortran_compat.hpp"
namespace modf_pv {
    struct vtr_file_handle {
        std::string prefix;
        std::ofstream file;
        int unit = 0, ni = 0, nj = 0, nk = 1;
        int rank = -1, procs = 1;
    };
    void vtr_open_file(const std::string& prefix,int proc_rank,int num_procs,vtr_file_handle& fd);
    void vtr_open_file(const std::string& prefix,vtr_file_handle& fd);
    void vtr_write_mesh(vtr_file_handle& fd,FArray<double,1> x,FArray<double,1> y);
    void vtr_write_mesh(vtr_file_handle& fd,FArray<double,1> x,FArray<double,1> y,FArray<double,1> z);
    void vtr_write_var(vtr_file_handle& fd,const std::string& name,FArray<double,2> field);
    void vtr_write_var(vtr_file_handle& fd,const std::string& name,FArray<double,3> field);
    void vtr_write_var(vtr_file_handle& fd,const std::string& name,FArray<double,2> vx,FArray<double,2> vy);
    void vtr_write_var(vtr_file_handle& fd,const std::string& name,FArray<double,3> vx,FArray<double,3> vy,FArray<double,3> vz);
    void vtr_close_file(vtr_file_handle& fd);
    void vtr_collect_file(vtr_file_handle& fd);
}
