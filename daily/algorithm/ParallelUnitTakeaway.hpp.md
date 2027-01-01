---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_16.cpp
    title: tests/multiset_expansion_16.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_16_samples.cpp
    title: tests/multiset_expansion_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelUnitTakeaway.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelUnitTakeaway.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParallelUnitTakeaway.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelUnitTakeaway.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::size_t>>\
    \ parallel_unit_takeaway(std::span<const std::uint64_t> piles){\n    std::vector<std::size_t>\
    \ ids;for(std::size_t i=0;i<piles.size();++i)if(piles[i]&1)ids.push_back(i);if(ids.empty())return\
    \ std::nullopt;return ids;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelUnitTakeaway.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelUnitTakeaway.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::size_t>>\
    \ parallel_unit_takeaway(std::span<const std::uint64_t> piles){\n    std::vector<std::size_t>\
    \ ids;for(std::size_t i=0;i<piles.size();++i)if(piles[i]&1)ids.push_back(i);if(ids.empty())return\
    \ std::nullopt;return ids;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParallelUnitTakeaway.hpp
  requiredBy:
  - tests/multiset_expansion_16_samples.cpp
  - tests/multiset_expansion_16.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParallelUnitTakeaway.hpp
layout: document
title: "\u9078\u3093\u3060\u8907\u6570\u306E\u5C71\u304B\u3089\u4E00\u500B\u305A\u3064\
  \u540C\u6642\u306B\u53D6\u308B\u30B2\u30FC\u30E0\u306E\u5FC5\u52DD\u624B\u3092\u8FD4\
  \u3059"
---

手番では任意の非空個の山を選び、各山から一個ずつ取る。最後の石を取った人の勝ち。 先手が必勝なら、必勝状態を保つため最初に選ぶ山番号を返す。

## API

`parallel_unit_takeaway(piles)` は非負64ビットの列。必敗時（全山空を含む）は `nullopt`。

~~~cpp
#include "daily/algorithm/ParallelUnitTakeaway.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{1,2,3}; auto z=parallel_unit_takeaway(a); assert((z && *z==std::vector<std::size_t>{0,2}));
}
~~~

## 正当性と計算量

全てが偶数なら、任意の合法手で少なくとも一つの奇数山が生まれる。逆に奇数山があれば、それら全てから一個ずつ取って全て偶数にできる。総数が必ず減り、全山空は偶数状態の終局なので帰納法からこの二分類は必要十分。

時間 $O(N)$、返した手に $O(N)$ 空間。
