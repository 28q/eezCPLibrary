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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PreparationAndPrebuiltOffers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PreparationAndPrebuiltOffers.hpp
  bundledCode: "#line 2 \"daily/algorithm/PreparationAndPrebuiltOffers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PreparationAndPrebuiltOffers.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <optional>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct PreparationOffersPlan {\n    std::uint64_t time;\n\
    \    std::optional<std::size_t> speed, stock;\n};\ninline PreparationOffersPlan\
    \ preparation_and_prebuilt_offers(\n    std::uint32_t n, std::uint32_t unit, std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> speed,\n    std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> stock, std::uint32_t budget) {\n    using U = std::uint32_t;\n\
    \    std::vector<std::pair<U, std::size_t>> p;\n    for (std::size_t i = 0; i\
    \ < stock.size(); ++i)\n        p.emplace_back(stock[i].first, i);\n    std::sort(p.begin(),\
    \ p.end());\n    for (std::size_t i = 1; i < p.size(); ++i)\n        if (stock[p[i\
    \ - 1].second].second > stock[p[i].second].second)\n            p[i].second =\
    \ p[i - 1].second;\n    PreparationOffersPlan z{std::uint64_t(n) * unit, {}, {}};\n\
    \    for (std::size_t j = 0; j <= speed.size(); ++j) {\n        auto [price, t]\
    \ = j == speed.size() ? std::pair{0u, unit} : speed[j];\n        if (price > budget)\n\
    \            continue;\n        auto it = std::upper_bound(p.begin(), p.end(),\
    \ budget - price,\n                                   [](U val, const auto &row)\
    \ { return val < row.first; });\n        U take = 0;\n        std::optional<std::size_t>\
    \ piece;\n        if (it != p.begin()) {\n            piece = std::prev(it)->second;\n\
    \            take = std::min(n, stock[*piece].second);\n        }\n        auto\
    \ time = std::uint64_t(n - take) * t;\n        if (time < z.time)\n          \
    \  z = {time, j == speed.size() ? std::nullopt : std::optional<std::size_t>(j),\
    \ piece};\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PreparationAndPrebuiltOffers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PreparationAndPrebuiltOffers.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <optional>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct PreparationOffersPlan {\n    std::uint64_t time;\n\
    \    std::optional<std::size_t> speed, stock;\n};\ninline PreparationOffersPlan\
    \ preparation_and_prebuilt_offers(\n    std::uint32_t n, std::uint32_t unit, std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> speed,\n    std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> stock, std::uint32_t budget) {\n    using U = std::uint32_t;\n\
    \    std::vector<std::pair<U, std::size_t>> p;\n    for (std::size_t i = 0; i\
    \ < stock.size(); ++i)\n        p.emplace_back(stock[i].first, i);\n    std::sort(p.begin(),\
    \ p.end());\n    for (std::size_t i = 1; i < p.size(); ++i)\n        if (stock[p[i\
    \ - 1].second].second > stock[p[i].second].second)\n            p[i].second =\
    \ p[i - 1].second;\n    PreparationOffersPlan z{std::uint64_t(n) * unit, {}, {}};\n\
    \    for (std::size_t j = 0; j <= speed.size(); ++j) {\n        auto [price, t]\
    \ = j == speed.size() ? std::pair{0u, unit} : speed[j];\n        if (price > budget)\n\
    \            continue;\n        auto it = std::upper_bound(p.begin(), p.end(),\
    \ budget - price,\n                                   [](U val, const auto &row)\
    \ { return val < row.first; });\n        U take = 0;\n        std::optional<std::size_t>\
    \ piece;\n        if (it != p.begin()) {\n            piece = std::prev(it)->second;\n\
    \            take = std::min(n, stock[*piece].second);\n        }\n        auto\
    \ time = std::uint64_t(n - take) * t;\n        if (time < z.time)\n          \
    \  z = {time, j == speed.size() ? std::nullopt : std::optional<std::size_t>(j),\
    \ piece};\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PreparationAndPrebuiltOffers.hpp
  requiredBy:
  - tests/multiset_expansion_28.cpp
  - tests/multiset_expansion_28_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PreparationAndPrebuiltOffers.hpp
layout: document
title: "\u5358\u4FA1\u6642\u9593\u306E\u5909\u66F4\u3068\u5B8C\u6210\u54C1\u306E\u5148\
  \u53D6\u308A\u3092\u4E00\u3064\u305A\u3064\u9078\u3073\u3001\u5FC5\u8981\u306A\u88FD\
  \u4F5C\u6642\u9593\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

同じ品を $N$ 個製作する。予算を使って、一個あたりの製作時間を変更する券と、完成品を一括で受け取る券をそれぞれ高々一枚購入できる。 必要個数がそろうまでの最小時間と使用した二種類の券番号を返す。

## API

`preparation_and_prebuilt_offers(n,unit,speed,stock,budget)`。各券は(価格,変更後時間または完成品数)。数値は非負32ビット。券を使わない成分は空。

~~~cpp
#include "daily/algorithm/PreparationAndPrebuiltOffers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> s{ {4,2} },b{ {3,3} }; assert(preparation_and_prebuilt_offers(5,10,s,b,7).time==4);
}
~~~

## 正当性と計算量

速度券を固定すれば、残予算で受け取れる完成品数を最大化すればよい。即納券を価格で整列し、接頭辞最大の品数を持つ券を二分探索で取り出す。速度券なしも含め比較する。

速度券 $A$ 枚、即納券 $B$ 枚で時間 $O((A+B)\log(B+2))$、空間 $O(B)$。
