#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedOrderStatistic.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedOrderStatistic.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_incremented_rank_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_incremented_rank_detail
inline std::optional<std::uint64_t>
maximum_incremented_rank(std::span<const std::uint32_t> p, std::size_t rank, std::uint32_t budget) {
    using namespace maximum_incremented_rank_detail;

    check(p.size());
    if (rank >= p.size())
        return std::nullopt;
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.begin(), a.end());
    U h = a[rank], left = budget;
    for (std::size_t j = rank + 1; j < a.size(); ++j) {
        U c = j - rank, g = a[j] - h;
        if (g > left / c)
            return h + left / c;
        left -= c * g;
        h = a[j];
    }
    return h + left / (a.size() - rank);
}
} // namespace eez::daily
