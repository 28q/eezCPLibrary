---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_08.cpp
    title: tests/multiset_expansion_08.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_08_samples.cpp
    title: tests/multiset_expansion_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OverlappingProductionStreams.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverlappingProductionStreams.hpp
  bundledCode: "#line 2 \"daily/algorithm/OverlappingProductionStreams.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OverlappingProductionStreams.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::optional<std::uint64_t> earliest_overlapping_production(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> types,std::uint64_t goal){\n    using\
    \ U=std::uint64_t;if(!goal)return 0;\n    std::vector<std::pair<std::uint32_t,std::uint32_t>>\
    \ a;for(auto [t,d]:types)if(t&&d)a.emplace_back(t,d);if(a.empty())return std::nullopt;\n\
    \    std::sort(a.begin(),a.end());std::vector<U> suffix(a.size()+1);for(std::size_t\
    \ i=a.size();i--;)suffix[i]=std::max<U>(a[i].second,suffix[i+1]);\n    const auto\
    \ mul=[&](U x,U y){return y && x>goal/y?goal:x*y;};\n    const auto plus=[&](U\
    \ x,U y){return x>=goal-y?goal:x+y;};\n    U left=1,fixed=0,remaining=goal;\n\
    \    auto chunk=[&](U r,U slope){U split=slope?std::min(r,fixed/slope):r;\n  \
    \      U nflat=split>=left?split-left+1:0;U sum=mul(fixed,nflat);\n        if(split<r){U\
    \ lo=std::max(left,split+1),count=r-lo+1;\n            U x=count,y=count-1;if(x%2)y/=2;else\
    \ x/=2;\n            sum=plus(sum,mul(slope,plus(mul(lo,count),mul(x,y))));}\n\
    \        return sum;};\n    for(std::size_t i=0;i<a.size();){U right=std::min<U>(a[i].first,goal),slope=suffix[i];U\
    \ produced=chunk(right,slope);\n        if(produced>=remaining){U l=left,r=right;while(l<r){U\
    \ m=l+(r-l)/2;if(chunk(m,slope)>=remaining)r=m;else l=m+1;}return l;}\n      \
    \  remaining-=produced;U stop=a[i].first;while(i<a.size()&&a[i].first==stop){fixed=std::max(fixed,U(a[i].first)*a[i].second);++i;}left=right+1;}\n\
    \    return left-1+(remaining-1)/fixed+1;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverlappingProductionStreams.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OverlappingProductionStreams.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::optional<std::uint64_t> earliest_overlapping_production(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> types,std::uint64_t goal){\n    using\
    \ U=std::uint64_t;if(!goal)return 0;\n    std::vector<std::pair<std::uint32_t,std::uint32_t>>\
    \ a;for(auto [t,d]:types)if(t&&d)a.emplace_back(t,d);if(a.empty())return std::nullopt;\n\
    \    std::sort(a.begin(),a.end());std::vector<U> suffix(a.size()+1);for(std::size_t\
    \ i=a.size();i--;)suffix[i]=std::max<U>(a[i].second,suffix[i+1]);\n    const auto\
    \ mul=[&](U x,U y){return y && x>goal/y?goal:x*y;};\n    const auto plus=[&](U\
    \ x,U y){return x>=goal-y?goal:x+y;};\n    U left=1,fixed=0,remaining=goal;\n\
    \    auto chunk=[&](U r,U slope){U split=slope?std::min(r,fixed/slope):r;\n  \
    \      U nflat=split>=left?split-left+1:0;U sum=mul(fixed,nflat);\n        if(split<r){U\
    \ lo=std::max(left,split+1),count=r-lo+1;\n            U x=count,y=count-1;if(x%2)y/=2;else\
    \ x/=2;\n            sum=plus(sum,mul(slope,plus(mul(lo,count),mul(x,y))));}\n\
    \        return sum;};\n    for(std::size_t i=0;i<a.size();){U right=std::min<U>(a[i].first,goal),slope=suffix[i];U\
    \ produced=chunk(right,slope);\n        if(produced>=remaining){U l=left,r=right;while(l<r){U\
    \ m=l+(r-l)/2;if(chunk(m,slope)>=remaining)r=m;else l=m+1;}return l;}\n      \
    \  remaining-=produced;U stop=a[i].first;while(i<a.size()&&a[i].first==stop){fixed=std::max(fixed,U(a[i].first)*a[i].second);++i;}left=right+1;}\n\
    \    return left-1+(remaining-1)/fixed+1;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OverlappingProductionStreams.hpp
  requiredBy:
  - tests/multiset_expansion_08_samples.cpp
  - tests/multiset_expansion_08.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OverlappingProductionStreams.hpp
layout: document
title: "\u6BCE\u65E5\u4E00\u3064\u751F\u7523\u5668\u3092\u8D77\u52D5\u3057\u3001\u6700\
  \u901F\u3067\u76EE\u6A19\u91CF\u306B\u5C4A\u304F"
---

各日一台を選んで起動する。種類 $(t,d)$ の生産器は起動日から $t$ 日間、毎日 $d$ 個ずつ独立して生産する。同じ種類を何台でも起動できる。 累計生産量が目標に届く最初の日数を求める。

## API

`earliest_overlapping_production(types,goal)`。寿命・日産は非負32ビット。目標は非負64ビット。目標0は0日、正目標に届かないなら `nullopt`。

~~~cpp
#include "daily/algorithm/OverlappingProductionStreams.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {1,9},{4,4} }; assert(earliest_overlapping_production(a,30)==3);
}
~~~

## 正当性と計算量

締切まで残り $s$ 日の起動は他の日に影響しないため、最適寄与は $\max_i d_i\min(t_i,s)$。寿命の昇順で区切ると各区間の寄与は、期限切れ型の最大総量 $C$ と未達型の最高日産 $D$ による $\max(C,Ds)$。切替点で分けて定数列と等差列を足せる。区間和を順に調べ、到達区間内だけ日数を二分探索する。

種類数 $N$、目標 $H$ に対し時間 $O(N\log N+\log H)$、空間 $O(N)$（正目標）。
