---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_26.cpp
    title: tests/multiset_expansion_26.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_26_samples.cpp
    title: tests/multiset_expansion_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CompatiblePortPurchases.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompatiblePortPurchases.hpp
  bundledCode: "#line 2 \"daily/algorithm/CompatiblePortPurchases.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CompatiblePortPurchases.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PortPurchasePlan {\n    std::uint64_t cost;\n    std::vector<std::pair<std::size_t,\
    \ bool>> devices;\n};\ninline PortPurchasePlan compatible_port_purchases(std::span<const\
    \ std::pair<unsigned, std::uint32_t>> a,\n                                   \
    \               std::span<const std::size_t> dedicated,\n                    \
    \                              std::size_t universal) {\n    if (a.size() > 1000000)\n\
    \        throw std::length_error(\"device count\");\n    std::vector<std::size_t>\
    \ p(a.size()), left(dedicated.begin(), dedicated.end()), rest;\n    for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n        if (a[i].first >= left.size())\n      \
    \      throw std::out_of_range(\"connector type\");\n        p[i] = i;\n    }\n\
    \    std::sort(p.begin(), p.end(),\n              [&](auto x, auto y) { return\
    \ a[x].second != a[y].second ? a[x].second < a[y].second : x < y; });\n    PortPurchasePlan\
    \ z{0, {}};\n    for (auto i : p) {\n        auto t = a[i].first;\n        if\
    \ (left[t]) {\n            --left[t];\n            z.cost += a[i].second;\n  \
    \          z.devices.emplace_back(i, false);\n        } else\n            rest.push_back(i);\n\
    \    }\n    for (std::size_t j = 0; j < std::min(rest.size(), universal); ++j)\
    \ {\n        z.cost += a[rest[j]].second;\n        z.devices.emplace_back(rest[j],\
    \ true);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompatiblePortPurchases.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CompatiblePortPurchases.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PortPurchasePlan {\n    std::uint64_t cost;\n    std::vector<std::pair<std::size_t,\
    \ bool>> devices;\n};\ninline PortPurchasePlan compatible_port_purchases(std::span<const\
    \ std::pair<unsigned, std::uint32_t>> a,\n                                   \
    \               std::span<const std::size_t> dedicated,\n                    \
    \                              std::size_t universal) {\n    if (a.size() > 1000000)\n\
    \        throw std::length_error(\"device count\");\n    std::vector<std::size_t>\
    \ p(a.size()), left(dedicated.begin(), dedicated.end()), rest;\n    for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n        if (a[i].first >= left.size())\n      \
    \      throw std::out_of_range(\"connector type\");\n        p[i] = i;\n    }\n\
    \    std::sort(p.begin(), p.end(),\n              [&](auto x, auto y) { return\
    \ a[x].second != a[y].second ? a[x].second < a[y].second : x < y; });\n    PortPurchasePlan\
    \ z{0, {}};\n    for (auto i : p) {\n        auto t = a[i].first;\n        if\
    \ (left[t]) {\n            --left[t];\n            z.cost += a[i].second;\n  \
    \          z.devices.emplace_back(i, false);\n        } else\n            rest.push_back(i);\n\
    \    }\n    for (std::size_t j = 0; j < std::min(rest.size(), universal); ++j)\
    \ {\n        z.cost += a[rest[j]].second;\n        z.devices.emplace_back(rest[j],\
    \ true);\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CompatiblePortPurchases.hpp
  requiredBy:
  - tests/multiset_expansion_26.cpp
  - tests/multiset_expansion_26_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CompatiblePortPurchases.hpp
layout: document
title: "\u5C02\u7528\u7AEF\u5B50\u3068\u5171\u7528\u7AEF\u5B50\u3092\u6301\u3064\u8A2D\
  \u5099\u306B\u3001\u6700\u591A\u6570\u306E\u6A5F\u5668\u3092\u6700\u5C11\u8CBB\u7528\
  \u3067\u53D6\u308A\u4ED8\u3051\u308B"
---

各機器は一つの規格の端子を一つ使い、一度だけ買える。規格ごとの専用端子数と、どの規格でも使える共用端子数を与える。 設置台数を最大にし、同じ台数の中で合計代金を最小にする。購入添字と使用する端子種別を返す。

## API

`compatible_port_purchases(devices,dedicated,universal)`。各品は0始まり規格・32ビット価格。100万品以下。

~~~cpp
#include "daily/algorithm/CompatiblePortPurchases.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<unsigned,std::uint32_t>> a{ {1,3},{1,4},{0,1} }; std::vector<std::size_t> d{1,0}; auto z=compatible_port_purchases(a,d,1); assert(z.cost==4 && z.devices.size()==2);
}
~~~

## 正当性と計算量

同規格なら安い品で高い品を交換できる。専用端子が使えるときは、その規格の最安の品を専用に置いてよい（共用なら専用へ移せ、未選択なら別の品と交換できる）。残る機器は共用端子へ安いものから順に選べば台数・費用とも最適。

機器数 $N$・規格数 $K$ に対し時間 $O(N\log N+K)$、空間 $O(N+K)$。
