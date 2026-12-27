---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_10.cpp
    title: tests/multiset_expansion_10.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_10_samples.cpp
    title: tests/multiset_expansion_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StableGapBridges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StableGapBridges.hpp
  bundledCode: "#line 2 \"daily/algorithm/StableGapBridges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StableGapBridges.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct StableGapBridges{std::size_t\
    \ groups;std::vector<std::tuple<std::int64_t,std::int64_t,std::uint64_t>> bridged;};\n\
    inline StableGapBridges stable_gap_bridges(std::span<const std::int64_t> values,std::uint64_t\
    \ d,std::uint64_t k){\n    if(!d)throw std::invalid_argument(\"positive neighbor\
    \ bound\");\n    std::vector<std::int64_t>a(values.begin(),values.end());std::sort(a.begin(),a.end());std::vector<std::pair<std::uint64_t,std::size_t>>\
    \ cost;\n    for(std::size_t i=1;i<a.size();++i){auto g=std::uint64_t(a[i])-std::uint64_t(a[i-1]);if(g>d)cost.emplace_back((g-1)/d,i);}\n\
    \    StableGapBridges out{cost.size()+(!a.empty()),{}};std::sort(cost.begin(),cost.end());for(auto\
    \ [c,i]:cost){if(c>k)break;k-=c;--out.groups;out.bridged.emplace_back(a[i-1],a[i],c);}return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StableGapBridges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StableGapBridges.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct StableGapBridges{std::size_t\
    \ groups;std::vector<std::tuple<std::int64_t,std::int64_t,std::uint64_t>> bridged;};\n\
    inline StableGapBridges stable_gap_bridges(std::span<const std::int64_t> values,std::uint64_t\
    \ d,std::uint64_t k){\n    if(!d)throw std::invalid_argument(\"positive neighbor\
    \ bound\");\n    std::vector<std::int64_t>a(values.begin(),values.end());std::sort(a.begin(),a.end());std::vector<std::pair<std::uint64_t,std::size_t>>\
    \ cost;\n    for(std::size_t i=1;i<a.size();++i){auto g=std::uint64_t(a[i])-std::uint64_t(a[i-1]);if(g>d)cost.emplace_back((g-1)/d,i);}\n\
    \    StableGapBridges out{cost.size()+(!a.empty()),{}};std::sort(cost.begin(),cost.end());for(auto\
    \ [c,i]:cost){if(c>k)break;k-=c;--out.groups;out.bridged.emplace_back(a[i-1],a[i],c);}return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StableGapBridges.hpp
  requiredBy:
  - tests/multiset_expansion_10.cpp
  - tests/multiset_expansion_10_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StableGapBridges.hpp
layout: document
title: "\u88DC\u52A9\u306E\u6570\u3092\u633F\u5165\u3057\u5024\u304C\u9023\u306A\u308B\
  \u73ED\u6570\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

整数を昇順に並べ、値の差が $D$ を超える隣り合う品は違う班に置く。好きな整数を高々 $K$ 個挿入してよい。 最少班数と、それを達成するのに埋めるギャップを返す。

## API

`stable_gap_bridges(a,d,k)`。元値は符号付き64ビット、上限差 $D$ は正64ビット。結果の `bridged` は元の隣接値対とその間の必要挿入個数。空の袋は0班。

~~~cpp
#include "daily/algorithm/StableGapBridges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t>a{1,10,18}; auto r=stable_gap_bridges(a,3,2); assert(r.groups==2 && r.bridged.size()==1);
}
~~~

## 正当性と計算量

幅 $g>D$ の切れ目を埋めるのに必要十分な個数は $\lfloor(g-1)/D\rfloor$。他の切れ目に影響せず一つ埋めるごとに班数が1減るので、費用の小さい順に予算内で買う。

時間 $O(N\log N)$、空間 $O(N)$。
