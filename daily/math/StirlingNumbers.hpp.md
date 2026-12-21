---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_ring_and_combinatorics.cpp
    title: tests/daily_ring_and_combinatorics.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/StirlingNumbers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/StirlingNumbers.hpp
  bundledCode: "#line 2 \"daily/math/StirlingNumbers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/StirlingNumbers.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nenum class StirlingKind { unsigned_first,\
    \ signed_first, second };\n\n// Computes entries 0..min(n,max_k) of a single Stirling\
    \ row.\ntemplate<class T>\nstd::vector<T> stirling_row(std::size_t n, std::size_t\
    \ max_k, StirlingKind kind,\n                            const T& zero, const\
    \ T& one) {\n    if (n == std::numeric_limits<std::size_t>::max())\n        throw\
    \ std::length_error(\"Stirling row size overflows\");\n    const auto kmax = std::min(n,\
    \ max_k);\n    std::vector<T> row(kmax+1, zero);\n    row[0] = one;\n    T previous=zero,\
    \ top=zero;\n    for (std::size_t i=1; i<=n; ++i) {\n        if (i<=kmax) top=top+one;\n\
    \        T j_ring=top;\n        for (auto j=std::min(i,kmax); j>0; --j) {\n  \
    \          if (kind == StirlingKind::second) row[j] = row[j-1]+j_ring*row[j];\n\
    \            else if (kind == StirlingKind::signed_first) row[j] = row[j-1]-previous*row[j];\n\
    \            else row[j] = row[j-1]+previous*row[j];\n            j_ring=j_ring-one;\n\
    \        }\n        row[0]=zero;\n        previous=previous+one;\n    }\n    return\
    \ row;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/StirlingNumbers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/StirlingNumbers.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nenum class StirlingKind { unsigned_first,\
    \ signed_first, second };\n\n// Computes entries 0..min(n,max_k) of a single Stirling\
    \ row.\ntemplate<class T>\nstd::vector<T> stirling_row(std::size_t n, std::size_t\
    \ max_k, StirlingKind kind,\n                            const T& zero, const\
    \ T& one) {\n    if (n == std::numeric_limits<std::size_t>::max())\n        throw\
    \ std::length_error(\"Stirling row size overflows\");\n    const auto kmax = std::min(n,\
    \ max_k);\n    std::vector<T> row(kmax+1, zero);\n    row[0] = one;\n    T previous=zero,\
    \ top=zero;\n    for (std::size_t i=1; i<=n; ++i) {\n        if (i<=kmax) top=top+one;\n\
    \        T j_ring=top;\n        for (auto j=std::min(i,kmax); j>0; --j) {\n  \
    \          if (kind == StirlingKind::second) row[j] = row[j-1]+j_ring*row[j];\n\
    \            else if (kind == StirlingKind::signed_first) row[j] = row[j-1]-previous*row[j];\n\
    \            else row[j] = row[j-1]+previous*row[j];\n            j_ring=j_ring-one;\n\
    \        }\n        row[0]=zero;\n        previous=previous+one;\n    }\n    return\
    \ row;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/StirlingNumbers.hpp
  requiredBy:
  - tests/daily_ring_and_combinatorics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/StirlingNumbers.hpp
layout: document
title: "\u30B9\u30BF\u30FC\u30EA\u30F3\u30B0\u6570\u306E1\u884C"
---

非負整数 $n$ に対して、$n$ 要素の順列の巡回数別個数、または集合分割のブロック数別個数を求める。

## API

- `stirling_row(n,kmax,kind,zero,one)`：添字 $0$ から $\min(n,k_{\max})$ までを返す。
- `StirlingKind::unsigned_first` は巡回数別の個数。`signed_first` はそれに $(-1)^{n-k}$ を掛ける。
- `StirlingKind::second` は空でない無順序ブロックへの分割数。
- $n=0$ では `[one]`、$n>0$ なら添字0は `zero`。
`zero` と `one` を係数型の0と1として渡す。符号なし第1種と第2種でも、ループカウンタを係数型で更新するため減算演算が必要。除算・逆元は不要。

## 計算量

$K=\min(n,k_{\max})$ として 非空入力は $O(n(1+K))$ 環演算、$O(1+K)$ 領域。第1種・第2種の漸化式を大きい添字から更新する。$K=0$ でも $n$ 回の更新がある。$n=0$ は定数時間。

~~~cpp
#include "daily/math/StirlingNumbers.hpp"
#include <cassert>
int main() {
    using eez::daily::StirlingKind;
    const auto s=eez::daily::stirling_row(4,3,StirlingKind::second,0,1);
    assert(s[2] == 7 && s[3] == 6);
}
~~~
