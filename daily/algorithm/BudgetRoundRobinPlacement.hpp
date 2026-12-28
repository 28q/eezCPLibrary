#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetRoundRobinPlacement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetRoundRobinPlacement.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct RoundRobinPlacement {
    std::size_t rank;
    std::vector<std::size_t> victories;
};
inline RoundRobinPlacement budget_round_robin_placement(std::span<const std::uint32_t> costs,
                                                        std::uint64_t budget) {
    auto n = costs.size();
    if (n > 1000000)
        throw std::length_error("opponents");
    std::vector<std::size_t> p(n);
    std::iota(p.begin(), p.end(), std::size_t{});
    std::sort(p.begin(), p.end(), [&](auto i, auto j) { return costs[i] < costs[j]; });
    std::uint64_t spent = 0;
    std::size_t w = 0;
    for (; w < n && costs[p[w]] <= budget - spent; ++w)
        spent += costs[p[w]];
    p.resize(w);
    if (w == n)
        return {1, p};
    bool special = std::find(p.begin(), p.end(), w) != p.end();
    if (!special && w && costs[w] <= budget - (spent - costs[p.back()])) {
        p.back() = w;
        special = true;
    }
    return {n - w + 1 - static_cast<unsigned>(special), p};
}
} // namespace eez::daily
