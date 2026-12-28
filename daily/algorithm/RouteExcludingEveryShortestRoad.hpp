#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RouteExcludingEveryShortestRoad.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RouteExcludingEveryShortestRoad.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"
#include <optional>

namespace eez::daily {
struct RouteExcludingEveryShortestRoad {
    struct Arc{int u,v;std::uint32_t length;};struct Result{std::vector<int>removed;std::optional<std::int64_t>distance;};
    static Result solve(int n,const std::vector<Arc>& arcs,int s,int t){
        using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);int m=size(arcs.size());WeightedDigraph g(n),rev(n);
        for(auto [u,v,w]:arcs){check(u>=0&&u<n&&v>=0&&v<n&&w>0);g[u].push_back({v,w});rev[v].push_back({u,w});}
        auto a=dijkstra(g,s).dist;if(!a[t])return {{},std::nullopt};auto b=dijkstra(rev,t).dist;Result r;WeightedDigraph keep(n);
        for(int i=0;i<m;++i){auto [u,v,w]=arcs[i];if(a[u]&&b[v]&&*a[u]<=*a[t]&&w<=*a[t]-*a[u]&&*b[v]==*a[t]-*a[u]-w)r.removed.push_back(i);
            else keep[u].push_back({v,w});}
        r.distance=dijkstra(keep,s).dist[t];return r;
    }
};
} // namespace eez::daily
