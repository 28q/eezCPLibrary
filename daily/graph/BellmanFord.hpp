#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BellmanFord.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BellmanFord.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct BellmanFordEdge { int from, to; long long cost; };

struct BellmanFordResult {
    enum class State { unreachable, finite, negative_infinity };
    int source;
    std::vector<State> state;
    std::vector<long long> distance;
    std::vector<int> parent;
    std::vector<std::size_t> parent_edge;

    // Empty for a nonfinite target or the empty path to the source.
    std::vector<std::size_t> edge_path(int target) const {
        if (state.at(target) != State::finite) return {};
        std::vector<std::size_t> p;
        for (int v = target; v != source; v = parent[v]) p.push_back(parent_edge[v]);
        std::reverse(p.begin(), p.end());
        return p;
    }
};

inline BellmanFordResult bellman_ford(int n, std::span<const BellmanFordEdge> edges, int source) {
    using State = BellmanFordResult::State;
    if (n < 0 || source < 0 || source >= n) throw std::invalid_argument("invalid graph size or source");
    const auto check = [&](int v) {
        if (v < 0 || v >= n) throw std::out_of_range("Bellman-Ford vertex");
    };
    std::vector<std::vector<int>> adj(n);
    for (auto [u, v, w] : edges) {
        check(u); check(v);
        adj[u].push_back(v);
    }
    BellmanFordResult res{source, std::vector<State>(n), std::vector<long long>(n),
                          std::vector<int>(n, -1), std::vector<std::size_t>(n, edges.size())};
    res.state[source] = State::finite;
    std::vector<int> affected;
    for (int k = 0; k < n; ++k) {
        bool changed = false;
        for (std::size_t i = 0; i < edges.size(); ++i) {
            auto [u, v, w] = edges[i];
            if (res.state[u] != State::finite || res.state[v] == State::negative_infinity) continue;
            auto d = res.distance[u];
            if ((w > 0 && d > std::numeric_limits<long long>::max() - w) ||
                (w < 0 && d < std::numeric_limits<long long>::min() - w))
                throw std::overflow_error("Bellman-Ford relaxation overflow");
            d += w;
            if (res.state[v] == State::unreachable || d < res.distance[v]) {
                changed = true;
                if (k == n - 1) {
                    // Mark on enqueue, including during this scan, so a
                    // vertex with many relaxable incoming edges is visited once.
                    res.state[v] = State::negative_infinity;
                    affected.push_back(v);
                } else {
                    res.state[v] = State::finite;
                    res.distance[v] = d; res.parent[v] = u; res.parent_edge[v] = i;
                }
            }
        }
        if (!changed) return res;
    }
    for (std::size_t i = 0; i < affected.size(); ++i)
        for (int v : adj[affected[i]])
            if (res.state[v] != State::negative_infinity) {
                res.state[v] = State::negative_infinity;
                affected.push_back(v);
            }
    return res;
}

} // namespace eez::daily
