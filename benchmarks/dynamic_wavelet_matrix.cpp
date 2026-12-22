// Build this file normally to benchmark the current header. For a paired run,
// pass -DEEZ_WM_COMPARE_BASELINE='"/absolute/path/to/old-header.hpp"'.
#ifdef EEZ_WM_COMPARE_BASELINE
#define eez eez_old
#include EEZ_WM_COMPARE_BASELINE
#undef eez
#endif
#include "fast/data-structure/DynamicWaveletMatrix.hpp"
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <array>
#include <limits>
#include <random>
#include <string>
#include <vector>
namespace {
using Tick=std::chrono::steady_clock;
using U=std::uint64_t;
struct Report{double build,prepare,body,cpubuild,cpuprep,cpubody;U checksum;};
std::chrono::nanoseconds cpu(){
#ifdef CLOCK_THREAD_CPUTIME_ID
    std::timespec t{};
    if(clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t)!=0)std::abort();
    return std::chrono::seconds(t.tv_sec)+std::chrono::nanoseconds(t.tv_nsec);
#else
    const auto ticks=std::clock();
    if(ticks==std::clock_t(-1))std::abort();
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::duration<double>(double(ticks)/CLOCKS_PER_SEC));
#endif
}
double cm(std::chrono::nanoseconds a,std::chrono::nanoseconds b){
    return std::chrono::duration<double,std::milli>(b-a).count();
}
enum class Op{freq,less,kth,rank,nbr,get,many,insert,erase,set};
template<class T> struct Query{Op op;int l,r,k;T x,y;std::uint32_t seed;};
U mix(U a,U b){return (a^(b+0x9e3779b97f4a7c15ULL+(a<<6)+(a>>2)))*0x100000001b3ULL;}
double ms(Tick::time_point a,Tick::time_point b){return std::chrono::duration<double,std::milli>(b-a).count();}
template<template<class,int> class Matrix,class T,int W> Report run(int n,int q,const std::string& mode,int distribution){
    const U top=~U(0)>>(64-W);
    std::mt19937_64 g(0x615c196b34a1bf2fULL+11*n+67*q+W+549*distribution);
    const auto value=[&]()->T{
        const U u=g()&top;
        if(distribution==1)return T(u&31U);
        if(distribution==2)return T(u%17==0?top:0);
        if(distribution==3)return T((u&255U)|(top^(top>>2)));
        if(distribution==4)return T(u%13?0:u);
        return T(u);
    };
    std::vector<T> a(n);
    for(auto& x:a)x=value();
    if(distribution==5)std::sort(a.begin(),a.end());
    std::vector<Query<T>> commands;
    commands.reserve(q);
    auto m=n;
    for(int i=0;i<q;++i){
        if(mode=="build")break;
        unsigned code=unsigned(g()%100);
        auto near=[&](int l){return std::min(m,l+1+int(g()%128));};
        int l=int(g()%unsigned(m)),r=1+int(g()%unsigned(m));
        if(l>=r)std::swap(l,r);
        if(l==r){if(l==m)--l;else ++r;}
        if(i%17==0){l=0;r=m;}
        if(i%23==0&&l<m)r=l+1;
        if(mode=="local"||mode=="tiny")r=near(l);
        const auto pairq=[&](Op op,T x,T y){
            commands.push_back({op,l,r,int(g()%unsigned(r-l)),x,y,std::uint32_t(g())});
        };
        if(mode=="mixed"||mode=="local"||mode=="tiny"||mode=="edit"){
            const bool editing=mode=="edit";
            if(code<12&&(m<n+22000)) {
                const int at=i%8==0?m:i%8==1?0:int(g()%(unsigned(m)+1));
                commands.push_back({Op::insert,at,0,0,value(),0,0});++m;continue;
            }
            if(code<24&&m>std::max(1,n/3)) {
                int at=i%8==1?m-1:i%8==2?0:int(g()%unsigned(m));
                commands.push_back({Op::erase,at,0,0,0,0,0});--m;continue;
            }
            if(editing||code<54){
                commands.push_back({Op::set,int(g()%unsigned(m)),0,0,value(),0,0});continue;
            }
            Op op=code<66?Op::kth:code<76?Op::freq:code<85?Op::rank:code<92?Op::nbr:Op::get;
            T x=value(),y=value();
            if(x>y)std::swap(x,y);
            pairq(op,x,y);
        }else if(mode=="rf_common"){
            const U keep=top&(top<<6),u=g()&keep;
            T x=T(u|(g()&63U&top)),y=T(u|(g()&63U&top));
            if(x>y)std::swap(x,y);
            pairq(Op::freq,x,y);
        }else if(mode=="rf_far"){
            T x=T(g()&(top>>1)),y=T((g()&(top>>1))|(top^(top>>1)));
            pairq(Op::freq,x,y);
        }else if(mode=="rf_single"){
            pairq(Op::less,value(),0);
        }else if(mode=="nbr"){
            pairq(Op::nbr,value(),0);
        }else if(mode=="many"){
            pairq(Op::many,0,0);
        }else if(mode=="single"){
            pairq(Op::get,0,0);
        }else if(mode=="kth"){
            pairq(Op::kth,0,0);
        }else if(mode=="binary"||mode=="mutable"||mode=="rebuild"){
            const auto op=i%5==0?Op::kth:i%5==1?Op::less:i%5==2?Op::freq:i%5==3?Op::rank:Op::nbr;
            T x=value(),y=value();if(x>y)std::swap(x,y);
            pairq(op,x,y);
        }else std::abort();
    }
    const auto start=Tick::now();
    const auto c_start=cpu();
    Matrix<T,W> wf(a);
    const auto c_built=cpu();const auto built=Tick::now();
    if(mode=="binary"||mode=="mutable"||mode=="rebuild"){
        const auto t=T(U(a[n/2])^1U);
        wf.set(n/2,t);wf.set(n/2,a[n/2]);
        if(mode=="binary")wf.prepare_queries();
        if(mode=="rebuild")wf.prepare_quad_queries();
    }
    const auto c_prepared=cpu();const auto prepared=Tick::now();
    U out=0x5f0adbe7ddf23b9bULL;
    if(mode=="build"){
        out=mix(out,U(wf.size()));
        for(int i=0;i<83;++i)out=mix(out,U(wf.access((i*22409)%n)));
    }
    for(const auto& c:commands){
        switch(c.op){
        case Op::freq:out=mix(out,wf.range_freq(c.l,c.r,c.x,c.y));break;
        case Op::less:out=mix(out,wf.range_freq(c.l,c.r,c.x));break;
        case Op::kth:{auto v=wf.kth_smallest_with_count(c.l,c.r,c.k);out=mix(mix(mix(out,U(v.value)),unsigned(v.less)),unsigned(v.equal));break;}
        case Op::rank:{auto v=wf.rank_all(c.l,c.r,c.x);out=mix(mix(out,v.equal),v.less);break;}
        case Op::nbr:{auto v=wf.neighbors(c.l,c.r,c.x);out=mix(out,v.previous?U(*v.previous):0x749);out=mix(out,v.next?U(*v.next):0x3e5);break;}
        case Op::get:out=mix(out,U(wf.access(c.l)));break;
        case Op::many:{
            int ids[17];T vals[17];auto d=c.seed;
            for(auto& xi:ids){d=d*1664525U+1013904223U;xi=int(d%unsigned(n));}
            wf.access_many(ids,17,vals);for(auto v:vals)out=mix(out,U(v));break;}
        case Op::insert:wf.insert(c.l,c.x);out=mix(out,wf.size());break;
        case Op::erase:out=mix(out,U(wf.erase(c.l)));break;
        case Op::set:out=mix(out,U(wf.set(c.l,c.x)));break;
        }
    }
    const auto c_done=cpu();const auto done=Tick::now();
    return {ms(start,built),ms(built,prepared),ms(prepared,done),cm(c_start,c_built),cm(c_built,c_prepared),cm(c_prepared,c_done),out};
}
}
template<template<class,int> class M>
Report bench(int w,int n,int q,const std::string& mode,int d){
 switch(w){
 case 9:return run<M,std::uint32_t,9>(n,q,mode,d);
 case 16:return run<M,std::uint32_t,16>(n,q,mode,d);
 case 31:return run<M,std::int32_t,31>(n,q,mode,d);
 case 64:return run<M,std::uint64_t,64>(n,q,mode,d);
 }
 std::abort();
}
double median(std::vector<double> a){std::sort(a.begin(),a.end());return a[a.size()/2];}
int main(int argc,char** argv){
    if(argc!=7){std::fprintf(stderr,"mode N Q width distribution repetitions\n");return 1;}
    const auto mode=std::string(argv[1]);
    const int n=std::atoi(argv[2]),q=std::atoi(argv[3]),w=std::atoi(argv[4]),d=std::atoi(argv[5]),reps=std::atoi(argv[6]);
    if(n<=0||q<0||reps<=0)return 2;
#ifdef EEZ_WM_COMPARE_BASELINE
    std::array<std::vector<Report>,2> results;
    for(int rep=0;rep<reps;++rep){
        std::array<Report,2> row{};
        if(rep%2){
            row[1]=bench<eez::DynamicWaveletMatrix>(w,n,q,mode,d);
            row[0]=bench<eez_old::DynamicWaveletMatrix>(w,n,q,mode,d);
        }else{
            row[0]=bench<eez_old::DynamicWaveletMatrix>(w,n,q,mode,d);
            row[1]=bench<eez::DynamicWaveletMatrix>(w,n,q,mode,d);
        }
        if(row[0].checksum!=row[1].checksum){std::fprintf(stderr,"CHECKSUM MISMATCH %s\n",mode.c_str());std::abort();}
        for(int x=0;x<2;++x){
            auto r=row[x];results[x].push_back(r);
            std::fprintf(stderr,"# %s %d %d %d %d %d %d cpu=%.5f+%.5f+%.5f wall=%.5f+%.5f+%.5f sum=%016llx\n",
                mode.c_str(),n,q,w,d,rep,x,r.cpubuild,r.cpuprep,r.cpubody,r.build,r.prepare,r.body,
                static_cast<unsigned long long>(r.checksum));
        }
    }
    std::printf("%s/%d/%d/%d/%d",mode.c_str(),n,q,w,d);
    std::vector<double> cpu_ratios,wall_ratios;
    for(int i=0;i<reps;++i){
      const auto a=results[0][i],b=results[1][i];
      cpu_ratios.push_back((a.cpubuild+a.cpuprep+a.cpubody)/(b.cpubuild+b.cpuprep+b.cpubody));
      wall_ratios.push_back((a.build+a.prepare+a.body)/(b.build+b.prepare+b.body));
    }
    for(int x=0;x<2;++x){
       std::vector<double> b,p,t,cpu_total,wall_total;
       for(auto r:results[x]){
           b.push_back(r.cpubuild);p.push_back(r.cpuprep);t.push_back(r.cpubody);
           cpu_total.push_back(r.cpubuild+r.cpuprep+r.cpubody);wall_total.push_back(r.build+r.prepare+r.body);
       }
       std::printf(" %s cpu=%.3f+%.3f+%.3f total=%.3f wall_total=%.3f",
            x?"new":"base",median(b),median(p),median(t),median(cpu_total),median(wall_total));
    }
    std::printf(" pair_cpu=%.3fx pair_wall=%.3fx\n",median(cpu_ratios),median(wall_ratios));
#else
    for(int rep=0;rep<reps;++rep){
        const auto row=bench<eez::DynamicWaveletMatrix>(w,n,q,mode,d);
        std::printf("%s/%d/%d/%d/%d rep=%d cpu=%.5f+%.5f+%.5f wall=%.5f+%.5f+%.5f sum=%016llx\n",
            mode.c_str(),n,q,w,d,rep,row.cpubuild,row.cpuprep,row.cpubody,row.build,row.prepare,row.body,
            static_cast<unsigned long long>(row.checksum));
    }
#endif
}
