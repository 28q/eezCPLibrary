---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_32.cpp
    title: tests/multiset_expansion_32.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_32_samples.cpp
    title: tests/multiset_expansion_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FavoriteLabelHandAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FavoriteLabelHandAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/FavoriteLabelHandAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FavoriteLabelHandAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <map>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ favorite_label_hand_allocation(std::span<const std::uint32_t> cards,\n     \
    \                                               std::span<const std::uint32_t>\
    \ favorites,\n                                                    std::span<const\
    \ std::uint32_t> joy) {\n    using U = std::uint64_t;\n    if (joy.empty() ||\
    \ joy.size() > 11 || favorites.size() > 500 || joy[0] ||\n        !std::is_sorted(joy.begin(),\
    \ joy.end()))\n        throw std::invalid_argument(\"joy menu\");\n    unsigned\
    \ k = static_cast<unsigned>(joy.size() - 1);\n    if (cards.size() != favorites.size()\
    \ * k)\n        throw std::invalid_argument(\"total cards\");\n    std::map<std::uint32_t,\
    \ unsigned> have, people;\n    for (auto c : cards)\n        ++have[c];\n    for\
    \ (auto c : favorites)\n        ++people[c];\n    std::vector<std::vector<unsigned>>\
    \ query(favorites.size() + 1);\n    unsigned m = 0;\n    for (auto [c, n] : people)\
    \ {\n        query[n].push_back(std::min(have[c], n * k));\n        m = std::max(m,\
    \ n);\n    }\n    std::vector<U> d(m * k + 1);\n    U ans = 0;\n    for (unsigned\
    \ i = 1; i <= m; ++i) {\n        std::vector<U> e(m * k + 1);\n        for (unsigned\
    \ s = 0; s <= (i - 1) * k; ++s)\n            for (unsigned j = 0; j <= k; ++j)\n\
    \                e[s + j] = std::max(e[s + j], d[s] + joy[j]);\n        d.swap(e);\n\
    \        for (auto s : query[i])\n            ans += d[s];\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FavoriteLabelHandAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FavoriteLabelHandAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <map>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ favorite_label_hand_allocation(std::span<const std::uint32_t> cards,\n     \
    \                                               std::span<const std::uint32_t>\
    \ favorites,\n                                                    std::span<const\
    \ std::uint32_t> joy) {\n    using U = std::uint64_t;\n    if (joy.empty() ||\
    \ joy.size() > 11 || favorites.size() > 500 || joy[0] ||\n        !std::is_sorted(joy.begin(),\
    \ joy.end()))\n        throw std::invalid_argument(\"joy menu\");\n    unsigned\
    \ k = static_cast<unsigned>(joy.size() - 1);\n    if (cards.size() != favorites.size()\
    \ * k)\n        throw std::invalid_argument(\"total cards\");\n    std::map<std::uint32_t,\
    \ unsigned> have, people;\n    for (auto c : cards)\n        ++have[c];\n    for\
    \ (auto c : favorites)\n        ++people[c];\n    std::vector<std::vector<unsigned>>\
    \ query(favorites.size() + 1);\n    unsigned m = 0;\n    for (auto [c, n] : people)\
    \ {\n        query[n].push_back(std::min(have[c], n * k));\n        m = std::max(m,\
    \ n);\n    }\n    std::vector<U> d(m * k + 1);\n    U ans = 0;\n    for (unsigned\
    \ i = 1; i <= m; ++i) {\n        std::vector<U> e(m * k + 1);\n        for (unsigned\
    \ s = 0; s <= (i - 1) * k; ++s)\n            for (unsigned j = 0; j <= k; ++j)\n\
    \                e[s + j] = std::max(e[s + j], d[s] + joy[j]);\n        d.swap(e);\n\
    \        for (auto s : query[i])\n            ans += d[s];\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FavoriteLabelHandAllocation.hpp
  requiredBy:
  - tests/multiset_expansion_32_samples.cpp
  - tests/multiset_expansion_32.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FavoriteLabelHandAllocation.hpp
layout: document
title: "\u540C\u3058\u679A\u6570\u306E\u624B\u672D\u306B\u5206\u3051\u3001\u5404\u4EBA\
  \u306E\u597D\u304D\u306A\u672D\u306E\u679A\u6570\u306B\u5FDC\u3058\u305F\u7DCF\u6E80\
  \u8DB3\u5EA6\u3092\u6700\u5927\u5316\u3059\u308B"
---

各人が好きなラベルを一つ持つ。全ての札を一人あたり同じ $K$ 枚に分け、好きな札が $j$ 枚なら共通の非減少満足度 $h_j$ を得る。 総満足度の最大値を返す。手札順は区別しない。

## API

`favorite_label_hand_allocation(cards,favorites,joy)`。joy[0]=0を含み、$K\le10$、人数500以下。総札数は $NK$。

~~~cpp
#include "daily/algorithm/FavoriteLabelHandAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,1,2,2},f{1,1},j{0,2,7};assert(favorite_label_hand_allocation(a,f,j)==7);
}
~~~

## 正当性と計算量

各ラベルでは、好きな人の手札枠と当該札の在庫の小さい側を全て使ってよい。余る札のラベルを好きな人はすでに満杯なので、別ラベルの残り枠に自由に詰められる。最初の $j$ 人に好きな札を合計 $s$ 枚渡す最適値を共通DPにし、ラベルごとの人数・供給で表引きする。

人数 $N$、種類数 $C$、同じラベルを好む最大人数 $M$ で時間 $O(NK\log(C+2)+M^2K^2)$、空間 $O(C+MK)$。
