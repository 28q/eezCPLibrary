#pragma once

#include <algorithm>
#include <cstddef>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct EliminationFill {
    std::vector<std::pair<int,int>> fill_edges;
    std::vector<std::vector<int>> later_neighbors;
    std::vector<int> parent;
    int width = 0;
};

// Input loops are ignored, and parallel edges have the same effect as one.
inline EliminationFill elimination_fill(std::span<const int> order,
                                        std::span<const std::pair<int,int>> edges) {
    if (order.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("elimination fill: too many vertices");
    const int n = static_cast<int>(order.size());
    std::vector<int> rank(n,-1);
    const auto check = [n](int v) {
        if (v < 0 || v >= n) throw std::invalid_argument("elimination fill: bad vertex");
    };
    for (int i = 0; i < n; ++i) {
        const int v = order[i];
        check(v);
        if (rank[v] >= 0) throw std::invalid_argument("elimination fill: nonpermutation");
        rank[v] = i;
    }
    std::vector<std::vector<int>> earlier(n);
    for (auto [u,v] : edges) {
        check(u);
        check(v);
        if (u == v) continue;
        if (rank[u] > rank[v]) std::swap(u,v);
        earlier[v].push_back(u);
    }
    EliminationFill out;
    out.parent.assign(n,-1);
    out.later_neighbors.resize(n);
    std::vector<int> dsu(n,-1), top(n);
    std::iota(top.begin(),top.end(),0);
    const auto find = [&dsu](int v) {
        int r = v;
        while (dsu[r] >= 0) r = dsu[r];
        while (v != r) {
            const int p = dsu[v];
            dsu[v] = r;
            v = p;
        }
        return r;
    };
    // Activating v merges some earlier components; each one's last
    // eliminated vertex acquires v as its first later neighbor.
    for (int v : order) {
        int root = v;
        for (int u : earlier[v]) {
            int other = find(u);
            if (root == other) continue;
            out.parent[top[other]] = v;
            if (dsu[root] > dsu[other]) std::swap(root,other);
            dsu[root] += dsu[other];
            dsu[other] = root;
            top[root] = v;
        }
    }
    std::vector<int> seen(n,-1), original(n,-1);
    for (int v : order) {
        seen[v] = v;
        for (int u : earlier[v]) original[u] = v;
        for (int u : earlier[v]) for (int p = u; seen[p] != v; p = out.parent[p]) {
            seen[p] = v;
            out.later_neighbors[p].push_back(v);
            if (original[p] != v) out.fill_edges.emplace_back(p,v);
        }
    }
    for (const auto& adj : out.later_neighbors) out.width = std::max(out.width,static_cast<int>(adj.size()));
    return out;
}

} // namespace eez::daily
