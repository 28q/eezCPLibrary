// Optionally pin the old header: -DEEZ_WM_EXPORT_REFERENCE_HEADER='"path/to/old.hpp"'
#ifdef EEZ_WM_EXPORT_REFERENCE_HEADER
#define eez eez_reference
#include EEZ_WM_EXPORT_REFERENCE_HEADER
#undef eez
#endif
#include "../fast/data-structure/DynamicWaveletMatrix.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <numeric>
#include <random>
#include <string>
#include <vector>
namespace {
using U=std::uint64_t;
using Clock=std::chrono::steady_clock;
double cpu(){timespec x{};if(clock_gettime(CLOCK_THREAD_CPUTIME_ID,&x)!=0)std::abort();return x.tv_sec*1000.0+x.tv_nsec*1e-6;}
struct Mark{Clock::time_point wall;double cpu;};
Mark mark(){return {Clock::now(),cpu()};}
struct Timing{double build,setup,body,wall;U digest;};
U mix(U u,U x){return (u^(x+0x9e3779b97f4a7c15ULL+(u<<6)+(u>>2)))*0x100000001b3ULL;}
template<class T>struct Edit{int index;T value;};
template<class Index,bool Packed>
Timing run(const std::vector<typename Index::value_type>& a,const std::vector<typename Index::value_type>& expected,
           const std::vector<Edit<typename Index::value_type>>& edits,const std::vector<int>& ids,const std::string& mode,int traversals){
    const Mark start=mark();Index w(a);const auto built=mark();
    for(const auto& e:edits)w.set(e.index,e.value);
    if(mode=="binary")w.prepare_queries();
    if(mode=="refreshed")w.prepare_quad_queries();
    const auto ready=mark();double t=0;U digest=0x2476fd8ad1dbce3ULL;
    for(int i=0;i<traversals;++i){
        const auto from=mark();
        auto out=[&]{if constexpr(Packed)return w.to_vector();else return w.access_many(ids);}();
        const auto done=mark();t+=done.cpu-from.cpu;
        if(out!=expected){std::fputs("export output mismatch\n",stderr);std::abort();}
        for(auto v:out)digest=mix(digest,U(v));
    }
    const auto finish=mark();
    return {built.cpu-start.cpu,ready.cpu-built.cpu,t,std::chrono::duration<double,std::milli>(finish.wall-start.wall).count(),digest};
}
double median(std::vector<double> v){std::sort(v.begin(),v.end());return v[v.size()/2];}
template<class T,int W>
void bench(int n,int distribution,const std::string& mode,int traversals,int rounds){
    constexpr U mask=~U(0)>>(64-W);
    std::mt19937_64 g(5167u+W+41*U(n)+113*U(distribution));
    auto sample=[&](){
        const auto x=g()&mask;
        if(distribution==1)return T(x&31);
        if(distribution==2)return T(mask);
        if(distribution==3)return T(x%17?0:mask);
        if(distribution==4)return T((x&255)|(mask&~U(2047)));
        return T(x);
    };
    std::vector<T> a(n);for(auto& x:a)x=sample();auto ref=a;
    std::vector<Edit<T>> edits;
    if(mode!="fresh"){
        for(int i=0;i<std::min(1001,n);++i){const int j=int(g()%n);const auto x=T(i==0?(U(ref[j])^1U):sample());
            edits.push_back({j,x});ref[j]=x;}
    }
    std::vector<int> ids(n);std::iota(ids.begin(),ids.end(),0);
    using New=eez::DynamicWaveletMatrix<T,W>;
#ifdef EEZ_WM_EXPORT_REFERENCE_HEADER
    using Old=eez_reference::DynamicWaveletMatrix<T,W>;
#else
    using Old=New;
#endif
    std::array<std::vector<Timing>,2> rows;
    std::vector<double> ratios;
    for(int r=0;r<rounds;++r){
        Timing a0{},a1{};
        if(r&1){a1=run<New,true>(a,ref,edits,ids,mode,traversals);a0=run<Old,false>(a,ref,edits,ids,mode,traversals);}
        else{a0=run<Old,false>(a,ref,edits,ids,mode,traversals);a1=run<New,true>(a,ref,edits,ids,mode,traversals);}
        if(a0.digest!=a1.digest)std::abort();
        rows[0].push_back(a0);rows[1].push_back(a1);ratios.push_back(a0.body/a1.body);
        std::fprintf(stderr,"raw n=%d W=%d d=%d %s i=%d cpu %.6f→%.6f wall %.6f→%.6f digest=%016llx\n",
            n,W,distribution,mode.c_str(),r,a0.body,a1.body,a0.wall,a1.wall,static_cast<unsigned long long>(a0.digest));
    }
    auto med=[&](int a,auto field){std::vector<double> v;for(auto x:rows[a])v.push_back(x.*field);return median(v);};
    std::printf("n=%d W=%d d=%d %s q=%d body %.5f→%.5f ms (paired %.3fx) build %.3f→%.3f prep %.3f→%.3f\n",n,W,distribution,mode.c_str(),traversals,
        med(0,&Timing::body),med(1,&Timing::body),median(ratios),med(0,&Timing::build),med(1,&Timing::build),med(0,&Timing::setup),med(1,&Timing::setup));
}
}
int main(int argc,char**argv){
    if(argc!=7)return 2;
    const int n=std::atoi(argv[1]),w=std::atoi(argv[2]),d=std::atoi(argv[3]),q=std::atoi(argv[5]),r=std::atoi(argv[6]);
    const std::string mode(argv[4]);
    if(n<=0||d<0||d>4||q<=0||r<=0)return 2;
    if(mode!="fresh"&&mode!="mutable"&&mode!="binary"&&mode!="refreshed")return 2;
    if(w==9)bench<std::uint32_t,9>(n,d,mode,q,r);
    else if(w==31)bench<std::int32_t,31>(n,d,mode,q,r);
    else if(w==64)bench<std::uint64_t,64>(n,d,mode,q,r);
    else return 2;
}
