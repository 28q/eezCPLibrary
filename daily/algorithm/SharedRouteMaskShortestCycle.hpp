#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedRouteMaskShortestCycle.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedRouteMaskShortestCycle.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <bit>
#include <optional>

namespace eez::daily {
struct SharedRouteMaskShortestCycle {
    static std::optional<int> length(std::span<const std::uint64_t> masks){
        std::array<int,64>cnt{};std::vector<std::uint64_t>a;for(auto x:masks)if(x){for(auto bits=x;bits;bits&=bits-1)if(++cnt[std::countr_zero(bits)]>=3)return 3;a.push_back(x);}
        int n=int(a.size()),best=n+1;std::vector<std::vector<int>>g(n);for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(a[i]&a[j]){g[i].push_back(j);g[j].push_back(i);}
        for(int s=0;s<n;++s){std::vector<int>d(n,-1),par(n,-1),q{s};d[s]=0;for(std::size_t j=0;j<q.size();++j){int v=q[j];for(int u:g[v]){
                    if(d[u]<0){d[u]=d[v]+1;par[u]=v;q.push_back(u);}else if(par[v]!=u&&par[u]!=v)best=std::min(best,d[u]+d[v]+1);}}}
        if(best>n)return {};
        return best;
    }
};
} // namespace eez::daily
