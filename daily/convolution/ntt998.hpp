#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/ntt998.hpp
// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html
#include <algorithm>
#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily::ntt998 {
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using usize = std::size_t;
inline constexpr u32 mod = 998244353;
inline constexpr usize max_size = usize{1} << 23;

class mint {
    u32 x = 0;
public:
    constexpr mint() = default;
    template<std::integral T> requires (sizeof(T) <= sizeof(u64))
    constexpr mint(T v) {
        if constexpr (std::signed_integral<T>) {
            auto r = static_cast<std::int64_t>(v) % mod;
            x = static_cast<u32>(r < 0 ? r + mod : r);
        } else x = static_cast<u32>(static_cast<u64>(v) % mod);
    }
    constexpr u32 val() const { return x; }
    constexpr mint& operator+=(mint b) { x += b.x; if (x >= mod) x -= mod; return *this; }
    constexpr mint& operator-=(mint b) { x += mod - b.x; if (x >= mod) x -= mod; return *this; }
    constexpr mint& operator*=(mint b) { x = static_cast<u32>(u64{x} * b.x % mod); return *this; }
    friend constexpr mint operator+(mint a, mint b) { return a += b; }
    friend constexpr mint operator-(mint a, mint b) { return a -= b; }
    friend constexpr mint operator*(mint a, mint b) { return a *= b; }
    friend constexpr bool operator==(mint, mint) = default;
    constexpr mint operator-() const { return mint{} - *this; }
    constexpr mint pow(u64 n) const {
        mint a = *this, r = 1;
        for (; n; n >>= 1, a *= a) if (n & 1) r *= a;
        return r;
    }
    constexpr mint inv() const {
        if (!x) throw std::domain_error("inverse of zero");
        return pow(mod - 2);
    }
};

namespace detail {
// DIF forward and DIT inverse: internal bit-reversed order, no permutation pass.
template<bool inverse> void transform(std::span<mint> a) {
    const usize n = a.size();
    for (usize len = inverse ? 2 : n; len >= 2 && len <= n; len = inverse ? len * 2 : len / 2) {
        const usize h = len / 2;
        const mint step = mint{3}.pow(inverse ? mod - 1 - (mod - 1) / len : (mod - 1) / len);
        for (usize i = 0; i < n; i += len) {
            mint w = 1;
            for (usize j = 0; j < h; ++j, w *= step) {
                const mint x = a[i+j], y = a[i+j+h];
                if constexpr (inverse) {
                    a[i+j] = x + y*w; a[i+j+h] = x - y*w;
                } else {
                    a[i+j] = x + y; a[i+j+h] = (x - y)*w;
                }
            }
        }
    }
    if constexpr (inverse) {
        const mint scale = mint{n}.inv();
        for (auto& x : a) x *= scale;
    }
}
}

inline std::vector<mint> convolution(std::span<const mint> a, std::span<const mint> b) {
    if (a.empty() || b.empty()) return {};
    if (b.size() > max_size || a.size() > max_size - b.size() + 1)
        throw std::length_error("daily NTT result exceeds 2^23");
    const usize need = a.size() + b.size() - 1;
    if (std::min(a.size(), b.size()) <= 32) {
        std::vector<mint> c(need);
        if (a.size() > b.size()) std::swap(a, b);
        for (usize i = 0; i < a.size(); ++i)
            for (usize j = 0; j < b.size(); ++j) c[i+j] += a[i] * b[j];
        return c;
    }
    const usize n = std::bit_ceil(need);
    std::vector<mint> x(a.begin(), a.end());
    x.resize(n);
    detail::transform<false>(x);
    if (a.data() == b.data() && a.size() == b.size()) {
        for (auto& v : x) v *= v;
    } else {
        std::vector<mint> y(b.begin(), b.end());
        y.resize(n);
        detail::transform<false>(y);
        for (usize i = 0; i < n; ++i) x[i] *= y[i];
    }
    detail::transform<true>(x);
    x.resize(need);
    return x;
}

inline std::vector<mint> square(std::span<const mint> a) { return convolution(a, a); }

template<std::integral T, std::integral U>
requires (sizeof(T) <= sizeof(u64) && sizeof(U) <= sizeof(u64))
std::vector<int> convolution_mod(const std::vector<T>& a, const std::vector<U>& b) {
    const auto c = convolution(std::vector<mint>(a.begin(), a.end()),
                               std::vector<mint>(b.begin(), b.end()));
    std::vector<int> out;
    out.reserve(c.size());
    for (auto x : c) out.push_back(static_cast<int>(x.val()));
    return out;
}
}
