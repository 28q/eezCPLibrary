---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_numeric_and_rencontres.cpp
    title: tests/daily_numeric_and_rencontres.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-montmort-number.test.cpp
    title: verify/verify-yosupo-math/yosupo-montmort-number.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/RencontresNumbers.hpp\"\n#include <cstddef>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// T only needs addition, multiplication and a constructor from size_t.\n\
    template<class T>\nstd::vector<T> derangement_numbers(std::size_t n) {\n    if\
    \ (n == std::numeric_limits<std::size_t>::max())\n        throw std::length_error(\"\
    derangement table too large\");\n    std::vector<T> d(n + 1, T{0});\n    d[0]\
    \ = T{1};\n    for (std::size_t i = 2; i <= n; ++i)\n        d[i] = static_cast<T>(i\
    \ - 1) * (d[i - 1] + d[i - 2]);\n    return d;\n}\n\n// Pascal update in one row;\
    \ works without factorial division over arbitrary rings.\ntemplate<class T>\n\
    std::vector<T> rencontres_numbers(std::size_t n) {\n    const auto d = derangement_numbers<T>(n);\n\
    \    std::vector<T> ans(n + 1, T{0});\n    ans[0] = T{1};\n    for (std::size_t\
    \ i = 1; i <= n; ++i)\n        for (auto j = i; j != 0; --j) ans[j] = ans[j] +\
    \ ans[j - 1];\n    for (std::size_t k = 0; k <= n; ++k) ans[k] = ans[k] * d[n\
    \ - k];\n    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n// T only needs addition, multiplication\
    \ and a constructor from size_t.\ntemplate<class T>\nstd::vector<T> derangement_numbers(std::size_t\
    \ n) {\n    if (n == std::numeric_limits<std::size_t>::max())\n        throw std::length_error(\"\
    derangement table too large\");\n    std::vector<T> d(n + 1, T{0});\n    d[0]\
    \ = T{1};\n    for (std::size_t i = 2; i <= n; ++i)\n        d[i] = static_cast<T>(i\
    \ - 1) * (d[i - 1] + d[i - 2]);\n    return d;\n}\n\n// Pascal update in one row;\
    \ works without factorial division over arbitrary rings.\ntemplate<class T>\n\
    std::vector<T> rencontres_numbers(std::size_t n) {\n    const auto d = derangement_numbers<T>(n);\n\
    \    std::vector<T> ans(n + 1, T{0});\n    ans[0] = T{1};\n    for (std::size_t\
    \ i = 1; i <= n; ++i)\n        for (auto j = i; j != 0; --j) ans[j] = ans[j] +\
    \ ans[j - 1];\n    for (std::size_t k = 0; k <= n; ++k) ans[k] = ans[k] * d[n\
    \ - k];\n    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/RencontresNumbers.hpp
  requiredBy:
  - tests/daily_numeric_and_rencontres.cpp
  timestamp: '2026-12-19 02:28:29+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-montmort-number.test.cpp
documentation_of: daily/math/RencontresNumbers.hpp
layout: document
title: "\u5B8C\u5168\u9806\u5217\u3068\u4E0D\u52D5\u70B9\u306E\u500B\u6570"
---

## 問題

整数 \(n\) が与えられる。固定点を持たない順列の個数、または固定点がちょうど \(k\) 個の順列の個数を求める。

## API

`derangement_numbers<T>(n), rencontres_numbers<T>(n)`

`derangement_numbers<T>(n)` は大きさ 0 から n の完全順列表。
`rencontres_numbers<T>(n)` は大きさ n を固定し、固定点数 0 から n の個数表。
完全順列は \(D_0=1, D_1=0, D_i=(i-1)(D_{i-1}+D_{i-2})\)。
固定点数別の表は \(\binom{n}{k}D_{n-k}\)。除算が不要なので合成数法でも使える。
型 T の加算・乗算・サイズからの変換が必要。固定幅整数でのオーバーフローは呼出側で避ける。

## 計算量

完全順列表は時間 \(O(n+1)\)、固定点個数別の表は \(O((n+1)^2)\)。メモリはいずれも \(O(n+1)\)。

## 使用例

~~~cpp
#include "daily/math/RencontresNumbers.hpp"
#include <cassert>
#include <cmath>
int main() {
    const auto d = eez::daily::derangement_numbers<long long>(4);
    const auto f = eez::daily::rencontres_numbers<long long>(4);
    assert(d[4] == 9 && f[2] == 6 && f[4] == 1);
}
~~~
