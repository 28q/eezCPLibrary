#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDiameterPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameterPartition.hpp.html
#include "TreeDiameter.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct DiameterPartition { int components; std::vector<std::size_t> cut_edges; std::vector<int> component; };

// Minimize the number of cuts subject to the bound in each remaining component.
inline DiameterPartition partition_tree_diameter(
    int n,std::span<const TreeLengthEdge> edges,std::int64_t max_diameter) {
    using Id=std::size_t;
    using W=std::int64_t;
    if (n<0 || max_diameter<0) throw std::invalid_argument("negative diameter partition parameter");
    std::vector<std::vector<Id>> adj(n);
    for (Id i=0;i<edges.size();++i) {
        auto [u,v,w]=edges[i];
        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("diameter partition vertex");
        if (w<0) throw std::invalid_argument("negative diameter edge length");
        adj[u].push_back(i); adj[v].push_back(i);
    }
    std::vector<int> parent(n,-2),order;
    std::vector<Id> incoming(n,edges.size());
    for (int r=0;r<n;++r) if (parent[r]==-2) {
        auto start=order.size();
        parent[r]=-1; order.push_back(r);
        for (Id j=start;j<order.size();++j) {
            const int u=order[j];
            for (Id e:adj[u]) if (e!=incoming[u]) {
                const auto& edge=edges[e];
                const int v=edge.u==u ? edge.v : edge.u;
                if (parent[v]!=-2) throw std::invalid_argument("diameter partition requires forest");
                parent[v]=u; incoming[v]=e; order.push_back(v);
            }
        }
    }
    std::vector<W> depth(n);
    std::vector<bool> cut(edges.size());
    std::vector<std::pair<W,Id>> branches;
    for (Id i=order.size();i-->0;) {
        const int u=order[i];
        branches.clear();
        for (Id e:adj[u]) if (e!=incoming[u]) {
            const auto [a,b,w]=edges[e];
            const int v=a==u ? b : a;
            if (w>max_diameter-depth[v]) cut[e]=true;
            else branches.emplace_back(w+depth[v],e);
        }
        std::sort(branches.begin(),branches.end());
        while (branches.size()>=2 && branches.back().first>max_diameter-branches[branches.size()-2].first) {
            cut[branches.back().second]=true; branches.pop_back();
        }
        if (!branches.empty()) depth[u]=branches.back().first;
    }
    DiameterPartition result{0,{},std::vector<int>(n)};
    for (int u:order)
        result.component[u]=parent[u]==-1 || cut[incoming[u]] ? result.components++ : result.component[parent[u]];
    for (Id e=0;e<edges.size();++e) if (cut[e]) result.cut_edges.push_back(e);
    return result;
}
}  // namespace eez::daily
