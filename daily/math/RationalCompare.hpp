#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/RationalCompare.hpp
// https://28q.github.io/eezCPLibrary/daily/math/RationalCompare.hpp.html
#include <cstdint>
#include <stdexcept>

namespace eez::daily {

// Compare a/b and c/d without forming cross-products. Denominators must be nonzero.
constexpr int rational_compare(std::int64_t a, std::int64_t b,
                               std::int64_t c, std::int64_t d) {
    using U = std::uint64_t;
    if (!b || !d) throw std::invalid_argument("zero rational denominator");
    const auto magnitude = [](std::int64_t x) {
        const auto y = static_cast<U>(x);
        return x < 0 ? U{0} - y : y;
    };
    const bool na = a != 0 && ((a < 0) != (b < 0));
    const bool nc = c != 0 && ((c < 0) != (d < 0));
    if (na != nc) return na ? -1 : 1;
    int sign = na ? -1 : 1;
    U p = magnitude(a), q = magnitude(b), r = magnitude(c), s = magnitude(d);
    while (true) {
        const U i = p / q, j = r / s;
        if (i != j) return i < j ? -sign : sign;
        const U x = p % q, y = r % s;
        if (!x || !y) return x == y ? 0 : (!x ? -sign : sign);
        p = q; q = x;
        r = s; s = y;
        sign = -sign;
    }
}

} // namespace eez::daily
