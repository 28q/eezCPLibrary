---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_01.cpp
    title: tests/multiset_expansion_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTariffEviction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTariffEviction.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoTariffEviction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTariffEviction.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct EvictionItem { std::uint32_t space; unsigned\
    \ cost; };\ninline std::optional<std::uint64_t> minimum_two_tariff_eviction(std::span<const\
    \ EvictionItem> items, std::uint64_t target) {\n    if (items.size() >= std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many items\");\n    std::vector<std::uint64_t>\
    \ p{0}, q{0};\n    for (auto [space,cost] : items) {\n        if (cost != 1 &&\
    \ cost != 2) throw std::invalid_argument(\"cost must be one or two\");\n     \
    \   (cost == 1 ? p : q).push_back(space);\n    }\n    for (auto* a : {&p,&q})\
    \ {\n        std::sort(a->begin()+1, a->end(), std::greater<>{});\n        for\
    \ (std::size_t i=1; i<a->size(); ++i) (*a)[i] += (*a)[i-1];\n    }\n    std::optional<std::uint64_t>\
    \ best;\n    for (std::size_t j=0; j<q.size(); ++j) {\n        auto it = std::lower_bound(p.begin(),p.end(),target\
    \ - std::min(target,q[j]));\n        if (it == p.end()) continue;\n        std::uint64_t\
    \ c = static_cast<std::uint64_t>(it-p.begin()) + 2ULL*j;\n        if (!best ||\
    \ c < *best) best = c;\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTariffEviction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTariffEviction.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct EvictionItem { std::uint32_t space; unsigned\
    \ cost; };\ninline std::optional<std::uint64_t> minimum_two_tariff_eviction(std::span<const\
    \ EvictionItem> items, std::uint64_t target) {\n    if (items.size() >= std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"too many items\");\n    std::vector<std::uint64_t>\
    \ p{0}, q{0};\n    for (auto [space,cost] : items) {\n        if (cost != 1 &&\
    \ cost != 2) throw std::invalid_argument(\"cost must be one or two\");\n     \
    \   (cost == 1 ? p : q).push_back(space);\n    }\n    for (auto* a : {&p,&q})\
    \ {\n        std::sort(a->begin()+1, a->end(), std::greater<>{});\n        for\
    \ (std::size_t i=1; i<a->size(); ++i) (*a)[i] += (*a)[i-1];\n    }\n    std::optional<std::uint64_t>\
    \ best;\n    for (std::size_t j=0; j<q.size(); ++j) {\n        auto it = std::lower_bound(p.begin(),p.end(),target\
    \ - std::min(target,q[j]));\n        if (it == p.end()) continue;\n        std::uint64_t\
    \ c = static_cast<std::uint64_t>(it-p.begin()) + 2ULL*j;\n        if (!best ||\
    \ c < *best) best = c;\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoTariffEviction.hpp
  requiredBy:
  - tests/multiset_expansion_01.cpp
  timestamp: '2026-12-27 02:01:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoTariffEviction.hpp
layout: document
title: "\u4E8C\u7A2E\u985E\u306E\u524A\u9664\u8CBB\u7528\u3067\u5FC5\u8981\u306A\u7A7A\
  \u304D\u5BB9\u91CF\u3092\u78BA\u4FDD\u3059\u308B"
---

各アプリに解放容量と削除費用 1 または 2 が与えられる。一度削除したアプリを重ねて選べない。 合計で少なくとも $T$ を解放する削除費用の最小値を求める。

## API

`minimum_two_tariff_eviction(items, target)`。各 `EvictionItem` は `{容量, 費用}`。不可能なら `nullopt`、目標 0 は費用 0。費用が 1/2 以外なら `invalid_argument`。項目数・各容量は32ビット範囲。

~~~cpp
#include "daily/algorithm/TwoTariffEviction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<EvictionItem> apps{ {6,2}, {4,1}, {3,1} };
    assert(minimum_two_tariff_eviction(apps,7)==2);
}
~~~

## 正当性と計算量

費用別の採用個数が決まれば、各種類から容量の大きい順に取るのが最良。費用 2 の採用個数をすべて試す。費用 1 で追加すべき個数は、降順容量の累積和の二分探索で最小にできる。

項目数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
