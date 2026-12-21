#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ShortestWalkCount.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/ShortestWalkCount.hpp.html
#include "ShortestPath.hpp"
#include "StronglyConnectedComponents.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct ShortestWalkCounts {
    ShortestPaths paths;
    std::vector<std::uint64_t> count;  // 0 if unreachable or infinite.
    std::vector<bool> infinite;
};

inline ShortestWalkCounts count_shortest_walks(
    const WeightedDigraph& graph,int source,std::uint64_t modulus) {
    if (!modulus) throw std::invalid_argument("zero count modulus");
    if (graph.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("too many walk count vertices");
    const int n=static_cast<int>(graph.size());
    if (source<0 || source>=n) throw std::out_of_range("walk count source");
    for (const auto& adj:graph) for (auto [v,w]:adj) {
        if (v<0 || v>=n) throw std::out_of_range("walk count edge");
        if (w<0) throw std::invalid_argument("negative shortest-walk edge");
    }
    auto paths=dijkstra(graph,source);
    std::vector<std::vector<int>> tight(n);
    std::vector<bool> loop(n);
    for (int u=0;u<n;++u) if (paths.dist[u]) {
        for (auto [v,w]:graph[u]) if (paths.dist[v] && *paths.dist[v]>=*paths.dist[u] &&
                                     w==*paths.dist[v]-*paths.dist[u]) {
            tight[u].push_back(v);
            if (u==v) loop[u]=true;
        }
    }
    const auto scc=strongly_connected_components(tight);
    ShortestWalkCounts out{std::move(paths),std::vector<std::uint64_t>(n),std::vector<bool>(n)};
    out.count[source]=1%modulus;
    auto add=[&](std::uint64_t a,std::uint64_t b) {
        return a>=modulus-b ? a-(modulus-b) : a+b;
    };
    for (const auto& group:scc.groups) {
        bool bad=group.size()>1;
        for (int u:group) if (loop[u] || out.infinite[u]) bad=true;
        for (int u:group) {
            if (bad) { out.infinite[u]=true; out.count[u]=0; }
            for (int v:tight[u]) {
                if (bad) out.infinite[v]=true;
                else out.count[v]=add(out.count[v],out.count[u]);
            }
        }
    }
    return out;
}
}  // namespace eez::daily
