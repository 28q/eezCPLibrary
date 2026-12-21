// Benchmark only: -O3 -std=c++20 -mavx2. All results are checked outside timing.
#include "../fast/fps/Analytic998.hpp"
#include "../daily/fps/FPS.hpp"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
using namespace eez::fps998;
using Clock=std::chrono::steady_clock;
static auto conv=[](std::span<const mint>a,std::span<const mint>b){return eez::ntt998::convolution(a,b);};
int main(int argc,char** argv){
    const unsigned n=argc>1?std::stoul(argv[1]):65536, reps=argc>2?std::stoul(argv[2]):7;
    if(!n || !reps)return 1;
    // Optional third argument: keep s nonconstant terms. Add "spread" to spread them.
    const unsigned support=argc>3?std::stoul(argv[3]):n;
    const bool show_support=argc>3;
    const bool spread=argc>4 && std::string_view(argv[4])=="spread";
    std::mt19937 gen(9871320);
    std::cout<<(show_support?"operation,n,support,shape,":"operation,n,")<<"fast_us,generic_avx_us,daily_us\n";
    for(int op=0;op<4;++op){
        poly f(n);eez::daily::FPS<> d(n);
        for(usize i=0;i<n;++i){auto x=i?gen()%mint::MOD:(op==0?0U:1U);f[i]=x;d[i]=x;}
        if(show_support){
            const usize s=std::min(support,n-1);usize j=0;
            for(usize i=1;i<n;++i){
                if(j<s && i==(spread?1+j*(n-2)/s:1+j))++j;
                else{f[i]=0;d[i]=0;}
            }
        }
        auto root=[](mint)->std::optional<mint>{return mint(1);};
        eez::daily::FormalPowerSeries<mint,decltype(conv)> g(conv);
        auto fast=[&](){switch(op){case 0:return exp(f,n);case 1:return log(f,n);case 2:return pow(f,117,n);default:return *sqrt(f,n,root);}};
        auto generic=[&](){switch(op){case 0:return g.exponential(f,n);case 1:return g.logarithm(f,n);case 2:return g.power(f,117,n);default:return *g.square_root(f,n,root);}};
        auto daily=[&](){switch(op){case 0:return d.exp(n);case 1:return d.log(n);case 2:return d.pow(117,n);default:return *d.sqrt(n);}};
        const auto expect=generic();std::vector<double> times[3];
        auto run=[&](auto&& fn,unsigned id,bool keep){
            auto t=Clock::now();auto y=fn();auto dt=std::chrono::duration<double,std::micro>(Clock::now()-t).count();
            if(y.size()!=expect.size())std::abort();
            for(usize j=0;j<n;++j)if(y[j].val()!=expect[j].val())std::abort();
            if(keep)times[id].push_back(dt);
        };
        for(unsigned r=0;r<=reps;++r)for(unsigned z=0;z<3;++z)switch((z+r)%3){
          case 0:run(fast,0,r!=0);break;case 1:run(generic,1,r!=0);break;default:run(daily,2,r!=0);
        }
        std::cout<<std::array{"exp","log","pow","sqrt"}[op]<<','<<n;
        if(show_support)std::cout<<','<<support<<','<<(spread?"spread":"prefix");
        for(auto& v:times){std::sort(v.begin(),v.end());std::cout<<','<<std::fixed<<std::setprecision(2)<<v[v.size()/2];}
        std::cout<<std::endl;
    }
}
