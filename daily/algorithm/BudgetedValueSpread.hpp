#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedValueSpread.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedValueSpread.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_unit_edit_spread_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_unit_edit_spread_detail

inline std::uint64_t minimum_unit_edit_spread(std::span<const std::uint32_t> p,
                                              std::uint64_t budget) {
    using namespace minimum_unit_edit_spread_detail;
    check(p.size());
    if (p.empty())
        return 0;
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.begin(), a.end());
    std::size_t i = 0, j = a.size() - 1;
    while (i < j) {
        U w = a[j] - a[i];
        if (!w)
            return 0;
        if (i + 1 <= a.size() - j) {
            U c = i + 1, g = a[i + 1] - a[i];
            if (g > budget / c)
                return w - budget / c;
            budget -= g * c;
            ++i;
        } else {
            U c = a.size() - j, g = a[j] - a[j - 1];
            if (g > budget / c)
                return w - budget / c;
            budget -= g * c;
            --j;
        }
    }
    return 0;
}
} // namespace eez::daily
