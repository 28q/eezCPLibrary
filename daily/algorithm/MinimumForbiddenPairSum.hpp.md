---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_15.cpp
    title: tests/multiset_expansion_15.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_15_samples.cpp
    title: tests/multiset_expansion_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumForbiddenPairSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumForbiddenPairSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumForbiddenPairSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumForbiddenPairSum.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ForbiddenPairSumSelection{std::uint64_t sum=0;std::vector<std::pair<std::uint64_t,std::uint64_t>>\
    \ ranges;};\ninline ForbiddenPairSumSelection minimum_forbidden_pair_sum(std::uint32_t\
    \ n,std::uint32_t t){\n    using U=std::uint64_t;ForbiddenPairSumSelection a;auto\
    \ push=[&](U lo,U count){if(!count)return;U hi=lo+count-1,x=count,y=lo+hi;if(x%2==0)x/=2;else\
    \ y/=2;a.sum+=x*y;a.ranges.emplace_back(lo,hi);};\n    auto small=t<=1?n:std::min(n,t/2);push(1,small);push(t,n-small);return\
    \ a;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumForbiddenPairSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumForbiddenPairSum.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ForbiddenPairSumSelection{std::uint64_t sum=0;std::vector<std::pair<std::uint64_t,std::uint64_t>>\
    \ ranges;};\ninline ForbiddenPairSumSelection minimum_forbidden_pair_sum(std::uint32_t\
    \ n,std::uint32_t t){\n    using U=std::uint64_t;ForbiddenPairSumSelection a;auto\
    \ push=[&](U lo,U count){if(!count)return;U hi=lo+count-1,x=count,y=lo+hi;if(x%2==0)x/=2;else\
    \ y/=2;a.sum+=x*y;a.ranges.emplace_back(lo,hi);};\n    auto small=t<=1?n:std::min(n,t/2);push(1,small);push(t,n-small);return\
    \ a;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumForbiddenPairSum.hpp
  requiredBy:
  - tests/multiset_expansion_15.cpp
  - tests/multiset_expansion_15_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumForbiddenPairSum.hpp
layout: document
title: "\u9078\u3093\u3060\u4E8C\u6570\u306E\u548C\u304C\u7981\u6B62\u5024\u306B\u306A\
  \u3089\u306A\u3044\u3088\u3046\u306B\u76F8\u7570\u306A\u308B\u6B63\u6574\u6570\u3092\
  \u9078\u3073\u7DCF\u548C\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

相異なる正整数を $N$ 個作る。異なる二数の和が指定した $T$ と等しくならないことを要求する。 最小の和と、それを作る高々二本の連続整数区間を求める。

## API

`minimum_forbidden_pair_sum(n,t)`。$N,T$ は非負32ビット。結果は厳密64ビット合計と、選んだ整数の閉区間。

~~~cpp
#include "daily/algorithm/MinimumForbiddenPairSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=minimum_forbidden_pair_sum(4,5); assert(a.sum==14 && a.ranges.size()==2);
}
~~~

## 正当性と計算量

1以上 $T$ 未満では $x$ と $T-x$ が対をなし、片方しか使えない。各対からは小さい方に取り替えて損しない。偶数 $T$ の中央は同じ数を二度使わないため安全。従って小さい順に $1,\ldots,\lfloor T/2\rfloor$、不足分に $T,T+1,\ldots$ を選ぶ。$T\le1$ のときは全数安全。

時間 $O(1)$、空間 $O(1)$。
