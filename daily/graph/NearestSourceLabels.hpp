#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/NearestSourceLabels.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/NearestSourceLabels.hpp.html

#include <cassert>
#include <functional>
#include <limits>
#include <queue>
#include <set>
#include <span>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

struct LabelledSource {
    int vertex, label;
    long long distance = 0;
};

// graph[u] contains (destination, nonnegative weight).
// Return up to k distinct labels per vertex, sorted by (distance, label).
// Distances above LLONG_MAX are omitted. Initial distances are nonnegative.
inline std::vector<std::vector<std::pair<long long,int>>> nearest_source_labels(
    const std::vector<std::vector<std::pair<int,long long>>>& graph,
    std::span<const LabelledSource> sources, int k) {
    assert(k >= 0);
    const int n = int(graph.size());
    std::vector<std::vector<std::pair<long long,int>>> result(n);
    if (k <= 0) return result;
    using Item = std::tuple<long long,int,int>; // distance, label, vertex
    std::vector<Item> initial;
    initial.reserve(sources.size());
    for (auto [v, label, d] : sources) {
        assert(0 <= v && v < n && d >= 0);
        initial.emplace_back(d, label, v);
    }
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>>
        heap(std::greater<Item>{}, std::move(initial));
    std::set<std::pair<int,int>> accepted;
    while (!heap.empty()) {
        auto [d, label, v] = heap.top();
        heap.pop();
        if (int(result[v].size()) >= k || !accepted.emplace(v, label).second)
            continue;
        result[v].emplace_back(d, label);
        for (auto [u,w] : graph[v]) {
            assert(0 <= u && u < n && w >= 0);
            if (w <= std::numeric_limits<long long>::max() - d &&
                int(result[u].size()) < k)
                heap.emplace(d+w, label, u);
        }
    }
    return result;
}

} // namespace eez::daily
