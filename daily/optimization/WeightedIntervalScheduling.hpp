#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedIntervalScheduling.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedIntervalScheduling.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {
struct WeightedInterval { long long start, end, value; };
struct WeightedIntervalSchedule { long long value; std::vector<std::size_t> indices; };

// Select pairwise disjoint half-open intervals; touching endpoints are allowed.
inline WeightedIntervalSchedule weighted_interval_scheduling(const std::vector<WeightedInterval>& intervals) {
    const auto n = intervals.size();
    std::vector<std::size_t> order(n);
    std::iota(order.begin(), order.end(), std::size_t{0});
    for (const auto& x : intervals)
        if (x.start >= x.end) throw std::invalid_argument("interval must have positive length");
    std::sort(order.begin(), order.end(), [&](auto i, auto j) {
        const auto& a = intervals[i];
        const auto& b = intervals[j];
        return std::tie(a.end, a.start, i) < std::tie(b.end, b.start, j);
    });
    std::vector<long long> ends, dp(n + 1);
    std::vector<std::size_t> prev(n + 1);
    ends.reserve(n);
    for (std::size_t i = 0; i < n; ++i) {
        const auto [l,r,v] = intervals[order[i]];
        const auto p = std::upper_bound(ends.begin(), ends.end(), l) - ends.begin();
        if (v > 0 && dp[p] > std::numeric_limits<long long>::max() - v)
            throw std::overflow_error("weighted interval objective");
        const auto take = v > 0 ? dp[p] + v : 0;
        dp[i + 1] = dp[i];
        prev[i + 1] = i;
        if (take > dp[i]) {
            dp[i + 1] = take;
            prev[i + 1] = static_cast<std::size_t>(p);
        }
        ends.push_back(r);
    }
    WeightedIntervalSchedule res{dp[n], {}};
    for (auto i = n; i; i = prev[i])
        if (dp[i] != dp[i - 1]) res.indices.push_back(order[i - 1]);
    std::reverse(res.indices.begin(), res.indices.end());
    return res;
}
} // namespace eez::daily
