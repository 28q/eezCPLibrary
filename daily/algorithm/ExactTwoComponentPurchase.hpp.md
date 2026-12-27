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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactTwoComponentPurchase.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactTwoComponentPurchase.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExactTwoComponentPurchase.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactTwoComponentPurchase.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct TwoComponentPack{std::uint16_t a,b;std::uint32_t\
    \ cost;};\ninline std::optional<std::uint64_t> exact_two_component_purchase(std::span<const\
    \ TwoComponentPack> packs,std::uint16_t ra,std::uint16_t rb,std::size_t span_limit=2000000){\n\
    \    using U=std::uint64_t;using W=std::int64_t;if(!ra||!rb)throw std::invalid_argument(\"\
    positive ratio\");if(packs.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"pack count\");\n    std::vector<std::pair<W,std::uint32_t>>\
    \ p;U neg=0,pos=0;auto g=std::gcd(ra,rb);ra/=g;rb/=g;for(auto v:packs)if(v.a||v.b){W\
    \ d=W(v.a)*rb-W(v.b)*ra;U shift=U(d<0?-d:d);\n        if(shift>=span_limit ||\
    \ neg+pos>=span_limit-shift || neg+pos+shift>=U(std::numeric_limits<W>::max()))throw\
    \ std::length_error(\"deviation span\");\n        (d<0?neg:pos)+=shift;p.emplace_back(d,v.cost);}\n\
    \    auto n=std::size_t(neg+pos+1);if(n>span_limit)throw std::length_error(\"\
    deviation span\");constexpr U inf=std::numeric_limits<U>::max();std::vector<U>\
    \ dp(n,inf);\n    for(auto [d,c]:p){auto next=dp;auto base=std::size_t(W(neg)+d);next[base]=std::min<U>(next[base],c);for(std::size_t\
    \ i=0;i<n;++i)if(dp[i]!=inf){auto j=W(i)+d;if(j>=0&&U(j)<n)next[std::size_t(j)]=std::min(next[std::size_t(j)],dp[i]+c);}dp.swap(next);}\n\
    \    if(dp[neg]==inf)return std::nullopt;\n    return dp[neg];\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactTwoComponentPurchase.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactTwoComponentPurchase.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct TwoComponentPack{std::uint16_t a,b;std::uint32_t\
    \ cost;};\ninline std::optional<std::uint64_t> exact_two_component_purchase(std::span<const\
    \ TwoComponentPack> packs,std::uint16_t ra,std::uint16_t rb,std::size_t span_limit=2000000){\n\
    \    using U=std::uint64_t;using W=std::int64_t;if(!ra||!rb)throw std::invalid_argument(\"\
    positive ratio\");if(packs.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"pack count\");\n    std::vector<std::pair<W,std::uint32_t>>\
    \ p;U neg=0,pos=0;auto g=std::gcd(ra,rb);ra/=g;rb/=g;for(auto v:packs)if(v.a||v.b){W\
    \ d=W(v.a)*rb-W(v.b)*ra;U shift=U(d<0?-d:d);\n        if(shift>=span_limit ||\
    \ neg+pos>=span_limit-shift || neg+pos+shift>=U(std::numeric_limits<W>::max()))throw\
    \ std::length_error(\"deviation span\");\n        (d<0?neg:pos)+=shift;p.emplace_back(d,v.cost);}\n\
    \    auto n=std::size_t(neg+pos+1);if(n>span_limit)throw std::length_error(\"\
    deviation span\");constexpr U inf=std::numeric_limits<U>::max();std::vector<U>\
    \ dp(n,inf);\n    for(auto [d,c]:p){auto next=dp;auto base=std::size_t(W(neg)+d);next[base]=std::min<U>(next[base],c);for(std::size_t\
    \ i=0;i<n;++i)if(dp[i]!=inf){auto j=W(i)+d;if(j>=0&&U(j)<n)next[std::size_t(j)]=std::min(next[std::size_t(j)],dp[i]+c);}dp.swap(next);}\n\
    \    if(dp[neg]==inf)return std::nullopt;\n    return dp[neg];\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExactTwoComponentPurchase.hpp
  requiredBy:
  - tests/multiset_expansion_10_samples.cpp
  - tests/multiset_expansion_10.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactTwoComponentPurchase.hpp
layout: document
title: "\u4E8C\u8272\u306E\u6210\u5206\u6BD4\u3092\u53B3\u5BC6\u306B\u5408\u308F\u305B\
  \u3066\u8CFC\u5165\u8CBB\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

各セットは二色の顔料を非負量含み、購入価格がある。各セットは一度だけ使える。二成分量がともに正で指定した比率に一致するよう選ぶ。 実現できる最小購入額を返す。

## API

`exact_two_component_purchase(packs,ra,rb,span_limit=2000000)`。比の両項は正16ビット、セット量は各16ビット、価格は32ビット。合計偏差幅が上限を超すと `length_error`、不可は `nullopt`。

~~~cpp
#include "daily/algorithm/ExactTwoComponentPurchase.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<TwoComponentPack>a{ {2,0,4},{0,3,6},{4,6,12} }; assert(exact_two_component_purchase(a,2,3)==10);
}
~~~

## 正当性と計算量

各セットの偏差を $d_i=a_i r_b-b_i r_a$ とおく。少なくとも一つ正量のセットを選んで偏差和を0にすることと目標比が同値。空の選択をDPに入れず、各セットの開始状態と既存の偏差から足した状態を別表に緩和する。

偏差幅 $W=1+\sum_i |d_i|$ として時間 $O(NW)$、空間 $O(W)$。
