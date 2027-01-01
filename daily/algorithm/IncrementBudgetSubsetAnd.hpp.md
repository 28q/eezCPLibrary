---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_20.cpp
    title: tests/multiset_expansion_20.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_20_samples.cpp
    title: tests/multiset_expansion_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementBudgetSubsetAnd.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementBudgetSubsetAnd.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncrementBudgetSubsetAnd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementBudgetSubsetAnd.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct IncrementSubsetAndPlan {\n    std::uint64_t value;\n\
    \    std::vector<std::pair<std::size_t, std::uint64_t>> chosen;\n};\ninline IncrementSubsetAndPlan\
    \ increment_budget_subset_and(std::span<const std::uint32_t> a, std::size_t k,\n\
    \                                                          std::uint32_t budget)\
    \ {\n    using U = std::uint64_t;\n    if (!k || k > a.size() || a.size() > 1000000)\n\
    \        throw std::invalid_argument(\"subset size\");\n    auto extra = [](U\
    \ x, U mask) -> U {\n        U missing = mask & ~x;\n        if (!missing)\n \
    \           return 0;\n        U bit = std::bit_floor(missing), lower = 2 * bit\
    \ - 1;\n        return ((x & ~lower) | (mask & lower)) - x;\n    };\n    std::vector<std::pair<U,\
    \ std::size_t>> cost(a.size());\n    auto prepare = [&](U m) {\n        for (std::size_t\
    \ i = 0; i < a.size(); ++i)\n            cost[i] = {extra(a[i], m), i};\n    \
    \    std::sort(cost.begin(), cost.end());\n        U s = 0;\n        for (std::size_t\
    \ i = 0; i < k; ++i)\n            s += cost[i].first;\n        return s;\n   \
    \ };\n    U mask = 0;\n    for (unsigned b = 33; b-- > 0;) {\n        auto cand\
    \ = mask | (U(1) << b);\n        if (prepare(cand) <= budget)\n            mask\
    \ = cand;\n    }\n    prepare(mask);\n    IncrementSubsetAndPlan z{mask, {}};\n\
    \    for (std::size_t i = 0; i < k; ++i)\n        z.chosen.emplace_back(cost[i].second,\
    \ cost[i].first);\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementBudgetSubsetAnd.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementBudgetSubsetAnd.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct IncrementSubsetAndPlan {\n    std::uint64_t value;\n\
    \    std::vector<std::pair<std::size_t, std::uint64_t>> chosen;\n};\ninline IncrementSubsetAndPlan\
    \ increment_budget_subset_and(std::span<const std::uint32_t> a, std::size_t k,\n\
    \                                                          std::uint32_t budget)\
    \ {\n    using U = std::uint64_t;\n    if (!k || k > a.size() || a.size() > 1000000)\n\
    \        throw std::invalid_argument(\"subset size\");\n    auto extra = [](U\
    \ x, U mask) -> U {\n        U missing = mask & ~x;\n        if (!missing)\n \
    \           return 0;\n        U bit = std::bit_floor(missing), lower = 2 * bit\
    \ - 1;\n        return ((x & ~lower) | (mask & lower)) - x;\n    };\n    std::vector<std::pair<U,\
    \ std::size_t>> cost(a.size());\n    auto prepare = [&](U m) {\n        for (std::size_t\
    \ i = 0; i < a.size(); ++i)\n            cost[i] = {extra(a[i], m), i};\n    \
    \    std::sort(cost.begin(), cost.end());\n        U s = 0;\n        for (std::size_t\
    \ i = 0; i < k; ++i)\n            s += cost[i].first;\n        return s;\n   \
    \ };\n    U mask = 0;\n    for (unsigned b = 33; b-- > 0;) {\n        auto cand\
    \ = mask | (U(1) << b);\n        if (prepare(cand) <= budget)\n            mask\
    \ = cand;\n    }\n    prepare(mask);\n    IncrementSubsetAndPlan z{mask, {}};\n\
    \    for (std::size_t i = 0; i < k; ++i)\n        z.chosen.emplace_back(cost[i].second,\
    \ cost[i].first);\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncrementBudgetSubsetAnd.hpp
  requiredBy:
  - tests/multiset_expansion_20_samples.cpp
  - tests/multiset_expansion_20.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncrementBudgetSubsetAnd.hpp
layout: document
title: "\u5358\u4F4D\u5897\u52A0\u306E\u7DCF\u4E88\u7B97\u3067K\u500B\u306E\u30D3\u30C3\
  \u30C8AND\u3092\u6700\u5927\u5316\u3059\u308B"
---

非負整数列の好きな要素を合計 $M$ 回まで1ずつ増加できる。その後に $K$ 個の異なる添字を選び、選んだ値のビットANDを求める。 達成できる最大ANDと選択添字・各要素の増加量を返す。

## API

`increment_budget_subset_and(values,k,budget)`。要素と予算は32ビット非負、件数100万以下、$1\le K\le N$。最終値は33ビットになる場合がある。

~~~cpp
#include "daily/algorithm/IncrementBudgetSubsetAnd.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3,4,6}; auto z=increment_budget_subset_and(a,2,3); assert(z.value==6);
}
~~~

## 正当性と計算量

希望ビット集合 $m$ がすべて立つまでの最小増加量を各要素で計算する。足りない最上位ビットを立てるとき、それより下は希望ビットだけを残し、高い部分を変えないのが最小。安い順に $K$ 個の増加量の和が予算以内なら実現可能。可能性はビットを消すと保たれるので高い桁から貪欲に立てられる。

ビット幅 $W$（ここでは33）として時間 $O(WN\log N)$、空間 $O(N)$。
