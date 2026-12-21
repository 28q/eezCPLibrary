#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGTransitiveReduction.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DAGTransitiveReduction.hpp.html
#include "TopologicalSort.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

inline std::optional<std::vector<std::size_t>> dag_transitive_reduction(
    int n,std::span<const std::pair<int,int>> edges) {
    using Id=std::size_t;
    using Word=std::uint64_t;
    if(n<0) throw std::invalid_argument("negative DAG vertex count");
    std::vector<std::vector<int>> g(n);
    std::vector<std::vector<Id>> outgoing(n);
    for(Id i=0;i<edges.size();++i) {
        auto [u,v]=edges[i];
        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("DAG endpoint");
        g[u].push_back(v);outgoing[u].push_back(i);
    }
    const auto topo=topological_sort(g);
    if(!topo.acyclic()) return std::nullopt;
    std::vector<int> number(n);
    for(int i=0;i<n;++i) number[topo.order[i]]=i;
    std::vector<int> indegree(n);
    for(auto& row:outgoing) {
        std::sort(row.begin(),row.end(),[&](Id a,Id b) {
            return std::pair{number[edges[a].second],a}<std::pair{number[edges[b].second],b};
        });
        row.erase(std::unique(row.begin(),row.end(),[&](Id a,Id b) {
            return edges[a].second==edges[b].second;
        }),row.end());
        for(auto e:row) ++indegree[edges[e].second];
    }
    std::vector<bool> keep(edges.size()),candidate(n);
    for(const auto& row:outgoing) for(Id id:row) {
        const int v=edges[id].second;
        if(row.size()==1 || indegree[v]==1) keep[id]=true;
        else candidate[v]=true;
    }
    std::vector<int> targets;
    for(int v:topo.order) if(candidate[v]) targets.push_back(v);
    std::vector<Word> mask(n),reach(n);
    // A direct successor can be an alternate path only if its topological rank is earlier.
    for(Id base=0;base<targets.size();base+=64) {
        const Id width=std::min(Id{64},targets.size()-base);
        for(Id j=0;j<width;++j) mask[targets[base+j]]=Word{1}<<j;
        for(auto it=topo.order.rbegin();it!=topo.order.rend();++it) {
            const int u=*it;
            Word seen=0;
            for(Id id:outgoing[u]) {
                const int v=edges[id].second;
                if(mask[v] && !(seen&mask[v])) keep[id]=true;
                seen|=reach[v];
            }
            reach[u]=seen|mask[u];
        }
        for(Id j=0;j<width;++j) mask[targets[base+j]]=0;
    }
    std::vector<Id> result;
    for(Id i=0;i<keep.size();++i) if(keep[i]) result.push_back(i);
    return result;
}

}  // namespace eez::daily
