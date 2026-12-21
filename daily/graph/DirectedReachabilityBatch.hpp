#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedReachabilityBatch.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DirectedReachabilityBatch.hpp.html
#include "StronglyConnectedComponents.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Answers many directed reachability queries with only linear working space.
inline std::vector<bool> directed_reachability_batch(
    const std::vector<std::vector<int>>& graph,std::span<const std::pair<int,int>> query) {
    using Id=std::size_t;
    if (graph.size()>static_cast<Id>(std::numeric_limits<int>::max()))
        throw std::length_error("too many reachability vertices");
    const auto check=[&](int v) {
        if (v<0 || static_cast<Id>(v)>=graph.size()) throw std::out_of_range("reachability vertex");
    };
    for (const auto& adj:graph) for (int w:adj) check(w);
    for (auto [a,b]:query) { check(a); check(b); }
    std::vector<bool> ans(query.size());
    if (query.empty()) return ans;
    const auto scc=strongly_connected_components(graph);
    const int n=static_cast<int>(scc.dag.size());
    std::vector<bool> is_source(n),is_target(n);
    int sources=0,targets=0;
    for (Id i=0;i<query.size();++i) {
        const auto [a,b]=query[i];
        const int u=scc.id[a],v=scc.id[b];
        if (u==v) { ans[i]=true; continue; }
        // The condensation has increasing topological component IDs.
        if (u>v) continue;
        if (!is_source[u]) { is_source[u]=true; ++sources; }
        if (!is_target[v]) { is_target[v]=true; ++targets; }
    }
    const bool forward=sources<=targets;
    std::vector<std::vector<std::pair<int,Id>>> by(n);
    for (Id i=0;i<query.size();++i) {
        const int u=scc.id[query[i].first],v=scc.id[query[i].second];
        if (u<v) by[forward ? u : v].emplace_back(forward ? v : u,i);
    }
    std::vector<int> keys;
    for (int v=0;v<n;++v) if (!by[v].empty()) keys.push_back(v);
    std::vector<std::uint64_t> mask(n);
    for (Id start=0;start<keys.size();start+=64) {
        std::fill(mask.begin(),mask.end(),0);
        const Id size=std::min<Id>(64,keys.size()-start);
        for (Id i=0;i<size;++i) mask[keys[start+i]]=std::uint64_t{1}<<i;
        if (forward) {
            for (int v=0;v<n;++v) if (mask[v])
                for (int w:scc.dag[v]) mask[w]|=mask[v];
        } else {
            for (int v=n;v-->0;) for (int w:scc.dag[v]) mask[v]|=mask[w];
        }
        for (Id i=0;i<size;++i)
            for (auto [v,q]:by[keys[start+i]]) ans[q]=bool((mask[v]>>i)&1);
    }
    return ans;
}
}  // namespace eez::daily
