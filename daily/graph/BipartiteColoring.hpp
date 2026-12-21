#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteColoring.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteColoring.hpp.html
#include <algorithm>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct BipartiteColoring {
    std::vector<int> color;                 // present on success
    std::vector<int> odd_vertices, odd_edges; // cyclic order on failure
    bool bipartite() const { return odd_edges.empty(); }
};

inline BipartiteColoring bipartite_coloring(int n, std::span<const std::pair<int,int>> edges) {
    if (n < 0) throw std::invalid_argument("negative graph size");
    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("too many graph edges");
    std::vector<std::vector<std::pair<int,int>>> adj(n);
    for (int id = 0; id < int(edges.size()); ++id) {
        auto [u, v] = edges[id];
        if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range("graph endpoint");
        adj[u].push_back({v, id}); adj[v].push_back({u, id});
    }
    BipartiteColoring ans;
    ans.color.assign(n, -1);
    std::vector<int> parent(n), edge(n), q;
    for (int s = 0; s < n; ++s) if (ans.color[s] < 0) {
        ans.color[s] = 0; q.assign(1, s);
        for (std::size_t i = 0; i < q.size(); ++i) {
            int u = q[i];
            for (auto [v, id] : adj[u]) {
                if (ans.color[v] < 0) {
                    ans.color[v] = ans.color[u] ^ 1;
                    parent[v] = u; edge[v] = id; q.push_back(v);
                } else if (ans.color[v] == ans.color[u]) {
                    // Same-colored BFS neighbors are on the same level.
                    std::vector<int> rv, re;
                    for (; u != v; u = parent[u], v = parent[v]) {
                        ans.odd_vertices.push_back(u); ans.odd_edges.push_back(edge[u]);
                        rv.push_back(v); re.push_back(edge[v]);
                    }
                    ans.odd_vertices.push_back(u);
                    ans.odd_vertices.insert(ans.odd_vertices.end(), rv.rbegin(), rv.rend());
                    ans.odd_edges.insert(ans.odd_edges.end(), re.rbegin(), re.rend());
                    ans.odd_edges.push_back(id); ans.color.clear();
                    return ans;
                }
            }
        }
    }
    return ans;
}

} // namespace eez::daily
