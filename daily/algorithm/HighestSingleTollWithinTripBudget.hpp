#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HighestSingleTollWithinTripBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HighestSingleTollWithinTripBudget.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"
#include <optional>

namespace eez::daily {
struct HighestSingleTollWithinTripBudget {
    struct Arc{int u,v;std::uint32_t cost;};struct Result{std::uint32_t cost;int road;};
    static std::optional<Result> best(int n,const std::vector<Arc>& arcs,int s,int t,std::uint64_t budget) {
        using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);int m=size(arcs.size());WeightedDigraph g(n),rev(n);
        for(auto[u,v,w]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});rev[v].push_back({u,w});}auto a=dijkstra(g,s).dist,b=dijkstra(rev,t).dist;
        std::optional<Result>ans;for(int i=0;i<m;++i){auto[u,v,w]=arcs[i];if(!a[u]||!b[v]||U(*a[u])>budget||w>budget-U(*a[u])||U(*b[v])>budget-U(*a[u])-w)continue;
            if(!ans||w>ans->cost)ans=Result{w,i};}return ans;
    }
};
} // namespace eez::daily
