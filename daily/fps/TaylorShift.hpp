#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/TaylorShift.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/TaylorShift.hpp.html
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// ascending coefficients of f(x+shift); convolution must return a full product
// (it may omit trailing zeros). inv is called once, at (n-1)!.
template<class T, class Convolution, class Inverse>
std::vector<T> taylor_shift(std::span<const T> f, const T& shift, const T& zero,
                           const T& one, Convolution conv, Inverse inv) {
    const std::size_t n = f.size();
    if (n <= 1) return std::vector<T>(f.begin(), f.end());
    std::vector<T> fact(n, one), ifact(n, one), a(n, zero), b(n, zero);
    T integer = one;
    for (std::size_t i=1; i<n; ++i) {
        fact[i] = fact[i-1]*integer;
        integer = integer + one;
    }
    if (fact.back() == zero) throw std::invalid_argument("Taylor shift requires invertible factorial");
    ifact.back() = inv(fact.back());
    integer = integer - one;
    for (std::size_t i=n-1; i>0; --i) {
        ifact[i-1] = ifact[i]*integer;
        integer = integer - one;
    }
    T power = one;
    for (std::size_t i=0; i<n; ++i) {
        a[n-1-i] = f[i]*fact[i];
        b[i] = power*ifact[i];
        power = power*shift;
    }
    auto ab = conv(a, b);
    for (std::size_t i=0; i<n; ++i)
        a[i] = n-1-i < ab.size() ? ab[n-1-i]*ifact[i] : zero;
    return a;
}

} // namespace eez::daily
