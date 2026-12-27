#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementBudgetSubsetAnd.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementBudgetSubsetAnd.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct IncrementSubsetAndPlan {
    std::uint64_t value;
    std::vector<std::pair<std::size_t, std::uint64_t>> chosen;
};
inline IncrementSubsetAndPlan increment_budget_subset_and(std::span<const std::uint32_t> a, std::size_t k,
                                                          std::uint32_t budget) {
    using U = std::uint64_t;
    if (!k || k > a.size() || a.size() > 1000000)
        throw std::invalid_argument("subset size");
    auto extra = [](U x, U mask) -> U {
        U missing = mask & ~x;
        if (!missing)
            return 0;
        U bit = std::bit_floor(missing), lower = 2 * bit - 1;
        return ((x & ~lower) | (mask & lower)) - x;
    };
    std::vector<std::pair<U, std::size_t>> cost(a.size());
    auto prepare = [&](U m) {
        for (std::size_t i = 0; i < a.size(); ++i)
            cost[i] = {extra(a[i], m), i};
        std::sort(cost.begin(), cost.end());
        U s = 0;
        for (std::size_t i = 0; i < k; ++i)
            s += cost[i].first;
        return s;
    };
    U mask = 0;
    for (unsigned b = 33; b-- > 0;) {
        auto cand = mask | (U(1) << b);
        if (prepare(cand) <= budget)
            mask = cand;
    }
    prepare(mask);
    IncrementSubsetAndPlan z{mask, {}};
    for (std::size_t i = 0; i < k; ++i)
        z.chosen.emplace_back(cost[i].second, cost[i].first);
    return z;
}
} // namespace eez::daily
