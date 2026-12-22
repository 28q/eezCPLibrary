#include "fast/convolution/SparseNonnegativeConvolution.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <string_view>
#include <vector>
using namespace eez::fast;
using U=std::uint64_t;
using W=__uint128_t;
using I=__int128_t;
using T=SparseNonnegativeTerm;
using S=SparseNonnegativeStatus;
using M=SparseNonnegativeMethod;
using V=std::vector<T>;
struct Fixture{V a,b,want;SparseNonnegativeOptions options;};
using A=std::array<std::vector<U>,4>;

static double now_cpu(){
    timespec ts{};
    if(clock_gettime(CLOCK_THREAD_CPUTIME_ID,&ts)!=0)std::abort();
    return double(ts.tv_sec)+double(ts.tv_nsec)*1e-9;
}
static const char* method(M m){
    if(m==M::direct)return "direct";
    if(m==M::dense)return "dense";
    if(m==M::folded)return "folded";
    return "automatic";
}
static V multiply_axes(const std::array<U,4>& radix,const A& weight,U shift){
    V out;
    const auto& [a,b,c,d]=weight;
    out.reserve(a.size()*b.size()*c.size()*d.size());
    for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j)
        for(std::size_t k=0;k<c.size();++k)for(std::size_t l=0;l<d.size();++l){
            const W exponent=W(i)*radix[0]+W(j)*radix[1]+W(k)*radix[2]+W(l)*radix[3]+shift;
            const W count=W(a[i])*b[j]*c[k]*d[l];
            if(exponent>std::numeric_limits<U>::max()||count>std::numeric_limits<U>::max())std::abort();
            if(count)out.push_back({U(exponent),U(count)});
        }
    return out;
}
static V merge_terms(V raw){
    std::sort(raw.begin(),raw.end(),[](T x,T y){return x.exponent<y.exponent;});
    std::size_t n=0;
    for(auto t:raw){if(n&&raw[n-1].exponent==t.exponent)raw[n-1].coefficient+=t.coefficient;else raw[n++]=t;}
    raw.resize(n);return raw;
}
static Fixture grid(std::string_view name){
    Fixture f;
    std::array<U,4> step{};
    std::array<std::size_t,4> n{},m{};
    U shift=0;
    const bool four=name=="four"||name=="four-mass";
    const bool forced=name=="forced";
    if(four){
        step={322122547200000001ULL,100000001800013ULL,500000083ULL,1409};
        n={7,9,13,21};m={8,11,11,19};shift=19;
    }else if(forced){
        step={12'345'678'900'019ULL,10'000'019ULL,1,1};
        n=m={100,500,1,1};shift=11;f.options.method=M::folded;
    }else{
        step={123456789000000003ULL,123456789011ULL,10000019ULL,1};
        n=m={24,31,35,1};shift=7;
    }
    A aw,bw,answer;
    for(std::size_t d=0;d<4;++d){
        aw[d].resize(n[d],1);bw[d].resize(m[d],1);
        if(four){
            const U ca=name=="four-mass"&&d==0?3000:1;
            const U cb=name=="four-mass"&&d==0?5000:1;
            for(std::size_t i=0;i<n[d];++i)aw[d][i]=ca+(i*5+d)%4;
            for(std::size_t i=0;i<m[d];++i)bw[d][i]=cb+(i*7+d)%5;
        }else if(!forced&&d==2)for(std::size_t i=0;i<m[d];++i)bw[d][i]=1+i%5;
        answer[d].resize(n[d]+m[d]-1);
        for(std::size_t a=0;a<n[d];++a)for(std::size_t b=0;b<m[d];++b)
            answer[d][a+b]+=aw[d][a]*bw[d][b];
    }
    f.a=multiply_axes(step,aw,0);f.b=multiply_axes(step,bw,shift);f.want=multiply_axes(step,answer,shift);
    if(name=="moved"){
        const std::size_t at=f.a.size()/2+177;
        const auto old=f.a[at];
        f.a[at].exponent+=step[1]/3+37;
        std::vector<std::pair<U,I>> log;
        log.reserve(f.want.size()+2*f.b.size());
        for(auto z:f.want)log.emplace_back(z.exponent,I(z.coefficient));
        for(auto b:f.b){
            const I c=I(old.coefficient)*b.coefficient;
            log.emplace_back(old.exponent+b.exponent,-c);
            log.emplace_back(f.a[at].exponent+b.exponent,c);
        }
        std::sort(log.begin(),log.end());
        f.want.clear();
        for(std::size_t i=0;i<log.size();){
            const U e=log[i].first;
            I c=0;
            do{c+=log[i++].second;}while(i<log.size()&&log[i].first==e);
            if(c<0||W(c)>std::numeric_limits<U>::max())std::abort();
            if(c)f.want.push_back({e,U(c)});
        }
    }
    return f;
}
static Fixture random_case(std::string_view name){
    Fixture f;
    f.options.max_pair_products=0;
    std::mt19937_64 rng(20261223010203ULL);
    const bool heavy=name=="random-mass";
    const bool aligned=name=="aligned";
    const bool fresh=name=="random-fresh",prime=name=="random-prime",tiny=name=="random-tiny";
    const bool square_fresh=name=="random-unit-square-fresh";
    const bool square=name=="random-unit-square"||square_fresh;
    const bool weighted_square=name=="random-weighted-square";
    if(fresh||name=="random-unit-fresh"||square_fresh)rng.seed(19393290017ULL);
    if(prime)rng.seed(1610612737005ULL);
    const U n=square_fresh?628:(square||weighted_square)?627:tiny?15:fresh?437:420,m=tiny?17:fresh?449:469;
    auto state=f.options.seed;
    const U first_prime=eez::fast::sparse_nonnegative_detail::prime_bucket(4096,state);
    const auto exponent=[&](U i,bool side){
        if(aligned)return i*(U(1)<<36)+(i%(side?151:161)?0:(side?29:7)+i);
        if(prime)return first_prime*(rng()%((U(1)<<49)-1))+((i%13==0)?i+1:0);
        return rng()%((U(1)<<(fresh?62:60))-1);
    };
    for(U i=0;i<n;++i)f.a.push_back({exponent(i,false),1+rng()%19});
    for(U i=0;i<m;++i)f.b.push_back({exponent(i,true),1+rng()%23});
    if(name=="random-unit"||name=="random-unit-fresh"||square){
        for(auto& x:f.a)x.coefficient=1;
        for(auto& x:f.b)x.coefficient=1;
        if(square)f.b=f.a;
    }
    if(weighted_square)f.b=f.a;
    if(heavy){
        U sum=0,other=0;
        for(auto z:f.b)sum+=z.coefficient;
        for(std::size_t i=1;i<f.a.size();++i)other+=f.a[i].coefficient;
        f.a[0].coefficient=std::numeric_limits<U>::max()/sum-other;
    }
    V raw;
    raw.reserve(f.a.size()*f.b.size());
    for(auto a:f.a)for(auto b:f.b){
        const W e=W(a.exponent)+b.exponent,c=W(a.coefficient)*b.coefficient;
        if(e>std::numeric_limits<U>::max()||c>std::numeric_limits<U>::max())std::abort();
        raw.push_back({U(e),U(c)});
    }
    f.want=merge_terms(std::move(raw));
    return f;
}

static Fixture automatic_square(std::string_view name){
    std::mt19937_64 rng(name=="auto-square"?202612230223ULL:760000013923ULL);
    constexpr std::size_t n=1001;
    Fixture f;
    for(std::size_t i=0;i<n;++i)f.a.push_back({rng()%((U(1)<<61)-1),1});
    std::sort(f.a.begin(),f.a.end(),[](T x,T y){return x.exponent<y.exponent;});
    if(std::adjacent_find(f.a.begin(),f.a.end())!=f.a.end())std::abort();
    f.b=f.a;
    V raw;
    raw.reserve(n*(n+1)/2);
    for(std::size_t i=0;i<n;++i)
        for(std::size_t j=i;j<n;++j)raw.push_back({f.a[i].exponent+f.a[j].exponent,i==j?U(1):U(2)});
    f.want=merge_terms(std::move(raw));
    return f;
}
static Fixture triangular_fixture(std::string_view name){
    std::mt19937_64 rng(name=="triangle-shared"?227001913424ULL:712091306044ULL);
    const bool above=name=="triangle-above-cap";
    const std::size_t n=above?1415:1001;
    Fixture f;
    for(std::size_t i=0;i<n;++i){
        const U e=above?(i<1335?rng()%(U(1)<<60):f.a[i-1335].exponent+(U(1)<<61)):
                        rng()%(U(1)<<61);
        f.a.push_back({e,1});
    }
    f.b=f.a;
    f.a[17].coefficient=1'000'003;
    if(name=="triangle-shared"){
        f.b[n-11].coefficient=1'000'033;
        for(auto& x:f.a)if(x.coefficient==1)x.coefficient=7;
        for(auto& x:f.b)if(x.coefficient==1)x.coefficient=43;
        f.a[77].coefficient=17321;
    }else f.b=f.a;
    V raw;
    raw.reserve(n*n);
    for(auto x:f.a)for(auto y:f.b)raw.push_back({x.exponent+y.exponent,x.coefficient*y.coefficient});
    f.want=merge_terms(std::move(raw));
    return f;
}
static Fixture exception_fixture(std::string_view name){
    const bool beyond=name=="exception-cap"||name=="exception-cap-mass",
               mass=name=="exception-alt-mass"||name=="exception-cap-mass";
    const bool varied=name=="exception-varied",distinct=varied||name=="exception-distinct";
    const std::size_t n=beyond?1421:(distinct?448:1001),m=distinct?447:n,run=beyond?142:200;
    const U step=beyond?U(1)<<58:U(1)<<59;
    std::mt19937_64 rng(712091306044ULL);
    Fixture f;
    for(std::size_t i=0;i<n;++i){
        const U e=distinct?rng()%(U(1)<<61):(i+1==n?(U(1)<<62)+7919:
                  (i<run?rng()%(step/4):f.a[i%run].exponent+U(i/run)*step));
        f.a.push_back({e,1});
    }
    if(distinct)for(std::size_t i=0;i<m;++i)f.b.push_back({rng()%(U(1)<<61),1});
    else f.b=f.a;
    f.a[17].coefficient=1'000'003;
    f.b[m-11].coefficient=1'000'033;
    if(!distinct){
        f.b.back().exponent+=9191;
        for(auto& t:f.a)if(t.coefficient==1)t.coefficient=7;
        for(auto& t:f.b)if(t.coefficient==1)t.coefficient=43;
        f.a[77].coefficient=17321;
    }else f.options.max_pair_products=20'000;
    if(mass){
        U right=0,other=0;
        for(auto t:f.b)right+=t.coefficient;
        for(std::size_t i=0;i<n;++i)if(i!=17)other+=f.a[i].coefficient;
        f.a[17].coefficient=std::numeric_limits<U>::max()/right-other;
    }
    if(varied){
        for(auto& t:f.a)t.coefficient=1+rng()%50;
        for(auto& t:f.b)t.coefficient=1+rng()%60;
    }
    V raw;
    raw.reserve(n*m);
    for(auto x:f.a)for(auto y:f.b)raw.push_back({x.exponent+y.exponent,x.coefficient*y.coefficient});
    f.want=merge_terms(std::move(raw));
    if(beyond&&(f.want.size()>f.options.max_output||W(n)*(W(n)+1)/2<=f.options.max_pair_products))
        std::abort();
    return f;
}
int main(int argc,char**argv){
    if(argc!=2&&argc!=3)return 2;
    const std::string_view flag=argc==3?argv[2]:"";
    const bool force_fold=flag=="--folded",relax_direct=flag=="--direct-relaxed";
    if(!flag.empty()&&!force_fold&&!relax_direct)return 2;
    const auto name=std::string_view(argv[1]);
    const bool above=name=="triangle-above-cap";
    const bool triangle=name=="triangle-sq"||name=="triangle-shared"||above;
    const bool exc_above=name=="exception-cap"||name=="exception-cap-mass";
    const bool exception=exc_above||name=="exception-alt"||name=="exception-alt-mass"||
                         name=="exception-varied"||name=="exception-distinct";
    const bool automatic=triangle||exception||name=="auto-square"||name=="auto-square-fresh";
    if(relax_direct&&(!automatic||above||exception))return 2;
    const bool randomized=name=="random"||name=="random-mass"||name=="random-fresh"||
                          name=="random-prime"||name=="random-tiny"||name=="aligned"||
                          name=="random-unit"||name=="random-unit-fresh"||name=="random-unit-square"||
                          name=="random-unit-square-fresh"||name=="random-weighted-square";
    if(name!="general"&&name!="four"&&name!="four-mass"&&name!="moved"&&name!="forced"&&!randomized&&!automatic)return 2;
    auto fixture=exception?exception_fixture(name):(triangle?triangular_fixture(name):
                 (automatic?automatic_square(name):(randomized?random_case(name):grid(name))));
    if(relax_direct){
        fixture.options.method=M::direct;
        fixture.options.max_pair_products=fixture.a.size()*fixture.b.size();
    }else if(!automatic||force_fold)fixture.options.method=M::folded;
    const auto start=std::chrono::steady_clock::now();const double cpu=now_cpu();
    const auto got=sparse_nonnegative_convolution(fixture.a,fixture.b,fixture.options);
    const double time=now_cpu()-cpu;
    const double wall=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
    if((above||exc_above)&&got.method!=M::folded)std::abort();
    if(automatic&&(got.status!=S::exact||
       (got.method!=M::folded&&(force_fold||got.method!=M::direct))||
       (relax_direct&&got.method!=M::direct)))std::abort();
    if(got.status==S::exact&&got.terms!=fixture.want)std::abort();
    if(got.status!=S::exact&&!got.terms.empty())std::abort();
    U ch=0;
    for(auto x:got.terms)ch=(ch^x.exponent^x.coefficient)*0x9e3779b97f4a7c15ULL;
    std::cout<<std::setprecision(8)<<name<<" nA="<<fixture.a.size()<<" nB="<<fixture.b.size()
             <<" expected="<<fixture.want.size()<<" terms="<<got.terms.size()<<" "<<method(got.method)
             <<" status="<<int(got.status)<<" folds="<<got.folds<<" NTT="<<got.largest_transform
             <<" cpu="<<time<<" wall="<<wall<<" checksum="<<ch<<'\n';
}
