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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CheapestTaggedStockDispatch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheapestTaggedStockDispatch.hpp
  bundledCode: "#line 2 \"daily/algorithm/CheapestTaggedStockDispatch.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CheapestTaggedStockDispatch.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct TaggedSaleItem {\n    std::uint32_t\
    \ price;\n    std::vector<std::uint32_t> tags;\n};\ninline std::vector<std::optional<std::size_t>>\n\
    cheapest_tagged_stock_dispatch(std::span<const TaggedSaleItem> items, std::span<const\
    \ std::uint32_t> wants) {\n    using T = std::pair<std::uint32_t, std::size_t>;\n\
    \    std::map<std::uint32_t, std::vector<T>> groups;\n    for (std::size_t i =\
    \ 0; i < items.size(); ++i)\n        for (auto t : items[i].tags)\n          \
    \  groups[t].emplace_back(items[i].price, i);\n    for (auto &[t, g] : groups)\
    \ {\n        (void)t;\n        std::sort(g.begin(), g.end(), std::greater<>());\n\
    \    }\n    std::vector<bool> sold(items.size());\n    std::vector<std::optional<std::size_t>>\
    \ z;\n    for (auto t : wants) {\n        auto it = groups.find(t);\n        if\
    \ (it == groups.end()) {\n            z.push_back(std::nullopt);\n           \
    \ continue;\n        }\n        auto &g = it->second;\n        while (!g.empty()\
    \ && sold[g.back().second])\n            g.pop_back();\n        if (g.empty())\
    \ {\n            z.push_back(std::nullopt);\n            continue;\n        }\n\
    \        auto i = g.back().second;\n        g.pop_back();\n        sold[i] = true;\n\
    \        z.push_back(i);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheapestTaggedStockDispatch.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CheapestTaggedStockDispatch.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct TaggedSaleItem {\n    std::uint32_t\
    \ price;\n    std::vector<std::uint32_t> tags;\n};\ninline std::vector<std::optional<std::size_t>>\n\
    cheapest_tagged_stock_dispatch(std::span<const TaggedSaleItem> items, std::span<const\
    \ std::uint32_t> wants) {\n    using T = std::pair<std::uint32_t, std::size_t>;\n\
    \    std::map<std::uint32_t, std::vector<T>> groups;\n    for (std::size_t i =\
    \ 0; i < items.size(); ++i)\n        for (auto t : items[i].tags)\n          \
    \  groups[t].emplace_back(items[i].price, i);\n    for (auto &[t, g] : groups)\
    \ {\n        (void)t;\n        std::sort(g.begin(), g.end(), std::greater<>());\n\
    \    }\n    std::vector<bool> sold(items.size());\n    std::vector<std::optional<std::size_t>>\
    \ z;\n    for (auto t : wants) {\n        auto it = groups.find(t);\n        if\
    \ (it == groups.end()) {\n            z.push_back(std::nullopt);\n           \
    \ continue;\n        }\n        auto &g = it->second;\n        while (!g.empty()\
    \ && sold[g.back().second])\n            g.pop_back();\n        if (g.empty())\
    \ {\n            z.push_back(std::nullopt);\n            continue;\n        }\n\
    \        auto i = g.back().second;\n        g.pop_back();\n        sold[i] = true;\n\
    \        z.push_back(i);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CheapestTaggedStockDispatch.hpp
  requiredBy:
  - tests/multiset_expansion_32_samples.cpp
  - tests/multiset_expansion_32.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CheapestTaggedStockDispatch.hpp
layout: document
title: "\u9806\u306B\u6765\u308B\u5BA2\u306B\u3001\u5E0C\u671B\u30E9\u30D9\u30EB\u3092\
  \u6301\u3064\u672A\u8CA9\u58F2\u54C1\u306E\u3046\u3061\u6700\u5B89\u3092\u5272\u308A\
  \u5F53\u3066\u308B"
---

各品は価格と複数のラベルを持つ。各客は希望ラベル一つを指定し、それを持つ最安品を購入する。価格同点は元の品番号が小さい方を選ぶ。 客ごとに売れた品の番号を返す。在庫がないときは空を返す。

## API

`cheapest_tagged_stock_dispatch(items,wants)`。価格・ラベルは非負32ビット。ラベルの重複や複数ラベルを持つ品も二重販売しない。

~~~cpp
#include "daily/algorithm/CheapestTaggedStockDispatch.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<TaggedSaleItem> p{ {5,{1,2}},{8,{1}} };std::vector<std::uint32_t>q{2,1,2};auto z=cheapest_tagged_stock_dispatch(p,q);assert(z[0]==0 && z[1]==1 && !z[2]);
}
~~~

## 正当性と計算量

各ラベルの候補を価格・番号順に整列する。売れたという状態を全ラベルで共用し、当該ラベルを次に使う時に売済みを飛ばす。各候補はそのラベル内で高々一度読まれる。

品数 $N$、ラベルの延べ数 $T$、客数 $Q$ で時間 $O(N+(T+Q)\log(T+2))$、空間 $O(N+T+Q)$。
