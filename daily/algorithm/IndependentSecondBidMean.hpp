#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentSecondBidMean.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentSecondBidMean.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline long double
independent_second_bid_mean(std::span<const std::pair<std::uint32_t, std::uint32_t>> ranges) {
    using U = std::uint64_t;
    if (ranges.size() < 2)
        throw std::invalid_argument("need two bidders");
    U lo = std::numeric_limits<std::uint32_t>::max(), hi = 0;
    for (auto [l, r] : ranges) {
        if (l > r)
            throw std::invalid_argument("bid interval");
        lo = std::min<U>(lo, l);
        hi = std::max<U>(hi, r);
    }
    if (hi - lo > 100000)
        throw std::length_error("bid support");
    long double ans = lo;
    for (U x = lo + 1; x <= hi; ++x) {
        long double z = 1, o = 0, t = 0;
        for (auto [l, r] : ranges) {
            long double p = x <= l ? 1 : x > r ? 0 : static_cast<long double>(r - x + 1) / (U(r) - l + 1);
            t += o * p;
            o = o * (1 - p) + z * p;
            z *= 1 - p;
        }
        ans += t;
    }
    return ans;
}
} // namespace eez::daily
