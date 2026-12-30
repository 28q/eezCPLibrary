---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_30.cpp
    title: tests/multiset_expansion_30.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_30_samples.cpp
    title: tests/multiset_expansion_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingColorFloorTower.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingColorFloorTower.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingColorFloorTower.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingColorFloorTower.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::size_t>\nalternating_color_floor_tower(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> floors) {\n    auto n = floors.size();\n\
    \    std::vector<std::size_t> p(n), prev(n, n), len(n);\n    std::iota(p.begin(),\
    \ p.end(), std::size_t{});\n    std::sort(p.begin(), p.end(), [&](auto a, auto\
    \ b) { return floors[a].first > floors[b].first; });\n    std::size_t best = n,\
    \ next = n;\n    auto better = [&](auto a, auto b) { return b == n || len[a] >\
    \ len[b]; };\n    for (std::size_t l = 0; l < n;) {\n        auto r = l;\n   \
    \     while (r < n && floors[p[r]].first == floors[p[l]].first)\n            ++r;\n\
    \        for (auto j = l; j < r; ++j) {\n            auto i = p[j];\n        \
    \    auto parent = best != n && floors[best].second == floors[i].second ? next\
    \ : best;\n            prev[i] = parent;\n            len[i] = 1 + (parent ==\
    \ n ? 0 : len[parent]);\n        }\n        for (auto j = l; j < r; ++j) {\n \
    \           auto i = p[j];\n            if (best != n && floors[i].second == floors[best].second)\
    \ {\n                if (better(i, best))\n                    best = i;\n   \
    \         } else if (better(i, best)) {\n                next = best;\n      \
    \          best = i;\n            } else if (better(i, next))\n              \
    \  next = i;\n        }\n        l = r;\n    }\n    std::vector<std::size_t> out;\n\
    \    for (auto i = best; i != n; i = prev[i])\n        out.push_back(i);\n   \
    \ std::reverse(out.begin(), out.end());\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingColorFloorTower.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingColorFloorTower.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::size_t>\nalternating_color_floor_tower(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> floors) {\n    auto n = floors.size();\n\
    \    std::vector<std::size_t> p(n), prev(n, n), len(n);\n    std::iota(p.begin(),\
    \ p.end(), std::size_t{});\n    std::sort(p.begin(), p.end(), [&](auto a, auto\
    \ b) { return floors[a].first > floors[b].first; });\n    std::size_t best = n,\
    \ next = n;\n    auto better = [&](auto a, auto b) { return b == n || len[a] >\
    \ len[b]; };\n    for (std::size_t l = 0; l < n;) {\n        auto r = l;\n   \
    \     while (r < n && floors[p[r]].first == floors[p[l]].first)\n            ++r;\n\
    \        for (auto j = l; j < r; ++j) {\n            auto i = p[j];\n        \
    \    auto parent = best != n && floors[best].second == floors[i].second ? next\
    \ : best;\n            prev[i] = parent;\n            len[i] = 1 + (parent ==\
    \ n ? 0 : len[parent]);\n        }\n        for (auto j = l; j < r; ++j) {\n \
    \           auto i = p[j];\n            if (best != n && floors[i].second == floors[best].second)\
    \ {\n                if (better(i, best))\n                    best = i;\n   \
    \         } else if (better(i, best)) {\n                next = best;\n      \
    \          best = i;\n            } else if (better(i, next))\n              \
    \  next = i;\n        }\n        l = r;\n    }\n    std::vector<std::size_t> out;\n\
    \    for (auto i = best; i != n; i = prev[i])\n        out.push_back(i);\n   \
    \ std::reverse(out.begin(), out.end());\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingColorFloorTower.hpp
  requiredBy:
  - tests/multiset_expansion_30_samples.cpp
  - tests/multiset_expansion_30.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingColorFloorTower.hpp
layout: document
title: "\u5024\u304C\u72ED\u7FA9\u5358\u8ABF\u6E1B\u5C11\u304B\u3064\u96A3\u63A5\u30E9\
  \u30D9\u30EB\u304C\u7570\u306A\u308B\u6700\u9577\u9078\u629E\u5217"
---

部品には大きさと任意の色がある。下から上へ大きさが厳密に減り、連続する二段の色が異なるよう任意の部分集合を積む。 最大段数と、それを実現する下から上への部品番号を返す。大きさが同じ部品は併用できない。

## API

`alternating_color_floor_tower(floors)`。各要素は(大きさ,色ID)、非負32ビット。部品番号は0始まり。

~~~cpp
#include "daily/algorithm/AlternatingColorFloorTower.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {6,1},{5,3},{5,2},{3,1} };assert(alternating_color_floor_tower(a).size()==3);
}
~~~

## 正当性と計算量

大きさの降順に同サイズをまとめる。ある色を上に足す最長の塔は、直前の色が違う最大の候補で終わっている。全体の上位二つを異色になるように保存すれば十分。同サイズの組を全て問い合わせてから更新して、同じ大きさを重ねない。

時間 $O(N\log N)$、空間 $O(N)$。
