#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ExtendedGcd.hpp
// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html

#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>

namespace eez::daily {

struct Bezout64 { std::int64_t gcd, x, y; };

inline Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {
    using I = std::int64_t;
    constexpr I min = std::numeric_limits<I>::min();
    if (a == min || b == min) throw std::invalid_argument("INT64_MIN in extended_gcd");
    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;
    I x = 1, u = 0, y = 0, v = 1;
    while (s) {
        const I q = r / s, rem = r % s;
        const I nx = x - q * u, ny = y - q * v;
        r = s; s = rem;
        x = u; u = nx;
        y = v; v = ny;
    }
    return {r, a < 0 ? -x : x, b < 0 ? -y : y};
}

inline std::optional<std::int64_t> modular_inverse(std::int64_t a, std::int64_t m) {
    if (m <= 0) throw std::invalid_argument("nonpositive modulus");
    a %= m;
    if (a < 0) a += m;
    const auto [g, x, y] = extended_gcd(a, m);
    if (g != 1) return std::nullopt;
    return x < 0 ? x + m : x;
}

}  // namespace eez::daily
