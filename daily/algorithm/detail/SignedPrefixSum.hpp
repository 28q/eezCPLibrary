#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/SignedPrefixSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/SignedPrefixSum.hpp.html
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily::signed_prefix_detail {
using I = std::int64_t;
constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();

inline I checked_add(I x, I y) {
    if ((y > 0 && x > hi - y) || (y < 0 && x < lo - y))
        throw std::overflow_error("signed prefix sum");
    return x + y;
}

// Compares x-y to k without forming a potentially overflowing difference.
inline bool difference_less(I x, I y, I k) {
    if (y > 0 && x < lo + y) return true;
    if (y < 0 && x > hi + y) return false;
    return x - y < k;
}
inline bool difference_greater(I x, I y, I k) {
    if (y > 0 && x < lo + y) return false;
    if (y < 0 && x > hi + y) return true;
    return x - y > k;
}
inline I checked_difference(I x, I y) {
    if ((y > 0 && x < lo + y) || (y < 0 && x > hi + y))
        throw std::overflow_error("signed subarray sum");
    return x - y;
}
inline std::vector<I> prefix(std::span<const I> a) {
    std::vector<I> p{0};
    for (auto x : a) p.push_back(checked_add(p.back(), x));
    return p;
}
} // namespace eez::daily::signed_prefix_detail
