#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AggregateScorelineAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AggregateScorelineAllocation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct AggregateScorelinePlan {
    std::size_t draws;
    std::vector<std::pair<std::uint32_t, std::uint32_t>> matches;
};
inline AggregateScorelinePlan aggregate_scoreline_allocation(std::size_t n, std::uint32_t a,
                                                             std::uint32_t b) {
    if (!n || n > 1000000)
        throw std::out_of_range("match count");
    if (n == 1)
        return {static_cast<std::size_t>(a == b), {std::pair{a, b}}};
    std::size_t count = std::min<std::uint64_t>(n, std::uint64_t(a) + b);
    std::size_t wins = std::min<std::size_t>(a, count);
    if (b && wins == count && wins)
        --wins;
    auto losses = count - wins;
    AggregateScorelinePlan z{n - count, std::vector<std::pair<std::uint32_t, std::uint32_t>>(n)};
    for (std::size_t i = 0; i < wins; ++i)
        z.matches[i].first = 1;
    for (std::size_t i = wins; i < count; ++i)
        z.matches[i].second = 1;
    if (wins)
        z.matches[0].first += a - static_cast<unsigned>(wins);
    if (losses)
        z.matches[wins].second += b - static_cast<unsigned>(losses);
    return z;
}
} // namespace eez::daily
