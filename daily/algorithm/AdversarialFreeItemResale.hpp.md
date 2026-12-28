---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_31.cpp
    title: tests/multiset_expansion_31.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_31_samples.cpp
    title: tests/multiset_expansion_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialFreeItemResale.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialFreeItemResale.hpp
  bundledCode: "#line 2 \"daily/algorithm/AdversarialFreeItemResale.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialFreeItemResale.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct AdversarialResalePlan {\n\
    \    std::int64_t profit;\n    std::vector<std::size_t> bought, free;\n};\ninline\
    \ AdversarialResalePlan\nadversarial_free_item_resale(std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> items, std::size_t k) {\n    using S = std::int64_t;\n    if\
    \ (items.size() > 1000000)\n        throw std::length_error(\"items\");\n    if\
    \ (k >= items.size())\n        return {0, {}, {}};\n    std::vector<std::size_t>\
    \ p(items.size());\n    std::iota(p.begin(), p.end(), std::size_t{});\n    std::sort(p.begin(),\
    \ p.end(), [&](auto i, auto j) { return items[i].second > items[j].second; });\n\
    \    S future = 0, cost = 0, best = 0;\n    auto gain = [&](auto i) { return std::max<S>(0,\
    \ S(items[i].second) - items[i].first); };\n    for (auto i : p)\n        future\
    \ += gain(i);\n    std::priority_queue<std::uint32_t> heap;\n    std::size_t split\
    \ = 0;\n    for (std::size_t j = 0; j <= p.size(); ++j) {\n        if (heap.size()\
    \ == k && future - cost > best) {\n            best = future - cost;\n       \
    \     split = j;\n        }\n        if (j == p.size())\n            break;\n\
    \        auto i = p[j];\n        future -= gain(i);\n        heap.push(items[i].first);\n\
    \        cost += items[i].first;\n        if (heap.size() > k) {\n           \
    \ cost -= heap.top();\n            heap.pop();\n        }\n    }\n    AdversarialResalePlan\
    \ z{best, {}, {}};\n    if (!best)\n        return z;\n    z.free.assign(p.begin(),\
    \ p.begin() + split);\n    std::sort(z.free.begin(), z.free.end(), [&](auto i,\
    \ auto j) { return items[i].first < items[j].first; });\n    z.free.resize(k);\n\
    \    z.bought = z.free;\n    for (auto j = split; j < p.size(); ++j)\n       \
    \ if (gain(p[j]))\n            z.bought.push_back(p[j]);\n    return z;\n}\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialFreeItemResale.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialFreeItemResale.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct AdversarialResalePlan {\n\
    \    std::int64_t profit;\n    std::vector<std::size_t> bought, free;\n};\ninline\
    \ AdversarialResalePlan\nadversarial_free_item_resale(std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> items, std::size_t k) {\n    using S = std::int64_t;\n    if\
    \ (items.size() > 1000000)\n        throw std::length_error(\"items\");\n    if\
    \ (k >= items.size())\n        return {0, {}, {}};\n    std::vector<std::size_t>\
    \ p(items.size());\n    std::iota(p.begin(), p.end(), std::size_t{});\n    std::sort(p.begin(),\
    \ p.end(), [&](auto i, auto j) { return items[i].second > items[j].second; });\n\
    \    S future = 0, cost = 0, best = 0;\n    auto gain = [&](auto i) { return std::max<S>(0,\
    \ S(items[i].second) - items[i].first); };\n    for (auto i : p)\n        future\
    \ += gain(i);\n    std::priority_queue<std::uint32_t> heap;\n    std::size_t split\
    \ = 0;\n    for (std::size_t j = 0; j <= p.size(); ++j) {\n        if (heap.size()\
    \ == k && future - cost > best) {\n            best = future - cost;\n       \
    \     split = j;\n        }\n        if (j == p.size())\n            break;\n\
    \        auto i = p[j];\n        future -= gain(i);\n        heap.push(items[i].first);\n\
    \        cost += items[i].first;\n        if (heap.size() > k) {\n           \
    \ cost -= heap.top();\n            heap.pop();\n        }\n    }\n    AdversarialResalePlan\
    \ z{best, {}, {}};\n    if (!best)\n        return z;\n    z.free.assign(p.begin(),\
    \ p.begin() + split);\n    std::sort(z.free.begin(), z.free.end(), [&](auto i,\
    \ auto j) { return items[i].first < items[j].first; });\n    z.free.resize(k);\n\
    \    z.bought = z.free;\n    for (auto j = split; j < p.size(); ++j)\n       \
    \ if (gain(p[j]))\n            z.bought.push_back(p[j]);\n    return z;\n}\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdversarialFreeItemResale.hpp
  requiredBy:
  - tests/multiset_expansion_31_samples.cpp
  - tests/multiset_expansion_31.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdversarialFreeItemResale.hpp
layout: document
title: "\u8CB7\u3044\u624B\u304C\u6307\u5B9A\u500B\u6570\u3092\u7121\u6599\u3067\u53D6\
  \u308C\u308B\u518D\u8CA9\u58F2\u3067\u3001\u4ED5\u5165\u308C\u5074\u306E\u4FDD\u8A3C\
  \u5229\u76CA\u3092\u6700\u5927\u5316\u3059\u308B"
---

品ごとに仕入れ値と再販売値がある。仕入れる部分集合を選ぶと、買い手はそこから最大 $K$ 個を無料にし、残りを再販売値で引き取る。 最悪の無料選択に対する最大利益と、仕入品・その一つの最悪無料集合を返す。

## API

`adversarial_free_item_resale(items,k)`。値は非負32ビット、品数100万以下。仕入れなしの利益0も可。

~~~cpp
#include "daily/algorithm/AdversarialFreeItemResale.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {1,9},{2,7},{3,8} };assert(adversarial_free_item_resale(a,1).profit==9);
}
~~~

## 正当性と計算量

買い手が無料にするのは再販売値が高い順の $K$ 品。再販売値降順の境を決めると、境より前から選ぶ無料分は仕入れ値の小さい $K$ 品、それより後からは再販売益が正の全品が最適。境を走査して接頭辞の小さい費用をヒープで保持する。

時間 $O(N\log N)$、空間 $O(N)$。
