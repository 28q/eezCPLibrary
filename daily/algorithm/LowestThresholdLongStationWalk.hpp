#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LowestThresholdLongStationWalk.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LowestThresholdLongStationWalk.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct LowestThresholdLongStationWalk {
    using Arc=std::pair<int,int>;
    static std::optional<int> minimum(std::span<const int> value,std::span<const Arc> road,std::uint64_t k){
        using namespace transport_detail;int n=size(value.size());check(k>0);std::vector<std::vector<int>>g(n);for(auto[u,v]:road){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);}
        std::vector<int> limits(value.begin(),value.end());std::sort(limits.begin(),limits.end());limits.erase(std::unique(limits.begin(),limits.end()),limits.end());
        auto can=[&](int lim){std::vector<std::size_t>d(n);std::vector<int>q,dist(n,1);std::size_t active=0;
            for(int i=0;i<n;++i)if(value[i]<=lim){++active;for(int j:g[i])if(value[j]<=lim)++d[j];}
            for(int i=0;i<n;++i)if(value[i]<=lim&&d[i]==0)q.push_back(i);
            for(std::size_t j=0;j<q.size();++j){int u=q[j];if(U(dist[u])>=k)return true;for(int v:g[u])if(value[v]<=lim){dist[v]=std::max(dist[v],dist[u]+1);if(--d[v]==0)q.push_back(v);}}
            return q.size()!=active;};
        std::size_t lo=0,hi=limits.size();while(lo<hi){auto m=lo+(hi-lo)/2;if(can(limits[m]))hi=m;else lo=m+1;}
        if(lo==limits.size())return {};
        return limits[lo];
    }
};
} // namespace eez::daily
