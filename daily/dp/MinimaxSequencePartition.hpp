#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MinimaxSequencePartition.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/MinimaxSequencePartition.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct MinimaxSequencePartitionResult {
    std::uint64_t maximum_sum;
    std::vector<std::size_t> cuts; // includes 0 and N
};

inline MinimaxSequencePartitionResult minimax_sequence_partition(
    std::span<const std::uint64_t> a, std::size_t k) {
    const auto n = a.size();
    if (k > n || (!k && n)) throw std::invalid_argument("minimax partition count");
    if (!n) return {0, {0}};
    auto lo = *std::max_element(a.begin(), a.end());
    const auto feasible = [&](std::uint64_t cap) {
        std::size_t groups = 1;
        std::uint64_t sum = 0;
        for (auto x : a) {
            if (x > cap) return false;
            if (x > cap - sum) {
                if (++groups > k) return false;
                sum = 0;
            }
            sum += x;
        }
        return true;
    };
    constexpr auto limit = std::numeric_limits<std::uint64_t>::max();
    std::uint64_t hi = 0;
    for (auto x : a) {
        if (x > limit - hi) { hi = limit; break; }
        hi += x;
    }
    if (!feasible(hi)) throw std::overflow_error("minimax partition sum");
    while (lo < hi) {
        const auto mid = std::midpoint(lo, hi);
        if (feasible(mid)) hi = mid;
        else lo = mid + 1;
    }

    // Split as late as possible unless the suffix needs singleton groups.
    std::vector<std::size_t> cuts{0};
    std::uint64_t sum = 0;
    for (std::size_t i = 0; i < n; ++i) {
        if (a[i] > lo - sum || (cuts.size() < k && k - cuts.size() == n - i)) {
            cuts.push_back(i);
            sum = 0;
        }
        sum += a[i];
    }
    cuts.push_back(n);
    return {lo, std::move(cuts)};
}

} // namespace eez::daily
