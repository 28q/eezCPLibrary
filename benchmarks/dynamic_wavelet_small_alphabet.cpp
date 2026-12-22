// Define EEZ_WM_SMALL_ALPHABET_REFERENCE to a quoted old header for an
// exact historical comparison; otherwise compare to this build's ordinary path.
#ifdef EEZ_WM_SMALL_ALPHABET_REFERENCE
#define eez eez_few_base
#include EEZ_WM_SMALL_ALPHABET_REFERENCE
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
#include <random>
#include <type_traits>
#include <vector>
using U=std::uint64_t;
using Wall=std::chrono::steady_clock;
double clock_ms(){timespec t{};if(clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t)!=0)std::abort();return t.tv_sec*1e3+t.tv_nsec*1e-6;}
struct Sample{double cpu,wall;U digest;};
template<class WM,bool Opt>
Sample run(const std::vector<typename WM::value_type>& a){
    const auto start=Wall::now();const auto b=clock_ms();
    WM w;
    if constexpr(Opt)w.build_small_alphabet(a);else w.build(a);
    const auto e=clock_ms();const auto done=Wall::now();
    U digest=74616476022ULL;
    for(int i=0;i<int(a.size());i+=std::max(1,int(a.size()/81))){
        if(w.access(i)!=a[i])std::abort();
        digest=digest*1099511628211ULL+w.access(i);
    }
    return {e-b,std::chrono::duration<double,std::milli>(done-start).count(),digest};
}
double med(std::vector<double> x){std::sort(x.begin(),x.end());return x[x.size()/2];}
template<int W>
void bench(int n,int d,int control){
    constexpr U mask=~U(0)>>(64-W);
    std::mt19937_64 g(1112323122+W+n+d);
    using T=std::conditional_t<W==31,std::uint32_t,U>;
    std::vector<T> sym(std::max(1,d));
    for(T& x:sym){
        x=g()&mask;
        if(control==1)x&=8191;
        if(control==2)x=(x&511)|0xc000;
    }
    std::vector<T> a(n);
    for(int i=0;i<n;++i){
        if(!d)a[i]=g()&mask;
        else if(control==3)a[i]=sym[g()%3];
        else if(control==4)a[i]=sym[i<n-24?0:g()%sym.size()];
        else a[i]=sym[g()%sym.size()];
    }
    if(control==3&&n>2*d)for(int i=3;i<d;++i)a[n-2-i]=sym[i];
    std::vector<double> ac,bc,p,aw,bw;
    for(int round=0;round<7;++round){
        Sample a0{},a1{};
        using New=eez::DynamicWaveletMatrix<T,W>;
#ifdef EEZ_WM_SMALL_ALPHABET_REFERENCE
        using Old=eez_few_base::DynamicWaveletMatrix<T,W>;
#else
        using Old=New;
#endif
        auto old=[&]{return run<Old,false>(a);};
        auto candidate=[&]{return run<New,true>(a);};
        if(round&1){a1=candidate();a0=old();}else{a0=old();a1=candidate();}
        if(a0.digest!=a1.digest)std::abort();
        ac.push_back(a0.cpu);bc.push_back(a1.cpu);p.push_back(a0.cpu/a1.cpu);aw.push_back(a0.wall);bw.push_back(a1.wall);
        std::fprintf(stderr,"raw w=%d n=%d d=%d c=%d round=%d cpu %.6f %.6f wall %.6f %.6f\n",W,n,d,control,round,a0.cpu,a1.cpu,a0.wall,a1.wall);
    }
    std::printf("w=%d n=%d d=%d c=%d CPU %.3f→%.3f (paired %.3fx) wall %.3f→%.3f\n",W,n,d,control,med(ac),med(bc),med(p),med(aw),med(bw));
}
int main(int argc,char** argv){
    if(argc!=5)return 2;
    int w=std::atoi(argv[1]),n=std::atoi(argv[2]),d=std::atoi(argv[3]),c=std::atoi(argv[4]);
    if(n<1||d<0||c<0||c>4||(c==3&&d<3))return 2;
    if(w==31)bench<31>(n,d,c);
    else if(w==64)bench<64>(n,d,c);
    else return 2;
}
