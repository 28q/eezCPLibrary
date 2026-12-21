#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/Knapsack.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/Knapsack.hpp.html
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct KnapsackItem { int weight; long long value; };
struct KnapsackResult {
    long long value;
    std::vector<int> multiplicities;
};

// At most capacity; the empty choice is allowed. All item weights must be positive.
inline KnapsackResult knapsack(const std::vector<KnapsackItem>& items, int capacity, bool unbounded = false) {
    if (capacity < 0) throw std::invalid_argument("knapsack capacity");
    if (!std::in_range<std::size_t>(capacity) || static_cast<std::size_t>(capacity) >= std::vector<long long>{}.max_size())
        throw std::length_error("knapsack table");
    const auto width = std::size_t(capacity) + 1;
    std::vector<long long> dp(width);
    std::vector<std::vector<bool>> chosen(items.size(), std::vector<bool>(width));
    for (std::size_t i = 0; i < items.size(); ++i) {
        const auto [w, value] = items[i];
        if (w <= 0) throw std::invalid_argument("knapsack weight");
        if (w > capacity || value <= 0) continue;
        auto update = [&](std::size_t c) {
            const auto cand = dp[c - w] + value;
            if (cand > dp[c]) dp[c] = cand, chosen[i][c] = true;
        };
        if (unbounded) for (auto c = std::size_t(w); c < width; ++c) update(c);
        else for (auto c = width; c-- > std::size_t(w);) update(c);
    }
    KnapsackResult result{dp[capacity], std::vector<int>(items.size())};
    int c = capacity;
    for (auto i = items.size(); i-- > 0;)
        while (chosen[i][c]) {
            ++result.multiplicities[i];
            c -= items[i].weight;
            if (!unbounded) break;
        }
    return result;
}
} // namespace eez::daily
