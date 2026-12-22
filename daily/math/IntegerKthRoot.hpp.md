---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/linear-algebra/PatersonStockmeyer.hpp
    title: "Paterson\u2013Stockmeyer \u6CD5\u306B\u3088\u308B\u591A\u9805\u5F0F\u8A55\
      \u4FA1"
  - icon: ':warning:'
    path: daily/math/FieldExtension.hpp
    title: "\u4F53\u62E1\u5927\u306E\u7D71\u4E00 API\u30FB\u5E73\u65B9\u6839\u30FB\
      k \u4E57\u6839\u30FB\u4EE3\u6570\u62E1\u5927\u3068\u6709\u9650\u4F53"
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeFactorialIndex.hpp
    title: "\u5927\u304D\u306A\u968E\u4E57\u306E\u7D20\u6570\u6CD5\u8A08\u7B97"
  - icon: ':warning:'
    path: daily/math/QuadraticExtensionRoots.hpp
    title: "\u6709\u7406\u6570\u306E k \u4E57\u6839\u3068\u4E8C\u6B21\u62E1\u5927\u306E\
      \u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: daily/math/SegmentedMultiplicativeValues.hpp
    title: "\u6574\u6570\u533A\u9593\u306E\u7D20\u56E0\u6570\u5206\u89E3\u3068\u4E57\
      \u6CD5\u7684\u95A2\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/math/SquarefreeCount.hpp
    title: "\u5E73\u65B9\u56E0\u5B50\u3092\u6301\u305F\u306A\u3044\u6574\u6570\u306E\
      \u500B\u6570"
  - icon: ':warning:'
    path: tests/daily_factorial_coprime_and_chain.cpp
    title: tests/daily_factorial_coprime_and_chain.cpp
  - icon: ':warning:'
    path: tests/daily_interval_counts_and_lattice.cpp
    title: tests/daily_interval_counts_and_lattice.cpp
  - icon: ':warning:'
    path: tests/daily_number_algebra.cpp
    title: tests/daily_number_algebra.cpp
  - icon: ':warning:'
    path: tests/daily_paterson_stockmeyer.cpp
    title: tests/daily_paterson_stockmeyer.cpp
  - icon: ':warning:'
    path: tests/daily_polynomial_and_count_indices.cpp
    title: tests/daily_polynomial_and_count_indices.cpp
  - icon: ':warning:'
    path: tests/unified_field_extension.cpp
    title: tests/unified_field_extension.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-daily-counting-squarefrees.test.cpp
    title: verify/verify-yosupo-math/yosupo-daily-counting-squarefrees.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-daily-prime-factorial-index.test.cpp
    title: verify/verify-yosupo-math/yosupo-daily-prime-factorial-index.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-kth-root-integer-daily.test.cpp
    title: verify/verify-yosupo-math/yosupo-kth-root-integer-daily.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntegerKthRoot.hpp
  bundledCode: "#line 2 \"daily/math/IntegerKthRoot.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html\n\
    \n#include <bit>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\ninline constexpr std::uint64_t integer_kth_root(std::uint64_t x, unsigned\
    \ k) {\n    if (!k) throw std::invalid_argument(\"zero root exponent\");\n   \
    \ if (k == 1 || x <= 1) return x;\n    const unsigned bits = std::bit_width(x);\n\
    \    if (k >= bits) return 1;\n    auto fits = [x, k](std::uint64_t a) {\n   \
    \     std::uint64_t p = 1;\n        for (unsigned j = 0; j < k; ++j) {\n     \
    \       if (p > x / a) return false;\n            p *= a;\n        }\n       \
    \ return true;\n    };\n    std::uint64_t lo = 1, hi = std::uint64_t(1) << ((bits\
    \ - 1) / k + 1);\n    while (hi - lo > 1) {\n        const auto m = lo + (hi -\
    \ lo) / 2;\n        (fits(m) ? lo : hi) = m;\n    }\n    return lo;\n}\n\n}  //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/IntegerKthRoot.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html\n\n#include\
    \ <bit>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\n\n\
    inline constexpr std::uint64_t integer_kth_root(std::uint64_t x, unsigned k) {\n\
    \    if (!k) throw std::invalid_argument(\"zero root exponent\");\n    if (k ==\
    \ 1 || x <= 1) return x;\n    const unsigned bits = std::bit_width(x);\n    if\
    \ (k >= bits) return 1;\n    auto fits = [x, k](std::uint64_t a) {\n        std::uint64_t\
    \ p = 1;\n        for (unsigned j = 0; j < k; ++j) {\n            if (p > x /\
    \ a) return false;\n            p *= a;\n        }\n        return true;\n   \
    \ };\n    std::uint64_t lo = 1, hi = std::uint64_t(1) << ((bits - 1) / k + 1);\n\
    \    while (hi - lo > 1) {\n        const auto m = lo + (hi - lo) / 2;\n     \
    \   (fits(m) ? lo : hi) = m;\n    }\n    return lo;\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/IntegerKthRoot.hpp
  requiredBy:
  - daily/math/SquarefreeCount.hpp
  - daily/math/SegmentedMultiplicativeValues.hpp
  - daily/math/QuadraticExtensionRoots.hpp
  - daily/math/FieldExtension.hpp
  - daily/math/PrimeFactorialIndex.hpp
  - daily/linear-algebra/PatersonStockmeyer.hpp
  - tests/daily_paterson_stockmeyer.cpp
  - tests/daily_factorial_coprime_and_chain.cpp
  - tests/daily_polynomial_and_count_indices.cpp
  - tests/daily_interval_counts_and_lattice.cpp
  - tests/unified_field_extension.cpp
  - tests/daily_number_algebra.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-daily-counting-squarefrees.test.cpp
  - verify/verify-yosupo-math/yosupo-daily-prime-factorial-index.test.cpp
  - verify/verify-yosupo-math/yosupo-kth-root-integer-daily.test.cpp
documentation_of: daily/math/IntegerKthRoot.hpp
layout: document
title: "\u6574\u6570 k \u4E57\u6839"
---

非負整数 $x$ と正整数 $k$ に対して、$r^k\leq x$ を満たす最大の非負整数 $r$ を求める。

## API

- `eez::daily::integer_kth_root(x,k)`：`uint64_t` の入力値 $x$ と `unsigned` の指数 $k$ を受け取り、最大の $r$ を `uint64_t` で返す。負の整数を符号なし型へ暗黙に変換して渡さない。
  $k=0$ は `std::invalid_argument`。$k=1$ や $x=0,1$ なら $x$ を返す。有効な入力では定数式としても評価でき、浮動小数点演算は行わない。

## 計算量

判定時は、次の乗算が $x$ を超えるか先に除算で確認する。
ビット長を $B$ とする。$x\ge2$ で $k\ge B$ なら定数時間で1を返す。
それ以外では二分探索は $O(B/k)$ 回、1回の判定は $O(k)$。全体で $O(\log x)$ 時間、追加領域 $O(1)$。

~~~cpp
#include "daily/math/IntegerKthRoot.hpp"
static_assert(eez::daily::integer_kth_root(63, 3) == 3);
static_assert(eez::daily::integer_kth_root(64, 3) == 4);
int main() {}
~~~
