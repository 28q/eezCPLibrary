#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDiameter.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct TreeLengthEdge { int u, v; std::int64_t length = 1; };
struct TreeDiameter {
    std::int64_t length = 0, radius = 0;
    std::vector<int> path, centers;
    std::vector<std::int64_t> eccentricity;
};

// Nonnegative lengths. A zero-edge path is allowed; centers are vertices.
inline TreeDiameter tree_diameter(int n, std::span<const TreeLengthEdge> edges) {
    if (n < 0 || edges.size() != (n ? std::size_t(n - 1) : 0))
        throw std::invalid_argument("expected a tree");
    if (!n) return {};
    std::vector<std::vector<std::pair<int, std::int64_t>>> adj(n);
    for (auto [u, v, w] : edges) {
        if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range("tree endpoint");
        if (w < 0) throw std::invalid_argument("negative tree length");
        adj[u].push_back({v, w}); adj[v].push_back({u, w});
    }
    std::vector<int> parent(n), order;
    auto sweep = [&](int s, std::vector<std::int64_t>& d) {
        std::fill(parent.begin(), parent.end(), -2);
        parent[s] = -1; d[s] = 0; order.assign(1, s);
        int far = s;
        for (std::size_t i = 0; i < order.size(); ++i) {
            int u = order[i];
            if (d[u] > d[far]) far = u;
            for (auto [v, w] : adj[u]) if (parent[v] == -2) {
                if (d[u] > std::numeric_limits<std::int64_t>::max() - w)
                    throw std::overflow_error("tree distance exceeds int64");
                parent[v] = u; d[v] = d[u] + w; order.push_back(v);
            }
        }
        if (int(order.size()) != n) throw std::invalid_argument("tree disconnected");
        return far;
    };
    TreeDiameter ans;
    auto& da = ans.eccentricity;
    da.resize(n);
    int a = sweep(0, da), b = sweep(a, da);
    ans.length = da[b];
    for (int u = b; u != -1; u = parent[u]) ans.path.push_back(u);
    std::reverse(ans.path.begin(), ans.path.end());
    std::vector<std::int64_t> db(n);
    sweep(b, db);
    for (int u = 0; u < n; ++u) da[u] = std::max(da[u], db[u]);
    ans.radius = *std::min_element(da.begin(), da.end());
    for (int u = 0; u < n; ++u) if (da[u] == ans.radius) ans.centers.push_back(u);
    return ans;
}

} // namespace eez::daily
