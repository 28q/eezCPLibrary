#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineTreePathPositions.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/OfflineTreePathPositions.hpp.html
#include "OfflineLCA.hpp"
#include <cstddef>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
struct TreePathPositionQuery { int from,to,k; };

// Returns the vertex k edges after from on the path to to, or -1.
inline std::vector<int> offline_tree_path_positions(
    std::span<const int> parent,std::span<const TreePathPositionQuery> queries) {
    using Id=std::size_t;
    std::vector<std::pair<int,int>> pairs;
    pairs.reserve(queries.size());
    for (auto [a,b,k]:queries) { (void)k; pairs.emplace_back(a,b); }
    const auto lca=offline_lca(parent,pairs);
    const int n=static_cast<int>(parent.size());
    std::vector<std::vector<int>> children(n);
    std::vector<int> roots, todo, depth(n);
    for (int v=0;v<n;++v) {
        if (parent[v]==-1) roots.push_back(v);
        else children[parent[v]].push_back(v);
    }
    todo=roots;
    for (Id i=0;i<todo.size();++i) {
        int v=todo[i];
        for (int w:children[v]) { depth[w]=depth[v]+1; todo.push_back(w); }
    }
    std::vector<std::vector<std::pair<int,Id>>> at(n);
    for (Id i=0;i<queries.size();++i) if (lca[i]!=-1) {
        const auto [a,b,k]=queries[i];
        const int x=depth[a]-depth[lca[i]], y=depth[b]-depth[lca[i]];
        if (k<0 || k>x+y) continue;
        if (k<=x) at[a].emplace_back(depth[a]-k,i);
        else at[b].emplace_back(depth[b]-(x+y-k),i);
    }
    std::vector<int> ans(queries.size(),-1);
    std::vector<int> path;
    std::vector<std::pair<int,Id>> stack;
    auto enter=[&](int v) {
        path.push_back(v); stack.emplace_back(v,0);
        for (auto [d,i]:at[v]) ans[i]=path[d];
    };
    for (int r:roots) {
        enter(r);
        while (!stack.empty()) {
            auto& [u,i]=stack.back();
            if (i==children[u].size()) { stack.pop_back(); path.pop_back(); }
            else enter(children[u][i++]);
        }
    }
    return ans;
}
}  // namespace eez::daily
