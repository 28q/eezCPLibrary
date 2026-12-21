#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGMaximumWeightAntichain.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DAGMaximumWeightAntichain.hpp.html
#include "MaxFlow.hpp"
#include "TopologicalSort.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct DAGMaximumWeightAntichain { std::int64_t weight; std::vector<int> vertices; };

// Comparability is strict reachability in the input DAG, not just adjacency.
inline DAGMaximumWeightAntichain maximum_weight_dag_antichain(
    std::span<const std::int64_t> weight,std::span<const std::pair<int,int>> edges) {
    using I=std::int64_t;
    if(weight.size()>static_cast<std::size_t>((std::numeric_limits<int>::max()-2)/2))
        throw std::length_error("weighted antichain graph size");
    const int n=static_cast<int>(weight.size()),s=2*n,t=s+1;
    I total=0;
    for(I w:weight) if(w>0) {
        if(w>std::numeric_limits<I>::max()-total) throw std::overflow_error("positive antichain weight sum");
        total+=w;
    }
    std::vector<std::vector<int>> g(n);
    for(auto [u,v]:edges) {
        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("weighted antichain edge endpoint");
        g[u].push_back(v);
    }
    if(!topological_sort(g).acyclic()) throw std::invalid_argument("weighted antichain requires a DAG");
    if(!total) return {0,{}};
    MaxFlow flow(t+1);
    for(int v=0;v<n;++v) if(weight[v]>0) {
        flow.add_edge(s,v,weight[v]);flow.add_edge(n+v,t,weight[v]);
    }
    // R vertices also act as transit states, so L(u)->R(v) paths represent
    // transitive comparability without explicitly storing the closure.
    for(auto [u,v]:edges) {
        flow.add_edge(u,n+v,total);
        flow.add_edge(n+u,n+v,total);
    }
    const auto cut=flow.flow(s,t,total);
    const auto from_source=flow.min_cut(s);
    DAGMaximumWeightAntichain result{0,{}};
    for(int v=0;v<n;++v) if(weight[v]>0 && from_source[v] && !from_source[n+v]) {
        result.vertices.push_back(v);result.weight+=weight[v];
    }
    if(result.weight!=total-cut) throw std::logic_error("weighted antichain cut invariant");
    return result;
}
}  // namespace eez::daily
