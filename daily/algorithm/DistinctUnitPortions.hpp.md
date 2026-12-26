---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_03.cpp
    title: tests/multiset_expansion_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctUnitPortions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctUnitPortions.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistinctUnitPortions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctUnitPortions.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,std::uint64_t>>\
    \ distinct_unit_portions(std::uint64_t total,std::uint64_t unit){\n    if(!unit)throw\
    \ std::invalid_argument(\"zero unit\");\n    if(total%unit)return std::nullopt;\n\
    \    using U=std::uint64_t;const U units=total/unit;\n    // sqrt(2*(2^64-1))\
    \ < 2^33.\n    U lo=0,hi=std::min<U>(units,U(1)<<33);\n    auto factors=[](U k){return\
    \ k%2?std::pair{k,k/2+1}:std::pair{k/2,k+1};};\n    while(lo<hi){U m=lo+(hi-lo+1)/2;auto\
    \ [a,b]=factors(m);if(a<=units/b)lo=m;else hi=m-1;}\n    if(!lo)return std::pair<U,U>{0,0};\n\
    \    auto [a,b]=factors(lo-1);return std::pair<U,U>{lo,(units-a*b)*unit};\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctUnitPortions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctUnitPortions.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,std::uint64_t>>\
    \ distinct_unit_portions(std::uint64_t total,std::uint64_t unit){\n    if(!unit)throw\
    \ std::invalid_argument(\"zero unit\");\n    if(total%unit)return std::nullopt;\n\
    \    using U=std::uint64_t;const U units=total/unit;\n    // sqrt(2*(2^64-1))\
    \ < 2^33.\n    U lo=0,hi=std::min<U>(units,U(1)<<33);\n    auto factors=[](U k){return\
    \ k%2?std::pair{k,k/2+1}:std::pair{k/2,k+1};};\n    while(lo<hi){U m=lo+(hi-lo+1)/2;auto\
    \ [a,b]=factors(m);if(a<=units/b)lo=m;else hi=m-1;}\n    if(!lo)return std::pair<U,U>{0,0};\n\
    \    auto [a,b]=factors(lo-1);return std::pair<U,U>{lo,(units-a*b)*unit};\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctUnitPortions.hpp
  requiredBy:
  - tests/multiset_expansion_03.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctUnitPortions.hpp
layout: document
title: "\u5168\u91CF\u3092\u76F8\u7570\u306A\u308B\u5358\u4F4D\u500D\u6570\u306B\u5206\
  \u3051\u3066\u500B\u6570\u3092\u6700\u5927\u306B\u3059\u308B"
---

総量 $S$ を、互いに異なる正の $U$ の倍数に分ける。 合計がちょうど $S$ となる最大個数とその簡潔な分割表現を返す。

## API

`distinct_unit_portions(total,unit)` の結果は `(count,last)`。先頭 $count-1$ 項は $U,2U,\ldots$、末項だけ `last`。単位で割れなければ `nullopt`、総量 0 は空分割、単位 0 は不正。

~~~cpp
#include "daily/algorithm/DistinctUnitPortions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=distinct_unit_portions(28,2); assert(p && p->first==4 && p->second==16);
}
~~~

## 正当性と計算量

$k$ 個の相異なる正の単位数の和は少なくとも $k(k+1)/2$。逆にこの量以上なら余剰を最大の項に足せばよい。積を取る前に偶数の因子を半分にし、除算でしきい値を判定する。

時間 $O(\log(S+2))$、追加空間 $O(1)$。
