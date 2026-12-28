---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_29.cpp
    title: tests/multiset_expansion_29.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_29_samples.cpp
    title: tests/multiset_expansion_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RandomBoxProductGrowth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomBoxProductGrowth.hpp
  bundledCode: "#line 2 \"daily/algorithm/RandomBoxProductGrowth.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RandomBoxProductGrowth.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 5 \"daily/math/ExtendedGcd.hpp\"\n#include <limits>\n#include <optional>\n\
    #line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
    \ { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a,\
    \ std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\
    \n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n\
    #include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P >= 2);\n\
    \    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n   \
    \ template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
    \ (std::signed_integral<I>) {\n            auto r = static_cast<std::int64_t>(x)\
    \ % static_cast<std::int64_t>(P);\n            v_ = static_cast<std::uint32_t>(r\
    \ < 0 ? r + P : r);\n        } else {\n            v_ = static_cast<std::uint64_t>(x)\
    \ % P;\n        }\n    }\n    static constexpr std::uint32_t modulus() { return\
    \ P; }\n    constexpr std::uint32_t value() const { return v_; }\n    constexpr\
    \ ModInt& operator+=(ModInt b) {\n        const auto s = std::uint64_t(v_) + b.v_;\n\
    \        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);\n        return *this;\n\
    \    }\n    constexpr ModInt& operator-=(ModInt b) {\n        v_ = v_ >= b.v_\
    \ ? v_ - b.v_ : P - (b.v_ - v_);\n        return *this;\n    }\n    constexpr\
    \ ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 10 \"daily/algorithm/RandomBoxProductGrowth.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint32_t random_box_product_growth(std::span<const\
    \ std::uint32_t> initial,\n                                               std::span<const\
    \ std::uint32_t> weights, std::uint64_t k) {\n    using M = ModInt<998244353>;\n\
    \    if (initial.empty() || initial.size() > 3000 || initial.size() != weights.size())\n\
    \        throw std::invalid_argument(\"boxes\");\n    M w = 0;\n    for (auto\
    \ x : weights)\n        w += M(x);\n    if (!w.value())\n        throw std::invalid_argument(\"\
    noninvertible total weight\");\n    M inv = w.inv();\n    auto lim = static_cast<unsigned>(std::min<std::uint64_t>(initial.size(),\
    \ k));\n    std::vector<M> d(lim + 1);\n    d[0] = 1;\n    for (unsigned i = 0;\
    \ i < initial.size(); ++i) {\n        auto p = M(weights[i]) * inv;\n        for\
    \ (unsigned j = std::min(lim, i + 1); j > 0; --j)\n            d[j] = d[j] * M(initial[i])\
    \ + d[j - 1] * p;\n        d[0] *= M(initial[i]);\n    }\n    M sum = d[0], fall\
    \ = 1;\n    for (unsigned j = 1; j <= lim; ++j) {\n        fall *= M(k - j + 1);\n\
    \        sum += fall * d[j];\n    }\n    return sum.value();\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RandomBoxProductGrowth.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RandomBoxProductGrowth.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\n#include \"../math/ModInt.hpp\"\n\nnamespace eez::daily {\n\
    inline std::uint32_t random_box_product_growth(std::span<const std::uint32_t>\
    \ initial,\n                                               std::span<const std::uint32_t>\
    \ weights, std::uint64_t k) {\n    using M = ModInt<998244353>;\n    if (initial.empty()\
    \ || initial.size() > 3000 || initial.size() != weights.size())\n        throw\
    \ std::invalid_argument(\"boxes\");\n    M w = 0;\n    for (auto x : weights)\n\
    \        w += M(x);\n    if (!w.value())\n        throw std::invalid_argument(\"\
    noninvertible total weight\");\n    M inv = w.inv();\n    auto lim = static_cast<unsigned>(std::min<std::uint64_t>(initial.size(),\
    \ k));\n    std::vector<M> d(lim + 1);\n    d[0] = 1;\n    for (unsigned i = 0;\
    \ i < initial.size(); ++i) {\n        auto p = M(weights[i]) * inv;\n        for\
    \ (unsigned j = std::min(lim, i + 1); j > 0; --j)\n            d[j] = d[j] * M(initial[i])\
    \ + d[j - 1] * p;\n        d[0] *= M(initial[i]);\n    }\n    M sum = d[0], fall\
    \ = 1;\n    for (unsigned j = 1; j <= lim; ++j) {\n        fall *= M(k - j + 1);\n\
    \        sum += fall * d[j];\n    }\n    return sum.value();\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: daily/algorithm/RandomBoxProductGrowth.hpp
  requiredBy:
  - tests/multiset_expansion_29_samples.cpp
  - tests/multiset_expansion_29.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RandomBoxProductGrowth.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u62BD\u9078\u3067\u7403\u3092\u4E00\u500B\u305A\u3064\
  \u8FFD\u52A0\u3057\u305F\u5F8C\u306E\u3001\u7BB1\u5185\u500B\u6570\u306E\u7A4D\u306E\
  \u671F\u5F85\u5024\u3092\u6C42\u3081\u308B"
---

各箱の初期個数と抽選重みがあり、各回独立に重み比例で一箱を選んで一個足す。 指定回数後の全箱の個数の積の期待値を法998244353で返す。

## API

`random_box_product_growth(initial,weights,k)`。同じ長さ1〜3000、初期数・重みは非負32ビット。重み総和は法の倍数不可、回数は非負64ビット。

~~~cpp
#include "daily/algorithm/RandomBoxProductGrowth.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,3},w{1,0};assert(random_box_product_growth(a,w,4)==18);
}
~~~

## 正当性と計算量

各箱の個数を初期値と抽選回数の和として積を展開する。選ばれた $j$ 箱ごとに別々の時刻を指定する方法が $(K)_j$ 個あるので、確率 $p_i$ に対し $\prod_i(A_i+p_i z)$ の $j$ 次係数に $(K)_j$ を掛けて合計する。

箱数 $N$、$J=\min(N,K)$ に対して時間 $O(N(J+1))$、空間 $O(J)$。
