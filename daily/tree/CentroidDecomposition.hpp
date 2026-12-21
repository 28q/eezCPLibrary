#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/CentroidDecomposition.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html
#include <algorithm>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Unweighted forest. dist[v][i] is the original-tree distance to the
// centroid ancestor at depth i (if distances were requested).
struct CentroidDecomposition {
    std::vector<int> parent, level;
    std::vector<std::vector<int>> dist;

    CentroidDecomposition(int n, std::span<const std::pair<int,int>> edges,
                          bool store_distances = false) {
        if (n < 0 || edges.size() > (n ? std::size_t(n - 1) : 0))
            throw std::invalid_argument("expected a forest");
        std::vector<std::vector<int>> adj(n);
        for (auto [u, v] : edges) {
            if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range("forest endpoint");
            adj[u].push_back(v); adj[v].push_back(u);
        }
        parent.assign(n, -1); level.assign(n, -1);
        if (store_distances) dist.resize(n);
        std::vector<int> tree_parent(n), sub(n), seen(n, -1), order;
        std::vector<std::pair<int,int>> todo;
        int epoch = 0;
        for (int root = 0; root < n; ++root) if (level[root] < 0) {
            todo.emplace_back(root, -1);
            while (!todo.empty()) {
                auto [s, p] = todo.back(); todo.pop_back();
                order.assign(1, s); tree_parent[s] = -1; seen[s] = epoch;
                for (std::size_t k = 0; k < order.size(); ++k) {
                    int u = order[k]; sub[u] = 1;
                    for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u]) {
                        if (seen[v] == epoch) throw std::invalid_argument("forest has a cycle");
                        seen[v] = epoch; tree_parent[v] = u; order.push_back(v);
                    }
                }
                ++epoch;
                const int count = int(order.size());
                // Follow the only child whose subtree exceeds half, if it exists.
                int c = s;
                for (auto it = order.rbegin(); it != order.rend(); ++it) {
                    int u = *it;
                    if (tree_parent[u] >= 0) sub[tree_parent[u]] += sub[u];
                    if (sub[u] > count / 2 && c == s) c = u;
                }
                parent[c] = p; level[c] = p == -1 ? 0 : level[p] + 1;
                if (store_distances) {
                    order.assign(1, c); tree_parent[c] = -1; dist[c].push_back(0);
                    for (std::size_t k = 0; k < order.size(); ++k) {
                        int u = order[k];
                        for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u]) {
                            tree_parent[v] = u; dist[v].push_back(dist[u].back() + 1);
                            order.push_back(v);
                        }
                    }
                }
                for (int v : adj[c]) if (level[v] < 0) todo.emplace_back(v, c);
            }
        }
    }
};

} // namespace eez::daily
