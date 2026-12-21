#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BatchEdgeFailureConnectivity.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BatchEdgeFailureConnectivity.hpp.html
#include "../data-structure/RollbackUnionFind.hpp"
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct BatchEdgeFailureQuery { int a,b; std::vector<std::size_t> removed_edges; };
struct BatchEdgeFailureAnswer { bool connected; int components,size_a,size_b; };

// Each query starts from the original undirected graph.
inline std::vector<BatchEdgeFailureAnswer> batch_edge_failure_connectivity(
    int n,std::span<const std::pair<int,int>> edges,std::span<const BatchEdgeFailureQuery> queries) {
    using Size=std::size_t;
    if (n<0) throw std::invalid_argument("negative edge-failure graph size");
    auto check=[&](int v) { if (v<0 || v>=n) throw std::out_of_range("batch failure vertex"); };
    for (auto [u,v]:edges) { check(u);check(v); }
    const Size q=queries.size();
    if (!q) return {};
    std::vector<std::vector<Size>> absent(edges.size());
    for (Size i=0;i<q;++i) {
        check(queries[i].a); check(queries[i].b);
        for (Size e:queries[i].removed_edges) {
            auto& v=absent.at(e);
            if (v.empty() || v.back()!=i) v.push_back(i);
        }
    }
    Size base=1;
    while (base<q) {
        if (base>std::numeric_limits<Size>::max()/2) throw std::length_error("too many failure queries");
        base*=2;
    }
    if (base>std::vector<std::vector<Size>>{}.max_size()/2) throw std::length_error("too many failure queries");
    std::vector<std::vector<Size>> active(2*base);
    RollbackUnionFind uf(n);
    auto include=[&](Size l,Size r,Size edge) {
        for (l+=base,r+=base;l<r;l/=2,r/=2) {
            if (l&1) active[l++].push_back(edge);
            if (r&1) active[--r].push_back(edge);
        }
    };
    for (Size i=0;i<edges.size();++i) {
        const auto [u,v]=edges[i];
        if (u==v) continue;
        if (absent[i].empty()) { uf.merge(u,v); continue; }
        Size begin=0;
        for (Size time:absent[i]) { include(begin,time,i); begin=time+1; }
        include(begin,q,i);
    }
    std::vector<BatchEdgeFailureAnswer> result(q);
    auto solve=[&](auto&& self,Size node)->void {
        const auto saved=uf.snapshot();
        for (Size e:active[node]) uf.merge(edges[e].first,edges[e].second);
        if (node<base) { self(self,node*2); self(self,node*2+1); }
        else if (node-base<q) {
            const Size i=node-base;
            const int a=queries[i].a,b=queries[i].b;
            result[i]={uf.same(a,b),uf.component_count(),uf.size(a),uf.size(b)};
        }
        uf.rollback(saved);
    };
    solve(solve,1);
    return result;
}
}  // namespace eez::daily
