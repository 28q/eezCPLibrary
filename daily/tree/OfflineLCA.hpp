#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineLCA.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Parent -1 denotes a root. Answers are in input query order.
inline std::vector<int> offline_lca(std::span<const int> parent,
                                    std::span<const std::pair<int,int>> queries) {
    using Id = std::size_t;
    if (parent.size() > static_cast<Id>(std::numeric_limits<int>::max())) throw std::length_error("too many vertices");
    const int n = static_cast<int>(parent.size());
    std::vector<std::vector<int>> children(n);
    for (int v=0; v<n; ++v) {
        const int p=parent[v];
        if (p < -1 || p >= n) throw std::out_of_range("parent vertex");
        if (p >= 0) children[p].push_back(v);
    }
    std::vector<std::vector<std::pair<int,Id>>> at(n);
    for (Id i=0; i<queries.size(); ++i) {
        const auto [u,v]=queries[i];
        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("LCA query vertex");
        at[u].emplace_back(v,i);
        at[v].emplace_back(u,i);
    }
    std::vector<int> ans(queries.size(),-1), dsu(n), size(n,1), ancestor(n), root(n,-1);
    std::vector<bool> done(n);
    auto find=[&](int u) {
        while (u!=dsu[u]) { dsu[u]=dsu[dsu[u]]; u=dsu[u]; }
        return u;
    };
    struct Frame { int vertex; Id next; };
    std::vector<Frame> stack;
    int seen=0;
    auto enter=[&](int v,int r) { dsu[v]=ancestor[v]=v; root[v]=r; ++seen; stack.push_back({v,0}); };
    for (int r=0; r<n; ++r) if (parent[r]==-1) {
        enter(r,r);
        while (!stack.empty()) {
            auto& [v,i]=stack.back();
            if (i<children[v].size()) { enter(children[v][i++],r); continue; }
            done[v]=true;
            for (auto [w,id]:at[v]) if (root[w]==r && done[w]) ans[id]=ancestor[find(w)];
            const int u=v;
            stack.pop_back();
            if (!stack.empty()) {
                const int p=stack.back().vertex;
                int a=find(p),b=find(u);
                if (size[a]<size[b]) std::swap(a,b);
                dsu[b]=a; size[a]+=size[b]; ancestor[a]=p;
            }
        }
    }
    if (seen!=n) throw std::invalid_argument("parent array contains a cycle");
    return ans;
}
}  // namespace eez::daily
