#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteWeightedVertexCover.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteWeightedVertexCover.hpp.html
#include "MaxFlow.hpp"
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct BipartiteWeightedVertexCover {
    long long cover_cost, independent_weight;
    std::vector<int> left_cover,right_cover,left_independent,right_independent;
    std::vector<long long> edge_packing;
};

inline BipartiteWeightedVertexCover minimum_weight_bipartite_vertex_cover(
    std::span<const long long> left,std::span<const long long> right,
    std::span<const std::pair<int,int>> edges) {
    using Id=std::size_t;
    constexpr auto max_vertices=Id(std::numeric_limits<int>::max())-2;
    constexpr auto limit=std::numeric_limits<long long>::max()-1;
    if(left.size()>max_vertices || right.size()>max_vertices-left.size())
        throw std::length_error("weighted bipartite cover vertex count");
    const int nl=static_cast<int>(left.size()),nr=static_cast<int>(right.size());
    const int s=nl+nr,t=s+1;
    MaxFlow flow(t+1);
    long long total=0;
    auto add_weight=[&](int u,int v,long long weight) {
        if(weight<0) throw std::invalid_argument("negative bipartite cover weight");
        if(weight>limit-total) throw std::overflow_error("bipartite vertex weight sum");
        total+=weight;flow.add_edge(u,v,weight);
    };
    for(int l=0;l<nl;++l) add_weight(s,l,left[l]);
    for(int r=0;r<nr;++r) add_weight(nl+r,t,right[r]);
    const auto offset=flow.edge_count();
    for(auto [l,r]:edges) {
        if(l<0 || l>=nl || r<0 || r>=nr) throw std::out_of_range("weighted bipartite endpoint");
        flow.add_edge(l,nl+r,total+1);
    }
    const auto cost=flow.flow(s,t);
    const auto from_source=flow.min_cut(s);
    BipartiteWeightedVertexCover ans{cost,total-cost,{},{},{},{},{}};
    for(int l=0;l<nl;++l)
        (from_source[l]?ans.left_independent:ans.left_cover).push_back(l);
    for(int r=0;r<nr;++r)
        (from_source[nl+r]?ans.right_cover:ans.right_independent).push_back(r);
    ans.edge_packing.reserve(edges.size());
    for(Id i=0;i<edges.size();++i) ans.edge_packing.push_back(flow.edge(offset+i).flow);
    return ans;
}

}  // namespace eez::daily
