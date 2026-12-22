// Set EEZ_WM_FREQ_REFERENCE to a quoted path to the pinned old header
// (blob a6cdd326) for a comparison, or omit it for a same-build control.
#ifdef EEZ_WM_FREQ_REFERENCE
#define eez eez_frequency_reference
#include EEZ_WM_FREQ_REFERENCE
#undef eez
#endif
#include "../fast/data-structure/DynamicWaveletMatrix.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <string>
#include <time.h>
#include <vector>

namespace {
using U=std::uint64_t;
double thread_ms(){
    timespec ts{};
    if(clock_gettime(CLOCK_THREAD_CPUTIME_ID,&ts)!=0)std::abort();
    return 1000.0*double(ts.tv_sec)+1e-6*double(ts.tv_nsec);
}
using Wall=std::chrono::steady_clock;
double elapsed(Wall::time_point start){
    return std::chrono::duration<double,std::milli>(Wall::now()-start).count();
}
double med(std::vector<double> v){std::sort(v.begin(),v.end());return v[v.size()/2];}
U use(U sum,U x){return (sum^(x+0x9e3779b97f4a7c15ULL))*0x100000001b3ull;}
enum class Op{range,one,pair,kth,rank,get};
enum class Shape{close,broad,mixed,local};
template<class T> struct Request{int l,r,k;T x,y;Op op;};
struct Sample{double cpu,wall;U digest;};
template<class T,class WM>
Sample reads(const WM& w,const std::vector<Request<T>>& queries){
    const auto wall=Wall::now();
    const double cpu=thread_ms();
    U h=0xa53c1d02d5bc982eULL;
    for(const auto& c:queries){
        switch(c.op){
        case Op::range:h=use(h,U(w.range_freq(c.l,c.r,c.x,c.y)));break;
        case Op::one:h=use(h,U(w.range_freq(c.l,c.r,c.x)));break;
        case Op::pair:{
            auto z=w.count_less_pair(c.l,c.r,c.x,c.y);
            h=use(use(h,U(z.first)),U(z.second));break;
        }
        case Op::kth:{
            auto z=w.kth_smallest_with_count(c.l,c.r,c.k);
            h=use(use(use(h,U(z.value)),U(z.less)),U(z.equal));break;
        }
        case Op::rank:{
            auto z=w.rank_all(c.l,c.r,c.x);
            h=use(use(use(h,U(z.less)),U(z.equal)),U(z.greater));break;
        }
        case Op::get:h=use(h,U(w.access(c.l)));break;
        }
    }
    return {thread_ms()-cpu,elapsed(wall),h};
}
template<class T,int W>
void bench(const char* name,int n,int q,Shape shape){
    constexpr U max_value=~U(0)>>(64-W);
    std::mt19937_64 gen(0xe4c65a69901254e3ull+19*n+71*q+W+23*unsigned(shape));
    auto draw=[&](){return T(gen()&max_value);};
    std::vector<T> values(n);
    for(auto& v:values)v=draw();
    std::vector<Request<T>> queries;
    queries.reserve(q);
    for(int i=0;i<q;++i){
        int l=int(gen()%n),r=int(gen()%n);if(l>r)std::swap(l,r);++r;
        if(shape==Shape::local)r=std::min(n,l+1+int(gen()%40));
        int k=int(gen()%unsigned(r-l));
        unsigned type=unsigned(gen()%100);
        T a{},b{};
        if(shape==Shape::close||(shape==Shape::mixed&&i%2==0)){
            const U pivot=U(values[l+k]);
            a=T(pivot&~U(63));b=T(pivot|U(63));
        }else{
            a=draw();b=draw();if(a>b)std::swap(a,b);
        }
        Op op=Op::range;
        if(shape==Shape::mixed)
            op=type<28?Op::range:type<51?Op::one:type<67?Op::pair:type<80?Op::kth:type<90?Op::rank:Op::get;
        queries.push_back({l,r,k,a,b,op});
    }
    const double s0=thread_ms();
#ifdef EEZ_WM_FREQ_REFERENCE
    eez_frequency_reference::DynamicWaveletMatrix<T,W> a(values);
#else
    eez::DynamicWaveletMatrix<T,W> a(values);
#endif
    const double s1=thread_ms();
    eez::DynamicWaveletMatrix<T,W> b(values);
    const double s2=thread_ms();
    // Build once, warm this exact trace independently, then time only the API reads.
    std::vector<double> at,bt,aw,bw,rate;
    U digest=0;
    for(int i=-2;i<9;++i){
        Sample x{},y{};
        if(i&1){x=reads(a,queries);y=reads(b,queries);}
        else{y=reads(b,queries);x=reads(a,queries);}
        if(x.digest!=y.digest)std::abort();
        digest=x.digest;
        if(i<0)continue;
        at.push_back(x.cpu);bt.push_back(y.cpu);aw.push_back(x.wall);bw.push_back(y.wall);rate.push_back(x.cpu/y.cpu);
        std::printf("# %s round%d CPU %.6f %.6f wall %.6f %.6f\n",name,i+1,x.cpu,y.cpu,x.wall,y.wall);
    }
    std::printf("%s W%d N%d Q%d CPU %.4f->%.4f paired %.4fx wall %.4f->%.4f init(single) %.4f->%.4f digest %016llx\n",
                name,W,n,q,med(at),med(bt),med(rate),med(aw),med(bw),s1-s0,s2-s1,(unsigned long long)digest);
    std::fflush(stdout);
}
}
int main(){
    bench<std::int32_t,31>("close31",131072,84000,Shape::close);
    bench<std::int32_t,31>("broad31",131072,84000,Shape::broad);
    bench<U,64>("close64",81920,68000,Shape::close);
    bench<U,64>("broad64",81920,68000,Shape::broad);
    bench<std::int32_t,31>("mixed31",131072,84000,Shape::mixed);
    bench<U,64>("mixed64",81920,68000,Shape::mixed);
    bench<std::int32_t,31>("local-small",48,120000,Shape::local);
}
