---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_22.cpp
    title: tests/multiset_expansion_22.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_22_samples.cpp
    title: tests/multiset_expansion_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WholePizzaTasteAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WholePizzaTasteAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/WholePizzaTasteAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WholePizzaTasteAllocation.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct PizzaTasteDemand {\n    std::uint32_t servings,\
    \ first, second;\n};\nstruct WholePizzaPlan {\n    std::uint64_t value, first_boxes,\
    \ second_boxes;\n    std::vector<std::uint32_t> first_slices;\n};\ninline WholePizzaPlan\
    \ whole_pizza_tastes(std::uint32_t s, std::span<const PizzaTasteDemand> a) {\n\
    \    using U = std::uint64_t;\n    if (!s || s > 1000000 || a.size() > 1000000)\n\
    \        throw std::invalid_argument(\"pizza size limits\");\n    std::array<U,\
    \ 2> group{};\n    std::array<std::vector<std::pair<unsigned, std::size_t>>, 2>\
    \ ord;\n    WholePizzaPlan z{0, 0, 0, {}};\n    for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n        auto [n, x, y] = a[i];\n        if (std::max({n, x, y}) > 1000000)\n\
    \            throw std::out_of_range(\"pizza demand/value\");\n        unsigned\
    \ side = x >= y ? 0 : 1;\n        group[side] += n;\n        z.value += U(n) *\
    \ std::max(x, y);\n        z.first_slices.push_back(side ? 0 : n);\n        ord[side].emplace_back(x\
    \ >= y ? x - y : y - x, i);\n    }\n    auto ceil = [&](U k) { return (k + s -\
    \ 1) / s; };\n    if (ceil(group[0]) + ceil(group[1]) > ceil(group[0] + group[1]))\
    \ {\n        std::array<U, 2> loss{};\n        for (unsigned g = 0; g < 2; ++g)\
    \ {\n            std::sort(ord[g].begin(), ord[g].end());\n            auto left\
    \ = group[g] % s;\n            for (auto [delta, i] : ord[g]) {\n            \
    \    auto t = std::min<U>(left, a[i].servings);\n                loss[g] += delta\
    \ * t;\n                left -= t;\n                if (!left)\n             \
    \       break;\n            }\n        }\n        unsigned g = loss[0] <= loss[1]\
    \ ? 0 : 1;\n        auto left = group[g] % s;\n        group[g] -= left;\n   \
    \     group[g ^ 1] += left;\n        z.value -= loss[g];\n        for (auto [delta,\
    \ i] : ord[g]) {\n            (void)delta;\n            auto t = static_cast<unsigned>(std::min<U>(left,\
    \ a[i].servings));\n            if (g)\n                z.first_slices[i] += t;\n\
    \            else\n                z.first_slices[i] -= t;\n            left -=\
    \ t;\n            if (!left)\n                break;\n        }\n    }\n    z.first_boxes\
    \ = ceil(group[0]);\n    z.second_boxes = ceil(group[1]);\n    return z;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WholePizzaTasteAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WholePizzaTasteAllocation.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct PizzaTasteDemand {\n    std::uint32_t servings,\
    \ first, second;\n};\nstruct WholePizzaPlan {\n    std::uint64_t value, first_boxes,\
    \ second_boxes;\n    std::vector<std::uint32_t> first_slices;\n};\ninline WholePizzaPlan\
    \ whole_pizza_tastes(std::uint32_t s, std::span<const PizzaTasteDemand> a) {\n\
    \    using U = std::uint64_t;\n    if (!s || s > 1000000 || a.size() > 1000000)\n\
    \        throw std::invalid_argument(\"pizza size limits\");\n    std::array<U,\
    \ 2> group{};\n    std::array<std::vector<std::pair<unsigned, std::size_t>>, 2>\
    \ ord;\n    WholePizzaPlan z{0, 0, 0, {}};\n    for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n        auto [n, x, y] = a[i];\n        if (std::max({n, x, y}) > 1000000)\n\
    \            throw std::out_of_range(\"pizza demand/value\");\n        unsigned\
    \ side = x >= y ? 0 : 1;\n        group[side] += n;\n        z.value += U(n) *\
    \ std::max(x, y);\n        z.first_slices.push_back(side ? 0 : n);\n        ord[side].emplace_back(x\
    \ >= y ? x - y : y - x, i);\n    }\n    auto ceil = [&](U k) { return (k + s -\
    \ 1) / s; };\n    if (ceil(group[0]) + ceil(group[1]) > ceil(group[0] + group[1]))\
    \ {\n        std::array<U, 2> loss{};\n        for (unsigned g = 0; g < 2; ++g)\
    \ {\n            std::sort(ord[g].begin(), ord[g].end());\n            auto left\
    \ = group[g] % s;\n            for (auto [delta, i] : ord[g]) {\n            \
    \    auto t = std::min<U>(left, a[i].servings);\n                loss[g] += delta\
    \ * t;\n                left -= t;\n                if (!left)\n             \
    \       break;\n            }\n        }\n        unsigned g = loss[0] <= loss[1]\
    \ ? 0 : 1;\n        auto left = group[g] % s;\n        group[g] -= left;\n   \
    \     group[g ^ 1] += left;\n        z.value -= loss[g];\n        for (auto [delta,\
    \ i] : ord[g]) {\n            (void)delta;\n            auto t = static_cast<unsigned>(std::min<U>(left,\
    \ a[i].servings));\n            if (g)\n                z.first_slices[i] += t;\n\
    \            else\n                z.first_slices[i] -= t;\n            left -=\
    \ t;\n            if (!left)\n                break;\n        }\n    }\n    z.first_boxes\
    \ = ceil(group[0]);\n    z.second_boxes = ceil(group[1]);\n    return z;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WholePizzaTasteAllocation.hpp
  requiredBy:
  - tests/multiset_expansion_22_samples.cpp
  - tests/multiset_expansion_22.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WholePizzaTasteAllocation.hpp
layout: document
title: "\u4E38\u3054\u3068\u3067\u3057\u304B\u767A\u6CE8\u3067\u304D\u306A\u3044\u4E8C\
  \u7A2E\u985E\u306E\u98DF\u4E8B\u3092\u6700\u5C11\u500B\u6570\u306B\u6291\u3048\u305F\
  \u4E0A\u3067\u6E80\u8DB3\u5EA6\u3092\u6700\u5927\u5316\u3059\u308B"
---

各人に必要な食数と二種類それぞれの一食の価値がある。どちらも一箱 $S$ 食入りで、箱ごとに一種類。各人の割当は種類間で分けられる。 最低箱数を購入する条件での最大価値、種類別箱数と各人の第一種類の割当量を返す。

## API

`whole_pizza_tastes(box_size,people)`。一人の食数・両価値・箱容量は100万以下、人数100万以下。箱容量は正。

~~~cpp
#include "daily/algorithm/WholePizzaTasteAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<PizzaTasteDemand>a{ {1,7,1},{1,1,4} }; auto z=whole_pizza_tastes(2,a); assert(z.first_boxes+z.second_boxes==1 && z.value==8);
}
~~~

## 正当性と計算量

自由配分では各人が価値の高い種類を選ぶ。その種類別注文の切り上げ合計が最少箱数を超える場合、いずれか一方の端数を他方へ移せば箱一つを減らせる。どんな最少箱配分も一方の端数以上を移すため、移すときの一食あたり損失の小さい人から振り替え、二通りの損失の小さい方を採る。

時間 $O(N\log N)$、空間 $O(N)$。
