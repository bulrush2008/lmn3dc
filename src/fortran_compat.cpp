#include "fortran_compat.hpp"
namespace {
    std::map<int,std::unique_ptr<std::fstream>> units;
    std::string lower(std::string s){
        for(char& c:s)c=std::tolower(static_cast<unsigned char>(c));
        return s;
    }
    std::string trim_ws(std::string s){
        auto a=s.find_first_not_of(" \r\n\t");
        if(a==std::string::npos)return "";
        auto b=s.find_last_not_of(" \r\n\t");
        return s.substr(a,b-a+1);
    }
    std::vector<std::string> csv(std::string s){
        std::vector<std::string> v;
        std::stringstream ss(s);
        std::string t;
        while(std::getline(ss,t,','))if(!trim_ws(t).empty())v.push_back(trim_ws(t));
        return v;
    }
    std::string pad(std::string s,int w){
        if(w==0)return s;
        if(int(s.size())>w)return std::string(w,'*');
        return std::string(w-s.size(),' ')+s;
    }
    double num(const FValue& v){
        return std::visit([](const auto& x)->double{
            using T=std::decay_t<decltype(x)>;
            if constexpr(std::is_same_v<T,std::string>)return std::stod(x);
            else return x;
        },v);
    }
    std::string text(const FValue& v){
        return std::visit([](const auto& x)->std::string{
            using T=std::decay_t<decltype(x)>;
            if constexpr(std::is_same_v<T,std::string>)return x;
            else{
                std::ostringstream o;
                o<<std::setprecision(17)<<x;
                return o.str();
            }
        },v);
    }
}
std::fstream& f_stream(int unit){
    auto it=units.find(unit);
    if(it==units.end())throw std::runtime_error("unopened file unit "+std::to_string(unit));
    return *it->second;
}
void f_open(int unit,const std::string& filename,const std::string& status,const std::string& form,const std::string& position){
    auto mode=std::ios::in|std::ios::out;
    if(form=="unformatted")mode|=std::ios::binary;
    if(status=="replace")mode|=std::ios::trunc;
    if(position=="append")mode|=std::ios::app;
    auto f=std::make_unique<std::fstream>(f_trim(filename),mode);
    if(!*f)throw std::runtime_error("cannot open "+f_trim(filename));
    units[unit]=std::move(f);
}
void f_close(int unit){
    units.erase(unit);
}
std::string f_format(std::string fmt,const std::vector<FValue>& values){
    std::string out;
    std::size_t vi=0;
    if(fmt=="*"){
        for(auto& v:values){
            out+=' ';
            out+=text(v);
        }
        return out;
    }
    fmt=lower(fmt);
    std::regex field(R"((\d*)([aifedx])\s*(\d*)(?:\.(\d+))?(?:e(\d+))?)");
    for(auto it=std::sregex_iterator(fmt.begin(),fmt.end(),field);it!=std::sregex_iterator();++it){
        auto m=*it;
        int reps=m[1].str().empty()?1:std::stoi(m[1]);
        char kind=m[2].str()[0];
        int w=m[3].str().empty()?0:std::stoi(m[3]);
        int digits=m[4].str().empty()?0:std::stoi(m[4]);
        int ed=m[5].str().empty()?2:std::stoi(m[5]);
        if(kind=='x'){
            out+=std::string(reps,' ');
            continue;
        }
        for(int r=0;r<reps&&vi<values.size();++r){
            const auto& v=values[vi++];
            std::string s;
            if(kind=='a'){
                s=text(v);
                if(w){
                    if(int(s.size())>w)s.resize(w);
                    else s=pad(s,w);
                }
            }
            else if(kind=='i'){
                int n=int(num(v));
                s=std::to_string(std::abs(n));
                if(int(s.size())<digits)s=std::string(digits-s.size(),'0')+s;
                if(n<0)s='-'+s;
                s=pad(s,w);
            }
            else if(kind=='f'){
                std::ostringstream o;
                o<<std::fixed<<std::setprecision(digits)<<num(v);
                s=pad(o.str(),w);
            }
            else {
                double x=num(v);
                int ex=0;
                double mant=0;
                if(std::isfinite(x)&&x!=0){
                    ex=int(std::floor(std::log10(std::abs(x))))+1;
                    mant=std::abs(x)/std::pow(10.,ex);
                    if(std::round(mant*std::pow(10.,digits))>=std::pow(10.,digits)){
                        mant/=10;
                        ++ex;
                    }
                }
                std::ostringstream o;
                if(std::signbit(x))o<<'-';
                o<<std::fixed<<std::setprecision(digits)<<mant;
                std::string es=std::to_string(std::abs(ex));
                if(int(es.size())<ed)es=std::string(ed-es.size(),'0')+es;
                s=pad(o.str()+(kind=='d'?"D":"E")+(ex<0?"-":"+")+es,w);
            }
            out+=s;
        }
    }
    return out;
}
void f_write(int unit,const std::string& fmt,const std::vector<FValue>& values){
    auto s=f_format(fmt,values);
    if(unit==6)std::cout<<s<<'\n';
    else f_stream(unit)<<s<<'\n';
}
void f_read_namelist(int unit,const std::string& group,const std::map<std::string,NmlTarget>& targets){
    auto& f=f_stream(unit);
    std::string contents,line;
    while(std::getline(f,line)){
        auto p=line.find('!');
        contents+=line.substr(0,p)+'\n';
    }
    contents=lower(contents);
    auto start=contents.find('&'+lower(group));
    if(start==std::string::npos)throw std::runtime_error("namelist group missing: "+group);
    start+=group.size()+1;
    auto end=contents.find('/',start);
    contents=contents.substr(start,end-start);
    std::regex assignment(R"(([a-z_]\w*)\s*(\([^)]*\))?\s*=)");
    std::vector<std::smatch> matches;
    for(auto it=std::sregex_iterator(contents.begin(),contents.end(),assignment);it!=std::sregex_iterator();++it)matches.push_back(*it);
    for(std::size_t m=0;m<matches.size();++m){
        auto match=matches[m];
        auto found=targets.find(match[1]);
        if(found==targets.end())throw std::runtime_error("unknown namelist key "+match[1].str());
        const auto& t=found->second;
        auto p=match.position()+match.length();
        auto q=m+1<matches.size()?matches[m+1].position():std::ptrdiff_t(contents.size());
        std::vector<std::string> vals;
        for(auto v:csv(contents.substr(p,q-p))){
            auto star=v.find('*');
            if(star==std::string::npos)vals.push_back(v);
            else {
                int n=std::stoi(v.substr(0,star));
                for(int i=0;i<n;++i)vals.push_back(v.substr(star+1));
            }
        }
        std::vector<std::vector<int>> indices;
        auto sel=match[2].str();
        auto parts=sel.empty()?std::vector<std::string>{}:csv(sel.substr(1,sel.size()-2));
        for(std::size_t d=0;d<t.bounds.size();++d){
            int a=t.bounds[d].first,b=t.bounds[d].second;
            if(d<parts.size()){
                auto colon=parts[d].find(':');
                if(colon==std::string::npos)a=b=std::stoi(parts[d]);
                else{
                    auto l=trim_ws(parts[d].substr(0,colon)),r=trim_ws(parts[d].substr(colon+1));
                    if(!l.empty())a=std::stoi(l);
                    if(!r.empty())b=std::stoi(r);
                }
            }
            if(a<t.bounds[d].first||b>t.bounds[d].second||b<a)throw std::runtime_error("namelist array index");
            std::vector<int> idx;
            for(int i=a;i<=b;++i)idx.push_back(i);
            indices.push_back(idx);
        }
        std::size_t count=1;
        for(auto& idx:indices)count*=idx.size();
        if(vals.size()>count)throw std::runtime_error("too many namelist values");
        for(std::size_t i=0;i<vals.size();++i){
            std::size_t a=i,offset=0,stride=1;
            for(std::size_t d=0;d<indices.size();++d){
                offset+=(indices[d][a%indices[d].size()]-t.bounds[d].first)*stride;
                a/=indices[d].size();
                stride*=t.bounds[d].second-t.bounds[d].first+1;
            }
            if(!vals[i].empty())t.set(offset,vals[i]);
        }
    }
}
BinaryRecord::BinaryRecord(int unit,bool output):unit_(unit),output_(output){
    if(!output){
        std::int32_t len=0;
        auto& f=f_stream(unit);
        f.read(reinterpret_cast<char*>(&len),4);
        if(!f||len<0)throw std::runtime_error("invalid Fortran record marker");
        bytes_.resize(len);
        f.read(bytes_.data(),len);
        std::int32_t tail=0;
        f.read(reinterpret_cast<char*>(&tail),4);
        if(!f||tail!=len)throw std::runtime_error("Fortran record marker mismatch");
    }
}
BinaryRecord::~BinaryRecord() noexcept(false){
    if(output_){
        if(bytes_.size()>std::size_t(std::numeric_limits<std::int32_t>::max()))throw std::runtime_error("record exceeds supported 2 GiB limit");
        auto n=std::int32_t(bytes_.size());
        auto& f=f_stream(unit_);
        f.write(reinterpret_cast<char*>(&n),4);
        f.write(bytes_.data(),n);
        f.write(reinterpret_cast<char*>(&n),4);
        if(!f)throw std::runtime_error("record write failed");
    }
    else if(offset_!=bytes_.size()&&std::uncaught_exceptions()==0)throw std::runtime_error("Fortran record size mismatch");
}
