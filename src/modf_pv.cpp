// Translation of modf_pv.F90, originally vtr_mod by Jalel Chergui (LIMSI-CNRS),
// with the lmn3d modifications by Xia Shuning. Same XML fields and Float32 data.
#include "modf_pv.hpp"
namespace modf_pv {
    namespace {
        void handle_error(const std::string& name, const std::string& message) {
            std::cout << "\n   *** Error *** " << name << ": " << message << "\n\n";
        }
        void handle_warning(const std::string& name, const std::string& message) {
            std::cout << "\n   *** Warning *** " << name << ": " << message << "\n\n";
        }
        void handle_info(const std::string& name, const std::string& message) {
            std::cout << "\n   *** info *** " << name << ": " << message << "\n\n";
        }
        template<int R> void check_shape(const vtr_file_handle& fd, FArray<double,R> field, const std::string& label) {
            bool matches = field.upper(0)-field.lower(0)+1 == fd.ni &&
                field.upper(1)-field.lower(1)+1 == fd.nj;
            if constexpr (R == 3) {
                matches = matches && field.upper(2)-field.lower(2)+1 == fd.nk;
            }
            if (!matches) {
                handle_warning("vtr_write_var", "incompatible " + label + " and mesh sizes");
            }
        }
        std::string rank_string(int rank) {
            std::ostringstream out;
            out << std::setw(3) << std::setfill('0') << rank;
            return out.str();
        }
        void begin_data(vtr_file_handle& fd,const std::string& name,int components) {
            fd.file << "    <DataArray type=\"Float32\" Name=\"" << f_trim(f_adjustl(name))
                << "\" NumberOfComponents=\"" << components << "\" format=\"ascii\">\n";
        }
        void end_data(vtr_file_handle& fd) {
            fd.file << "\n    </DataArray>\n";
        }
        template<class F> void write_data(vtr_file_handle& fd,const std::string& name,int components,std::size_t count,F value) {
            begin_data(fd,name,components);
            for(std::size_t i=0;i<count;++i) {
                fd.file << ' ' << std::setprecision(9) << static_cast<float>(value(i));
            }
            end_data(fd);
        }
        void mesh_header(vtr_file_handle& fd) {
            fd.file << " <RectilinearGrid WholeExtent=\"1 " << fd.ni << " 1 " << fd.nj << " 1 " << fd.nk << "\">\n"
                << "  <Piece Extent=\"1 " << fd.ni << " 1 " << fd.nj << " 1 " << fd.nk << "\">\n"
                << "   <Coordinates>\n";
        }
    }
    void vtr_open_file(const std::string& prefix,int proc_rank,int num_procs,vtr_file_handle& fd) {
        fd.prefix=f_trim(prefix);
        fd.rank=proc_rank;
        fd.procs=num_procs;
        fd.file.open(fd.prefix+(proc_rank<0?"":"_"+rank_string(proc_rank))+".vtr",std::ios::trunc);
        if(!fd.file) {
            throw std::runtime_error("vtr_open_file: cannot open "+fd.prefix);
        }
        fd.file << "<VTKFile type=\"RectilinearGrid\" version=\"0.1\" format=\"ascii\">\n";
    }
    void vtr_open_file(const std::string& prefix,vtr_file_handle& fd) {
        vtr_open_file(prefix,-1,1,fd);
    }
    void vtr_write_mesh_2d(vtr_file_handle& fd,FArray<double,1> x,FArray<double,1> y) {
        fd.ni=int(x.size());
        fd.nj=int(y.size());
        fd.nk=1;
        mesh_header(fd);
        write_data(fd,"X_COORDINATES",1,x.size(),[&](auto i){
            return x.flat(i);
        });
        write_data(fd,"Y_COORDINATES",1,y.size(),[&](auto i){
            return y.flat(i);
        });
        write_data(fd,"Z_COORDINATES",1,1,[](auto){
            return 0.;
        });
        fd.file << "   </Coordinates>\n   <PointData>\n";
    }
    void vtr_write_mesh_3d(vtr_file_handle& fd,FArray<double,1> x,FArray<double,1> y,FArray<double,1> z) {
        fd.ni=int(x.size());
        fd.nj=int(y.size());
        fd.nk=int(z.size());
        mesh_header(fd);
        write_data(fd,"X_COORDINATES",1,x.size(),[&](auto i){
            return x.flat(i);
        });
        write_data(fd,"Y_COORDINATES",1,y.size(),[&](auto i){
            return y.flat(i);
        });
        write_data(fd,"Z_COORDINATES",1,z.size(),[&](auto i){
            return z.flat(i);
        });
        fd.file << "   </Coordinates>\n   <PointData>\n";
    }
    void vtr_write_scalar_2d(vtr_file_handle& fd,const std::string& name,FArray<double,2> field) {
        check_shape(fd, field, "FIELD");
        write_data(fd,name,1,field.size(),[&](auto i){
            return field.flat(i);
        });
    }
    void vtr_write_scalar_3d(vtr_file_handle& fd,const std::string& name,FArray<double,3> field) {
        check_shape(fd, field, "FIELD");
        write_data(fd,name,1,field.size(),[&](auto i){
            return field.flat(i);
        });
    }
    void vtr_write_vector_2d(vtr_file_handle& fd,const std::string& name,FArray<double,2> vx,FArray<double,2> vy) {
        check_shape(fd, vx, "vx component");
        check_shape(fd, vy, "vy component");
        write_data(fd,name,3,vx.size()*3,[&](auto i){
            return i%3==0?vx.flat(i/3):i%3==1?vy.flat(i/3):0.;
        });
        write_data(fd,"X_"+name,1,vx.size(),[&](auto i){
            return vx.flat(i);
        });
        write_data(fd,"Y_"+name,1,vy.size(),[&](auto i){
            return vy.flat(i);
        });
    }
    void vtr_write_vector_3d(vtr_file_handle& fd,const std::string& name,FArray<double,3> vx,FArray<double,3> vy,FArray<double,3> vz) {
        check_shape(fd, vx, "vx component");
        check_shape(fd, vy, "vy component");
        check_shape(fd, vz, "vz component");
        write_data(fd,name,3,vx.size()*3,[&](auto i){
            return i%3==0?vx.flat(i/3):i%3==1?vy.flat(i/3):vz.flat(i/3);
        });
        write_data(fd,"X_"+name,1,vx.size(),[&](auto i){
            return vx.flat(i);
        });
        write_data(fd,"Y_"+name,1,vy.size(),[&](auto i){
            return vy.flat(i);
        });
        write_data(fd,"Z_"+name,1,vz.size(),[&](auto i){
            return vz.flat(i);
        });
    }
    void vtr_write_mesh(vtr_file_handle& fd, FArray<double,1> x, FArray<double,1> y) {
        vtr_write_mesh_2d(fd, x, y);
    }
    void vtr_write_mesh(vtr_file_handle& fd, FArray<double,1> x, FArray<double,1> y, FArray<double,1> z) {
        vtr_write_mesh_3d(fd, x, y, z);
    }
    void vtr_write_var(vtr_file_handle& fd, const std::string& name, FArray<double,2> field) {
        vtr_write_scalar_2d(fd, name, field);
    }
    void vtr_write_var(vtr_file_handle& fd, const std::string& name, FArray<double,3> field) {
        vtr_write_scalar_3d(fd, name, field);
    }
    void vtr_write_var(vtr_file_handle& fd, const std::string& name, FArray<double,2> vx, FArray<double,2> vy) {
        vtr_write_vector_2d(fd, name, vx, vy);
    }
    void vtr_write_var(vtr_file_handle& fd, const std::string& name, FArray<double,3> vx, FArray<double,3> vy, FArray<double,3> vz) {
        vtr_write_vector_3d(fd, name, vx, vy, vz);
    }
    void vtr_close_file(vtr_file_handle& fd) {
        if(fd.file.is_open()) {
            fd.file << "   </PointData>\n  </Piece>\n </RectilinearGrid>\n</VTKFile>\n";
            fd.file.close();
        }
        else {
            handle_warning("vtr_close_file", "No such file to close. Please, check file descriptor.");
        }
    }
    void vtr_collect_file(vtr_file_handle& fd) {
        // The Fortran module-local iproc remains zero (the open routine shadows it),
        // so each rank writes the same collection. Preserve that behavior.
        std::ofstream out(fd.prefix+".pvd",std::ios::trunc);
        if(!out) {
            throw std::runtime_error("vtr_collect_file: cannot open "+fd.prefix);
        }
        out << "<?xml version=\"1.0\"?>\n<VTKFile type=\"Collection\" version=\"0.1\" format=\"ascii\">\n <Collection>\n";
        std::string base=std::filesystem::path(fd.prefix).filename().string();
        if(fd.procs==1) {
            out << "  <DataSet timestep=\"\" part=\"0\" file=\"" << base << ".vtr\"/>\n";
        }
        else {
            for(int k=0;k<fd.procs;++k) {
                auto rank=rank_string(k);
                out << "  <DataSet timestep=\"\" part=\"" << rank << "\" file=\"" << base << '_' << rank << ".vtr\"/>\n";
            }
        }
        out << " </Collection>\n</VTKFile>\n";
    }
}
