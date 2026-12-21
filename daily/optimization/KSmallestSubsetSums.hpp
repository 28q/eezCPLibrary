#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/KSmallestSubsetSums.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/KSmallestSubsetSums.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Enumerates by multiplicity of index subsets. Includes the empty subset.
inline std::vector<std::int64_t> k_smallest_subset_sums(const std::vector<std::int64_t>& a,
                                                        std::size_t k) {
    if (k == 0) return {};
    constexpr auto max = std::uint64_t(std::numeric_limits<std::int64_t>::max());
    std::uint64_t neg = 0, pos = 0;
    std::vector<std::uint64_t> cost;
    cost.reserve(a.size());
    for (auto x : a) {
        auto mag = x < 0 ? std::uint64_t(-(x + 1)) + 1 : std::uint64_t(x);
        auto& total = x < 0 ? neg : pos;
        auto limit = x < 0 ? max + 1 : max;
        if (mag > limit - total) throw std::overflow_error("subset sums outside int64");
        total += mag;
        cost.push_back(mag);
    }
    const auto apply = [&](std::uint64_t diff) {
        return diff >= neg ? static_cast<std::int64_t>(diff - neg)
                           : -1 - static_cast<std::int64_t>(neg - diff - 1);
    };
    std::vector<std::int64_t> out{apply(0)};
    if (cost.empty() || k == 1) return out;
    std::sort(cost.begin(), cost.end());
    using State = std::pair<std::uint64_t, std::size_t>;
    std::priority_queue<State, std::vector<State>, std::greater<>> queue;
    queue.emplace(cost[0],0);
    while (out.size() < k && !queue.empty()) {
        auto [d,i] = queue.top();
        queue.pop();
        out.push_back(apply(d));
        if (i + 1 < cost.size()) {
            queue.emplace(d + cost[i + 1], i + 1);
            queue.emplace(d - cost[i] + cost[i + 1], i + 1);
        }
    }
    return out;
}
} // namespace eez::daily
