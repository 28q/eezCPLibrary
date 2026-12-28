#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RegrowingCropsDailyReturnRadius.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RegrowingCropsDailyReturnRadius.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"

namespace eez::daily {
struct RegrowingCropsDailyReturnRadius {
    struct Road{int a,b;std::uint32_t length;};
    static std::optional<std::uint64_t> minimum(int n,const std::vector<Road>& roads,int home,const std::vector<int>& crops,
                                                 std::uint32_t k,std::uint32_t days){
        using transport_detail::check;auto legal=[n](int v){return v>=0&&v<n;};check(legal(home)&&k>0);
        WeightedDigraph g(n);for(auto[a,b,w]:roads){check(legal(a)&&legal(b));g[a].push_back({b,w});g[b].push_back({a,w});}
        std::vector<bool> seen(n);for(int v:crops){check(legal(v)&&!seen[v]);seen[v]=true;}
        if(!days)return 0;
        auto d=dijkstra(g,home);std::vector<std::uint64_t> dist;for(int v:crops)if(d.dist[v])dist.push_back(*d.dist[v]);
        auto want=std::min(k,days);if(dist.size()<want)return std::nullopt;
        std::sort(dist.begin(),dist.end());return 2*dist[want-1];
    }
};
} // namespace eez::daily
