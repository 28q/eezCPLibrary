#include "../daily/algorithm/MinimumMonotoneChainCover.hpp"
#include "../daily/dp/BitonicTour.hpp"
#include "../daily/dp/KDisjointSubarrayPlan.hpp"
#include "../daily/dp/MultistageSwitchingPlan.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <limits>
#include <optional>
#include <random>
#include <vector>

using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;

int main(){
    std::mt19937 rng(1210822);
    for(int z=0;z<1600;++z){
        const unsigned n=rng()%12,k=rng()%7,a=1+rng()%6,b=a+rng()%8,g=rng()%5;
        std::vector<I>x(n);
        for(auto& v:x)v=I(rng()%29)-14;
        std::optional<I> best;
        const auto rec=[&](auto&& self,unsigned l,unsigned kleft,I total)->void{
            if(!kleft){if(!best||total>*best)best=total;return;}
            for(unsigned i=l;i<n;++i){
                I v=0;
                for(unsigned j=i;j<n&&j-i<b;++j){
                    v+=x[j];
                    if(j-i+1>=a)self(self,j+1+g,kleft-1,total+v);
                }
            }
        };
        rec(rec,0,k,0);
        const auto got=k_disjoint_subarray_plan(x,k,a,b,g);
        assert(bool(got)==bool(best));
        if(got){
            assert(got->intervals.size()==k&&got->score==best);
            std::size_t next=0;I score=0;
            for(auto [l,r]:got->intervals){
                assert(l>=next&&r<=n&&l<r&&a<=r-l&&r-l<=b);
                for(auto j=l;j<r;++j)score+=x[j];
                next=r+g;
            }
            assert(score==best);
        }
    }
    for(int z=0;z<1150;++z){
        const unsigned n=rng()%13;
        std::vector<int> a(n);
        for(auto& x:a)x=int(rng()%8)-4;
        for(bool strict:{false,true}){
            const auto got=minimum_monotone_chain_cover(a,strict,std::greater<>());
            unsigned obstruction=0;
            for(unsigned s=0;s<(1U<<n);++s){
                bool ok=true;
                int prev=0;
                unsigned len=0;
                for(unsigned j=0;j<n;++j)if(s&(1U<<j)){
                    if(len&&(prev>a[j]||(!strict&&prev==a[j])))ok=false;
                    ++len;prev=a[j];
                }
                if(ok)obstruction=std::max(obstruction,len);
            }
            assert(got.chains.size()==obstruction&&got.obstruction.size()==obstruction);
            std::vector<bool> used(n);
            for(auto& q:got.chains)for(unsigned j=0;j<q.size();++j){
                auto p=q[j];
                assert(p<n&&!used[p]);used[p]=true;
                if(j)assert(q[j-1]<p&&a[q[j-1]]>=a[p]&&(!strict||a[q[j-1]]>a[p]));
            }
            for(bool u:used)assert(u);
            for(unsigned j=1;j<got.obstruction.size();++j){
                auto l=got.obstruction[j-1],r=got.obstruction[j];
                assert(l<r&&a[l]<=a[r]&&(strict||a[l]<a[r]));
            }
        }
    }
    for(int z=0;z<1100;++z){
        const unsigned n=rng()%12;
        std::vector<std::vector<U>> d(n,std::vector<U>(n));
        for(unsigned i=0;i<n;++i)for(unsigned j=0;j<i;++j)d[i][j]=d[j][i]=rng()%46;
        U best=0;
        if(n>1){
            best=std::numeric_limits<U>::max();
            for(unsigned mask=0;mask<(1U<<(n-2));++mask){
                U c=0;unsigned a=0,b=0;
                for(unsigned i=1;i+1<n;++i){
                    if(mask&(1U<<(i-1))){c+=d[a][i];a=i;}
                    else{c+=d[b][i];b=i;}
                }
                c+=d[a][n-1]+d[b][n-1];
                best=std::min(best,c);
            }
        }
        const auto got=bitonic_tour(n,[&](auto i,auto j){return d[i][j];});
        assert(got.cost==best&&got.cycle.size()==n);
        if(n){
            std::vector<bool> used(n);
            bool down=false;
            U cost=0;
            assert(got.cycle.front()==0);
            for(unsigned i=0;i<n;++i){
                const auto a=got.cycle[i],b=got.cycle[(i+1)%n];
                assert(a<n&&!used[a]);used[a]=true;
                if(a>b)down=true;
                if(down)assert(a>=b);
                cost+=d[a][b];
            }
            assert(cost==best);
        }
    }
    for(int z=0;z<1400;++z){
        const unsigned s=rng()%7,t=rng()%6;
        std::vector<I> p(s);
        std::vector<std::vector<std::optional<I>>> fee(t,std::vector<std::optional<I>>(s));
        for(auto& x:p)x=I(rng()%27)-13;
        std::sort(p.begin(),p.end());
        std::vector<U> rate(t?t-1:0);
        for(auto& x:rate)x=rng()%9;
        for(auto& layer:fee)for(auto& x:layer)if(rng()%5)x=I(rng()%24)-12;
        std::optional<I> best;
        const auto rec=[&](auto&& self,unsigned at,unsigned u,I score)->void{
            if(at==t){if(!best||score<*best)best=score;return;}
            for(unsigned j=0;j<s;++j)if(fee[at][j]){
                const auto move=at?I(rate[at-1])*std::llabs(p[u]-p[j]):I(0);
                self(self,at+1,j,score+*fee[at][j]+move);
            }
        };
        rec(rec,0,0,0);
        const auto got=multistage_switching_plan(p,fee,rate);
        assert(bool(got)==bool(best));
        if(got){
            assert(got->cost==best&&got->states.size()==t);
            I sum=0;
            for(unsigned i=0;i<t;++i){
                auto j=got->states[i];
                assert(j<s&&fee[i][j]);sum+=*fee[i][j];
                if(i)sum+=I(rate[i-1])*std::llabs(p[j]-p[got->states[i-1]]);
            }
            assert(sum==best);
        }
    }
    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    constexpr U max=std::numeric_limits<U>::max();
    const I p[]{lo,hi};
    const U rates[]{1};
    const std::vector<std::vector<std::optional<I>>> fee{{lo,std::nullopt},{std::nullopt,0}};
    assert(multistage_switching_plan(p,fee,rates)->cost==hi);
    const std::vector<I> v(200000,-1'000'000'000);
    const auto ans=k_disjoint_subarray_plan(v,10,50,100,100);
    assert(ans&&ans->score==-500'000'000'000LL);
    const auto wide=bitonic_tour(3,[&](auto i,auto j)->U{return i==0&&j==1?max:0;});
    assert(wide.cost==max);
}
