#pragma once
// Language adapters only: Fortran bounds, column-major sections, records and formats.
#include <mpi.h>
#include <algorithm>
#include <array>
#include <cassert>
#include <cctype>
#include <exception>
#include <cmath>
#include <cstdint>
#include <ctime>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>
#include <map>
#include <cstring>
static_assert(sizeof(double)==8 && std::numeric_limits<double>::is_iec559,
    "The original files require IEEE binary64");
static_assert(sizeof(int)==4, "The original files require 32-bit integers");
inline constexpr int default_bound = std::numeric_limits<int>::min();
template<int N, class T> inline T f_ipow(T x) {
    if constexpr (N == 0) return T(1);
    else if constexpr (N == 1) return x;
    else {
        T half = f_ipow<N / 2>(x);
        if constexpr (N % 2) return half * half * x;
        else return half * half;
    }
}
struct Range {
    int lo,hi;
    Range(int l=default_bound,int h=default_bound):lo(l),hi(h) {
    }
};
template<class T,int R> class FArray {
    template<class,int> friend class FArray;
    std::shared_ptr<T[]> owner_;
    T* data_=nullptr;
    std::array<int,R> lo_{},hi_{};
    std::array<std::ptrdiff_t,R> stride_{};
    public:
    using value_type=T;
    FArray() {
        hi_.fill(-1);
    }
    explicit FArray(std::array<std::array<int,2>,R> b) {
        allocate(b);
    }
    FArray(std::array<std::array<int,2>,R> b,T v):FArray(b) {
        fill(v);
    }
    FArray(std::array<std::array<int,2>,R> b,std::initializer_list<T> v):FArray(b) {
        if(v.size()!=size()) throw std::runtime_error("array initializer shape");
        std::copy(v.begin(),v.end(),data_);
    }
    void allocate(std::array<std::array<int,2>,R> b) {
        std::size_t count=1;
        for(int d=0;d<R;++d) {
            lo_[d]=b[d][0];
            hi_[d]=b[d][1];
            stride_[d]=count;
            count*=std::max(0,hi_[d]-lo_[d]+1);
        }
        owner_.reset(new T[count](),std::default_delete<T[]>());
        data_=owner_.get();
    }
    void deallocate() {
        owner_.reset();
        data_=nullptr;
        hi_.fill(-1);
    }
    bool allocated() const {
        return data_!=nullptr;
    }
    std::size_t size() const {
        std::size_t n=1;
        for(int d=0;d<R;++d)n*=std::max(0,hi_[d]-lo_[d]+1);
        return n;
    }
    int lower(int d) const {
        return lo_[d];
    }
    int upper(int d) const {
        return hi_[d];
    }
    T* data() const {
        return data_;
    }
    bool contiguous() const {
        std::ptrdiff_t s=1;
        for(int d=0;d<R;++d){
            if(hi_[d]>lo_[d]&&stride_[d]!=s)return false;
            s*=hi_[d]-lo_[d]+1;
        }
        return true;
    }
    template<class... I> T& operator()(I... inds) const {
        static_assert(sizeof...(I)==R,"array rank");
        std::array<int,R> x{int(inds)...};
        std::ptrdiff_t p=0;
        for(int d=0;d<R;++d) {
#ifdef LMN_BOUNDS_CHECK
            if(x[d]<lo_[d]||x[d]>hi_[d])throw std::out_of_range("Fortran array subscript");
#endif
            p+=(x[d]-lo_[d])*stride_[d];
        }
        return data_[p];
    }
    T& flat(std::size_t n) const {
        if constexpr (R == 1) return data_[n * stride_[0]];
        if (contiguous()) return data_[n];
        std::ptrdiff_t p=0;
        for(int d=0;d<R;++d){
            auto extent=std::size_t(hi_[d]-lo_[d]+1);
            p+=(n%extent)*stride_[d];
            n/=extent;
        }
        return data_[p];
    }
    template <class F> void visit_blocks(std::size_t count, F copy) const {
        if (!count)
            return;
        if (contiguous()) {
            copy(data_, 0, count);
            return;
        }
        std::size_t run = stride_[0] == 1 ? std::size_t(hi_[0] - lo_[0] + 1) : 1;
        for (std::size_t n = 0; n < count; n += run)
            copy(&flat(n), n, std::min(run, count - n));
    }
    void fill(T v) const {
        if (contiguous()) std::fill_n(data_, size(), v);
        else for(std::size_t i=0;i<size();++i)flat(i)=v;
    }
    void rebase(std::array<std::array<int,2>,R> b) {
        for(int d=0;d<R;++d){
            lo_[d]=b[d][0];
            hi_[d]=b[d][1];
        }
    }
    template<class... S> auto section(S... ss) const {
        static_assert(sizeof...(S)==R,"section rank");
        constexpr int N=(0+...+(std::is_same_v<S,Range>?1:0));
        static_assert(N>0,"scalar sections use operator()");
        FArray<T,N> v;
        v.owner_=owner_;
        v.data_=data_;
        int d=0,n=0;
        auto add=[&](auto s) {
            using U=decltype(s);
            if constexpr(std::is_same_v<U,Range>) {
                int a=s.lo==default_bound?lo_[d]:s.lo,b=s.hi==default_bound?hi_[d]:s.hi;
#ifdef LMN_BOUNDS_CHECK
                if(a<lo_[d]||b>hi_[d])throw std::out_of_range("Fortran array section");
#endif
                v.data_+=(a-lo_[d])*stride_[d];
                v.lo_[n]=1;
                v.hi_[n]=b-a+1;
                v.stride_[n++]=stride_[d];
            }
            else {
                v.data_+=(int(s)-lo_[d])*stride_[d];
            }
            ++d;
        };
        (add(ss),...);
        return v;
    }
};
template<class T,int R,class F> inline void f_assign(FArray<T,R> a,F fn) {
    // Evaluate the complete RHS first, including overlapping Fortran sections.
    std::vector<T> values(a.size());
    for(std::size_t i=0;i<a.size();++i)values[i]=fn(i);
    if (a.contiguous()) std::copy(values.begin(), values.end(), a.data());
    else for(std::size_t i=0;i<a.size();++i)a.flat(i)=values[i];
}
template<class T> T* f_ptr(T& x) {
    return &x;
}
template<class T,int R> T* f_ptr(FArray<T,R> x) {
    if(!x.contiguous())throw std::runtime_error("noncontiguous asynchronous MPI buffer");
    return x.data();
}
template<class T> int f_mpi_send(T& v,int count,MPI_Datatype dt,int dest,int tag,MPI_Comm comm) {
    return MPI_Send(&v,count,dt,dest,tag,comm);
}
template<class T,int R> int f_mpi_send(FArray<T,R> a,int count,MPI_Datatype dt,int dest,int tag,MPI_Comm comm) {
    if(a.contiguous())return MPI_Send(a.data(),count,dt,dest,tag,comm);
    std::vector<T> packed(count);
    a.visit_blocks(count,[&](const T* p,std::size_t off,std::size_t n) {
        std::copy_n(p,n,packed.data()+off);
    });
    return MPI_Send(packed.data(),count,dt,dest,tag,comm);
}
template<class T> int f_mpi_recv(T& v,int count,MPI_Datatype dt,int src,int tag,MPI_Comm comm,MPI_Status& st) {
    return MPI_Recv(&v,count,dt,src,tag,comm,&st);
}
template<class T,int R> int f_mpi_recv(FArray<T,R> a,int count,MPI_Datatype dt,int src,int tag,MPI_Comm comm,MPI_Status& st) {
    if(a.contiguous())return MPI_Recv(a.data(),count,dt,src,tag,comm,&st);
    if(src==MPI_PROC_NULL)return MPI_Recv(nullptr,count,dt,src,tag,comm,&st);
    std::vector<T> packed(count);
    int err=MPI_Recv(packed.data(),count,dt,src,tag,comm,&st);
    a.visit_blocks(count,[&](T* p,std::size_t off,std::size_t n) {
        std::copy_n(packed.data()+off,n,p);
    });
    return err;
}
template<class A,class B> auto f_min(A a,B b){
    using T=std::common_type_t<A,B>;
    return std::min(T(a),T(b));
}
template<class A,class B,class... C> auto f_min(A a,B b,C... c){
    return f_min(f_min(a,b),c...);
}
template<class A,class B> auto f_max(A a,B b){
    using T=std::common_type_t<A,B>;
    return std::max(T(a),T(b));
}
template<class A,class B,class... C> auto f_max(A a,B b,C... c){
    return f_max(f_max(a,b),c...);
}
inline int f_mod(int a,int b){
    return a%b;
}
inline double f_mod(double a,double b){
    return std::fmod(a,b);
}
inline std::string f_trim(std::string s){
    auto n=s.find_last_not_of(' ');
    s.resize(n==std::string::npos?0:n+1);
    return s;
}
inline std::string f_adjustl(std::string s){
    auto n=s.find_first_not_of(' ');
    return n==std::string::npos?s:s.substr(n)+std::string(n,' ');
}
inline std::string f_fixed(std::string s,std::size_t n){
    s.resize(n,' ');
    return s;
}
inline void f_string_assign(std::string& s,std::string v,int n){
    s=f_fixed(v,n);
}
inline void f_substring_assign(std::string& s,int lo,int hi,std::string v){
    s.replace(lo-1,hi-lo+1,f_fixed(v,hi-lo+1));
}
inline std::string f_concat(const std::string& a,const std::string& b){
    return a+b;
}
using FValue=std::variant<int,double,std::string>;
inline void f_values(std::vector<FValue>& v,int x){
    v.emplace_back(x);
}
inline void f_values(std::vector<FValue>& v,double x){
    v.emplace_back(x);
}
inline void f_values(std::vector<FValue>& v,const std::string& x){
    v.emplace_back(x);
}
template<class T,int R> void f_values(std::vector<FValue>& v,FArray<T,R> a){
    for(std::size_t i=0;i<a.size();++i)f_values(v,a.flat(i));
}
std::string f_format(std::string fmt,const std::vector<FValue>& values);
void f_write(int unit,const std::string& fmt,const std::vector<FValue>& values);
void f_open(int unit,const std::string& filename,const std::string& status,const std::string& form,const std::string& position);
void f_close(int unit);
std::fstream& f_stream(int unit);
struct NmlTarget {
    std::vector<std::pair<int,int>> bounds;
    std::function<void(std::size_t,const std::string&)> set;
};
inline double nml_double(std::string s) {
    for(char& c:s)if(c=='d'||c=='D')c='e';
    return std::stod(s);
}
template<class T> void nml_set(T& x,const std::string& s) {
    if constexpr(std::is_integral_v<T>)x=static_cast<T>(nml_double(s));
    else x=nml_double(s);
}
template<class T> NmlTarget nml_target(T& x){
    return {{},[&x](std::size_t,const std::string& s){
        nml_set(x,s);
    }};
}
template<class T,int R> NmlTarget nml_target(FArray<T,R> x){
    NmlTarget t;
    for(int d=0;d<R;++d)t.bounds.push_back({x.lower(d),x.upper(d)});
    t.set=[x](std::size_t i,const std::string& s){
        nml_set(x.flat(i),s);
    };
    return t;
}
void f_read_namelist(int unit,const std::string& group,const std::map<std::string,NmlTarget>& targets);
class BinaryRecord {
    int unit_;
    bool output_;
    std::vector<char> bytes_;
    std::size_t offset_=0;
    public:
    BinaryRecord(int unit,bool output);
    ~BinaryRecord() noexcept(false);
    template<class T> void write(const T& v){
        static_assert(std::is_arithmetic_v<T>);
        const char* p=reinterpret_cast<const char*>(&v);
        bytes_.insert(bytes_.end(),p,p+sizeof(T));
    }
    template <class T> void write(const T *values, std::size_t count) {
        static_assert(std::is_arithmetic_v<T>);
        const char *p = reinterpret_cast<const char *>(values);
        bytes_.insert(bytes_.end(), p, p + sizeof(T) * count);
    }
    template<class T> void read(T& v){
        static_assert(std::is_arithmetic_v<T>);
        if(offset_+sizeof(T)>bytes_.size())throw std::runtime_error("truncated Fortran record");
        std::memcpy(&v,bytes_.data()+offset_,sizeof(T));
        offset_+=sizeof(T);
    }
};
