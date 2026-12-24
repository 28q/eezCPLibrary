#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReusableFlatDiscount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReusableFlatDiscount.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_flat_coupon_total_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_flat_coupon_total_detail
inline std::uint64_t minimum_flat_coupon_total(std::span<const std::uint32_t> a, std::uint32_t x,
                                               std::uint64_t k) {
    using namespace minimum_flat_coupon_total_detail;

    check(a.size());
    U sum = 0, full = 0;
    std::vector<std::uint32_t> rem;
    for (U p : a) {
        sum += p;
        if (x) {
            full += p / x;
            rem.push_back(p % x);
        }
    }
    if (!x)
        return sum;
    U use = std::min(k, full);
    sum -= use * x;
    k -= use;
    if (!k)
        return sum;
    std::sort(rem.rbegin(), rem.rend());
    for (U v : rem) {
        if (!k--)
            break;
        sum -= v;
    }
    return sum;
}
} // namespace eez::daily
