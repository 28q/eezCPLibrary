#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KCoreDecomposition.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/KCoreDecomposition.hpp.html
#include <algorithm>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct KCoreDecomposition {
    std::vector<int> core,order;
    int degeneracy=0;
};

inline KCoreDecomposition k_core_decomposition(
    int n,std::span<const std::pair<int,int>> edges) {
    if (n<0) throw std::invalid_argument("negative graph size");
    if (edges.size()>std::size_t(std::numeric_limits<int>::max()/2))
        throw std::length_error("too many core decomposition edges");
    std::vector<std::vector<int>> adj(n);
    for (auto [u,v]:edges) {
        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("core decomposition vertex");
        if (u==v) throw std::invalid_argument("core decomposition self-loop");
        adj[u].push_back(v); adj[v].push_back(u);
    }
    KCoreDecomposition r{std::vector<int>(n),std::vector<int>(n)};
    auto& d=r.core; auto& order=r.order;
    int max_deg=0;
    for (int u=0;u<n;++u) { d[u]=int(adj[u].size()); max_deg=std::max(max_deg,d[u]); }
    std::vector<int> first(std::size_t(max_deg)+1),pos(n);
    for (int x:d) ++first[x];
    for (int x=0,i=0;x<=max_deg;++x) { int count=first[x]; first[x]=i; i+=count; }
    auto next=first;
    for (int u=0;u<n;++u) { pos[u]=next[d[u]]++; order[pos[u]]=u; }
    for (int u:order) {
        for (int v:adj[u]) if (d[v]>d[u]) {
            const int j=first[d[v]]++, w=order[j];
            std::swap(order[pos[v]],order[j]); std::swap(pos[v],pos[w]);
            --d[v];
        }
        r.degeneracy=std::max(r.degeneracy,d[u]);
    }
    return r;
}

} // namespace eez::daily
