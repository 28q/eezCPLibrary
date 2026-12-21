#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/SubsetPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/SubsetPartition.hpp.html
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct SubsetPartitionResult {
    long long cost;
    std::vector<std::size_t> blocks;
};

// block_cost(mask) returns optional<long long>; nullopt forbids the block.
template<class Cost>
std::optional<SubsetPartitionResult> subset_partition(int n, Cost block_cost) {
    if (n < 0 || n > 20) throw std::invalid_argument("subset partition size");
    const auto size = std::size_t{1} << n;
    std::vector<std::optional<long long>> cost(size), dp(size);
    std::vector<std::size_t> choice(size);
    for (std::size_t s = 1; s < size; ++s) cost[s] = block_cost(s);
    dp[0] = 0;
    for (std::size_t s = 1; s < size; ++s) {
        const auto first = s & (std::size_t{0} - s);
        const auto rest = s ^ first;
        for (auto t = rest;; t = (t - 1) & rest) {
            const auto b = t | first;
            if (cost[b] && dp[s ^ b]) {
                const auto x = *cost[b], y = *dp[s ^ b];
                if ((x > 0 && y > std::numeric_limits<long long>::max() - x) ||
                    (x < 0 && y < std::numeric_limits<long long>::min() - x))
                    throw std::overflow_error("subset partition cost");
                const auto z = x + y;
                if (!dp[s] || z < *dp[s]) {
                    dp[s] = z;
                    choice[s] = b;
                }
            }
            if (!t) break;
        }
    }
    if (!dp.back()) return std::nullopt;
    SubsetPartitionResult result{*dp.back(), {}};
    for (auto s = size - 1; s; s ^= choice[s]) result.blocks.push_back(choice[s]);
    return result;
}

} // namespace eez::daily
