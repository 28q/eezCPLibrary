#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/BoundedKnapsack.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/BoundedKnapsack.hpp.html
#include <algorithm>
#include <cstddef>
#include <deque>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct BoundedKnapsackItem { int weight, count; long long value; };

// Maximum value for every upper-bound capacity, with an empty choice allowed.
inline std::vector<long long> bounded_knapsack(const std::vector<BoundedKnapsackItem>& items, int capacity) {
    if (capacity < 0) throw std::invalid_argument("bounded knapsack capacity");
    std::vector<long long> dp;
    if (!std::in_range<std::size_t>(capacity) || static_cast<std::size_t>(capacity) >= dp.max_size())
        throw std::length_error("bounded knapsack capacity");
    const auto c = static_cast<std::size_t>(capacity);
    dp.resize(c + 1);
    long long bonus = 0;
    for (auto [weight, count, value] : items) {
        if (weight < 0 || count < 0) throw std::invalid_argument("bounded knapsack item");
        if (count == 0 || value <= 0 || weight > capacity) continue;
        if (weight == 0) {
            bonus += value * count;
            continue;
        }
        const auto w = static_cast<std::size_t>(weight);
        const auto limit = static_cast<std::size_t>(std::min(count, capacity));
        std::deque<std::pair<std::size_t, long long>> q;
        for (std::size_t r = 0; r < w; ++r) {
            q.clear();
            for (std::size_t t = 0; t <= (c - r) / w; ++t) {
                const auto j = r + t * w;
                while (!q.empty() && t - q.front().first > limit) q.pop_front();
                const auto evaluate = [&](const auto& e) {
                    return e.second + value * static_cast<long long>(t - e.first);
                };
                while (!q.empty() && evaluate(q.back()) <= dp[j]) q.pop_back();
                q.emplace_back(t, dp[j]);
                dp[j] = evaluate(q.front());
            }
        }
    }
    for (auto& d : dp) d += bonus;
    return dp;
}
} // namespace eez::daily
