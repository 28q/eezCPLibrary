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
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/BareissDeterminant.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/BareissDeterminant.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/BareissDeterminant.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/BareissDeterminant.hpp.html\n\
    \n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Exact integer determinant; intermediate multiply/subtract\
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/BareissDeterminant.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/BareissDeterminant.hpp.html\n\
    \n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Exact integer determinant; intermediate multiply/subtract\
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
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/BareissDeterminant.hpp
  requiredBy:
  - tests/daily_exact_math.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/BareissDeterminant.hpp
layout: document
title: "\u5206\u6570\u3092\u4F7F\u308F\u306A\u3044\u6574\u6570\u884C\u5217\u5F0F"
---

整数の正方行列に対して、分数を作らず行列式を求める。 Bareiss 法で行を入れ替えながら消去を行い、各除算は数学的に割り切れる。

## API

- `eez::daily::bareiss_determinant(a)`：整数正方行列を `std::vector<std::vector<T>>` で渡し、`T` の行列式を返す。入力は値渡し。
  空行列では $1$、特異行列では $0$。正方形でなければ `std::invalid_argument`。
- 型には整数の正確な加減乗除を備えたものを使う。
  負の値も扱える型が必要。固定幅型では最終値だけでなく、除算前の積・差や最後の符号反転を含む中間値も範囲内に収まること。オーバーフローの検査はしない。
  大きな入力には多倍長整数型を渡す。

## 計算量

$N>0$ 次行列に対して $O(N^3)$ 回の整数演算、入力の書き換え用コピーを含む $O(N^2)$ 領域。空行列は定数時間・空間。
演算コストには、中間値のビット長による増加を含めない。

~~~cpp
#include <cassert>
#include "daily/linear-algebra/BareissDeterminant.hpp"
int main() {
    std::vector<std::vector<long long>> a{ {0,2}, {3,5} };
    assert(eez::daily::bareiss_determinant(a) == -6);
}
~~~
