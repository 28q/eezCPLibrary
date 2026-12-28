#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparateRoadSystemMeetingStations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SeparateRoadSystemMeetingStations.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"
#include <optional>

namespace eez::daily {
struct SeparateRoadSystemMeetingStations {
    struct Arc{int from,to;std::uint32_t cost;};struct Result{std::uint64_t cost;std::vector<int> stations;};
    static std::optional<Result> best(int n,const std::vector<Arc>& first,const std::vector<Arc>& second,int s,int t) {
        using namespace transport_detail;check(n>0&&0<=s&&s<n&&0<=t&&t<n);
        auto reach=[&](const auto& e,int start){WeightedDigraph g(n);for(auto [u,v,w]:e){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});}return dijkstra(g,start).dist;};
        auto a=reach(first,s),b=reach(second,t);std::optional<Result>best;for(int v=0;v<n;++v)if(a[v]&&b[v]){U cost=U(*a[v])+U(*b[v]);
            if(!best||cost<best->cost)best=Result{cost,{v}};else if(cost==best->cost)best->stations.push_back(v);}
        return best;
    }
};
} // namespace eez::daily
