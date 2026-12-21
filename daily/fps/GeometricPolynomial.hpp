#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/GeometricPolynomial.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/GeometricPolynomial.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace geometric_polynomial_detail {
using Size = std::size_t;

template<class T, class Inverse>
T unit(const T& x, Inverse& inverse) {
    const auto r = inverse(x);
    if (!r) throw std::invalid_argument("geometric polynomial needs an invertible coefficient");
    return *r;
}

inline Size sum_minus_one(Size a, Size b) {
    if (a > std::numeric_limits<Size>::max() - (b - 1))
        throw std::length_error("geometric polynomial convolution is too large");
    return a + (b - 1);
}

template<class T, class Convolve>
std::vector<T> checked_convolution(std::span<const T> a, std::span<const T> b,
                                   Convolve& convolve) {
    const Size size = sum_minus_one(a.size(), b.size());
    std::vector<T> result = convolve(a, b);
    if (result.size() != size) throw std::invalid_argument("wrong geometric convolution length");
    return result;
}

template<class T>
T horner(std::span<const T> f, const T& x, T zero) {
    for (Size i = f.size(); i-- > 0;) zero = zero * x + f[i];
    return zero;
}

// T(i+j) - T(i) - T(j) = ij, with T(i)=i(i-1)/2.
template<class T, class Convolve>
std::vector<T> chirp(std::span<const T> f, const T& a, const T& r, const T& inv_r,
                     Size count, const T& zero, const T& one, Convolve& convolve) {
    const Size n = f.size();
    const Size len = sum_minus_one(n, count);
    (void)sum_minus_one(n, len);
    std::vector<T> x(n, zero), y(len, zero);
    T p = one, step = a;
    for (Size i = 0; i < n; ++i) {
        x[n - 1 - i] = f[i] * p;
        p = p * step;
        step = step * inv_r;
    }
    p = step = one;
    for (Size i = 0; i < len; ++i) {
        y[i] = p;
        p = p * step;
        step = step * r;
    }
    const auto c = checked_convolution<T>(x, y, convolve);
    std::vector<T> out(count, zero);
    p = step = one;
    for (Size j = 0; j < count; ++j) {
        out[j] = c[n - 1 + j] * p;
        p = p * step;
        step = step * inv_r;
    }
    return out;
}
} // namespace geometric_polynomial_detail

template<class T, class Convolve, class Inverse>
std::vector<T> geometric_evaluate(std::span<const T> f, const T& a, const T& r,
                                  std::size_t count, const T& zero, const T& one,
                                  Convolve convolve, Inverse inverse) {
    using namespace geometric_polynomial_detail;
    if (!count) return {};
    if (f.empty()) return std::vector<T>(count, zero);
    if (f.size() == 1 || a == zero) return std::vector<T>(count, f[0]);
    if (r == one || count == 1) return std::vector<T>(count, horner(f, a, zero));
    if (r == zero) {
        std::vector<T> result(count, f[0]);
        result[0] = horner(f, a, zero);
        return result;
    }
    const T inv_r = unit(r, inverse);
    return chirp(f, a, r, inv_r, count, zero, one, convolve);
}

template<class T, class Convolve, class Inverse>
std::vector<T> geometric_interpolate(std::span<const T> values, const T& a, const T& r,
                                     const T& zero, const T& one,
                                     Convolve convolve, Inverse inverse) {
    using namespace geometric_polynomial_detail;
    const Size n = values.size();
    if (!n) return {};
    if (n == 1) return {values[0]};
    const T inv_a = unit(a, inverse);
    if (r == zero) {
        if (n != 2) throw std::invalid_argument("geometric interpolation repeats the zero point");
        return {values[1], (values[0] - values[1]) * inv_a};
    }
    const T inv_r = unit(r, inverse);
    const Size nt = sum_minus_one(n, 2);
    const Size twice = sum_minus_one(n, n);
    (void)sum_minus_one(n, twice);
    std::vector<T> d(nt, one), inv_d(n, one), triangular(nt, one), factors(nt, one);
    T p = r, step = one;
    for (Size j = 1; j <= n; ++j) {
        factors[j] = one - p;
        d[j] = d[j - 1] * factors[j];
        triangular[j] = triangular[j - 1] * step;
        p = p * r;
        step = step * r;
    }
    // D[n] may vanish even when all interpolation points are distinct.
    inv_d[n - 1] = unit(d[n - 1], inverse);
    for (Size j = n - 1; j > 0; --j) inv_d[j - 1] = inv_d[j] * factors[j];

    // P = product_j (X - r^j); only nonconstant coefficients are needed.
    std::vector<T> poly(n, one);
    for (Size k = 1; k < n; ++k) {
        const T c = triangular[n - k] * d[n] * inv_d[k] * inv_d[n - k];
        poly[k - 1] = (n - k) % 2 ? zero - c : c;
    }
    std::vector<T> w(n, zero);
    p = step = one;
    for (Size j = 0; j < n - 2; ++j) step = step * inv_r;
    for (Size i = 0; i < n; ++i) {
        const T c = values[i] * p * inv_d[i] * inv_d[n - 1 - i];
        w[i] = i % 2 ? zero - c : c;
        p = p * step;
        step = step * r;
    }
    auto s = chirp<T>(w, one, r, inv_r, n, zero, one, convolve);
    std::reverse(s.begin(), s.end());
    const auto c = checked_convolution<T>(poly, s, convolve);
    p = one;
    for (Size k = 0; k < n; ++k) {
        w[k] = c[n - 1 + k] * p;
        p = p * inv_a;
    }
    return w;
}
} // namespace eez::daily
