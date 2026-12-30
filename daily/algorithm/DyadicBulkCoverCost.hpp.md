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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicBulkCoverCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicBulkCoverCost.hpp
  bundledCode: "#line 2 \"daily/algorithm/DyadicBulkCoverCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicBulkCoverCost.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> minimum_dyadic_cover_cost(std::span<const\
    \ std::uint32_t> prices, std::uint32_t need) {\n    if (prices.size()>32) throw\
    \ std::length_error(\"at most 32 denominations\");\n    if (!need) return 0;\n\
    \    if (prices.empty()) return std::nullopt;\n    using U = std::uint64_t;\n\
    \    std::vector<U> cost(prices.begin(),prices.end());\n    for (std::size_t i=1;\
    \ i<cost.size(); ++i) cost[i]=std::min(cost[i],2*cost[i-1]);\n    U rem = need,\
    \ paid=0, best=std::numeric_limits<U>::max();\n    for (std::size_t i=cost.size();\
    \ i-->0;) {\n        const U unit = U{1}<<i;\n        paid+=(rem/unit)*cost[i];\
    \ rem%=unit;\n        best=std::min(best,paid+(rem ? cost[i] : 0));\n    }\n \
    \   return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicBulkCoverCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicBulkCoverCost.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> minimum_dyadic_cover_cost(std::span<const\
    \ std::uint32_t> prices, std::uint32_t need) {\n    if (prices.size()>32) throw\
    \ std::length_error(\"at most 32 denominations\");\n    if (!need) return 0;\n\
    \    if (prices.empty()) return std::nullopt;\n    using U = std::uint64_t;\n\
    \    std::vector<U> cost(prices.begin(),prices.end());\n    for (std::size_t i=1;\
    \ i<cost.size(); ++i) cost[i]=std::min(cost[i],2*cost[i-1]);\n    U rem = need,\
    \ paid=0, best=std::numeric_limits<U>::max();\n    for (std::size_t i=cost.size();\
    \ i-->0;) {\n        const U unit = U{1}<<i;\n        paid+=(rem/unit)*cost[i];\
    \ rem%=unit;\n        best=std::min(best,paid+(rem ? cost[i] : 0));\n    }\n \
    \   return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DyadicBulkCoverCost.hpp
  requiredBy:
  - tests/multiset_expansion_01.cpp
  timestamp: '2026-12-27 02:01:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DyadicBulkCoverCost.hpp
layout: document
title: "\u30B5\u30A4\u30BA\u304C 2 \u306E\u51AA\u306E\u7121\u5236\u9650\u30CA\u30C3\
  \u30D7\u30B5\u30C3\u30AF\uFF08\u5FC5\u8981\u91CF\u4EE5\u4E0A\u306E\u6700\u5C0F\u8CBB\
  \u7528\uFF09"
---

種類 $i$ の要素はサイズ $2^i$、費用 $c_i$ で、任意個選べる。 サイズの合計を指定量以上にする最小費用を求める。

## API

`minimum_dyadic_cover_cost(prices, need)` は `optional<uint64_t>`。種類数 0 なら目標 0 にのみ 0 を返す。価格と目標は32ビット非負整数、種類数は最大32（超過は `length_error`）。

~~~cpp
#include "daily/algorithm/DyadicBulkCoverCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> prices{5,7,8};
    assert(minimum_dyadic_cover_cost(prices,3)==8);
}
~~~

## 正当性と計算量

$c_i$ を $\min(c_i,2c_{i-1})$ に前処理すると、下位を 2 個使うより 1 つ上の単位が高くならない。従って大きい単位から必要量を超えない最大個数まで確定できる。ただし超過購入して最適にする案もあり、残りをこの単位 1 個で覆って終了する価格を各桁で比較する。

種類数 $D$ に対して時間・追加空間とも $O(D)$。
