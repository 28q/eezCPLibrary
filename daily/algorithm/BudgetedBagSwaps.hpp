#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedBagSwaps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedBagSwaps.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_sum_after_cross_swaps_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_sum_after_cross_swaps_detail
inline std::uint64_t maximum_sum_after_cross_swaps(std::span<const std::uint32_t> p,
                                                   std::span<const std::uint32_t> q,
                                                   std::uint32_t k) {
    using namespace maximum_sum_after_cross_swaps_detail;

    check(p.size());
    check(q.size());
    std::vector<std::uint32_t> a(p.begin(), p.end()), b(q.begin(), q.end());
    std::sort(a.begin(), a.end());
    std::sort(b.rbegin(), b.rend());
    U ans = 0;
    for (auto x : a)
        ans += x;
    for (std::size_t i = 0; i < std::min(a.size(), b.size()) && i < k && a[i] < b[i]; ++i)
        ans += b[i] - a[i];
    return ans;
}
} // namespace eez::daily
