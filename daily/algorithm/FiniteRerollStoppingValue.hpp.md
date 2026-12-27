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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteRerollStoppingValue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiniteRerollStoppingValue.hpp
  bundledCode: "#line 2 \"daily/algorithm/FiniteRerollStoppingValue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteRerollStoppingValue.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<long double> finite_reroll_values(std::vector<std::int32_t>\
    \ scores,std::size_t throws){\n    if(scores.empty())throw std::invalid_argument(\"\
    nonempty die\");\n    std::sort(scores.begin(),scores.end());std::vector<long\
    \ double> suffix(scores.size()+1);for(auto i=scores.size();i;--i)suffix[i-1]=suffix[i]+scores[i-1];\n\
    \    std::vector<long double> value;value.reserve(throws);if(!throws)return value;value.push_back(suffix[0]/scores.size());\n\
    \    while(value.size()<throws){auto v=value.back();auto k=std::size_t(std::upper_bound(scores.begin(),scores.end(),v)-scores.begin());value.push_back((v*k+suffix[k])/scores.size());}\n\
    \    return value;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiniteRerollStoppingValue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteRerollStoppingValue.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<long double> finite_reroll_values(std::vector<std::int32_t>\
    \ scores,std::size_t throws){\n    if(scores.empty())throw std::invalid_argument(\"\
    nonempty die\");\n    std::sort(scores.begin(),scores.end());std::vector<long\
    \ double> suffix(scores.size()+1);for(auto i=scores.size();i;--i)suffix[i-1]=suffix[i]+scores[i-1];\n\
    \    std::vector<long double> value;value.reserve(throws);if(!throws)return value;value.push_back(suffix[0]/scores.size());\n\
    \    while(value.size()<throws){auto v=value.back();auto k=std::size_t(std::upper_bound(scores.begin(),scores.end(),v)-scores.begin());value.push_back((v*k+suffix[k])/scores.size());}\n\
    \    return value;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FiniteRerollStoppingValue.hpp
  requiredBy:
  - tests/multiset_expansion_13.cpp
  - tests/multiset_expansion_13_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FiniteRerollStoppingValue.hpp
layout: document
title: "\u6B8B\u308A\u306E\u632F\u308A\u76F4\u3057\u3092\u5931\u3046\u4EE3\u308F\u308A\
  \u306B\u51FA\u76EE\u3092\u78BA\u5B9A\u3067\u304D\u308B\u30B2\u30FC\u30E0\u306E\u6700\
  \u9069\u671F\u5F85\u5F97\u70B9\u3092\u6C42\u3081\u308B"
---

同じ確率で選ばれる面得点の列と、ダイスを振れる最大回数がある。各回の出目を見て確定するか、捨ててもう一度振るか選ぶ。最後の出目は確定させる。 最適な停止方針の期待得点と、残り回数ごとの継続価値を返す。

## API

`finite_reroll_values(scores,throws)` の要素 $i$ はあと $i+1$ 回振れるときの価値。面は非空の符号付き32ビット、回数0なら空。重複面は確率の重みになる。Kick Start「Lucky Dip」のように初回の抽選後に $K$ 回引き直せる場合は、最大試行数を $K+1$ とする。

~~~cpp
#include "daily/algorithm/FiniteRerollStoppingValue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=finite_reroll_values({1,2,3,4,5,6},2); assert(v.size()==2 && v[0]==3.5L && v[1]==4.25L);
}
~~~

## 正当性と計算量

一回の価値は平均。あと $k$ 回振れるとき各面で、確定した得点と残り $k-1$ 回の期待値の大きい方を選ぶ。整列した面のうち継続値以下の範囲は上限検索でき、残りの得点和は累積和で求まる。

面数 $F$、回数 $T$ として時間 $O((F+T)\log(F+2))$、空間 $O(F+T)$。
