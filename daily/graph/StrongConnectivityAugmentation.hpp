#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/StrongConnectivityAugmentation.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/StrongConnectivityAugmentation.hpp.html
#include "StronglyConnectedComponents.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace strong_augmentation_detail {
inline SCCDecomposition decomposition(const std::vector<std::vector<int>>& graph) {
    if (graph.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("too many SCC augmentation vertices");
    for (const auto& adj:graph) for (int w:adj)
        if (w<0 || static_cast<std::size_t>(w)>=graph.size()) throw std::out_of_range("SCC augmentation edge");
    return strongly_connected_components(graph);
}
inline std::pair<std::vector<int>,std::vector<int>> ends(const std::vector<std::vector<int>>& dag) {
    const int n=static_cast<int>(dag.size());
    std::vector<bool> in(n);
    for (const auto& adj:dag) for (int w:adj) in[w]=true;
    std::vector<int> sources,sinks;
    for (int v=0;v<n;++v) {
        if (!in[v]) sources.push_back(v);
        if (dag[v].empty()) sinks.push_back(v);
    }
    return {std::move(sources),std::move(sinks)};
}
}  // namespace strong_augmentation_detail

inline std::size_t minimum_strong_augmentation_size(const std::vector<std::vector<int>>& graph) {
    auto scc=strong_augmentation_detail::decomposition(graph);
    if (scc.dag.size()<=1) return 0;
    const auto [sources,sinks]=strong_augmentation_detail::ends(scc.dag);
    return std::max(sources.size(),sinks.size());
}

inline std::vector<std::pair<int,int>> augment_strong_connectivity(
    const std::vector<std::vector<int>>& graph) {
    auto scc=strong_augmentation_detail::decomposition(graph);
    const int n=static_cast<int>(scc.dag.size());
    if (n<=1) return {};
    const auto [sources,sinks]=strong_augmentation_detail::ends(scc.dag);
    std::vector<int> used_at(n,-1),todo,free_sources,free_sinks;
    std::vector<bool> paired_sink(n);
    std::vector<std::pair<int,int>> pair;
    for (int s:sources) {
        todo.clear(); todo.push_back(s); used_at[s]=s;
        int t=-1;
        for (std::size_t i=0;i<todo.size();++i) {
            const int v=todo[i];
            if (scc.dag[v].empty() && !paired_sink[v]) { t=v; break; }
            for (int w:scc.dag[v]) if (used_at[w]!=s) { used_at[w]=s; todo.push_back(w); }
        }
        if (t<0) free_sources.push_back(s);
        else { pair.emplace_back(s,t); paired_sink[t]=true; }
    }
    for (int t:sinks) if (!paired_sink[t]) free_sinks.push_back(t);
    std::vector<std::pair<int,int>> out;
    auto add=[&](int t,int s) { out.emplace_back(scc.groups[t].front(),scc.groups[s].front()); };
    for (std::size_t i=0;i<pair.size();++i) add(pair[i].second,pair[(i+1)%pair.size()].first);
    for (std::size_t i=0;i<std::max(free_sources.size(),free_sinks.size());++i)
        add(i<free_sinks.size() ? free_sinks[i] : pair.front().second,
            i<free_sources.size() ? free_sources[i] : pair.front().first);
    return out;
}
}  // namespace eez::daily
