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
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/BareissDeterminant.hpp\"\n\n#include\
    \ <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Exact integer determinant; intermediate multiply/subtract\
    \ must fit T.\ntemplate<class T>\nT bareiss_determinant(std::vector<std::vector<T>>\
    \ a) {\n    const auto n = a.size();\n    for (const auto& row : a)\n        if\
    \ (row.size() != n) throw std::invalid_argument(\"determinant needs square matrix\"\
    );\n    if (!n) return T{1};\n    bool negate = false;\n    T previous{1};\n \
    \   for (std::size_t k = 0; k + 1 < n; ++k) {\n        auto p = k;\n        while\
    \ (p < n && a[p][k] == T{}) ++p;\n        if (p == n) return T{};\n        if\
    \ (p != k) {\n            std::swap(a[p], a[k]);\n            negate = !negate;\n\
    \        }\n        const T pivot = a[k][k];\n        for (std::size_t i = k +\
    \ 1; i < n; ++i) {\n            for (std::size_t j = k + 1; j < n; ++j)\n    \
    \            a[i][j] = (a[i][j] * pivot - a[i][k] * a[k][j]) / previous;\n   \
    \         a[i][k] = T{};\n        }\n        previous = pivot;\n    }\n    return\
    \ negate ? T{} - a.back().back() : a.back().back();\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once\n\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Exact integer determinant; intermediate\
    \ multiply/subtract must fit T.\ntemplate<class T>\nT bareiss_determinant(std::vector<std::vector<T>>\
    \ a) {\n    const auto n = a.size();\n    for (const auto& row : a)\n        if\
    \ (row.size() != n) throw std::invalid_argument(\"determinant needs square matrix\"\
    );\n    if (!n) return T{1};\n    bool negate = false;\n    T previous{1};\n \
    \   for (std::size_t k = 0; k + 1 < n; ++k) {\n        auto p = k;\n        while\
    \ (p < n && a[p][k] == T{}) ++p;\n        if (p == n) return T{};\n        if\
    \ (p != k) {\n            std::swap(a[p], a[k]);\n            negate = !negate;\n\
    \        }\n        const T pivot = a[k][k];\n        for (std::size_t i = k +\
    \ 1; i < n; ++i) {\n            for (std::size_t j = k + 1; j < n; ++j)\n    \
    \            a[i][j] = (a[i][j] * pivot - a[i][k] * a[k][j]) / previous;\n   \
    \         a[i][k] = T{};\n        }\n        previous = pivot;\n    }\n    return\
    \ negate ? T{} - a.back().back() : a.back().back();\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/BareissDeterminant.hpp
  requiredBy:
  - tests/daily_exact_math.cpp
  timestamp: '2026-12-19 00:41:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/BareissDeterminant.hpp
layout: document
title: "\u5206\u6570\u3092\u4F7F\u308F\u306A\u3044\u6574\u6570\u884C\u5217\u5F0F"
---

整数の正方行列 $A$ に対して、分数を作らずに行列式 $\det A$ を求める。
行基本変形の除算は、毎回割り切れる。

## API

- `bareiss_determinant(a)`：整数正方行列を行ベクトルの列として渡す。
  空行列では $1$、特異行列では $0$。正方形でなければ `std::invalid_argument`。
- 型には整数の正確な加減乗除を備えたものを使う。
  固定幅型では、除算前の積と差を含む中間値も範囲内に収まること。オーバーフローの検出はしない。
  大きな入力には多倍長整数型を渡す。

## 計算量

$N$ 次行列に対して $O(N^3)$ 回の整数演算、$O(N^2)$ 領域。
演算コストには、中間値のビット長による増加を含めない。

~~~cpp
#include <cassert>
#include "daily/linear-algebra/BareissDeterminant.hpp"
int main() {
    std::vector<std::vector<long long>> a{ {0,2}, {3,5} };
    assert(eez::daily::bareiss_determinant(a) == -6);
}
~~~
