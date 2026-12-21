#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/GaussianEuclid.hpp
// https://28q.github.io/eezCPLibrary/daily/math/GaussianEuclid.hpp.html
#include <cstdint>
#include <stdexcept>
#include <utility>

namespace eez::daily {

struct GaussianInteger {
    std::int64_t real, imag;
    friend constexpr bool operator==(GaussianInteger, GaussianInteger) = default;
};

struct GaussianBezout {
    GaussianInteger gcd, u, v;
};

namespace gaussian_euclid_detail {
using G = GaussianInteger;
using W = __int128_t;
using I = std::int64_t;
inline constexpr G zero{0, 0}, one{1, 0};

inline void validate(G a) {
    constexpr I bound = I(1) << 61;
    if (a.real < -bound || a.real > bound || a.imag < -bound || a.imag > bound)
        throw std::out_of_range("Gaussian component exceeds 2^61");
}

inline W norm(G a) { return W(a.real) * a.real + W(a.imag) * a.imag; }

inline I nearest(W x, W den) {
    W q = x / den;
    const W rem = x % den;
    if (rem > den / 2) ++q;
    if (rem < -(den / 2)) --q;
    return static_cast<I>(q);
}

// a - b*c, with the range guaranteed by nearest division or the Bezout bound.
inline G subtract_product(G a, G b, G c) {
    return {static_cast<I>(W(a.real) - W(b.real) * c.real + W(b.imag) * c.imag),
            static_cast<I>(W(a.imag) - W(b.real) * c.imag - W(b.imag) * c.real)};
}

inline std::pair<G, G> divmod(G a, G b) {
    const W den = norm(b);
    const G q{nearest(W(a.real) * b.real + W(a.imag) * b.imag, den),
              nearest(W(a.imag) * b.real - W(a.real) * b.imag, den)};
    return {q, subtract_product(a, q, b)};
}

// Quarter-turns counterclockwise to reach real>0, imag>=0, or leave zero unchanged.
inline int turns(G a) {
    if (a.imag < 0) return a.real >= 0 ? 1 : 2;
    if (a.real < 0 && a.imag == 0) return 2;
    return a.real <= 0 && a.imag > 0 ? 3 : 0;
}
inline G rotate(G a, int t) {
    if (t == 1) return {-a.imag, a.real};
    if (t == 2) return {-a.real, -a.imag};
    if (t == 3) return {a.imag, -a.real};
    return a;
}
} // namespace gaussian_euclid_detail

inline std::pair<GaussianInteger, GaussianInteger> gaussian_divmod(
    GaussianInteger a, GaussianInteger b) {
    using namespace gaussian_euclid_detail;
    validate(a); validate(b);
    if (b == zero) throw std::domain_error("Gaussian division by zero");
    return divmod(a, b);
}

inline GaussianInteger gaussian_gcd(GaussianInteger a, GaussianInteger b) {
    using namespace gaussian_euclid_detail;
    validate(a); validate(b);
    while (b != zero) {
        const auto r = divmod(a, b).second;
        a = b; b = r;
    }
    return rotate(a, turns(a));
}

inline GaussianBezout gaussian_extended_gcd(GaussianInteger a, GaussianInteger b) {
    using namespace gaussian_euclid_detail;
    validate(a); validate(b);
    G u = one, v = zero, s = zero, t = one;
    if (norm(a) < norm(b)) { std::swap(a, b); std::swap(u, s); std::swap(v, t); }
    while (b != zero) {
        const auto [q, r] = divmod(a, b);
        if (r == zero) { a = b; u = s; v = t; break; }
        const G next_u = subtract_product(u, q, s), next_v = subtract_product(v, q, t);
        a = b; b = r;
        u = s; s = next_u;
        v = t; t = next_v;
    }
    const int k = turns(a);
    return {rotate(a, k), rotate(u, k), rotate(v, k)};
}
} // namespace eez::daily
