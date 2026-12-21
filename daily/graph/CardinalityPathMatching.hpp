#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CardinalityPathMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/CardinalityPathMatching.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

enum class MatchingTopology { path, cycle };
enum class MatchingObjective { maximum, minimum };

namespace cardinality_matching_detail {
inline std::vector<long long> path(std::span<const long long> w,
                                   MatchingObjective objective) {
    using W = long long;
    const int n = int(w.size());
    std::vector<W> value(n);
    std::vector<int> prev(n), next(n);
    std::vector<bool> live(n, true);
    using Item = std::pair<W,int>;
    std::vector<Item> items;
    items.reserve(n);
    for (int i = 0; i < n; ++i) {
        prev[i] = i - 1;
        next[i] = i + 1 == n ? -1 : i + 1;
        value[i] = objective == MatchingObjective::maximum ? w[i] : -w[i];
        items.emplace_back(value[i], i);
    }
    std::priority_queue<Item> heap(std::less<Item>{}, std::move(items));
    std::vector<W> result{0};
    W sum = 0;
    while (!heap.empty()) {
        auto [cost, i] = heap.top();
        heap.pop();
        if (!live[i] || value[i] != cost) continue;
        sum += cost;
        result.push_back(objective == MatchingObjective::maximum ? sum : -sum);
        int l = prev[i], r = next[i];
        int a = l == -1 ? -1 : prev[l], b = r == -1 ? -1 : next[r];
        if (l != -1) live[l] = false;
        if (r != -1) live[r] = false;
        if (l == -1 || r == -1) {
            live[i] = false;
            if (a != -1) next[a] = b;
            if (b != -1) prev[b] = a;
        } else {
            // Replace consecutive (l,i,r) by one marginal representing
            // the extra gain of choosing l and r instead of i.
            value[i] = value[l] + value[r] - cost;
            prev[i] = a;
            next[i] = b;
            if (a != -1) next[a] = i;
            if (b != -1) prev[b] = i;
            heap.emplace(value[i], i);
        }
    }
    return result;
}
} // namespace cardinality_matching_detail

// result[k] is the optimum for choosing exactly k non-adjacent positions.
// A cycle also forbids choosing both endpoints when size >= 2.
// The sum of the absolute input weights must fit in long long.
inline std::vector<long long> cardinality_path_matching(
    std::span<const long long> weights,
    MatchingTopology topology = MatchingTopology::path,
    MatchingObjective objective = MatchingObjective::maximum) {
    using W = long long;
    constexpr W max = std::numeric_limits<W>::max();
    if (weights.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("too many matching positions");
    W bound = 0;
    for (W w : weights) {
        if (w < -(max-bound) || w > max-bound)
            throw std::overflow_error("matching weight bound");
        bound += w < 0 ? -w : w;
    }
    using cardinality_matching_detail::path;
    const auto n = weights.size();
    if (topology == MatchingTopology::path || n < 2)
        return path(weights, objective);
    auto result = path(weights.subspan(1), objective);
    auto inner = path(weights.subspan(2, n > 2 ? n-3 : 0), objective);
    for (std::size_t k = 0; k < inner.size(); ++k) {
        W candidate = weights[0] + inner[k];
        if (k + 1 == result.size()) result.push_back(candidate);
        else if (objective == MatchingObjective::maximum)
            result[k+1] = std::max(result[k+1], candidate);
        else result[k+1] = std::min(result[k+1], candidate);
    }
    return result;
}
} // namespace eez::daily
