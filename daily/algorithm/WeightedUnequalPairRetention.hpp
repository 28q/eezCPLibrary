#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedUnequalPairRetention.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedUnequalPairRetention.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct UnequalRetentionPlan {
    std::uint64_t deleted_cost;
    std::vector<std::size_t> kept;
};
// Keep an even subsequence with distinct values inside every consecutive PAIR.
inline std::optional<UnequalRetentionPlan>
weighted_unequal_pair_retention(std::span<const int> p, std::span<const std::uint32_t> cost) {
    if (p.size() != cost.size())
        return std::nullopt;
    if (p.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("retention length");
    using U = std::uint64_t;
    const int n = int(p.size());
    std::vector<int> keys(p.begin(), p.end());
    std::sort(keys.begin(), keys.end());
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    std::vector<std::pair<U, int>> open(keys.size(), {0, -1});
    std::set<std::pair<U, int>> sorted;
    U closed = 0, total = 0;
    int last = -1;
    std::vector<int> parent(n, -1), link(n, -1);
    std::vector<std::pair<int, int>> pairs;
    for (int i = 0; i < n; ++i) {
        const int c = int(std::lower_bound(keys.begin(), keys.end(), p[i]) - keys.begin());
        const U old = closed;
        const int prev = last;
        total += cost[i];
        auto it = sorted.rbegin();
        if (it != sorted.rend() && it->second == c)
            ++it;
        if (it != sorted.rend() && it->first + cost[i] > closed) {
            const int a = open[it->second].second;
            closed = it->first + cost[i];
            last = int(pairs.size());
            pairs.emplace_back(a, i);
            parent[last] = link[a];
        }
        const auto [s, j] = open[c];
        if (j < 0 || old + cost[i] > s) {
            if (j >= 0) {
                sorted.erase({s, c});
            }
            open[c] = {old + cost[i], i};
            link[i] = prev;
            sorted.emplace(open[c].first, c);
        }
    }
    std::vector<std::size_t> kept;
    for (int j = last; j >= 0; j = parent[j]) {
        kept.push_back(std::size_t(pairs[j].second));
        kept.push_back(std::size_t(pairs[j].first));
    }
    std::reverse(kept.begin(), kept.end());
    return UnequalRetentionPlan{total - closed, kept};
}
} // namespace eez::daily
