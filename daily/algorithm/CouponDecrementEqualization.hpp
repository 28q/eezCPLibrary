#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CouponDecrementEqualization.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CouponDecrementEqualization.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace equalize_with_125_decrements_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace equalize_with_125_decrements_detail
inline std::uint64_t equalize_with_125_decrements(std::span<const std::uint32_t> a) {
    using namespace equalize_with_125_decrements_detail;

    check(a.size());
    if (a.empty())
        return 0;
    U m = *std::min_element(a.begin(), a.end()), best = std::numeric_limits<U>::max();
    for (U v = 0; v < 5; ++v) {
        U cur = 0;
        for (U x : a) {
            U d = x - m + v;
            cur += d / 5 + (d % 5) / 2 + (d % 5) % 2;
        }
        best = std::min(best, cur);
    }
    return best;
}
} // namespace eez::daily
