---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_number_algebra.cpp
    title: tests/daily_number_algebra.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-pow-of-matrix-daily.test.cpp
    title: verify/verify-yosupo-math/yosupo-pow-of-matrix-daily.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-system-of-linear-equations-daily.test.cpp
    title: verify/verify-yosupo-math/yosupo-system-of-linear-equations-daily.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/ModInt.hpp\"\n\n#line 2 \"daily/math/ExtendedGcd.hpp\"\
    \n\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\ninline\
    \ Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I = std::int64_t;\n\
    \    constexpr I min = std::numeric_limits<I>::min();\n    if (a == min || b ==\
    \ min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\");\n    I r =\
    \ a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0, v = 1;\n   \
    \ while (s) {\n        const I q = r / s, rem = r % s;\n        const I nx = x\
    \ - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u = nx;\n\
    \        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ? -y : y};\n\
    }\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t a, std::int64_t\
    \ m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive modulus\");\n\
    \    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] = extended_gcd(a,\
    \ m);\n    if (g != 1) return std::nullopt;\n    return x < 0 ? x + m : x;\n}\n\
    \n}  // namespace eez::daily\n#line 4 \"daily/math/ModInt.hpp\"\n#include <concepts>\n\
    #line 6 \"daily/math/ModInt.hpp\"\n#include <istream>\n#include <ostream>\n#line\
    \ 9 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily {\n\ntemplate<std::uint32_t\
    \ P>\nclass ModInt {\n    static_assert(P >= 2);\n    std::uint32_t v_ = 0;\n\n\
    public:\n    constexpr ModInt() = default;\n    template<std::integral I>\n  \
    \  constexpr ModInt(I x) {\n        if constexpr (std::signed_integral<I>) {\n\
    \            auto r = static_cast<std::int64_t>(x) % static_cast<std::int64_t>(P);\n\
    \            v_ = static_cast<std::uint32_t>(r < 0 ? r + P : r);\n        } else\
    \ {\n            v_ = static_cast<std::uint64_t>(x) % P;\n        }\n    }\n \
    \   static constexpr std::uint32_t modulus() { return P; }\n    constexpr std::uint32_t\
    \ value() const { return v_; }\n    constexpr ModInt& operator+=(ModInt b) {\n\
    \        const auto s = std::uint64_t(v_) + b.v_;\n        v_ = static_cast<std::uint32_t>(s\
    \ < P ? s : s - P);\n        return *this;\n    }\n    constexpr ModInt& operator-=(ModInt\
    \ b) {\n        v_ = v_ >= b.v_ ? v_ - b.v_ : P - (b.v_ - v_);\n        return\
    \ *this;\n    }\n    constexpr ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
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
    \    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once\n\n#include \"ExtendedGcd.hpp\"\n#include <concepts>\n#include\
    \ <cstdint>\n#include <istream>\n#include <ostream>\n#include <stdexcept>\n\n\
    namespace eez::daily {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P\
    \ >= 2);\n    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n\
    \    template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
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
    \    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: daily/math/ModInt.hpp
  requiredBy:
  - tests/daily_number_algebra.cpp
  timestamp: '2026-12-19 00:29:54+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-pow-of-matrix-daily.test.cpp
  - verify/verify-yosupo-math/yosupo-system-of-linear-equations-daily.test.cpp
documentation_of: daily/math/ModInt.hpp
layout: document
title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
---

固定した法 $P$ に対して、加算・減算・乗算・累乗の結果を剰余で求める。
除算は割る値が法と互いに素な場合に使える。

## API

- `ModInt<P>`：整数から変換できる。法 $2\le P<2^{32}$ はコンパイル時定数で、合成数も可。
- `value()`・`modulus()`：$[0,P)$ の剰余・法を返す。入力ストリームは符号付き64ビット整数を読む。
- `+`・`-`・`*`・`/`、各複合代入、等値比較、単項マイナス、ストリーム入出力。
- `pow(k)`：符号なし64ビット指数で累乗。$k=0$ は $1$。
- `inv()`：逆元。逆元なしのとき、`/` と同様に `std::domain_error`。

## 計算量

加減乗算は $O(1)$、逆元・除算は $O(\log P)$、累乗は指数 $k\geq 2$ で $O(\log k)$。

~~~cpp
#include <cassert>
#include "daily/math/ModInt.hpp"
int main() {
    using M = eez::daily::ModInt<17>;
    assert(M(-3) + 8 == 5 && M(3).pow(4) == 13);
    assert(M(4) / 3 == 7);
}
~~~
