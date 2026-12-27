---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_25.cpp
    title: tests/multiset_expansion_25.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_25_samples.cpp
    title: tests/multiset_expansion_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedCurrencyPairPurchase.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedCurrencyPairPurchase.hpp
  bundledCode: "#line 2 \"daily/algorithm/SeparatedCurrencyPairPurchase.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedCurrencyPairPurchase.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CurrencyItem {\n    std::size_t currency;\n    std::uint32_t price,\
    \ value;\n};\nstruct CurrencyPair {\n    std::uint64_t value;\n    std::size_t\
    \ first, second;\n};\ninline std::optional<CurrencyPair> separated_currency_pair_purchase(std::span<const\
    \ CurrencyItem> a,\n                                                         \
    \           std::span<const std::uint32_t> b) {\n    std::vector<std::vector<std::size_t>>\
    \ g(b.size());\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        if (a[i].currency\
    \ >= b.size())\n            throw std::out_of_range(\"currency\");\n        if\
    \ (a[i].price <= b[a[i].currency])\n            g[a[i].currency].push_back(i);\n\
    \    }\n    std::optional<std::size_t> other;\n    std::optional<CurrencyPair>\
    \ z;\n    auto offer = [&](auto i, auto j) {\n        auto v = std::uint64_t(a[i].value)\
    \ + a[j].value;\n        if (!z || z->value < v)\n            z = CurrencyPair{v,\
    \ i, j};\n    };\n    for (std::size_t j = 0; j < g.size(); ++j) {\n        auto\
    \ &p = g[j];\n        if (p.empty())\n            continue;\n        std::sort(p.begin(),\
    \ p.end(), [&](auto x, auto y) { return a[x].price < a[y].price; });\n       \
    \ std::vector<std::size_t> best;\n        for (std::size_t i = 0; i < p.size();\
    \ ++i) {\n            auto m = std::upper_bound(p.begin(), p.begin() + i, b[j]\
    \ - a[p[i]].price,\n                                      [&](auto cost, auto\
    \ id) { return cost < a[id].price; });\n            if (m != p.begin())\n    \
    \            offer(p[i], best[static_cast<std::size_t>(m - p.begin() - 1)]);\n\
    \            best.push_back(i && a[best.back()].value >= a[p[i]].value ? best.back()\
    \ : p[i]);\n        }\n        if (other)\n            offer(*other, best.back());\n\
    \        if (!other || a[*other].value < a[best.back()].value)\n            other\
    \ = best.back();\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedCurrencyPairPurchase.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedCurrencyPairPurchase.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CurrencyItem {\n    std::size_t currency;\n    std::uint32_t price,\
    \ value;\n};\nstruct CurrencyPair {\n    std::uint64_t value;\n    std::size_t\
    \ first, second;\n};\ninline std::optional<CurrencyPair> separated_currency_pair_purchase(std::span<const\
    \ CurrencyItem> a,\n                                                         \
    \           std::span<const std::uint32_t> b) {\n    std::vector<std::vector<std::size_t>>\
    \ g(b.size());\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        if (a[i].currency\
    \ >= b.size())\n            throw std::out_of_range(\"currency\");\n        if\
    \ (a[i].price <= b[a[i].currency])\n            g[a[i].currency].push_back(i);\n\
    \    }\n    std::optional<std::size_t> other;\n    std::optional<CurrencyPair>\
    \ z;\n    auto offer = [&](auto i, auto j) {\n        auto v = std::uint64_t(a[i].value)\
    \ + a[j].value;\n        if (!z || z->value < v)\n            z = CurrencyPair{v,\
    \ i, j};\n    };\n    for (std::size_t j = 0; j < g.size(); ++j) {\n        auto\
    \ &p = g[j];\n        if (p.empty())\n            continue;\n        std::sort(p.begin(),\
    \ p.end(), [&](auto x, auto y) { return a[x].price < a[y].price; });\n       \
    \ std::vector<std::size_t> best;\n        for (std::size_t i = 0; i < p.size();\
    \ ++i) {\n            auto m = std::upper_bound(p.begin(), p.begin() + i, b[j]\
    \ - a[p[i]].price,\n                                      [&](auto cost, auto\
    \ id) { return cost < a[id].price; });\n            if (m != p.begin())\n    \
    \            offer(p[i], best[static_cast<std::size_t>(m - p.begin() - 1)]);\n\
    \            best.push_back(i && a[best.back()].value >= a[p[i]].value ? best.back()\
    \ : p[i]);\n        }\n        if (other)\n            offer(*other, best.back());\n\
    \        if (!other || a[*other].value < a[best.back()].value)\n            other\
    \ = best.back();\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SeparatedCurrencyPairPurchase.hpp
  requiredBy:
  - tests/multiset_expansion_25.cpp
  - tests/multiset_expansion_25_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SeparatedCurrencyPairPurchase.hpp
layout: document
title: "\u4E21\u66FF\u3067\u304D\u306A\u3044\u8907\u6570\u8CA1\u5E03\u306E\u7BC4\u56F2\
  \u3067\u8CB7\u3046\u4E8C\u54C1\u306E\u4FA1\u5024\u7DCF\u548C\u3092\u6700\u5927\u5316\
  \u3059\u308B"
---

各品は一つの通貨でしか買えず、通貨ごとに独立した予算がある。相異なる二品をちょうど一つずつ購入する。 最大合計価値と対象の元添字を返す。二品購入不可能なら解なし。

## API

`separated_currency_pair_purchase(items,budgets)`。価格・価値は32ビット非負。通貨は0始まりで二種類に限らない。

~~~cpp
#include "daily/algorithm/SeparatedCurrencyPairPurchase.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<CurrencyItem>a{ {0,4,5},{0,2,8},{1,3,3} }; std::vector<std::uint32_t>b{5,3}; assert(separated_currency_pair_purchase(a,b)->value==11);
}
~~~

## 正当性と計算量

異なる通貨なら各通貨で単品購入可能な最大価値を選べばよい。同じ通貨なら価格昇順で後の品を固定し、前の品の予算上限を二分探索、前方の価値最大から相手を得る。この二種類を全て比較する。

総品数 $N$、通貨数 $C$ で時間 $O(N\log N+C)$、空間 $O(N+C)$。
