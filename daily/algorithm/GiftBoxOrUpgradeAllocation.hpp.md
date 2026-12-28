---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_33.cpp
    title: tests/multiset_expansion_33.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_33_samples.cpp
    title: tests/multiset_expansion_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GiftBoxOrUpgradeAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GiftBoxOrUpgradeAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/GiftBoxOrUpgradeAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GiftBoxOrUpgradeAllocation.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <queue>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::size_t>\ngift_box_or_upgrade_allocation(std::vector<std::uint32_t>\
    \ boxes,\n                               std::vector<std::array<std::uint32_t,\
    \ 3>> people, std::uint64_t budget) {\n    if (boxes.size() > 1000000 || people.size()\
    \ > 1000000)\n        throw std::length_error(\"gift size\");\n    std::uint64_t\
    \ base = 0;\n    for (auto [x, y, z] : people) {\n        (void)x;\n        if\
    \ (y > z)\n            throw std::invalid_argument(\"cost\");\n        base +=\
    \ y;\n    }\n    if (base > budget)\n        return std::nullopt;\n    budget\
    \ -= base;\n    std::sort(boxes.begin(), boxes.end());\n    std::sort(people.begin(),\
    \ people.end());\n    std::priority_queue<std::uint32_t> q;\n    std::size_t at\
    \ = 0, happy = 0;\n    for (auto b : boxes) {\n        while (at < people.size()\
    \ && people[at][0] <= b) {\n            auto p = people[at++];\n            q.push(p[2]\
    \ - p[1]);\n        }\n        if (!q.empty()) {\n            q.pop();\n     \
    \       ++happy;\n        }\n    }\n    std::vector<std::uint32_t> rest;\n   \
    \ while (!q.empty()) {\n        rest.push_back(q.top());\n        q.pop();\n \
    \   }\n    while (at < people.size()) {\n        auto p = people[at++];\n    \
    \    rest.push_back(p[2] - p[1]);\n    }\n    std::sort(rest.begin(), rest.end());\n\
    \    for (auto x : rest) {\n        if (x > budget)\n            break;\n    \
    \    budget -= x;\n        ++happy;\n    }\n    return happy;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GiftBoxOrUpgradeAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GiftBoxOrUpgradeAllocation.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <queue>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::size_t>\ngift_box_or_upgrade_allocation(std::vector<std::uint32_t>\
    \ boxes,\n                               std::vector<std::array<std::uint32_t,\
    \ 3>> people, std::uint64_t budget) {\n    if (boxes.size() > 1000000 || people.size()\
    \ > 1000000)\n        throw std::length_error(\"gift size\");\n    std::uint64_t\
    \ base = 0;\n    for (auto [x, y, z] : people) {\n        (void)x;\n        if\
    \ (y > z)\n            throw std::invalid_argument(\"cost\");\n        base +=\
    \ y;\n    }\n    if (base > budget)\n        return std::nullopt;\n    budget\
    \ -= base;\n    std::sort(boxes.begin(), boxes.end());\n    std::sort(people.begin(),\
    \ people.end());\n    std::priority_queue<std::uint32_t> q;\n    std::size_t at\
    \ = 0, happy = 0;\n    for (auto b : boxes) {\n        while (at < people.size()\
    \ && people[at][0] <= b) {\n            auto p = people[at++];\n            q.push(p[2]\
    \ - p[1]);\n        }\n        if (!q.empty()) {\n            q.pop();\n     \
    \       ++happy;\n        }\n    }\n    std::vector<std::uint32_t> rest;\n   \
    \ while (!q.empty()) {\n        rest.push_back(q.top());\n        q.pop();\n \
    \   }\n    while (at < people.size()) {\n        auto p = people[at++];\n    \
    \    rest.push_back(p[2] - p[1]);\n    }\n    std::sort(rest.begin(), rest.end());\n\
    \    for (auto x : rest) {\n        if (x > budget)\n            break;\n    \
    \    budget -= x;\n        ++happy;\n    }\n    return happy;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GiftBoxOrUpgradeAllocation.hpp
  requiredBy:
  - tests/multiset_expansion_33_samples.cpp
  - tests/multiset_expansion_33.cpp
  timestamp: '2026-12-28 18:01:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GiftBoxOrUpgradeAllocation.hpp
layout: document
title: "\u7BB1\u306E\u54C1\u8CEA\u304B\u8FFD\u52A0\u6599\u91D1\u3067\u8D08\u7B54\u6761\
  \u4EF6\u3092\u6E80\u305F\u3057\u3001\u6E80\u8DB3\u3059\u308B\u4EBA\u6570\u3092\u6700\
  \u5927\u5316\u3059\u308B"
---

各人に最低価格の品を渡す。品質の足りる箱を一箱使うか、品を指定額まで値上げするとその人が満足する。 全員の最低価格を支払えるときの最大満足人数を返す。予算不足は解なし。

## API

`gift_box_or_upgrade_allocation(boxes,people,budget)`。三つ組は必要箱品質・最低価格・昇格価格、100万人・100万箱以下。

~~~cpp
#include "daily/algorithm/GiftBoxOrUpgradeAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::uint32_t,3>> f{ {2,1,8},{1,1,3} };assert(gift_box_or_upgrade_allocation({2},f,4)==2);
}
~~~

## 正当性と計算量

品質の低い箱から、使う資格のある人のうち昇格差額最大の人に渡す。別人が受け取った解では、相手の箱があれば交換し、無ければ残る有料昇格の差額を下げられる。残った人を安い順に昇格する。

総人数と箱数の和を $N$ として時間 $O(N\log N)$、空間 $O(N)$。
