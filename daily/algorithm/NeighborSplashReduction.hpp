#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSplashReduction.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSplashReduction.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct NeighborSplashPlan{std::int64_t moves;std::vector<int> uses;};
// Firing an allowed center subtracts A there and B one step to either side.
// Each cell saturates at its OWN target (overkill is allowed).
inline std::optional<NeighborSplashPlan> neighbor_splash_reduction(
        std::span<const int> p,std::span<const int> q,std::span<const int> allowed,
        int a,int b,std::size_t cell_budget=8'000'000){
    if(a<=0 || b<=0 || p.size()!=q.size() || p.size()!=allowed.size())return std::nullopt;
    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    const int n=int(p.size());
    if(!n)return NeighborSplashPlan{0,{}};
    std::vector<std::int64_t> need(n);
    std::int64_t maxneed=0;
    for(int i=0;i<n;++i){
        if(p[i]<q[i] || (allowed[i]!=0 && allowed[i]!=1))return std::nullopt;
        need[i]=std::int64_t(p[i])-q[i];maxneed=std::max(maxneed,need[i]);
    }
    if(maxneed==0)return NeighborSplashPlan{0,std::vector<int>(n)};
    const int h=std::min(a,b);const auto upper=(maxneed+h-1)/h;
    if(upper>=std::numeric_limits<int>::max())throw std::length_error("splash count limit");
    const int k=int(upper),w=k+1;
    if(std::size_t(w)>cell_budget/std::size_t(n)/std::size_t(w))throw std::length_error("splash DP budget");
    const auto rows=std::size_t(w)*w;const auto inf=std::numeric_limits<std::int64_t>::max();
    std::vector<int> back(std::size_t(n)*rows,-1),suffix(w);
    std::vector<std::int64_t> dp(rows,inf),next(rows);
    auto key=[&](int x,int y){return std::size_t(x)*w+y;};
    for(int v=0;v<=(allowed[0]?k:0);++v)dp[key(0,v)]=v;
    for(int i=0;i<n;++i){
        std::fill(next.begin(),next.end(),inf);
        for(int v=0;v<=(allowed[i]?k:0);++v){
            int best=-1;
            for(int u=k;u>=0;--u){
                if(dp[key(u,v)]!=inf && (best<0 || dp[key(u,v)]<dp[key(best,v)]))best=u;
                suffix[u]=best;
            }
            for(int z=0;z<=((i+1<n && allowed[i+1])?k:0);++z){
                const auto rem=need[i]-std::int64_t(a)*v-std::int64_t(b)*z;
                const auto required=rem<=0?0:(rem+b-1)/b;
                if(required>k)continue;
                const int u=suffix[std::size_t(required)];
                if(u>=0){
                    next[key(v,z)]=dp[key(u,v)]+z;
                    back[std::size_t(i)*rows+key(v,z)]=u;
                }
            }
        }
        dp.swap(next);
    }
    int v=0;for(int x=1;x<=k;++x)if(dp[key(x,0)]<dp[key(v,0)])v=x;
    if(dp[key(v,0)]==inf)return std::nullopt;
    NeighborSplashPlan result{dp[key(v,0)],std::vector<int>(n)};
    for(int i=n-1,z=0;i>=0;--i){
        result.uses[i]=v;const int u=back[std::size_t(i)*rows+key(v,z)];z=v;v=u;
    }
    return result;
}
}  // namespace eez::daily
