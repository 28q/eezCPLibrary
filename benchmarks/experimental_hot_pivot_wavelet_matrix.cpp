#ifdef EEZ_HOT_REFERENCE_HEADER
#define eez eez_reference
#include EEZ_HOT_REFERENCE_HEADER
#undef eez
#endif
#include "../fast/data-structure/HotPivotWaveletMatrix.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string_view>
#include <vector>

using U=std::uint64_t;
using Clock=std::chrono::steady_clock;
struct Op {int type,a,b,k;U x;};
struct Run {double build,all,cpu;std::vector<std::array<U,3>> results;};
double thread_ms(){
#if defined(CLOCK_THREAD_CPUTIME_ID)
    timespec clock{};
    if(clock_gettime(CLOCK_THREAD_CPUTIME_ID,&clock)==0)
        return double(clock.tv_sec)*1000.0+double(clock.tv_nsec)/1000000.0;
#endif
    return 0;
}
template<class M>
Run simulate(const std::vector<typename M::value_type>& a,const std::vector<Op>& ops){
    using T=typename M::value_type;
    const auto cpu=thread_ms();
    const auto t=Clock::now();
    M m(a);
    const auto built=Clock::now();
    std::vector<std::array<U,3>> result;result.reserve(ops.size());
    for(const auto [type,l,r,k,x]:ops){
        if(type==0){m.insert(l,T(x));result.push_back({});}
        else if(type==1)result.push_back({U(m.erase(l)),0,0});
        else if(type==2)result.push_back({U(m.set(l,T(x))),0,0});
        else if(type==3){const auto a=m.kth_smallest_with_count(l,r,k);result.push_back({U(a.value),U(a.less),U(a.equal)});}
        else if(type==4){const auto a=m.rank_all(l,r,T(x));result.push_back({U(a.less),U(a.equal),U(a.greater)});}
        else if(type==5){const auto a=m.neighbors(l,r,T(x));result.push_back({a.previous?U(*a.previous):0,a.next?U(*a.next):0,U(bool(a.previous))+2*U(bool(a.next))});}
        else result.push_back({U(m.access(l)),0,0});
    }
    const auto ms=[](auto d){return std::chrono::duration<double,std::milli>(d).count();};
    return {ms(built-t),ms(Clock::now()-t),thread_ms()-cpu,std::move(result)};
}
double median(std::vector<double> a){std::sort(a.begin(),a.end());return a[a.size()/2];}

template<class T,int LOG>
void probe(const char* name,int n,int Q,int initial_hot,int updates_hot,int kind,int methods){
#ifdef EEZ_HOT_REFERENCE_HEADER
    using Binary=eez_reference::DynamicWaveletMatrix<T,LOG>;
    using Bits=eez_reference::DynamicBitVector;
#else
    using Binary=eez::DynamicWaveletMatrix<T,LOG>;
    using Bits=eez::DynamicBitVector;
#endif
    if(const char* cases=std::getenv("EEZ_WM_CASES");cases&&std::string_view(cases).find(name)==std::string_view::npos)return;
    using HotBinary=eez::hot_pivot_detail::Matrix<T,LOG,Binary,eez::hot_pivot_detail::Route<Bits>>;
    std::mt19937_64 rng(9054115+LOG);
    const U h=U(1)<<(LOG-1);
    const auto value=[&](int hot){
        if(int(rng()%100)<hot)return h;
        if constexpr(LOG==64)return U(rng());
        else return U(rng())&((U(1)<<LOG)-1);
    };
    std::vector<T> a(n);
    for(auto& x:a)x=T(value(initial_hot));
    std::vector<Op> ops;
    const auto start_n=n;
    for(int i=0;i<Q;++i){
        const int d=int(rng()%100);
        const int type=kind==1?d<92?2:3+d%4:
            kind==2?3+d%4:kind==3?(i<n||d<60?2:3+d%4):
            d<18?0:d<36?1:d<54?2:3+d%4;
        int l=int(rng()%n),r=int(rng()%(n+1));
        if(type>=3&&l>r)std::swap(l,r);
        if(type==3&&l==r){if(r==n)--l;else ++r;}
        if(kind==3&&i<n)l=i;
        const U x=kind==1?value(i<Q/5?initial_hot:updates_hot):
            kind==3?(i<n||int(rng()%100)<95?h+3:value(0)):value(updates_hot);
        ops.push_back({type,l,r,l<r?int(rng()%(r-l)):0,x});
        if(type==0)++n;
        if(type==1)--n;
    }
    const auto route=[&](int i){
        switch(i){
        case 0:return simulate<Binary>(a,ops);
        case 1:return simulate<HotBinary>(a,ops);
        default:throw std::logic_error("unknown variant");
        }
    };
    std::array<std::vector<double>,4> build,wall,cpu;
    const int rounds=std::getenv("EEZ_WM_QUICK")?3:5;
    for(int t=0;t<rounds;++t){
        std::array<Run,4> results;
        for(int j=0;j<methods;++j){const int i=(t+j)%methods;results[i]=route(i);}
        for(int i=0;i<methods;++i){
            if(results[i].results!=results[0].results)throw std::runtime_error("hot pivot mismatch");
            build[i].push_back(results[i].build);wall[i].push_back(results[i].all);cpu[i].push_back(results[i].cpu);
            if(std::getenv("EEZ_WM_RAW"))std::cout<<name<<" rep="<<t<<" r="<<i<<" wall="<<results[i].all<<" cpu="<<results[i].cpu<<std::endl;
        }
    }
    std::cout<<std::fixed<<std::setprecision(2)<<name<<" LOG="<<LOG<<" N="<<start_n<<" Q="<<Q;
    for(int i=0;i<methods;++i)std::cout<<" r"<<i<<"="<<median(wall[i])<<" (build "<<median(build[i])<<", cpu "<<median(cpu[i])<<")";
    std::cout<<std::endl;
}
int main(int argc,char** argv){
    (void)argc;(void)argv;
    constexpr int m=2;
    probe<std::uint64_t,64>("skew-95",100000,160000,95,95,0,m);
    probe<std::uint32_t,31>("skew-70",100000,160000,70,70,0,m);
    probe<std::uint64_t,64>("all-hot",100000,160000,100,100,0,m);
    probe<std::uint32_t,31>("no-pivot",100000,160000,0,0,0,m);
    probe<std::uint32_t,31>("pivot-drifts-away",100000,260000,90,0,1,m);
    probe<std::uint32_t,31>("hot-value-replaced",100000,220000,95,0,3,m);
    probe<std::uint32_t,31>("static-skew-70",100000,160000,70,70,2,m);
    probe<std::uint32_t,31>("few-Q",100000,100,70,70,0,m);
}
