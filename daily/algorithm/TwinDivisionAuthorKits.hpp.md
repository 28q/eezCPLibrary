---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_35.cpp
    title: tests/multiset_expansion_35.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_35_samples.cpp
    title: tests/multiset_expansion_35_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwinDivisionAuthorKits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwinDivisionAuthorKits.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwinDivisionAuthorKits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwinDivisionAuthorKits.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\ninline std::uint64_t twin_division_author_kits(std::span<const\
    \ std::array<std::uint32_t, 3>> a) {\n    using U = std::uint64_t;\n    if (a.size()\
    \ > 1000000)\n        throw std::length_error(\"authors\");\n    U x = 0, y =\
    \ 0, s = 0;\n    for (auto [h, m, e] : a) {\n        x += std::min(h, m);\n  \
    \      y += std::min(e, m);\n        s += std::min<U>(m, U(h) + e);\n    }\n \
    \   return std::min({x, y, s / 2});\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwinDivisionAuthorKits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwinDivisionAuthorKits.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\ninline std::uint64_t twin_division_author_kits(std::span<const\
    \ std::array<std::uint32_t, 3>> a) {\n    using U = std::uint64_t;\n    if (a.size()\
    \ > 1000000)\n        throw std::length_error(\"authors\");\n    U x = 0, y =\
    \ 0, s = 0;\n    for (auto [h, m, e] : a) {\n        x += std::min(h, m);\n  \
    \      y += std::min(e, m);\n        s += std::min<U>(m, U(h) + e);\n    }\n \
    \   return std::min({x, y, s / 2});\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwinDivisionAuthorKits.hpp
  requiredBy:
  - tests/multiset_expansion_35.cpp
  - tests/multiset_expansion_35_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwinDivisionAuthorKits.hpp
layout: document
title: "\u4F5C\u8005\u3054\u3068\u306E\u4E09\u96E3\u5EA6\u5728\u5EAB\u304B\u3089\u3001\
  \u4E8C\u90E8\u9580\u30BB\u30C3\u30C8\u3092\u6700\u5927\u3067\u4F55\u7D44\u4F5C\u308C\
  \u308B\u304B\u6C42\u3081\u308B"
---

上位部門用に同一作者の難・中を一個ずつ、下位部門用に同一作者の中・易を一個ずつ消費する。二部門間の作者は異なってよい。 両部門が一つずつそろう開催回数の最大値を返す。

## API

`twin_division_author_kits(stock)`。各組は(難,中,易)の32ビット非負数、作者数100万以下。

~~~cpp
#include "daily/algorithm/TwinDivisionAuthorKits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::uint32_t,3>> a{ {3,2,0},{0,2,2} };assert(twin_division_author_kits(a)==2);
}
~~~

## 正当性と計算量

作者ごとに中級数だけの容量を持ち、二部門へ難数・易数だけ流せる二口のフローとなる。両需要を各 $k$ 満たすのに必要なカットは、上位単独・下位単独・両部門の三条件。各作者での容量は順に $\min(H,M),\min(E,M),\min(H+E,M)$。整数フローなので十分でもある。

時間 $O(N)$、空間 $O(1)$。
