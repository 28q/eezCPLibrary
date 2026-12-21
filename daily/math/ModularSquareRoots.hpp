#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ModularSquareRoots.hpp
// https://28q.github.io/eezCPLibrary/daily/math/ModularSquareRoots.hpp.html
#include "Factor64.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace square_root_detail {
using U = std::uint64_t;
using W = __uint128_t;

inline U mul(U a, U b, U m) { return static_cast<U>(W(a) * b % m); }
inline U sub(U a, U b, U m) { return a >= b ? a - b : m - (b - a); }
inline U power(U a, U n, U m) {
    U result = 1;
    for (; n; n >>= 1, a = mul(a, a, m))
        if (n & 1) result = mul(result, a, m);
    return result;
}

// p is already known to be prime.
inline std::optional<U> prime_root(U a, U p) {
    if (p == 2 || a == 0) return a;
    if (power(a, (p - 1) / 2, p) != 1) return std::nullopt;
    const int s = std::countr_zero(p - 1);
    const U q = (p - 1) >> s;
    U r = power(a, q / 2 + 1, p);
    if (s == 1) return r;
    U z = 2;
    while (power(z, (p - 1) / 2, p) != p - 1) ++z;
    U c = power(z, q, p), t = power(a, q, p);
    int m = s;
    while (t != 1) {
        U tt = mul(t, t, p);
        int i = 1;
        while (tt != 1) { tt = mul(tt, tt, p); ++i; }
        U b = c;
        for (int j = i + 1; j < m; ++j) b = mul(b, b, p);
        c = mul(b, b, p);
        r = mul(r, b, p);
        t = mul(t, c, p);
        m = i;
    }
    return r;
}

inline U inverse(U a, U m) {
    U b = m, x = 1, y = 0;
    while (b) {
        const U q = a / b;
        const U r = a % b;
        const U z = sub(x, mul(q, y, m), m);
        a = b; b = r; x = y; y = z;
    }
    return x;
}

inline std::pair<U, std::vector<U>> local(U a, U p, U q, unsigned e) {
    a %= q;
    if (!a) {
        U stride = 1;
        for (unsigned j = 0; j < (e + 1) / 2; ++j) stride *= p;
        return {stride, {0}};
    }
    unsigned v = 0;
    for (; a % p == 0; a /= p) ++v;
    if (v % 2) return {1, {}};
    U scale = 1;
    for (unsigned j = 0; j < v / 2; ++j) scale *= p;
    // For v=2h, divide out p^(2h) before lifting the unit roots.
    const U mod = q / scale / scale;
    std::vector<U> roots;
    if (p == 2) {
        roots.push_back(1);
        for (U cur = 2; cur < mod; cur *= 2) {
            std::vector<U> next;
            for (U r : roots)
                for (U x : {r, r + cur})
                    if (mul(x, x, cur * 2) == a % (cur * 2)) next.push_back(x);
            if (next.empty()) return {1, {}};
            roots = std::move(next);
        }
    } else {
        const auto u = prime_root(a % p, p);
        if (!u) return {1, {}};
        U r = *u;
        if (mod != p) {
            const U inv = power(mul(2, r, p), p - 2, p);
            for (U cur = p; cur < mod; cur *= p) {
                const U next = cur * p;
                // The modular difference is divisible by the old modulus cur.
                const U delta = sub(a % next, mul(r, r, next), next);
                r += cur * mul(delta / cur, inv, p);
            }
        }
        roots = {r, mod - r};
    }
    for (U& r : roots) r *= scale;
    return {q / scale, std::move(roots)};
}
} // namespace square_root_detail

inline std::optional<std::uint64_t> modular_sqrt_prime(std::uint64_t a, std::uint64_t p) {
    if (!is_prime_64(p)) throw std::invalid_argument("prime square root needs a prime modulus");
    return square_root_detail::prime_root(a % p, p);
}

class ModularSquareRoots {
    using U = std::uint64_t;
    U modulus_, stride_;
    std::vector<U> residues_;
    ModularSquareRoots(U modulus, U stride, std::vector<U> residues)
        : modulus_(modulus), stride_(stride), residues_(std::move(residues)) {}
    friend ModularSquareRoots modular_square_roots(U, U);

public:
    U modulus() const { return modulus_; }
    U stride() const { return stride_; }
    std::span<const U> residues() const { return residues_; }
    U count() const { return (modulus_ / stride_) * residues_.size(); }
    std::optional<U> kth(U k) const {
        if (k >= count()) return std::nullopt;
        return (k / residues_.size()) * stride_ + residues_[k % residues_.size()];
    }
};

inline ModularSquareRoots modular_square_roots(std::uint64_t a, std::uint64_t m) {
    using namespace square_root_detail;
    if (!m) throw std::invalid_argument("square root needs a positive modulus");
    const auto factors = factorize_64(m);
    std::vector<U> residues{0};
    U stride = 1;
    for (std::size_t i = 0, j; i < factors.size(); i = j) {
        const U p = factors[i];
        U q = 1;
        for (j = i; j < factors.size() && factors[j] == p; ++j) q *= p;
        auto [next_stride, roots] = local(a, p, q, static_cast<unsigned>(j - i));
        if (roots.empty()) return ModularSquareRoots(m, 1, {});
        // Combine modulo the chosen strides, not the full prime powers.
        const U inv = inverse(stride % next_stride, next_stride);
        std::vector<U> next;
        next.reserve(residues.size() * roots.size());
        for (U x : residues)
            for (U y : roots) {
                const U k = mul(sub(y, x % next_stride, next_stride), inv, next_stride);
                next.push_back(x + stride * k);
            }
        stride *= next_stride;
        residues = std::move(next);
    }
    std::sort(residues.begin(), residues.end());
    return ModularSquareRoots(m, stride, std::move(residues));
}

} // namespace eez::daily
