#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MutuallyReachableDepotInstallations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MutuallyReachableDepotInstallations.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/StronglyConnectedComponents.hpp"
#include <utility>

namespace eez::daily {
struct MutuallyReachableDepotInstallations {
    using Arc=std::pair<int,int>;struct Result{int depots;std::uint64_t total;int ways;};
    static Result minimum(std::span<const std::uint32_t> cost,std::span<const Arc> arcs,int mod=1000000007){
        using namespace transport_detail;int n=size(cost.size());check(mod>0);std::vector<std::vector<int>>g(n);
        for(auto[u,v]:arcs){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);}auto c=scc_ids(g);std::vector<std::uint32_t> price(c.count,UINT32_MAX);std::vector<int>cnt(c.count);
        for(int i=0;i<n;++i){int j=c.id[i];if(cost[i]<price[j]){cnt[j]=0;price[j]=cost[i];}if(cost[i]==price[j])++cnt[j];}
        Result a{c.count,0,1%mod};for(int i=0;i<c.count;++i){a.total+=price[i];a.ways=int((std::int64_t(a.ways)*cnt[i])%mod);}
        return a;
    }
};
} // namespace eez::daily
