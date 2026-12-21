#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/StronglyConnectedComponents.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace eez::daily {
// Vertices are 0..n-1. IDs increase along every edge between distinct SCCs.
struct SCCIds { int count; std::vector<int> id; };

inline SCCIds scc_ids(const std::vector<std::vector<int>>& g) {
    const int n = static_cast<int>(g.size());
    std::vector<std::vector<int>> rev(n);
    for (int v = 0; v < n; ++v) for (int u : g[v]) rev.at(u).push_back(v);
    std::vector<int> order, stack, id(n, -1);
    std::vector<unsigned char> seen(n);
    std::vector<std::size_t> next(n);
    for (int s = 0; s < n; ++s) if (!seen[s]) {
        seen[s] = 1; stack.push_back(s);
        while (!stack.empty()) {
            int v = stack.back();
            if (next[v] == g[v].size()) { order.push_back(v); stack.pop_back(); }
            else if (int u = g[v][next[v]++]; !seen[u]) {
                seen[u] = 1; stack.push_back(u);
            }
        }
    }
    int k = 0;
    std::reverse(order.begin(), order.end());
    for (int s : order) if (id[s] < 0) {
        id[s] = k; stack.push_back(s);
        while (!stack.empty()) {
            int v = stack.back(); stack.pop_back();
            for (int u : rev[v]) if (id[u] < 0) { id[u] = k; stack.push_back(u); }
        }
        ++k;
    }
    return {k, std::move(id)};
}

struct SCCDecomposition {
    std::vector<int> id;
    std::vector<std::vector<int>> groups, dag;
};

inline SCCDecomposition strongly_connected_components(const std::vector<std::vector<int>>& g) {
    auto [k, id] = scc_ids(g);
    std::vector<std::vector<int>> groups(k), dag(k);
    for (int v = 0; v < static_cast<int>(g.size()); ++v) groups[id[v]].push_back(v);
    std::vector<int> last(k, -1);
    for (int i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {
        int j = id[u];
        if (j != i && last[j] != i) { dag[i].push_back(j); last[j] = i; }
    }
    return {std::move(id), std::move(groups), std::move(dag)};
}
} // namespace eez::daily
