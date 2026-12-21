---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_exact_math.cpp
    title: tests/daily_exact_math.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/QuadraticSymbol.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuadraticSymbol.hpp
  bundledCode: "#line 2 \"daily/math/QuadraticSymbol.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/QuadraticSymbol.hpp.html\n\
    \n#include <bit>\n#include <concepts>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\n\n// The denominator is positive\
    \ and odd. Negative numerators are allowed.\ntemplate<std::integral I>\nint jacobi_symbol(I\
    \ numerator, std::uint64_t n) {\n    using U = std::uint64_t;\n    if (!(n & 1))\
    \ throw std::invalid_argument(\"Jacobi denominator must be positive odd\");\n\
    \    U a = static_cast<U>(numerator) % n;\n    if constexpr (std::signed_integral<I>)\
    \ if (numerator < 0) {\n        const U r = (U{0} - static_cast<U>(numerator))\
    \ % n;\n        a = r ? n - r : 0;\n    }\n    int sign = 1;\n    while (a) {\n\
    \        const auto z = std::countr_zero(a);\n        a >>= z;\n        if ((z\
    \ & 1) && ((n & 7) == 3 || (n & 7) == 5)) sign = -sign;\n        if ((a & 3) ==\
    \ 3 && (n & 3) == 3) sign = -sign;\n        std::swap(a, n);\n        a %= n;\n\
    \    }\n    return n == 1 ? sign : 0;\n}\n\ninline int kronecker_symbol(std::int64_t\
    \ a, std::int64_t denominator) {\n    using U = std::uint64_t;\n    if (!denominator)\
    \ return a == 1 || a == -1;\n    U n = static_cast<U>(denominator);\n    int sign\
    \ = 1;\n    if (denominator < 0) {\n        n = U{0} - n;\n        if (a < 0)\
    \ sign = -sign;\n    }\n    const auto z = std::countr_zero(n);\n    n >>= z;\n\
    \    if (z) {\n        const U r = static_cast<U>(a) & 7;\n        if (!(r & 1))\
    \ return 0;\n        if ((z & 1) && (r == 3 || r == 5)) sign = -sign;\n    }\n\
    \    return sign * jacobi_symbol(a, n);\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuadraticSymbol.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/QuadraticSymbol.hpp.html\n\n\
    #include <bit>\n#include <concepts>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\n\n// The denominator is positive\
    \ and odd. Negative numerators are allowed.\ntemplate<std::integral I>\nint jacobi_symbol(I\
    \ numerator, std::uint64_t n) {\n    using U = std::uint64_t;\n    if (!(n & 1))\
    \ throw std::invalid_argument(\"Jacobi denominator must be positive odd\");\n\
    \    U a = static_cast<U>(numerator) % n;\n    if constexpr (std::signed_integral<I>)\
    \ if (numerator < 0) {\n        const U r = (U{0} - static_cast<U>(numerator))\
    \ % n;\n        a = r ? n - r : 0;\n    }\n    int sign = 1;\n    while (a) {\n\
    \        const auto z = std::countr_zero(a);\n        a >>= z;\n        if ((z\
    \ & 1) && ((n & 7) == 3 || (n & 7) == 5)) sign = -sign;\n        if ((a & 3) ==\
    \ 3 && (n & 3) == 3) sign = -sign;\n        std::swap(a, n);\n        a %= n;\n\
    \    }\n    return n == 1 ? sign : 0;\n}\n\ninline int kronecker_symbol(std::int64_t\
    \ a, std::int64_t denominator) {\n    using U = std::uint64_t;\n    if (!denominator)\
    \ return a == 1 || a == -1;\n    U n = static_cast<U>(denominator);\n    int sign\
    \ = 1;\n    if (denominator < 0) {\n        n = U{0} - n;\n        if (a < 0)\
    \ sign = -sign;\n    }\n    const auto z = std::countr_zero(n);\n    n >>= z;\n\
    \    if (z) {\n        const U r = static_cast<U>(a) & 7;\n        if (!(r & 1))\
    \ return 0;\n        if ((z & 1) && (r == 3 || r == 5)) sign = -sign;\n    }\n\
    \    return sign * jacobi_symbol(a, n);\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/QuadraticSymbol.hpp
  requiredBy:
  - tests/daily_exact_math.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/QuadraticSymbol.hpp
layout: document
title: "\u30E4\u30B3\u30D3\u8A18\u53F7\u30FB\u30AF\u30ED\u30CD\u30C3\u30AB\u30FC\u8A18\
  \u53F7"
---

整数 $a,n$ に対して、二次剰余に関する記号を $-1,0,1$ のいずれかで求める。
$n$ が奇素数ならヤコビ記号はルジャンドル記号に等しい。

## API

- `eez::daily::jacobi_symbol(a,n)`：分母の型は `std::uint64_t`。正の奇数を渡し、0または偶数は `std::invalid_argument`。負の分母を暗黙変換で渡さず、負数には `kronecker_symbol` を使う。分子は64ビットまでの標準整数型で、分母1なら常に1。
- `kronecker_symbol(a,n)`：ヤコビ記号を偶数・負数・零の分母にも拡張したもの。$a,n$ は符号付き64ビット全域。
  $n=0$ の場合は $|a|=1$ のときだけ1、それ以外は0。$n=-1$ の場合は $a<0$ なら $-1$、それ以外は1。
- 合成数の法では、ヤコビ記号が $1$ でも平方根の存在は保証されない。

## 計算量

分母の絶対値 $|n|\ge2$ に対して $O(\log|n|)$ 回の整数演算、追加領域は $O(1)$。
因数分解は不要。

~~~cpp
#include <cassert>
#include "daily/math/QuadraticSymbol.hpp"
int main() {
    assert(eez::daily::jacobi_symbol(2, 7) == 1);
    assert(eez::daily::jacobi_symbol(3, 7) == -1);
    assert(eez::daily::kronecker_symbol(3, 2) == -1);
}
~~~
