#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedDiscountRetagProfit.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedDiscountRetagProfit.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<std::int64_t, unsigned> shared_discount_retag_profit(std::span<const std::uint32_t> p,
                                                                      std::uint32_t fee) {
    unsigned v = 0;
    if (p.size() > 1000000)
        throw std::length_error("price list");
    for (auto x : p) {
        if (!x || x > 1000000)
            throw std::out_of_range("price");
        v = std::max(v, x);
    }
    std::vector<unsigned> cnt(v + 1), pref(v + 1);
    for (auto x : p)
        ++cnt[x];
    std::partial_sum(cnt.begin(), cnt.end(), pref.begin());
    std::int64_t best = std::numeric_limits<std::int64_t>::min();
    unsigned divisor = 2;
    for (unsigned d = 2; d <= std::max(v, 2u); ++d) {
        std::int64_t revenue = 0;
        for (unsigned j = 1, l = 0; l < v; l += d, ++j) {
            auto f = pref[std::min(v, l + d)] - pref[l];
            revenue += std::int64_t(j) * f;
            if (f > cnt[j])
                revenue -= std::int64_t(f - cnt[j]) * fee;
        }
        if (revenue > best) {
            best = revenue;
            divisor = d;
        }
    }
    return {best, divisor};
}
} // namespace eez::daily
