---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_37.cpp
    title: tests/multiset_expansion_37.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_37_samples.cpp
    title: tests/multiset_expansion_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctAxisItemTriples.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctAxisItemTriples.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistinctAxisItemTriples.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctAxisItemTriples.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ distinct_axis_item_triples(std::span<const std::pair<int, int>> a) {\n    using\
    \ U = std::uint64_t;\n    U n = a.size();\n    if (n > 1000000)\n        throw\
    \ std::length_error(\"items\");\n    std::map<int, U> x, y;\n    std::set<std::pair<int,\
    \ int>> seen;\n    for (auto i : a) {\n        if (!seen.insert(i).second)\n \
    \           throw std::invalid_argument(\"duplicate pair\");\n        ++x[i.first];\n\
    \        ++y[i.second];\n    }\n    U ans = n < 3 ? 0 : n * (n - 1) * (n - 2)\
    \ / 6;\n    for (auto [i, j] : a)\n        ans -= (x[i] - 1) * (y[j] - 1);\n \
    \   return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctAxisItemTriples.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctAxisItemTriples.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ distinct_axis_item_triples(std::span<const std::pair<int, int>> a) {\n    using\
    \ U = std::uint64_t;\n    U n = a.size();\n    if (n > 1000000)\n        throw\
    \ std::length_error(\"items\");\n    std::map<int, U> x, y;\n    std::set<std::pair<int,\
    \ int>> seen;\n    for (auto i : a) {\n        if (!seen.insert(i).second)\n \
    \           throw std::invalid_argument(\"duplicate pair\");\n        ++x[i.first];\n\
    \        ++y[i.second];\n    }\n    U ans = n < 3 ? 0 : n * (n - 1) * (n - 2)\
    \ / 6;\n    for (auto [i, j] : a)\n        ans -= (x[i] - 1) * (y[j] - 1);\n \
    \   return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctAxisItemTriples.hpp
  requiredBy:
  - tests/multiset_expansion_37.cpp
  - tests/multiset_expansion_37_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctAxisItemTriples.hpp
layout: document
title: "\u9078\u3093\u3060\u4E09\u54C1\u306E\u3046\u3061\u3001\u5C11\u306A\u304F\u3068\
  \u3082\u7247\u65B9\u306E\u5C5E\u6027\u304C\u5168\u54C1\u3067\u7570\u306A\u308B\u9078\
  \u3073\u65B9\u3092\u6570\u3048\u308B"
---

相異なる二属性の組 $(x_i,y_i)$ を持つ品から、相異なる添字を三つ選ぶ。 三つの第一属性が相異なるか、三つの第二属性が相異なる選び方を重複なしで数える。

## API

`distinct_axis_item_triples(items)`。入力の二属性組に重複がある場合は例外。$N\le10^6$。

~~~cpp
#include "daily/algorithm/DistinctAxisItemTriples.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>>a{ {1,1},{1,2},{2,1},{3,3} };assert(distinct_axis_item_triples(a)==3);
}
~~~

## 正当性と計算量

不適な三品では、第一属性の重複対と第二属性の重複対が異なり、一品だけを共有する。中心が $i$ のものは $(f_x-1)(f_y-1)$ 個。全三品からこの和を引く。

時間 $O(N\log N)$、空間 $O(N)$。
