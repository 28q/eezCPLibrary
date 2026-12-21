#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/StrongOrientation.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/StrongOrientation.hpp.html
#include "Lowlink.hpp"
#include <cstddef>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {

// The output at index i is an orientation of input edge i.
inline std::optional<std::vector<std::pair<int,int>>> strong_orientation(
    int n,std::span<const std::pair<int,int>> edges) {
    using Id=std::size_t;
    Lowlink cut(n,edges);
    if (cut.groups.size()>1) return std::nullopt; // bridge or disconnected
    std::vector<std::pair<int,int>> out(edges.size());
    if (!n) return out;
    std::vector<std::vector<Id>> adj(n);
    for (Id i=0;i<edges.size();++i) {
        const auto [u,v]=edges[i];
        adj[u].push_back(i); adj[v].push_back(i);
    }
    std::vector<bool> seen(n),used(edges.size());
    std::vector<std::pair<int,Id>> stack{{0,0}};
    seen[0]=true;
    while (!stack.empty()) {
        auto& [u,k]=stack.back();
        if (k==adj[u].size()) { stack.pop_back(); continue; }
        const auto id=adj[u][k++];
        if (used[id]) continue;
        used[id]=true;
        const auto [a,b]=edges[id];
        const int v=u==a ? b : a;
        out[id]={u,v};
        if (!seen[v]) { seen[v]=true; stack.emplace_back(v,0); }
    }
    return out;
}
}  // namespace eez::daily
