---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_28.cpp
    title: tests/multiset_expansion_28.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_28_samples.cpp
    title: tests/multiset_expansion_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EarliestExchangePurchases.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EarliestExchangePurchases.hpp
  bundledCode: "#line 2 \"daily/algorithm/EarliestExchangePurchases.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EarliestExchangePurchases.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct EarliestExchangePlan {\n    std::size_t day;\n\
    \    std::uint64_t cost;\n    std::vector<std::pair<std::size_t, std::size_t>>\
    \ purchases;\n};\ninline std::optional<EarliestExchangePlan>\nearliest_exchange_purchases(std::span<const\
    \ std::vector<std::uint32_t>> rates,\n                            std::span<const\
    \ std::pair<std::size_t, std::uint32_t>> goods, std::size_t k,\n             \
    \               std::uint64_t budget) {\n    using U = std::uint64_t;\n    if\
    \ (!k)\n        throw std::invalid_argument(\"nonzero count\");\n    if (rates.empty())\n\
    \        return std::nullopt;\n    auto d = rates.front().size();\n    std::vector<std::vector<std::size_t>>\
    \ p(rates.size());\n    for (std::size_t c = 0; c < rates.size(); ++c) {\n   \
    \     if (rates[c].size() != d)\n            throw std::invalid_argument(\"ragged\
    \ rates\");\n        p[c].resize(d);\n        for (std::size_t j = 0; j < d; ++j)\n\
    \            p[c][j] = j && rates[c][p[c][j - 1]] <= rates[c][j] ? p[c][j - 1]\
    \ : j;\n    }\n    for (auto [c, x] : goods) {\n        (void)x;\n        if (c\
    \ >= rates.size())\n            throw std::out_of_range(\"goods currency\");\n\
    \    }\n    if (k > goods.size() || !d)\n        return std::nullopt;\n    auto\
    \ plan = [&](std::size_t day) -> std::optional<EarliestExchangePlan> {\n     \
    \   std::vector<std::pair<U, std::size_t>> v;\n        for (std::size_t i = 0;\
    \ i < goods.size(); ++i) {\n            auto [c, x] = goods[i];\n            v.emplace_back(U(x)\
    \ * rates[c][p[c][day]], i);\n        }\n        std::sort(v.begin(), v.end());\n\
    \        EarliestExchangePlan z{day, 0, {}};\n        for (std::size_t j = 0;\
    \ j < k; ++j) {\n            auto [val, i] = v[j];\n            if (val > budget\
    \ - z.cost)\n                return std::nullopt;\n            z.cost += val;\n\
    \            z.purchases.emplace_back(i, p[goods[i].first][day]);\n        }\n\
    \        return z;\n    };\n    std::size_t l = 0, r = d;\n    while (l < r) {\n\
    \        auto m = l + (r - l) / 2;\n        if (plan(m))\n            r = m;\n\
    \        else\n            l = m + 1;\n    }\n    if (l == d)\n        return\
    \ std::nullopt;\n    return plan(l);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EarliestExchangePurchases.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EarliestExchangePurchases.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct EarliestExchangePlan {\n    std::size_t day;\n\
    \    std::uint64_t cost;\n    std::vector<std::pair<std::size_t, std::size_t>>\
    \ purchases;\n};\ninline std::optional<EarliestExchangePlan>\nearliest_exchange_purchases(std::span<const\
    \ std::vector<std::uint32_t>> rates,\n                            std::span<const\
    \ std::pair<std::size_t, std::uint32_t>> goods, std::size_t k,\n             \
    \               std::uint64_t budget) {\n    using U = std::uint64_t;\n    if\
    \ (!k)\n        throw std::invalid_argument(\"nonzero count\");\n    if (rates.empty())\n\
    \        return std::nullopt;\n    auto d = rates.front().size();\n    std::vector<std::vector<std::size_t>>\
    \ p(rates.size());\n    for (std::size_t c = 0; c < rates.size(); ++c) {\n   \
    \     if (rates[c].size() != d)\n            throw std::invalid_argument(\"ragged\
    \ rates\");\n        p[c].resize(d);\n        for (std::size_t j = 0; j < d; ++j)\n\
    \            p[c][j] = j && rates[c][p[c][j - 1]] <= rates[c][j] ? p[c][j - 1]\
    \ : j;\n    }\n    for (auto [c, x] : goods) {\n        (void)x;\n        if (c\
    \ >= rates.size())\n            throw std::out_of_range(\"goods currency\");\n\
    \    }\n    if (k > goods.size() || !d)\n        return std::nullopt;\n    auto\
    \ plan = [&](std::size_t day) -> std::optional<EarliestExchangePlan> {\n     \
    \   std::vector<std::pair<U, std::size_t>> v;\n        for (std::size_t i = 0;\
    \ i < goods.size(); ++i) {\n            auto [c, x] = goods[i];\n            v.emplace_back(U(x)\
    \ * rates[c][p[c][day]], i);\n        }\n        std::sort(v.begin(), v.end());\n\
    \        EarliestExchangePlan z{day, 0, {}};\n        for (std::size_t j = 0;\
    \ j < k; ++j) {\n            auto [val, i] = v[j];\n            if (val > budget\
    \ - z.cost)\n                return std::nullopt;\n            z.cost += val;\n\
    \            z.purchases.emplace_back(i, p[goods[i].first][day]);\n        }\n\
    \        return z;\n    };\n    std::size_t l = 0, r = d;\n    while (l < r) {\n\
    \        auto m = l + (r - l) / 2;\n        if (plan(m))\n            r = m;\n\
    \        else\n            l = m + 1;\n    }\n    if (l == d)\n        return\
    \ std::nullopt;\n    return plan(l);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EarliestExchangePurchases.hpp
  requiredBy:
  - tests/multiset_expansion_28.cpp
  - tests/multiset_expansion_28_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EarliestExchangePurchases.hpp
layout: document
title: "\u65E5\u3005\u306E\u70BA\u66FF\u3068\u901A\u8CA8\u5225\u306E\u5024\u672D\u304B\
  \u3089\u3001\u4E88\u7B97\u5185\u306B\u6307\u5B9A\u70B9\u6570\u3092\u8CB7\u3048\u308B\
  \u6700\u521D\u306E\u65E5\u3092\u6C42\u3081\u308B"
---

各日の通貨別為替レート、各品の通貨と値札が与えられる。各品は一度まで、それまでのどの日でも購入可能である。 指定点数を予算内に買える最初の日と、購入品番号・購入日の組を返す。無理なら解なし。

## API

`earliest_exchange_purchases(rates,goods,k,budget)`。rates[通貨][日]、goodsは(通貨番号,現地価格)。日・各番号0始まり。kは正、通貨・日が空なら解なし。

~~~cpp
#include "daily/algorithm/EarliestExchangePurchases.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>> r{ {5,2},{3,4} }; std::vector<std::pair<std::size_t,std::uint32_t>> g{ {0,1},{1,2} }; auto z=earliest_exchange_purchases(r,g,2,8); assert(z->day==1 && z->cost==8);
}
~~~

## 正当性と計算量

期限を固定すると各通貨で最安だった日に買えるため、全商品の換算最安値の小さい順に選べばよい。期限を延ばすと悪化しないので二分探索し、最小期限で証人を作る。

通貨数 $C$、日数 $D$、商品数 $N$。時間 $O(CD+(C+N\log N)\log(D+1))$、追加空間 $O(CD+N)$。
