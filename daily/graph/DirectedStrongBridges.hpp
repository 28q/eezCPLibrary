#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedStrongBridges.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DirectedStrongBridges.hpp.html
#include "DominatorTree.hpp"
#include "StronglyConnectedComponents.hpp"
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct DirectedStrongBridge {
    std::size_t edge;
    int root;
    bool disconnects_from_root,disconnects_to_root;
};

inline std::vector<DirectedStrongBridge> directed_strong_bridges(
    int n,std::span<const std::pair<int,int>> edges) {
    using Id=std::size_t;
    if(n<0) throw std::invalid_argument("negative strong-bridge graph size");
    if(n==std::numeric_limits<int>::max()) throw std::length_error("strong-bridge graph size");
    std::vector<std::vector<int>> g(n);
    for(auto [u,v]:edges) {
        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("strong-bridge graph endpoint");
        g[u].push_back(v);
    }
    const auto scc=scc_ids(g);
    std::vector<int> root(scc.count,-1),size(scc.count),local(n);
    for(int v=0;v<n;++v) {
        const int c=scc.id[v];
        if(root[c]<0) root[c]=v;
        local[v]=size[c]++;
    }
    std::vector<std::vector<Id>> inside(scc.count);
    for(Id i=0;i<edges.size();++i) {
        auto [u,v]=edges[i];
        if(u!=v && scc.id[u]==scc.id[v]) inside[scc.id[u]].push_back(i);
    }
    std::vector<unsigned char> flags(edges.size());
    for(int c=0;c<scc.count;++c) if(size[c]>1) {
        const int k=size[c];
        for(unsigned dir=0;dir<2;++dir) {
            std::vector<std::vector<int>> subgraph(k);
            auto local_arc=[&](Id i) {
                auto [u,v]=edges[i];
                if(dir) std::swap(u,v);
                return std::pair{local[u],local[v]};
            };
            for(Id i:inside[c]) {
                const auto [u,v]=local_arc(i);
                subgraph[u].push_back(v);
            }
            const auto parent=dominator_tree(subgraph,0);
            std::vector<std::vector<int>> child(k);
            for(int v=1;v<k;++v) child[parent[v]].push_back(v);
            std::vector<int> entry(k),exit(k);
            std::vector<std::pair<int,Id>> stack{{0,0}};
            int timer=1;
            while(!stack.empty()) {
                auto& [v,i]=stack.back();
                if(i==child[v].size()) {exit[v]=timer;stack.pop_back();}
                else {
                    const int u=child[v][i++];
                    entry[u]=timer++;stack.emplace_back(u,0);
                }
            }
            std::vector<unsigned char> count(k);
            std::vector<Id> unique(k);
            // If u is outside v's dominator subtree, the root can reach u without
            // visiting v. Each such u->v is a distinct possible final edge.
            for(Id i:inside[c]) {
                const auto [u,v]=local_arc(i);
                if(entry[v]<=entry[u] && entry[u]<exit[v]) continue;
                if(count[v]<2) {++count[v];unique[v]=i;}
            }
            for(int v=1;v<k;++v) if(count[v]==1) flags[unique[v]]|=1U<<dir;
        }
    }
    std::vector<DirectedStrongBridge> result;
    for(Id i=0;i<edges.size();++i) if(flags[i])
        result.push_back({i,root[scc.id[edges[i].first]],bool(flags[i]&1U),bool(flags[i]&2U)});
    return result;
}
}  // namespace eez::daily
