#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuadraticSymbol.hpp
// https://28q.github.io/eezCPLibrary/daily/math/QuadraticSymbol.hpp.html

#include <bit>
#include <concepts>
#include <cstdint>
#include <stdexcept>
#include <utility>

namespace eez::daily {

// The denominator is positive and odd. Negative numerators are allowed.
template<std::integral I>
int jacobi_symbol(I numerator, std::uint64_t n) {
    using U = std::uint64_t;
    if (!(n & 1)) throw std::invalid_argument("Jacobi denominator must be positive odd");
    U a = static_cast<U>(numerator) % n;
    if constexpr (std::signed_integral<I>) if (numerator < 0) {
        const U r = (U{0} - static_cast<U>(numerator)) % n;
        a = r ? n - r : 0;
    }
    int sign = 1;
    while (a) {
        const auto z = std::countr_zero(a);
        a >>= z;
        if ((z & 1) && ((n & 7) == 3 || (n & 7) == 5)) sign = -sign;
        if ((a & 3) == 3 && (n & 3) == 3) sign = -sign;
        std::swap(a, n);
        a %= n;
    }
    return n == 1 ? sign : 0;
}

inline int kronecker_symbol(std::int64_t a, std::int64_t denominator) {
    using U = std::uint64_t;
    if (!denominator) return a == 1 || a == -1;
    U n = static_cast<U>(denominator);
    int sign = 1;
    if (denominator < 0) {
        n = U{0} - n;
        if (a < 0) sign = -sign;
    }
    const auto z = std::countr_zero(n);
    n >>= z;
    if (z) {
        const U r = static_cast<U>(a) & 7;
        if (!(r & 1)) return 0;
        if ((z & 1) && (r == 3 || r == 5)) sign = -sign;
    }
    return sign * jacobi_symbol(a, n);
}

}  // namespace eez::daily
