#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuadraticExtensionRoots.hpp
// https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtensionRoots.hpp.html
#include "QuadraticExtension.hpp"
#include "ModularSquareRoots.hpp"
#include "PrimeFieldIrreducibility.hpp"
#include "IntegerKthRoot.hpp"
#include "Rational64.hpp"
#include <type_traits>
#include <utility>

namespace eez::daily {

// sqrt_f(x) -> optional<F>. Exact field, char != 2, D != 0.
// A base element has either a scalar or a purely radical square root, if any.
template<class F, std::int64_t D, class Sqrt>
std::optional<QuadraticExtension<F,D>> try_sqrt_extension(const F& x, Sqrt sqrt_f) {
    using Q = QuadraticExtension<F,D>;
    if (F(D) == F(0) || F(2) == F(0)) throw std::invalid_argument("degenerate quadratic");
    if (auto t = sqrt_f(x)) return Q(*t);
    if (auto t = sqrt_f(x / F(D))) return Q(F(0), *t);
    return std::nullopt;
}

// For b != 0, (r+s*u)^2=a+b*u implies 2r^2=a +/- sqrt(norm(x)).
template<class F, std::int64_t D, class Sqrt>
std::optional<QuadraticExtension<F,D>> quadratic_sqrt(QuadraticExtension<F,D> x, Sqrt sqrt_f) {
    using Q = QuadraticExtension<F,D>;
    if (x.b == F(0)) return try_sqrt_extension<F,D>(x.a, sqrt_f);
    if (F(D) == F(0) || F(2) == F(0)) throw std::invalid_argument("degenerate quadratic");
    auto t = sqrt_f(x.norm());
    if (!t) return std::nullopt;
    for (int i = 0; i != 2; ++i) {
        auto r = sqrt_f((x.a + *t) / F(2));
        if (r && *r != F(0)) {
            Q y(*r, x.b / (*r + *r));
            if (y.square() == x) return y;
        }
        *t = F(0) - *t;
    }
    return std::nullopt;
}

template<class F>
std::optional<F> prime_scalar_sqrt(F x) {
    if (auto r = modular_sqrt_prime(x.value(), F::modulus())) return F(*r);
    return std::nullopt;
}

// A reduced fraction has a rational k-th root iff both magnitudes are
// perfect k-th powers and a negative sign is compatible with k.
inline std::optional<Rational64> rational_kth_root(Rational64 x, std::uint64_t k) {
    using U = std::uint64_t;
    if (!k) throw std::invalid_argument("zero root exponent");
    if (k == 1) return x;
    const bool negative = x.numerator() < 0;
    if (negative && !(k & 1)) return std::nullopt;
    const U n = negative ? U(0) - U(x.numerator()) : U(x.numerator());
    auto exact = [k](U a) -> std::optional<U> {
        if (a <= 1) return a;
        if (k >= 64) return std::nullopt;
        U t = integer_kth_root(a, static_cast<unsigned>(k));
        U v = 1;
        for (U i = 0; i < k; ++i) v *= t; // t^k <= a
        if (v == a) return t;
        return std::nullopt;
    };
    const auto a = exact(n), b = exact(x.denominator());
    if (!a || !b) return std::nullopt;
    Rational64 y(*a, *b);
    return negative ? -y : y;
}

template<class F, std::int64_t D>
std::optional<QuadraticExtension<F,D>> quadratic_sqrt(QuadraticExtension<F,D> x) {
    return quadratic_sqrt(x, [](F y) -> std::optional<F> {
        if constexpr (std::is_same_v<F,Rational64>) return rational_kth_root(y, 2);
        else if constexpr (requires { F::modulus(); y.value(); }) return prime_scalar_sqrt(y);
        else return quadratic_sqrt(y);
    });
}

// Over F_p, a single nonsquare D works for every input, with no tables.
template<std::int64_t D, class F>
QuadraticExtension<F,D> sqrt_ext(F x) {
    constexpr auto p = F::modulus();
    static_assert(p > 2 && prime_field_irred_detail::prime(p));
    static const bool valid = F(D).pow((p - 1) / 2) == F(-1);
    if (!valid) throw std::invalid_argument("D must be a nonsquare");
    return try_sqrt_extension<F,D>(x, prime_scalar_sqrt<F>).value();
}

template<class F, std::int64_t D>
std::optional<QuadraticExtension<F,D>> sqrt(QuadraticExtension<F,D> x) {
    return quadratic_sqrt(x);
}
} // namespace eez::daily
