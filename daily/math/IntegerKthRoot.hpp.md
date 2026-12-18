---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: daily/math/SquarefreeCount.hpp
    title: "\u5E73\u65B9\u56E0\u5B50\u3092\u6301\u305F\u306A\u3044\u6574\u6570\u306E\
      \u500B\u6570"
  - icon: ':warning:'
    path: tests/daily_number_algebra.cpp
    title: tests/daily_number_algebra.cpp
  - icon: ':warning:'
    path: tests/daily_polynomial_and_count_indices.cpp
    title: tests/daily_polynomial_and_count_indices.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-daily-counting-squarefrees.test.cpp
    title: verify/verify-yosupo-math/yosupo-daily-counting-squarefrees.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-kth-root-integer-daily.test.cpp
    title: verify/verify-yosupo-math/yosupo-kth-root-integer-daily.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/IntegerKthRoot.hpp\"\n\n#include <bit>\n#include\
    \ <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\n\ninline constexpr\
    \ std::uint64_t integer_kth_root(std::uint64_t x, unsigned k) {\n    if (!k) throw\
    \ std::invalid_argument(\"zero root exponent\");\n    if (k == 1 || x <= 1) return\
    \ x;\n    const unsigned bits = std::bit_width(x);\n    if (k >= bits) return\
    \ 1;\n    auto fits = [x, k](std::uint64_t a) {\n        std::uint64_t p = 1;\n\
    \        for (unsigned j = 0; j < k; ++j) {\n            if (p > x / a) return\
    \ false;\n            p *= a;\n        }\n        return true;\n    };\n    std::uint64_t\
    \ lo = 1, hi = std::uint64_t(1) << ((bits - 1) / k + 1);\n    while (hi - lo >\
    \ 1) {\n        const auto m = lo + (hi - lo) / 2;\n        (fits(m) ? lo : hi)\
    \ = m;\n    }\n    return lo;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once\n\n#include <bit>\n#include <cstdint>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\ninline constexpr std::uint64_t integer_kth_root(std::uint64_t\
    \ x, unsigned k) {\n    if (!k) throw std::invalid_argument(\"zero root exponent\"\
    );\n    if (k == 1 || x <= 1) return x;\n    const unsigned bits = std::bit_width(x);\n\
    \    if (k >= bits) return 1;\n    auto fits = [x, k](std::uint64_t a) {\n   \
    \     std::uint64_t p = 1;\n        for (unsigned j = 0; j < k; ++j) {\n     \
    \       if (p > x / a) return false;\n            p *= a;\n        }\n       \
    \ return true;\n    };\n    std::uint64_t lo = 1, hi = std::uint64_t(1) << ((bits\
    \ - 1) / k + 1);\n    while (hi - lo > 1) {\n        const auto m = lo + (hi -\
    \ lo) / 2;\n        (fits(m) ? lo : hi) = m;\n    }\n    return lo;\n}\n\n}  //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/IntegerKthRoot.hpp
  requiredBy:
  - tests/daily_number_algebra.cpp
  - tests/daily_polynomial_and_count_indices.cpp
  - daily/math/SquarefreeCount.hpp
  timestamp: '2026-12-19 00:29:54+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-kth-root-integer-daily.test.cpp
  - verify/verify-yosupo-math/yosupo-daily-counting-squarefrees.test.cpp
documentation_of: daily/math/IntegerKthRoot.hpp
layout: document
title: "\u6574\u6570 k \u4E57\u6839"
---

非負整数 $x$ と正整数 $k$ に対して、$r^k\leq x$ を満たす最大の非負整数 $r$ を求める。

## API

- `integer_kth_root(x,k)`：符号なし64ビット整数 $x$ の $k$ 乗根の床を返す。
  $k=0$ は `std::invalid_argument`。浮動小数点演算は行わない。

## 計算量

判定時は、次の乗算が $x$ を超えるか先に除算で確認する。
探索幅のビット数は $O((\log x)/k)$。$x\geq 2$ で全体は $O(\log x)$ 時間、$O(1)$ 追加領域。

~~~cpp
#include "daily/math/IntegerKthRoot.hpp"
static_assert(eez::daily::integer_kth_root(63, 3) == 3);
static_assert(eez::daily::integer_kth_root(64, 3) == 4);
int main() {}
~~~
