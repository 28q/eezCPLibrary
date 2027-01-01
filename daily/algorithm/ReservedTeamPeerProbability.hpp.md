---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_33.cpp
    title: tests/multiset_expansion_33.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_33_samples.cpp
    title: tests/multiset_expansion_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReservedTeamPeerProbability.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReservedTeamPeerProbability.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReservedTeamPeerProbability.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReservedTeamPeerProbability.hpp.html\n\
    #include <cmath>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::optional<long double> reserved_team_peer_probability(std::span<const\
    \ std::uint32_t> g,\n                                                        \
    \         std::size_t h, std::uint64_t team) {\n    using U = std::uint64_t;\n\
    \    if (g.size() > 1000000 || h >= g.size() || !g[h] || !team)\n        throw\
    \ std::invalid_argument(\"team\");\n    auto total = std::accumulate(g.begin(),\
    \ g.end(), U{});\n    if (team > total)\n        return std::nullopt;\n    U T\
    \ = total - 1, H = g[h] - 1, K = team - 1;\n    if (K > T - H)\n        return\
    \ 1.L;\n    if (H > K)\n        std::swap(H, K);\n    if (H > 1000000)\n     \
    \   throw std::length_error(\"exact ratio span\");\n    long double s = 0;\n \
    \   for (U i = 0; i < H; ++i)\n        s += std::log1p(-static_cast<long double>(K)\
    \ / (T - i));\n    return -std::expm1(s);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReservedTeamPeerProbability.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReservedTeamPeerProbability.hpp.html\n\
    #include <cmath>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::optional<long double> reserved_team_peer_probability(std::span<const\
    \ std::uint32_t> g,\n                                                        \
    \         std::size_t h, std::uint64_t team) {\n    using U = std::uint64_t;\n\
    \    if (g.size() > 1000000 || h >= g.size() || !g[h] || !team)\n        throw\
    \ std::invalid_argument(\"team\");\n    auto total = std::accumulate(g.begin(),\
    \ g.end(), U{});\n    if (team > total)\n        return std::nullopt;\n    U T\
    \ = total - 1, H = g[h] - 1, K = team - 1;\n    if (K > T - H)\n        return\
    \ 1.L;\n    if (H > K)\n        std::swap(H, K);\n    if (H > 1000000)\n     \
    \   throw std::length_error(\"exact ratio span\");\n    long double s = 0;\n \
    \   for (U i = 0; i < H; ++i)\n        s += std::log1p(-static_cast<long double>(K)\
    \ / (T - i));\n    return -std::expm1(s);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReservedTeamPeerProbability.hpp
  requiredBy:
  - tests/multiset_expansion_33.cpp
  - tests/multiset_expansion_33_samples.cpp
  timestamp: '2026-12-28 18:01:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReservedTeamPeerProbability.hpp
layout: document
title: "\u4E00\u8981\u7D20\u3092\u56FA\u5B9A\u3057\u305F\u975E\u5FA9\u5143\u62BD\u51FA\
  \u3067\u540C\u30E9\u30D9\u30EB\u306E\u5225\u8981\u7D20\u3092\u542B\u3080\u78BA\u7387"
---

指定の一人を確定し、残りは全員から一様に非復元抽出する。所属先別の人数と選抜人数を与える。 同所属の他の人を少なくとも一人選ぶ確率を返す。チームが組めなければ解なし。

## API

`reserved_team_peer_probability(groups,home,team)`。所属数100万以下、抽選数と同所属残数の小さい方100万以下。

~~~cpp
#include "daily/algorithm/ReservedTeamPeerProbability.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>g{2,2};auto z=reserved_team_peer_probability(g,0,2);assert(z && *z>0.3333L && *z<0.3334L);
}
~~~

## 正当性と計算量

補集合は残りの同所属者を一人も引かない事象。全残人数 $T$、同所属残人数 $H$、残席 $K$ に対し確率は $\binom{T-H}{K}/\binom{T}{K}$。$H$ と $K$ を交換しても同じなので短い側の積を対数で計算する。

所属数 $M$ で時間 $O(M+\min(H,K))$、空間 $O(1)$。long doubleによる数値計算。
