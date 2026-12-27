---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_13.cpp
    title: tests/multiset_expansion_13.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_13_samples.cpp
    title: tests/multiset_expansion_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairFloorQuotientSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairFloorQuotientSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/PairFloorQuotientSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairFloorQuotientSum.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <numeric>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ pair_floor_quotient_sum(std::span<const std::uint32_t> a){\n    if(a.size()>1000000)throw\
    \ std::length_error(\"bag size\");\n    std::uint32_t v=0;for(auto x:a){if(!x||x>1000000)throw\
    \ std::invalid_argument(\"values 1..1000000\");v=std::max(v,x);}\n    std::vector<std::uint32_t>\
    \ pref(v+2);for(auto x:a)++pref[x+1];std::partial_sum(pref.begin(),pref.end(),pref.begin());std::uint64_t\
    \ ans=0;\n    for(std::uint32_t d=1;d<=v;++d){std::uint64_t f=pref[d+1]-pref[d];if(!f)continue;ans+=f*(f-1)/2;\n\
    \        for(auto l=d;l<=v;l+=d)ans+=f*(l/d)*(pref[std::min(v+1,l+d)]-pref[l+(l==d)]);}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairFloorQuotientSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairFloorQuotientSum.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <numeric>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ pair_floor_quotient_sum(std::span<const std::uint32_t> a){\n    if(a.size()>1000000)throw\
    \ std::length_error(\"bag size\");\n    std::uint32_t v=0;for(auto x:a){if(!x||x>1000000)throw\
    \ std::invalid_argument(\"values 1..1000000\");v=std::max(v,x);}\n    std::vector<std::uint32_t>\
    \ pref(v+2);for(auto x:a)++pref[x+1];std::partial_sum(pref.begin(),pref.end(),pref.begin());std::uint64_t\
    \ ans=0;\n    for(std::uint32_t d=1;d<=v;++d){std::uint64_t f=pref[d+1]-pref[d];if(!f)continue;ans+=f*(f-1)/2;\n\
    \        for(auto l=d;l<=v;l+=d)ans+=f*(l/d)*(pref[std::min(v+1,l+d)]-pref[l+(l==d)]);}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairFloorQuotientSum.hpp
  requiredBy:
  - tests/multiset_expansion_13_samples.cpp
  - tests/multiset_expansion_13.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairFloorQuotientSum.hpp
layout: document
title: "\u5168\u3066\u306E\u7570\u306A\u308B\u6DFB\u5B57\u5BFE\u306B\u3064\u3044\u3066\
  \u5927\u304D\u3044\u5024\u3092\u5C0F\u3055\u3044\u5024\u3067\u5272\u3063\u305F\u6574\
  \u6570\u5546\u306E\u7DCF\u548C\u3092\u6C42\u3081\u308B"
---

正整数の列 $A$ が与えられる。相異なる添字の無順序対ごとに大きい値を小さい値で割り、小数点以下を切り捨てる。 得られた商の総和を求める。

## API

`pair_floor_quotient_sum(a)`。要素は正で100万以下、要素数100万以下。空列は0。

~~~cpp
#include "daily/algorithm/PairFloorQuotientSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,2,5}; assert(pair_floor_quotient_sum(a)==5);
}
~~~

## 正当性と計算量

小さい値 $d$ を固定する。商 $k$ となる大きい値の区間 $[kd,(k+1)d)$ の個数を度数の累積和で数え、$d$ の出現数と $k$ を掛ける。同値対だけは異なる添字を2つ選ぶ組合せとして別計上する。

最大値 $V$、個数 $N$ として時間 $O(N+V\log(V+2))$、空間 $O(V)$。
