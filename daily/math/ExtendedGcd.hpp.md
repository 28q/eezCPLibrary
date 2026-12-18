---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/math/ChineseRemainder.hpp
    title: "\u4E2D\u56FD\u5270\u4F59\u5B9A\u7406\u30FB\u4E00\u6B21\u5408\u540C\u5F0F"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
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
  bundledCode: "#line 2 \"daily/math/ExtendedGcd.hpp\"\n\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t\
    \ a, std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once\n\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t\
    \ gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a, std::int64_t b)\
    \ {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/ExtendedGcd.hpp
  requiredBy:
  - daily/math/ChineseRemainder.hpp
  - daily/math/ModInt.hpp
  - tests/daily_number_algebra.cpp
  timestamp: '2026-12-19 00:29:54+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-pow-of-matrix-daily.test.cpp
  - verify/verify-yosupo-math/yosupo-system-of-linear-equations-daily.test.cpp
documentation_of: daily/math/ExtendedGcd.hpp
layout: document
title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\u9006\
  \u5143"
---

整数 $a,b$ に対して、最大公約数 $g$ と $ax+by=g$ を満たす整数 $x,y$ を求める。
法 $m$ における逆元の存在判定にも使える。

## API

- `extended_gcd(a,b)`：`{gcd,x,y}` を返す。$g\geq 0$。入力には符号付き64ビットの最小値を使えない。
  $(a,b)=(0,0)$ のときは $(g,x,y)=(0,1,0)$。
- `modular_inverse(a,m)`：逆元の $[0,m)$ の代表元。存在しなければ `std::nullopt`。
  $m$ は正で、$a$ は符号付き64ビット全域。$m=1$ の結果は $0$。

## 計算量

反復回数は入力の桁数に比例し、追加領域は $O(1)$。

~~~cpp
#include <cassert>
#include "daily/math/ExtendedGcd.hpp"
int main() {
    const auto [g, x, y] = eez::daily::extended_gcd(-12, 18);
    assert(g == 6 && -12*x + 18*y == g);
    assert(eez::daily::modular_inverse(3, 17) == 6);
}
~~~
