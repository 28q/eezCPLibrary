---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_09.cpp
    title: tests/multiset_expansion_09.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_09_samples.cpp
    title: tests/multiset_expansion_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactHalfSumCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactHalfSumCuts.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExactHalfSumCuts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactHalfSumCuts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ExactHalfSumPlan{std::size_t moves=0;std::vector<std::uint8_t>\
    \ per_item;};\ninline ExactHalfSumPlan exact_half_sum_cuts(std::span<const std::uint32_t>\
    \ input){\n    using U=std::uint64_t;using V=std::pair<U,U>;constexpr U base=U(1)<<33;\n\
    \    if(input.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    bag size\");\n    U sum=0;std::priority_queue<std::tuple<U,U,std::size_t>> heap;for(std::size_t\
    \ i=0;i<input.size();++i){sum+=input[i];if(input[i])heap.emplace(input[i],0,i);}\n\
    \    ExactHalfSumPlan plan{0,std::vector<std::uint8_t>(input.size())};V removed{},target{sum/2,(sum%2)*(base/2)};\n\
    \    while(removed<target){auto [w,f,i]=heap.top();heap.pop();auto a=w/2,b=(w%2)*(base/2)+f/2;removed.first+=a;removed.second+=b;\n\
    \        if(removed.second>=base){removed.second-=base;++removed.first;}heap.emplace(a,b,i);++plan.moves;++plan.per_item[i];}\n\
    \    return plan;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactHalfSumCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactHalfSumCuts.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ExactHalfSumPlan{std::size_t moves=0;std::vector<std::uint8_t>\
    \ per_item;};\ninline ExactHalfSumPlan exact_half_sum_cuts(std::span<const std::uint32_t>\
    \ input){\n    using U=std::uint64_t;using V=std::pair<U,U>;constexpr U base=U(1)<<33;\n\
    \    if(input.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error(\"\
    bag size\");\n    U sum=0;std::priority_queue<std::tuple<U,U,std::size_t>> heap;for(std::size_t\
    \ i=0;i<input.size();++i){sum+=input[i];if(input[i])heap.emplace(input[i],0,i);}\n\
    \    ExactHalfSumPlan plan{0,std::vector<std::uint8_t>(input.size())};V removed{},target{sum/2,(sum%2)*(base/2)};\n\
    \    while(removed<target){auto [w,f,i]=heap.top();heap.pop();auto a=w/2,b=(w%2)*(base/2)+f/2;removed.first+=a;removed.second+=b;\n\
    \        if(removed.second>=base){removed.second-=base;++removed.first;}heap.emplace(a,b,i);++plan.moves;++plan.per_item[i];}\n\
    \    return plan;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExactHalfSumCuts.hpp
  requiredBy:
  - tests/multiset_expansion_09_samples.cpp
  - tests/multiset_expansion_09.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactHalfSumCuts.hpp
layout: document
title: "\u8981\u7D20\u306E\u534A\u6E1B\u64CD\u4F5C\u3067\u7DCF\u548C\u3092\u521D\u671F\
  \u5024\u306E\u534A\u5206\u4EE5\u4E0B\u306B\u3059\u308B\u6700\u5C0F\u56DE\u6570"
---

非負整数列の要素を選んで正確に半分にする操作を繰り返す（小数も残る）。 総和を初期値の半分以下にする最少回数と各要素の切断回数を求める。

## API

`exact_half_sum_cuts(a)` の `moves, per_item`。値・要素数は非負32ビット。空・全零は0手。端数は通常の整数型で正確に扱う。

~~~cpp
#include "daily/algorithm/ExactHalfSumCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{5,19,8,1}; auto r=exact_half_sum_cuts(a); assert(r.moves==3 && r.per_item[1]==2);
}
~~~

## 正当性と計算量

一要素の削減量列は $a/2,a/4,\ldots$ と減少する。各列の次候補のうち最大を取ると、全削減量の上位を制約通りに取り出せる。正要素の個数を $m$ とすれば停止前の総和は $m/2$ より大きく、選ぶ最大要素は $1/2$ より大きい。よって32ビット初期値に対する分母は次の半減後でも $2^{33}$ 以下。整数部と固定小数部に分ければ浮動小数は不要。

時間 $O(N\log N)$、空間 $O(N)$。各正要素を一度ずつ半減すれば足りるので最適手数は $N$ 以下。
