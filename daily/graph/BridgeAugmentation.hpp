#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BridgeAugmentation.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BridgeAugmentation.hpp.html
#include "Lowlink.hpp"
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Connected input. Added edges may be parallel to previous input edges.
inline std::vector<std::pair<int,int>> augment_bridges(
    int n,std::span<const std::pair<int,int>> edges) {
    const Lowlink cut(n,edges);
    if (!n) return {};
    const int k=static_cast<int>(cut.groups.size());
    if (cut.bridge_forest.size()+1!=cut.groups.size())
        throw std::invalid_argument("bridge augmentation requires a connected graph");
    if (k==1) return {};
    std::vector<std::vector<int>> adj(k);
    for (auto [u,v,id]:cut.bridge_forest) {
        (void)id;
        adj[u].push_back(v); adj[v].push_back(u);
    }
    std::vector<int> leaf;
    std::vector<std::pair<int,int>> stack{{0,-1}};
    while (!stack.empty()) {
        const auto [u,p]=stack.back(); stack.pop_back();
        if (adj[u].size()==1) leaf.push_back(cut.groups[u].front());
        for (int v:adj[u]) if (v!=p) stack.emplace_back(v,u);
    }
    if (leaf.size()%2) leaf.push_back(leaf.front());
    const auto half=leaf.size()/2;
    std::vector<std::pair<int,int>> out;
    for (std::size_t i=0;i<half;++i) out.emplace_back(leaf[i],leaf[i+half]);
    return out;
}
}  // namespace eez::daily
