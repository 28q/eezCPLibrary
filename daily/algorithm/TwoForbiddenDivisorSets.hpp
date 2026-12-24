#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoForbiddenDivisorSets.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoForbiddenDivisorSets.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <numeric>

namespace eez::daily {
inline std::optional<std::uint64_t> minimum_avoiding_set_maximum(std::uint32_t x, std::uint32_t y,
                                                                 std::uint32_t a, std::uint32_t b) {

    if (!a || !b)
        throw std::invalid_argument("zero divisor");
    if ((a == 1 && x) || (b == 1 && y))
        return std::nullopt;
    std::uint64_t s = std::uint64_t(x) + y, l = std::uint64_t(a / std::gcd(a, b)) * b, lo = 0,
                  hi = 2 * s;
    while (lo < hi) {
        std::uint64_t m = (lo + hi) / 2;
        if (m - m / a >= x && m - m / b >= y && m - m / l >= s)
            hi = m;
        else
            lo = m + 1;
    }
    return lo;
}
} // namespace eez::daily
