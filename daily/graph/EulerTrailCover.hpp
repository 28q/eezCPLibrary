#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/EulerTrailCover.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/EulerTrailCover.hpp.html
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

enum class EulerGraph { directed, undirected };

struct EulerTrail {
    std::vector<int> vertices;
    std::vector<std::size_t> edges;
};

inline std::vector<EulerTrail> minimum_euler_trail_cover(
    int n, std::span<const std::pair<int, int>> edges, EulerGraph graph) {
    using Size = std::size_t;
    if (n < 0) throw std::invalid_argument("negative Euler trail graph size");
    const int super = n;
    const bool directed = graph == EulerGraph::directed;
    std::vector<std::vector<Size>> adj(Size(n) + 1);
    std::vector<Size> indegree(directed ? n : 0);
    for (Size id = 0; id < edges.size(); ++id) {
        const auto [u, v] = edges[id];
        if (u < 0 || u >= n || v < 0 || v >= n)
            throw std::out_of_range("Euler trail vertex outside graph");
        adj[u].push_back(id);
        if (directed) ++indegree[v];
        else adj[v].push_back(id);
    }
    if (edges.empty()) return {};

    std::vector<std::pair<int, int>> dummy;
    const auto append = [&](int u, int v) {
        if (dummy.size() >= std::numeric_limits<Size>::max() - edges.size())
            throw std::length_error("too many Euler trail edges");
        const Size id = edges.size() + dummy.size();
        dummy.emplace_back(u, v);
        adj[u].push_back(id);
        if (!directed) adj[v].push_back(id);
    };
    for (int v = 0; v < n; ++v) {
        const Size out = adj[v].size();
        if (directed) {
            if (out > indegree[v])
                for (Size k = indegree[v]; k < out; ++k) append(super, v);
            else
                for (Size k = out; k < indegree[v]; ++k) append(v, super);
        } else if (out % 2) append(super, v);
    }
    std::vector<Size> cursor(Size(n) + 1);
    std::vector<bool> used(edges.size() + dummy.size());
    std::vector<EulerTrail> result;
    struct Frame { int vertex; Size incoming; };
    std::vector<Frame> stack, reverse;
    const auto has_next = [&](int u) {
        while (cursor[u] < adj[u].size() && used[adj[u][cursor[u]]]) ++cursor[u];
        return cursor[u] < adj[u].size();
    };
    const auto walk = [&](int start) {
        stack.push_back({start, 0});
        while (!stack.empty()) {
            const int u = stack.back().vertex;
            if (!has_next(u)) {
                reverse.push_back(stack.back());
                stack.pop_back();
                continue;
            }
            const Size id = adj[u][cursor[u]++];
            used[id] = true;
            const auto [a, b] = id < edges.size() ? edges[id] : dummy[id - edges.size()];
            stack.push_back({a == u ? b : a, id});
        }
        EulerTrail trail;
        int prev = start;
        reverse.pop_back(); // Initial frame has no incoming edge.
        for (auto it = reverse.rbegin(); it != reverse.rend(); ++it) {
            if (it->incoming < edges.size()) {
                if (trail.edges.empty()) trail.vertices.push_back(prev);
                trail.vertices.push_back(it->vertex);
                trail.edges.push_back(it->incoming);
            } else if (!trail.edges.empty()) {
                result.push_back(std::move(trail));
                trail = EulerTrail{};
            }
            prev = it->vertex;
        }
        if (!trail.edges.empty()) result.push_back(std::move(trail));
        reverse.clear();
    };
    if (has_next(super)) walk(super);
    for (int v = 0; v < n; ++v)
        if (has_next(v)) walk(v);
    return result;
}

} // namespace eez::daily
