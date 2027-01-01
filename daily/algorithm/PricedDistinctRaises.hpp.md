---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_38.cpp
    title: tests/multiset_expansion_38.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_38_samples.cpp
    title: tests/multiset_expansion_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PricedDistinctRaises.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedDistinctRaises.hpp
  bundledCode: "#line 2 \"daily/algorithm/PricedDistinctRaises.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PricedDistinctRaises.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::vector<std::uint64_t>>\npriced_distinct_raises(std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> a) {\n    using U = std::uint64_t;\n    auto n = a.size();\n\
    \    if (n > 100000)\n        throw std::length_error(\"items\");\n    std::vector<std::size_t>\
    \ o(n);\n    std::iota(o.begin(), o.end(), 0);\n    std::sort(o.begin(), o.end(),\
    \ [&](auto i, auto j) { return a[i].first < a[j].first; });\n    std::priority_queue<std::pair<unsigned,\
    \ std::size_t>> q;\n    std::vector<U> z(n);\n    U time = 0, cost = 0;\n    for\
    \ (std::size_t j = 0; j < n || !q.empty(); ++time) {\n        if (q.empty())\n\
    \            time = std::max<U>(time, a[o[j]].first);\n        while (j < n &&\
    \ a[o[j]].first <= time) {\n            q.emplace(a[o[j]].second, o[j]);\n   \
    \         ++j;\n        }\n        auto [w, i] = q.top();\n        q.pop();\n\
    \        z[i] = time;\n        U g = (time - a[i].first) * w;\n        if (g >\
    \ std::numeric_limits<U>::max() - cost)\n            throw std::overflow_error(\"\
    cost\");\n        cost += g;\n    }\n    return {cost, std::move(z)};\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedDistinctRaises.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PricedDistinctRaises.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::vector<std::uint64_t>>\npriced_distinct_raises(std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> a) {\n    using U = std::uint64_t;\n    auto n = a.size();\n\
    \    if (n > 100000)\n        throw std::length_error(\"items\");\n    std::vector<std::size_t>\
    \ o(n);\n    std::iota(o.begin(), o.end(), 0);\n    std::sort(o.begin(), o.end(),\
    \ [&](auto i, auto j) { return a[i].first < a[j].first; });\n    std::priority_queue<std::pair<unsigned,\
    \ std::size_t>> q;\n    std::vector<U> z(n);\n    U time = 0, cost = 0;\n    for\
    \ (std::size_t j = 0; j < n || !q.empty(); ++time) {\n        if (q.empty())\n\
    \            time = std::max<U>(time, a[o[j]].first);\n        while (j < n &&\
    \ a[o[j]].first <= time) {\n            q.emplace(a[o[j]].second, o[j]);\n   \
    \         ++j;\n        }\n        auto [w, i] = q.top();\n        q.pop();\n\
    \        z[i] = time;\n        U g = (time - a[i].first) * w;\n        if (g >\
    \ std::numeric_limits<U>::max() - cost)\n            throw std::overflow_error(\"\
    cost\");\n        cost += g;\n    }\n    return {cost, std::move(z)};\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PricedDistinctRaises.hpp
  requiredBy:
  - tests/multiset_expansion_38.cpp
  - tests/multiset_expansion_38_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PricedDistinctRaises.hpp
layout: document
title: "\u8981\u7D20\u5225\u5358\u4FA1\u3067\u5897\u52A0\u3055\u305B\u3001\u5168\u5024\
  \u3092\u76F8\u7570\u306A\u308B\u6574\u6570\u306B\u3059\u308B\u6700\u5C0F\u8CBB\u7528\
  \u3092\u6C42\u3081\u308B"
---

各品は開始値と一単位の増加費を持つ。各値を減らさず、全品に相異なる整数値を割り当てる。 費用の最小値と各品の終値を返す。

## API

`priced_distinct_raises(items)`。開始値と単価は32ビット非負値、10万品以下。費用が64ビットを超えると例外。

~~~cpp
#include "daily/algorithm/PricedDistinctRaises.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {1,1},{1,8},{2,7} };auto z=priced_distinct_raises(a);assert(z.first==2&&z.second[0]==3);
}
~~~

## 正当性と計算量

各終値を昇順に埋める。確定可能な二品のうち高単価の品を後にすると、高単価の品と低単価の品を交換して損しない。従って開始済みの最大単価を先に確定する。候補が空の期間は次の開始値まで飛ばす。

時間 $O(N\log N)$、空間 $O(N)$。
