#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NondecreasingSegmentSumMerges.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingSegmentSumMerges.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
// Merge consecutive positive values by addition; retain as many nondecreasing
// block sums as possible. Returns half-open end indices in order.
inline std::optional<std::vector<std::size_t>>
nondecreasing_segment_sum_merges(std::span<const int> p, std::size_t budget = 4'000'000) {
    for (int x : p)
        if (x <= 0)
            return std::nullopt;
    if (p.empty())
        return std::vector<std::size_t>{};
    if (p.size() >= std::size_t(std::numeric_limits<int>::max()) ||
        p.size() + 1 > budget / (p.size() + 1))
        throw std::length_error("segment sum DP budget");
    const int n = int(p.size()), w = n + 1;
    std::vector<std::int64_t> pref(w), dp(w, -1), next(w, -1);
    std::vector<int> predecessor(std::size_t(w) * w, -1);
    dp[0] = 0;
    for (int i = 0; i < n; ++i)
        pref[i + 1] = pref[i] + p[i];
    int groups = 0;
    for (int k = 1; k <= n; ++k) {
        std::vector<std::pair<std::int64_t, int>> events;
        for (int j = 0; j < n; ++j)
            if (dp[j] >= 0)
                events.emplace_back(pref[j] + dp[j], j);
        if (events.empty())
            break;
        std::sort(events.begin(), events.end());
        int best = -1;
        std::size_t t = 0;
        std::fill(next.begin(), next.end(), -1);
        for (int i = 1; i <= n; ++i) {
            while (t < events.size() && events[t].first <= pref[i]) {
                best = std::max(best, events[t].second);
                ++t;
            }
            if (best >= 0) {
                next[i] = pref[i] - pref[best];
                predecessor[std::size_t(k) * w + i] = best;
            }
        }
        if (next[n] >= 0)
            groups = k;
        dp.swap(next);
    }
    std::vector<std::size_t> ends(groups);
    int i = n;
    for (int k = groups; k > 0; --k) {
        ends[k - 1] = std::size_t(i);
        i = predecessor[std::size_t(k) * w + i];
    }
    return ends;
}
} // namespace eez::daily
