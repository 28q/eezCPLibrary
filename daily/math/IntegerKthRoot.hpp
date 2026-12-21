#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntegerKthRoot.hpp
// https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html

#include <bit>
#include <cstdint>
#include <stdexcept>

namespace eez::daily {

inline constexpr std::uint64_t integer_kth_root(std::uint64_t x, unsigned k) {
    if (!k) throw std::invalid_argument("zero root exponent");
    if (k == 1 || x <= 1) return x;
    const unsigned bits = std::bit_width(x);
    if (k >= bits) return 1;
    auto fits = [x, k](std::uint64_t a) {
        std::uint64_t p = 1;
        for (unsigned j = 0; j < k; ++j) {
            if (p > x / a) return false;
            p *= a;
        }
        return true;
    };
    std::uint64_t lo = 1, hi = std::uint64_t(1) << ((bits - 1) / k + 1);
    while (hi - lo > 1) {
        const auto m = lo + (hi - lo) / 2;
        (fits(m) ? lo : hi) = m;
    }
    return lo;
}

}  // namespace eez::daily
