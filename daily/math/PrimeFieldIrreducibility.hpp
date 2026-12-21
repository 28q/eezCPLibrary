#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PrimeFieldIrreducibility.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PrimeFieldIrreducibility.hpp.html
#include "PolynomialExtensionField.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {

namespace prime_field_irred_detail {
constexpr bool prime(std::uint32_t p) {
    if (p < 2 || p % 2 == 0) return p == 2;
    for (std::uint32_t i = 3; i <= p / i; i += 2)
        if (p % i == 0) return false;
    return true;
}
} // namespace prime_field_irred_detail

// Over the prime residue field F, return F[X]/f only if f is irreducible.
// Ascending coefficients; scalar multiples and high zero padding are accepted.
template<class F>
std::optional<PolynomialExtensionField<F>> try_make_prime_field_extension(std::vector<F> f) {
    constexpr auto p = F::modulus();
    static_assert(p >= 2 && p <= std::numeric_limits<std::uint32_t>::max()
                  && prime_field_irred_detail::prime(static_cast<std::uint32_t>(p)),
                  "F must be a static prime residue field with a 32-bit modulus");
    while (!f.empty() && f.back() == F(0)) f.pop_back();
    if (f.size() < 2) return std::nullopt;
    if (f.back() != F(1)) {
        const F scale = F(1) / f.back();
        for (F& c : f) c = c * scale;
    }
    // Do not make the returned field retain arbitrarily long zero padding.
    if (f.capacity() / 2 >= f.size()) std::vector<F>(f.begin(), f.end()).swap(f);
    PolynomialExtensionField<F> algebra(std::move(f));
    const std::size_t n = algebra.degree();
    if (n == 1) return algebra;

    // Checkpoints n/q for distinct prime divisors q of n, largest first.
    std::vector<std::size_t> checks;
    std::size_t rest = n;
    for (std::size_t q = 2; q <= rest / q; ++q) {
        if (rest % q != 0) continue;
        checks.push_back(n / q);
        do { rest /= q; } while (rest % q == 0);
    }
    if (rest > 1) checks.push_back(n / rest);

    const auto x = algebra.generator();
    auto h = x;
    for (std::size_t i = 1; i <= n; ++i) {
        h = algebra.pow(h, p);  // X^(p^i) mod f; p^i itself need not fit.
        if (!checks.empty() && checks.back() == i) {
            // Unit modulo f iff gcd(h-X,f) == 1; do not assume f is irreducible.
            if (!algebra.try_inverse(algebra.sub(h, x))) return std::nullopt;
            checks.pop_back();
        }
    }
    if (h != x) return std::nullopt;
    return algebra;
}

template<class F>
bool is_irreducible_prime_field(std::vector<F> f) {
    return try_make_prime_field_extension(std::move(f)).has_value();
}

} // namespace eez::daily
