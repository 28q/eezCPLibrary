#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumWeightVertexSeparator.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/MinimumWeightVertexSeparator.hpp.html
#include "MaxFlow.hpp"
#include <algorithm>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct VertexSeparator {
    long long cost = 0;
    std::vector<int> removed;
    std::vector<bool> reachable;
    // Empty for feasible instances; otherwise an S-to-T path with protected vertices only.
    std::vector<int> protected_path;
    bool feasible() const { return protected_path.empty(); }
};

inline VertexSeparator minimum_weight_vertex_separator(
    std::span<const std::optional<long long>> weights,
    std::span<const std::pair<int, int>> arcs,
    std::span<const int> sources, std::span<const int> sinks) {
    if (weights.size() > (std::numeric_limits<int>::max() - 2u) / 2u)
        throw std::length_error("vertex separator graph too large");
    const int n = static_cast<int>(weights.size());
    auto check = [&](int v) {
        if (v < 0 || v >= n) throw std::out_of_range("vertex separator endpoint");
    };
    std::vector<bool> source(n), sink(n), removable(n);
    for (int v : sources) { check(v); source[v] = true; }
    for (int v : sinks) { check(v); sink[v] = true; }
    for (int v = 0; v < n; ++v) {
        if (weights[v] && *weights[v] < 0)
            throw std::invalid_argument("negative vertex separator cost");
        removable[v] = weights[v].has_value() && !source[v] && !sink[v];
    }
    std::vector<std::vector<int>> graph(n);
    for (auto [u, v] : arcs) { check(u); check(v); graph[u].push_back(v); }
    auto bfs = [&](const std::vector<bool>& blocked) {
        std::vector<int> parent(n, -1);
        std::queue<int> todo;
        for (int v = 0; v < n; ++v) if (source[v]) {
            parent[v] = v; todo.push(v);
        }
        while (!todo.empty()) {
            const int u = todo.front(); todo.pop();
            for (int v : graph[u]) if (!blocked[v] && parent[v] == -1) {
                parent[v] = u; todo.push(v);
            }
        }
        return parent;
    };
    VertexSeparator result;
    const auto protected_parent = bfs(removable);
    for (int v = 0; v < n; ++v) if (sink[v] && protected_parent[v] != -1) {
        while (true) {
            result.protected_path.push_back(v);
            if (protected_parent[v] == v) break;
            v = protected_parent[v];
        }
        std::reverse(result.protected_path.begin(), result.protected_path.end());
        return result;
    }

    long long fixed = 1;
    for (int v = 0; v < n; ++v) if (removable[v]) {
        if (*weights[v] > std::numeric_limits<long long>::max() - fixed)
            throw std::overflow_error("sum of removable vertex costs too large");
        fixed += *weights[v];
    }
    MaxFlow flow(2 * n + 2);
    const int s = 2 * n, t = s + 1;
    for (int v = 0; v < n; ++v) {
        flow.add_edge(2 * v, 2 * v + 1, removable[v] ? *weights[v] : fixed);
        if (source[v]) flow.add_edge(s, 2 * v, fixed);
        if (sink[v]) flow.add_edge(2 * v + 1, t, fixed);
    }
    for (auto [u, v] : arcs) if (u != v) flow.add_edge(2 * u + 1, 2 * v, fixed);
    result.cost = flow.flow(s, t, fixed);
    const auto side = flow.min_cut(s);
    std::vector<bool> removed(n);
    for (int v = 0; v < n; ++v) if (removable[v] && side[2*v] && !side[2*v+1]) {
        removed[v] = true;
        result.removed.push_back(v);
    }
    const auto parent = bfs(removed);
    result.reachable.resize(n);
    for (int v = 0; v < n; ++v) result.reachable[v] = parent[v] != -1;
    return result;
}

} // namespace eez::daily
