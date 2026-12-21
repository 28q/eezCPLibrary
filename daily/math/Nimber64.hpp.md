---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/nimber64.cpp
    title: tests/nimber64.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-nim-product-64.test.cpp
    title: verify/verify-yosupo-math/yosupo-nim-product-64.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/Nimber64.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/Nimber64.hpp
  bundledCode: "#line 2 \"daily/math/Nimber64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Nimber64.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\nnamespace nimber64_detail {\nusing U = std::uint64_t;\n\
    \ntemplate<unsigned W>\nconstexpr U small(U a, U b) {\n    if constexpr (W ==\
    \ 1) return a & b;\n    else {\n        constexpr unsigned h = W / 2;\n      \
    \  constexpr U mask = (U(1) << h) - 1;\n        const U a0 = a & mask, a1 = a\
    \ >> h, b0 = b & mask, b1 = b >> h;\n        const U p00 = small<h>(a0, b0), p11\
    \ = small<h>(a1, b1);\n        const U cross = small<h>(a0 ^ a1, b0 ^ b1) ^ p00;\n\
    \        return (p00 ^ small<h>(p11, U(1) << (h - 1))) ^ (cross << h);\n    }\n\
    }\n\nclass Tables {\n    std::array<std::array<std::uint8_t, 256>, 256> product8_{};\n\
    \    std::array<std::array<std::uint16_t, 256>, 2> scale16_{};\n    std::array<std::array<std::uint32_t,\
    \ 256>, 4> scale32_{};\n\n    template<unsigned W>\n    U scale(U a) const {\n\
    \        if constexpr (W == 8) return product8_[a][128];\n        if constexpr\
    \ (W == 16) return scale16_[0][a & 255] ^ scale16_[1][a >> 8];\n        if constexpr\
    \ (W == 32) {\n            U r = 0;\n            for (unsigned i = 0; i < 4; ++i)\
    \ r ^= scale32_[i][(a >> (8 * i)) & 255];\n            return r;\n        }\n\
    \    }\n\npublic:\n    template<unsigned W>\n    U multiply(U a, U b) const {\n\
    \        if constexpr (W == 8) return product8_[a][b];\n        else {\n     \
    \       constexpr unsigned h = W / 2;\n            constexpr U mask = (U(1) <<\
    \ h) - 1;\n            const U a0 = a & mask, a1 = a >> h, b0 = b & mask, b1 =\
    \ b >> h;\n            const U p00 = multiply<h>(a0, b0), p11 = multiply<h>(a1,\
    \ b1);\n            const U cross = multiply<h>(a0 ^ a1, b0 ^ b1) ^ p00;\n   \
    \         return (p00 ^ scale<h>(p11)) ^ (cross << h);\n        }\n    }\n\n \
    \   Tables() {\n        // Both byte dimensions are XOR-linear; only 64 basis\
    \ products need recursion.\n        for (unsigned i = 0; i < 8; ++i)\n       \
    \     for (unsigned j = 0; j < 8; ++j)\n                product8_[1U << i][1U\
    \ << j] = small<8>(1U << i, 1U << j);\n        for (unsigned a = 1; a < 256; ++a)\
    \ {\n            const unsigned lo = a & -a;\n            if (a != lo)\n     \
    \           for (unsigned b = 1; b < 256; b *= 2)\n                    product8_[a][b]\
    \ = product8_[a ^ lo][b] ^ product8_[lo][b];\n            for (unsigned b = 1;\
    \ b < 256; ++b) {\n                const unsigned bit = b & -b;\n            \
    \    if (b != bit) product8_[a][b] = product8_[a][b ^ bit] ^ product8_[a][bit];\n\
    \            }\n        }\n        for (unsigned i = 0; i < 2; ++i)\n        \
    \    for (U x = 0; x < 256; ++x) scale16_[i][x] = multiply<16>(x << (8 * i), U(1)\
    \ << 15);\n        for (unsigned i = 0; i < 4; ++i)\n            for (U x = 0;\
    \ x < 256; ++x) scale32_[i][x] = multiply<32>(x << (8 * i), U(1) << 31);\n   \
    \ }\n};\n} // namespace nimber64_detail\n\ninline std::uint64_t nim_product_64(std::uint64_t\
    \ a, std::uint64_t b) {\n    static const nimber64_detail::Tables table;\n   \
    \ return table.multiply<64>(a, b);\n}\n\nclass Nimber64 {\n    std::uint64_t value_;\n\
    \npublic:\n    constexpr explicit Nimber64(std::uint64_t value = 0) : value_(value)\
    \ {}\n    constexpr std::uint64_t value() const { return value_; }\n    friend\
    \ constexpr bool operator==(Nimber64, Nimber64) = default;\n    friend constexpr\
    \ Nimber64 operator+(Nimber64 a, Nimber64 b) { return Nimber64(a.value_ ^ b.value_);\
    \ }\n    friend constexpr Nimber64 operator-(Nimber64 a, Nimber64 b) { return\
    \ a + b; }\n    friend Nimber64 operator*(Nimber64 a, Nimber64 b) { return Nimber64(nim_product_64(a.value_,\
    \ b.value_)); }\n    Nimber64 pow(std::uint64_t n) const {\n        Nimber64 r(1),\
    \ b = *this;\n        while (n) {\n            if (n & 1) r = r * b;\n       \
    \     n >>= 1;\n            if (n) b = b * b;\n        }\n        return r;\n\
    \    }\n    Nimber64 inv() const {\n        if (!value_) throw std::domain_error(\"\
    cannot invert zero nimber\");\n        return pow(std::numeric_limits<std::uint64_t>::max()\
    \ - 1);\n    }\n    friend Nimber64 operator/(Nimber64 a, Nimber64 b) { return\
    \ a * b.inv(); }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/Nimber64.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/Nimber64.hpp.html\n#include <array>\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace nimber64_detail {\nusing U = std::uint64_t;\n\ntemplate<unsigned\
    \ W>\nconstexpr U small(U a, U b) {\n    if constexpr (W == 1) return a & b;\n\
    \    else {\n        constexpr unsigned h = W / 2;\n        constexpr U mask =\
    \ (U(1) << h) - 1;\n        const U a0 = a & mask, a1 = a >> h, b0 = b & mask,\
    \ b1 = b >> h;\n        const U p00 = small<h>(a0, b0), p11 = small<h>(a1, b1);\n\
    \        const U cross = small<h>(a0 ^ a1, b0 ^ b1) ^ p00;\n        return (p00\
    \ ^ small<h>(p11, U(1) << (h - 1))) ^ (cross << h);\n    }\n}\n\nclass Tables\
    \ {\n    std::array<std::array<std::uint8_t, 256>, 256> product8_{};\n    std::array<std::array<std::uint16_t,\
    \ 256>, 2> scale16_{};\n    std::array<std::array<std::uint32_t, 256>, 4> scale32_{};\n\
    \n    template<unsigned W>\n    U scale(U a) const {\n        if constexpr (W\
    \ == 8) return product8_[a][128];\n        if constexpr (W == 16) return scale16_[0][a\
    \ & 255] ^ scale16_[1][a >> 8];\n        if constexpr (W == 32) {\n          \
    \  U r = 0;\n            for (unsigned i = 0; i < 4; ++i) r ^= scale32_[i][(a\
    \ >> (8 * i)) & 255];\n            return r;\n        }\n    }\n\npublic:\n  \
    \  template<unsigned W>\n    U multiply(U a, U b) const {\n        if constexpr\
    \ (W == 8) return product8_[a][b];\n        else {\n            constexpr unsigned\
    \ h = W / 2;\n            constexpr U mask = (U(1) << h) - 1;\n            const\
    \ U a0 = a & mask, a1 = a >> h, b0 = b & mask, b1 = b >> h;\n            const\
    \ U p00 = multiply<h>(a0, b0), p11 = multiply<h>(a1, b1);\n            const U\
    \ cross = multiply<h>(a0 ^ a1, b0 ^ b1) ^ p00;\n            return (p00 ^ scale<h>(p11))\
    \ ^ (cross << h);\n        }\n    }\n\n    Tables() {\n        // Both byte dimensions\
    \ are XOR-linear; only 64 basis products need recursion.\n        for (unsigned\
    \ i = 0; i < 8; ++i)\n            for (unsigned j = 0; j < 8; ++j)\n         \
    \       product8_[1U << i][1U << j] = small<8>(1U << i, 1U << j);\n        for\
    \ (unsigned a = 1; a < 256; ++a) {\n            const unsigned lo = a & -a;\n\
    \            if (a != lo)\n                for (unsigned b = 1; b < 256; b *=\
    \ 2)\n                    product8_[a][b] = product8_[a ^ lo][b] ^ product8_[lo][b];\n\
    \            for (unsigned b = 1; b < 256; ++b) {\n                const unsigned\
    \ bit = b & -b;\n                if (b != bit) product8_[a][b] = product8_[a][b\
    \ ^ bit] ^ product8_[a][bit];\n            }\n        }\n        for (unsigned\
    \ i = 0; i < 2; ++i)\n            for (U x = 0; x < 256; ++x) scale16_[i][x] =\
    \ multiply<16>(x << (8 * i), U(1) << 15);\n        for (unsigned i = 0; i < 4;\
    \ ++i)\n            for (U x = 0; x < 256; ++x) scale32_[i][x] = multiply<32>(x\
    \ << (8 * i), U(1) << 31);\n    }\n};\n} // namespace nimber64_detail\n\ninline\
    \ std::uint64_t nim_product_64(std::uint64_t a, std::uint64_t b) {\n    static\
    \ const nimber64_detail::Tables table;\n    return table.multiply<64>(a, b);\n\
    }\n\nclass Nimber64 {\n    std::uint64_t value_;\n\npublic:\n    constexpr explicit\
    \ Nimber64(std::uint64_t value = 0) : value_(value) {}\n    constexpr std::uint64_t\
    \ value() const { return value_; }\n    friend constexpr bool operator==(Nimber64,\
    \ Nimber64) = default;\n    friend constexpr Nimber64 operator+(Nimber64 a, Nimber64\
    \ b) { return Nimber64(a.value_ ^ b.value_); }\n    friend constexpr Nimber64\
    \ operator-(Nimber64 a, Nimber64 b) { return a + b; }\n    friend Nimber64 operator*(Nimber64\
    \ a, Nimber64 b) { return Nimber64(nim_product_64(a.value_, b.value_)); }\n  \
    \  Nimber64 pow(std::uint64_t n) const {\n        Nimber64 r(1), b = *this;\n\
    \        while (n) {\n            if (n & 1) r = r * b;\n            n >>= 1;\n\
    \            if (n) b = b * b;\n        }\n        return r;\n    }\n    Nimber64\
    \ inv() const {\n        if (!value_) throw std::domain_error(\"cannot invert\
    \ zero nimber\");\n        return pow(std::numeric_limits<std::uint64_t>::max()\
    \ - 1);\n    }\n    friend Nimber64 operator/(Nimber64 a, Nimber64 b) { return\
    \ a * b.inv(); }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/Nimber64.hpp
  requiredBy:
  - tests/nimber64.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-nim-product-64.test.cpp
documentation_of: daily/math/Nimber64.hpp
layout: document
title: "64\u30D3\u30C3\u30C8 nimber \u306E\u7A4D\u3068\u4F53\u6F14\u7B97"
---

符号なし64ビット表現の Conway nimber に対して、nim 積・逆元・累乗などを求める。加減算は XOR。通常の整数の積や、他の多項式基底の $\mathrm{GF}(2^{64})$ の積に、同じビット列をそのまま渡しても一般には一致しない。

## API

`eez::daily` 名前空間にあります。

- `nim_product_64(a, b)`：2つの `uint64_t` の nim 積を `uint64_t` で返します。
- `Nimber64(x)` / `value()`：nimber を構築し、元の64ビット表現を取得します。既定値は0です。
- `+`、`-`、`*`、`/`、`==`：nimber の算術・等値比較。`inv()` は逆元です。
  0 の逆元と 0 による除算は `std::domain_error` を送出します。
- `pow(k)`：`uint64_t` の非負指数で累乗します。指数0は 0^0 を含めて1です。

```cpp
#include "daily/math/Nimber64.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    assert(nim_product_64(2, 2) == 3);
    const Nimber64 x(2), y(3);
    assert(x * y == Nimber64(1));
    assert(x + y == Nimber64(1));
    assert(y / x == Nimber64(2));
}
```

## アルゴリズムと計算量

ビット幅を半分ずつに分け、下位の nimber 体上の二次拡大として積を計算します。
幅 $2h$ の拡大で整数表現 $\Omega=2^h$ とすると、Conway の nim 積で $\Omega\otimes\Omega=\Omega\oplus 2^{h-1}$。この関係と加算の XOR により、3回の半幅積と1回の固定係数積に帰着します。

8ビット同士の積と固定係数積をバイト表で持ち、初回に一度だけ初期化します。
表の合計は69 KiB です。64ビット固定では初期化後の積は $O(1)$、$k\ge2$ の累乗は $O(\log k)$ 回の nim 積。逆元は指数 $2^{64}-2$ の固定回数の二分累乗で求める。SIMD や特定の命令セットには依存しません。

参考：J. H. Conway, *On Numbers and Games*。
検証：[Nim Product](https://judge.yosupo.jp/problem/nim_product_64)。
