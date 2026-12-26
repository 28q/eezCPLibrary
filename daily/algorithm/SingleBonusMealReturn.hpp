#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleBonusMealReturn.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleBonusMealReturn.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"
#include <optional>
#include <queue>
#include <functional>

namespace eez::daily {
struct MealRoad{int u,v;std::uint32_t time;};struct MealStop{int city;std::uint32_t bonus;};
inline std::vector<std::optional<std::int64_t>> meal_return_savings(int n,std::span<const MealRoad>roads,std::span<const MealStop>meals,int home){
    using namespace transport_detail;using I=std::int64_t;check(home>=0&&home<n);WeightedDigraph g(n);
    for(auto [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});g[v].push_back({u,w});}
    auto orig=dijkstra(g,home).dist;
    // Distances via a meal can be almost twice a shortest simple-path length.
    // Add a common nonnegative offset and store unsigned labels for that phase.
    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;std::vector<std::optional<U>>d(n);
    constexpr U offset=std::numeric_limits<std::uint32_t>::max();auto relax=[&](int v,U x){if(!d[v]||x<*d[v]){d[v]=x;q.emplace(x,v);}};
    for(auto [u,b]:meals){check(u>=0&&u<n);if(orig[u])relax(u,U(*orig[u])+offset-b);}
    while(!q.empty()){auto [x,u]=q.top();q.pop();if(d[u]!=x)continue;
        for(auto [v,w]:g[u])if(x<=std::numeric_limits<U>::max()-U(w))relax(v,x+U(w));}
    std::vector<std::optional<I>>result(n);for(int i=0;i<n;++i)if(orig[i]&&d[i]){U orig_plus=U(*orig[i])+offset;
        if(orig_plus>=*d[i])result[i]=I(orig_plus-*d[i]);else{U loss=*d[i]-orig_plus;if(loss>(U(1)<<63))throw std::overflow_error("meal detour");
            result[i]=loss==(U(1)<<63)?std::numeric_limits<I>::min():-I(loss);}}
    return result;
}
} // namespace eez::daily
