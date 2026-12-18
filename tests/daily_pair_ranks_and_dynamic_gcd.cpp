#include "../daily/algorithm/SortedPairSumIndex.hpp"
#include "../daily/data-structure/DynamicGcdSubarrays.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <tuple>
#include <vector>

using namespace eez::daily;
using S=std::int64_t;
using U=std::uint64_t;
std::mt19937_64 rng(983892);
int pick(int n) { return static_cast<int>(rng()%n); }
void pairs() {
    constexpr S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();
    for (int t=0;t<550;++t) {
        std::vector<S> a(pick(23)),b(pick(26));
        for (auto& x:a) x=pick(20)-10;
        for (auto& y:b) y=pick(20)-10;
        SortedPairSumIndex ds(a,b);
        std::vector<SortedPairSumIndex::Pair> ref;
        for (std::size_t i=0;i<a.size();++i) for (std::size_t j=0;j<b.size();++j)
            ref.push_back({a[i]+b[j],i,j});
        std::sort(ref.begin(),ref.end(),[](auto x,auto y){
            return std::tie(x.sum,x.first,x.second)<std::tie(y.sum,y.first,y.second);
        });
        assert(ds.size()==ref.size() && !ds.kth(ref.size()) && !ds.kth_pair(ref.size()));
        for (std::size_t k=0;k<ref.size();++k) {
            assert(ds.kth_pair(k)==ref[k] && ds.kth(k)==ref[k].sum);
        }
        for (int q=0;q<90;++q) {
            const auto x=q==0?lo:q==1?hi:pick(90)-45;
            const auto y=q==2?hi:q==3?lo:pick(90)-45;
            U lt=0,le=0,between=0;
            for(const auto& p:ref) {
                lt+=(p.sum<x);
                le+=(p.sum<=x);
                between+=(x<=p.sum && p.sum<=y);
            }
            assert(ds.count_below(x)==lt && ds.count_at_most(x)==le && ds.count_between(x,y)==between);
        }
    }
    std::vector<S> a{hi,0,lo,hi},b{0};
    SortedPairSumIndex ds(a,b);
    assert(ds.count_below(lo)==0 && ds.count_at_most(lo)==1);
    assert(ds.count_between(lo,hi)==4 && ds.kth(2)==hi);
    assert(ds.kth_pair(3)->first==3 && ds.kth_pair(0)->first==2);
    for(auto z:std::vector<S>{-1,1}) {
        b[0]=z;
        bool bad=false;
        try { SortedPairSumIndex invalid(a,b); } catch(const std::overflow_error&) { bad=true; }
        assert(bad);
    }
    const std::vector<S> c(80000,11),d(85000,-20);
    SortedPairSumIndex large(c,d);
    constexpr U k=U{80000}*85000-1;
    assert(large.size()==k+1 && large.kth(k)==-9);
    assert((large.kth_pair(k)==SortedPairSumIndex::Pair{-9,79999,84999}));
}
DynamicGcdSubarrays::Stats brute(const std::vector<U>& a,int l,int r,U target) {
    DynamicGcdSubarrays::Stats out;
    for(int i=l;i<r;++i) {
        U g=0;
        for(int j=i;j<r;++j) {
            g=std::gcd(g,a[j]);
            if(g==target) {
                ++out.count;
                out.longest=std::max(out.longest,static_cast<std::size_t>(j-i+1));
            }
        }
    }
    return out;
}
void gcd_subarrays() {
    constexpr U max=std::numeric_limits<U>::max();
    for (int t=0;t<490;++t) {
        int n=pick(95);
        U target=t%8==0?max:t%4==0?0:1+pick(30);
        auto value=[&]() -> U {
            const int k=pick(13);
            if(k==0) return 0;
            if(k==1) return max;
            if(k<=2) return U{1}<<pick(64);
            if(k<=4) return rng();
            if(k<=10 && target<1000 && target) return (1+pick(60))*target;
            return pick(200);
        };
        std::vector<U> a(n);
        for(auto& x:a) x=value();
        DynamicGcdSubarrays ds(a,target);
        for(int q=0;q<450;++q) {
            if(n && q%2==0) {
                int i=pick(n);
                ds.set(i,a[i]=value());
            }
            int l=pick(n+1),r=pick(n+1);
            if (l>r) std::swap(l,r);
            assert(ds.query(l,r)==brute(a,l,r,target));
            if (q%30==0) assert(ds.all()==brute(a,0,n,target));
        }
    }
    std::vector<U> long_run(220000,0);
    DynamicGcdSubarrays zero(long_run,0);
    const U n=long_run.size();
    assert((zero.all()==DynamicGcdSubarrays::Stats{n*(n+1)/2,n}));
    zero.set(n/2,1);
    const U a=n/2,b=n-a-1;
    assert((zero.all()==DynamicGcdSubarrays::Stats{a*(a+1)/2+b*(b+1)/2,a}));
    std::vector<U> levels;
    for (int i=0;i<64;++i) levels.push_back(U{1}<<i);
    auto more=levels;
    std::reverse(more.begin(),more.end());
    levels.insert(levels.end(),more.begin(),more.end());
    DynamicGcdSubarrays power(levels,1);
    assert(power.all()==brute(levels,0,levels.size(),1));
}
int main(){ pairs(); gcd_subarrays(); }
