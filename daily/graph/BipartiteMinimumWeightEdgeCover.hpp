#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteMinimumWeightEdgeCover.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMinimumWeightEdgeCover.hpp.html
#include "MinCostFlow.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct WeightedEdgeCoverEdge { int left,right; std::int64_t weight; };
struct BipartiteMinimumWeightEdgeCover { std::int64_t weight; std::vector<std::size_t> edges; };

inline std::optional<BipartiteMinimumWeightEdgeCover> minimum_weight_bipartite_edge_cover(
    int nl,int nr,std::span<const WeightedEdgeCoverEdge> edges) {
    using Id=std::size_t;
    using I=std::int64_t;
    if(nl<0 || nr<0) throw std::invalid_argument("negative edge cover size");
    if(nl>std::numeric_limits<int>::max()-nr-4) throw std::length_error("edge cover vertex count");
    constexpr I budget=std::numeric_limits<I>::max()/8;
    const int n=nl+nr,s=n,t=n+1,x=n+2,y=n+3;
    I magnitude=0,negative_cost=0;
    std::vector<bool> incident(n),covered(n);
    for(auto [l,r,w]:edges) {
        if(l<0 || l>=nl || r<0 || r>=nr) throw std::out_of_range("edge cover endpoint");
        if(w< -budget || w>budget) throw std::overflow_error("edge cover weight magnitude");
        const I a=w<0?-w:w;
        if(a>budget-magnitude) throw std::overflow_error("edge cover absolute weight sum");
        magnitude+=a;
        incident[l]=incident[nl+r]=true;
        if(w<0) {covered[l]=covered[nl+r]=true;negative_cost+=w;}
    }
    if(std::find(incident.begin(),incident.end(),false)!=incident.end()) return std::nullopt;

    // Model lower bounds on s->L and R->t as balances at x,y. Vertices
    // already covered by a negative edge have no lower bound.
    MinCostFlow flow(n+4);
    int need_left=0,need_right=0;
    for(int l=0;l<nl;++l) {
        const int need=!covered[l];
        flow.add_edge(s,l,n-need,0);
        if(need) {flow.add_edge(x,l,1,0);++need_left;}
    }
    for(int r=0;r<nr;++r) {
        const int v=nl+r,need=!covered[v];
        flow.add_edge(v,t,n-need,0);
        if(need) {flow.add_edge(v,y,1,0);++need_right;}
    }
    flow.add_edge(t,s,n,0);
    flow.add_edge(s,y,need_left,0);
    flow.add_edge(x,t,need_right,0);
    std::vector<Id> ids(edges.size());
    for(Id i=0;i<edges.size();++i) {
        const auto [l,r,w]=edges[i];
        if(w>=0) ids[i]=flow.add_edge(l,nl+r,1,w);
    }
    const auto opt=flow.flow(x,y,need_left+need_right);
    if(opt.flow!=need_left+need_right) return std::nullopt;
    BipartiteMinimumWeightEdgeCover result{negative_cost+opt.cost,{}};
    for(Id i=0;i<edges.size();++i)
        if(edges[i].weight<0 || flow.edge(ids[i]).flow) result.edges.push_back(i);
    return result;
}
}  // namespace eez::daily
