#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
using namespace eez::fast::bounded_monotone_min_plus_detail::affine_periods;
std::vector<I> brute(Span a,Span b){
    std::vector<I> c(a.size()+b.size()-1,inf);
    for(std::size_t i=0;i<a.size();++i)
        for(std::size_t j=0;j<b.size();++j)c[i+j]=std::min(c[i+j],I(a[i])+b[j]);
    return c;
}
std::vector<std::int64_t> from_increments(int n, std::span<const int> inc, std::int64_t start) {
    std::vector<std::int64_t> x(n,start);
    for(int i=1;i<n;++i)x[i]=x[i-1]+inc[(i-1)%inc.size()];
    return x;
}
int main(){
    std::mt19937_64 rng(20261223);
    std::uint64_t detection=0,full=0,coeff=0;
    std::array<std::uint64_t,3> methods{};
    for(int n=1;n<=13;++n)for(int mask=0;mask<(1<<(n-1));++mask){
        std::vector<std::int64_t> a(n,LLONG_MIN);
        for(int i=1;i<n;++i)a[i]=a[i-1]+(mask>>(i-1)&1);
        for(int cap=0;cap<n+2;++cap){
            int want=n;
            for(int p=1;p<=std::min(n-1,cap);++p) {
                bool ok=true;
                for(int i=p;i<n;++i)ok &= I(a[i])-a[i-p]==I(a[p])-a[0];
                if(ok){want=p;break;}
            }
            const auto t=detect(a,cap);
            assert(t.step==want);
            assert(t.rise==(want==n?0:I(a[want])-a[0]));
            ++detection;
        }
    }
    for(int t=0;t<13000;++t){
        const int n=1+rng()%197,m=n+(t%11?rng()%208:0);
        int p=1+rng()%std::min(n,42),q=1+rng()%std::min(m,42);
        if(t%7==0)p=n;
        if(t%5==0)q=m;
        std::vector<std::int64_t> a(n),b(m);
        const auto gen=[&](auto& x,int period,bool common){
            const auto scale=t%3==0?std::int64_t(1)<<48:1;
            const auto offset=(t&1)?LLONG_MIN:LLONG_MAX/2;
            if(common){
                for(int i=0;i<int(x.size());++i)
                    x[i]=i<period?offset+300LL*i+int(rng()%87):x[i-period]+300LL*period;
            }else{
                std::vector<int> steps(period);
                for(int& v:steps)v=int(rng()%257)+(t%3==0?52:0);
                x[0]=offset;
                for(int i=1;i<int(x.size());++i)x[i]=x[i-1]+steps[(i-1)%period]*scale;
            }
        };
        gen(a,p,t%3==0);gen(b,q,t%3==0);
        if(t%11==0)++a.back();
        if(t%13==0)++b.back();
        const auto limit=t%4==0?rng()%(n*m+1):1'000'000;
        const int cap=t%9==0?int(rng()%172):4096;
        const auto w=plan(a,b,limit,cap);
        auto z=t&1?product(a,b,limit,cap):product(b,a,limit,cap);
        assert(bool(w.a.step)==!z.empty());
        if(z.empty())continue;
        assert(z==brute(a,b));
        ++full;coeff+=z.size();++methods[unsigned(w.method)];
    }
    const std::array<int,4> ap{0,5,1,2};
    const std::array<int,6> bp{4,0,2,3,1,2}, different{4,0,2,3,1,3};
    for(int n:{11,12}) {
        const auto a=from_increments(n,ap,-81);
        for(const auto& increments:{bp,different}) {
            const auto b=from_increments(31,increments,-330);
            const auto setup=plan(a,b,1'000'000,32);
            assert(setup.method==Middle::cyclic);
            assert(setup.modulus==(n==12 && increments==bp ? 2 : 6));
            assert(product(a,b,1'000'000)==brute(a,b));
        }
    }
    // Public dispatch: different affine slopes, nontrivial periods, both
    // middle branches, and fallback after a late disagreement.
    for(int n:{1101,1204}) {
        std::vector<int> pi(37),qi(47);
        for(int& v:pi)v=10+int(rng()%29);
        for(int& v:qi)v=241+int(rng()%58);
        for(int orientation=0;orientation<3;++orientation) {
            auto a=from_increments(n,pi,LLONG_MIN+100);
            auto b=from_increments(1304,qi,LLONG_MAX-2'000'000);
            if(orientation==1)++a.back();
            if(orientation==2)++b.back();
            assert(eez::fast::bounded_monotone_min_plus(a,b)==brute(a,b));
            assert(eez::fast::bounded_monotone_min_plus(b,a)==brute(a,b));
        }
    }
    // The unsigned-increment conversion handles arbitrary monotone int64
    // endpoints, including a step strictly larger than INT64_MAX.
    const std::vector<std::int64_t> a={LLONG_MIN,-1,LLONG_MAX-1};
    const std::vector<std::int64_t> b={LLONG_MIN,LLONG_MAX-1,LLONG_MAX};
    assert(product(a,b,1'000'000)==brute(a,b));
    assert(product({},b,1'000'000).empty());
    assert(methods[0]>500 && methods[1]>500 && methods[2]>500);
    std::cout<<detection<<" detector checks, "<<full<<" actual "<<coeff<<" coefficients, routes "
             <<methods[0]<<' '<<methods[1]<<' '<<methods[2]<<'\n';
}
