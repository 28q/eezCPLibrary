#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctColorPairWalk.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColorPairWalk.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>
namespace eez::daily {
// Both walkers MUST move. After every move the two destination colors must differ.
inline std::optional<std::vector<std::pair<int, int>>>
distinct_color_pair_walk(std::span<const int> colors, std::span<const std::pair<int, int>> arcs,
                         std::pair<int, int> start, std::pair<int, int> goal,
                         std::size_t max_states = 4000000) {
    using namespace transport_detail;
    int n = size(colors.size());
    auto valid = [&](int v) { return v >= 0 && v < n; };
    check(valid(start.first) && valid(start.second) && valid(goal.first) && valid(goal.second));
    if (std::size_t(n) >
        std::min(max_states, std::size_t(std::numeric_limits<int>::max())) / std::size_t(n))
        throw std::length_error("pair walk states");
    std::vector<std::vector<int>> g(n);
    for (auto [u, v] : arcs) {
        check(valid(u) && valid(v));
        g[u].push_back(v);
    }
    auto id = [n](int a, int b) { return a * n + b; };
    int root = id(start.first, start.second), end = id(goal.first, goal.second);
    std::vector<int> queue{root}, parent(n * n, -1);
    parent[root] = root;
    for (std::size_t j = 0; j < queue.size() && parent[end] < 0; ++j) {
        int z = queue[j], u = z / n, v = z % n;
        for (int a : g[u])
            for (int b : g[v])
                if (colors[a] != colors[b]) {
                    int y = id(a, b);
                    if (parent[y] < 0) {
                        parent[y] = z;
                        queue.push_back(y);
                    }
                }
    }
    if (parent[end] < 0)
        return std::nullopt;
    std::vector<std::pair<int, int>> path;
    for (int z = end;; z = parent[z]) {
        path.emplace_back(z / n, z % n);
        if (z == root)
            break;
    }
    std::reverse(path.begin(), path.end());
    return path;
}
} // namespace eez::daily
