#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/fps998.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/fps998.hpp.html
#include "../convolution/ntt998.hpp"

namespace eez::daily::fps998 {
using ntt998::mint;
using ntt998::usize;
using ntt998::u64;
using poly = std::vector<mint>;
inline constexpr usize max_size = ntt998::max_size / 2;

// Return f^{-1} mod x^n. Coefficients beyond f.size() are zero.
inline poly inv(std::span<const mint> f, usize n) {
    if (!n) return {};
    if (n > max_size) throw std::length_error("daily FPS inverse exceeds 2^22");
    if (f.empty() || f[0] == mint{}) throw std::invalid_argument("nonzero constant term required");
    poly g{f[0].inv()};
    while (g.size() < n) {
        const auto next = std::min(n, g.size() * 2);
        auto t = ntt998::convolution(f.first(std::min(next, f.size())), g);
        t.resize(next);
        for (auto& x : t) x = -x;
        t[0] += 2;
        g = ntt998::convolution(g, t);
        g.resize(next);
    }
    return g;
}
inline poly inv(std::span<const mint> f) { return inv(f, f.size()); }

// c[0] multiplies a[k-1], c[1] multiplies a[k-2], etc.
inline mint linear_recurrence(std::span<const mint> initial, std::span<const mint> c, u64 k) {
    const usize d = initial.size();
    if (!d || c.size() != d) throw std::invalid_argument("initial and c must have the same positive length");
    if (k < d) return initial[static_cast<usize>(k)];
    if (d >= max_size) throw std::length_error("daily recurrence exceeds NTT limit");
    poly q(d+1);
    q[0] = 1;
    for (usize i = 0; i < d; ++i) q[i+1] = -c[i];
    auto p = ntt998::convolution(initial, q);
    p.resize(d);
    for (; k; k >>= 1) {
        auto neg = q;
        for (usize i = 1; i < neg.size(); i += 2) neg[i] = -neg[i];
        auto a = ntt998::convolution(p, neg);
        auto b = ntt998::convolution(q, neg);
        for (usize i = 0; i < d; ++i) p[i] = a[2*i + (k & 1)];
        for (usize i = 0; i <= d; ++i) q[i] = b[2*i];
    }
    return p[0]; // q[0] remains 1.
}
}
