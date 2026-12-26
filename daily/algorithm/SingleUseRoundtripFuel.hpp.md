---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_10.cpp
    title: tests/sequence_transport/batch2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_10.cpp
    title: tests/sequence_transport/official2_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleUseRoundtripFuel.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleUseRoundtripFuel.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleUseRoundtripFuel.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleUseRoundtripFuel.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SingleUseRoundtripFuel.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct FuelPackStop{std::uint32_t\
    \ position,price,liters;};\ninline std::optional<std::uint64_t> single_use_roundtrip_fuel(int\
    \ h,std::uint32_t target,const std::vector<FuelPackStop>&stations,\n    std::size_t\
    \ max_cells=1000000){\n    using namespace transport_detail;check(h>=0);int n=size(stations.size());std::uint32_t\
    \ previous=0;for(auto p:stations){check(previous<p.position&&p.position<target);previous=p.position;}\n\
    \    std::size_t side=std::size_t(h)+1;if(side>max_cells/side)throw std::length_error(\"\
    roundtrip fuel cells\");\n    constexpr U hi=std::numeric_limits<U>::max();auto\
    \ id=[side](std::size_t a,std::size_t b){return a*side+b;};\n    std::vector<U>dp(side*side,hi),next(dp);for(std::size_t\
    \ a=0;a<side;++a)dp[id(a,a)]=0;\n    for(int j=n;j>=0;--j){FuelPackStop p=j==n?FuelPackStop{target,0,0}:stations[j];auto\
    \ outer=j?stations[j-1].position:0u;\n        auto gap=p.position-outer;if(gap>static_cast<unsigned>(h))return\
    \ std::nullopt;\n        std::fill(next.begin(),next.end(),hi);\n        for(std::size_t\
    \ a=gap;a<side;++a){auto left=a-gap;auto charged=std::size_t(std::min<U>(h,U(left)+p.liters));\n\
    \            for(std::size_t z=0;z<side;++z){auto plain=dp[id(left,z)];\n    \
    \            if(z>=gap){auto&v=next[id(a,z-gap)];v=std::min(v,plain);auto paid=dp[id(charged,z)];if(paid!=hi)v=std::min(v,paid+p.price);}\n\
    \                auto ret=std::size_t(std::min<U>(h,U(z)+p.liters));if(plain!=hi&&ret>=gap){auto&v=next[id(a,ret-gap)];v=std::min(v,plain+p.price);}}}\n\
    \        dp.swap(next);}\n    auto best=*std::min_element(dp.begin()+id(h,0),dp.end());if(best==hi)return\
    \ std::nullopt;\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleUseRoundtripFuel.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleUseRoundtripFuel.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct FuelPackStop{std::uint32_t position,price,liters;};\ninline std::optional<std::uint64_t>\
    \ single_use_roundtrip_fuel(int h,std::uint32_t target,const std::vector<FuelPackStop>&stations,\n\
    \    std::size_t max_cells=1000000){\n    using namespace transport_detail;check(h>=0);int\
    \ n=size(stations.size());std::uint32_t previous=0;for(auto p:stations){check(previous<p.position&&p.position<target);previous=p.position;}\n\
    \    std::size_t side=std::size_t(h)+1;if(side>max_cells/side)throw std::length_error(\"\
    roundtrip fuel cells\");\n    constexpr U hi=std::numeric_limits<U>::max();auto\
    \ id=[side](std::size_t a,std::size_t b){return a*side+b;};\n    std::vector<U>dp(side*side,hi),next(dp);for(std::size_t\
    \ a=0;a<side;++a)dp[id(a,a)]=0;\n    for(int j=n;j>=0;--j){FuelPackStop p=j==n?FuelPackStop{target,0,0}:stations[j];auto\
    \ outer=j?stations[j-1].position:0u;\n        auto gap=p.position-outer;if(gap>static_cast<unsigned>(h))return\
    \ std::nullopt;\n        std::fill(next.begin(),next.end(),hi);\n        for(std::size_t\
    \ a=gap;a<side;++a){auto left=a-gap;auto charged=std::size_t(std::min<U>(h,U(left)+p.liters));\n\
    \            for(std::size_t z=0;z<side;++z){auto plain=dp[id(left,z)];\n    \
    \            if(z>=gap){auto&v=next[id(a,z-gap)];v=std::min(v,plain);auto paid=dp[id(charged,z)];if(paid!=hi)v=std::min(v,paid+p.price);}\n\
    \                auto ret=std::size_t(std::min<U>(h,U(z)+p.liters));if(plain!=hi&&ret>=gap){auto&v=next[id(a,ret-gap)];v=std::min(v,plain+p.price);}}}\n\
    \        dp.swap(next);}\n    auto best=*std::min_element(dp.begin()+id(h,0),dp.end());if(best==hi)return\
    \ std::nullopt;\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SingleUseRoundtripFuel.hpp
  requiredBy:
  - tests/sequence_transport/batch2_10.cpp
  - tests/sequence_transport/official2_10.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleUseRoundtripFuel.hpp
layout: document
title: "\u5F80\u5FA9\u3092\u901A\u3057\u3066\u4E00\u5EA6\u3060\u3051\u4F7F\u3048\u308B\
  \u7D66\u6CB9\u5238\u3067\u6700\u5C0F\u8CBB\u7528\u306E\u5F80\u5FA9\u3092\u4F5C\u308B"
---

## 問題

容量Hで一直線上の終点へ往復し、途中の各スタンドで一度しか買えない燃料パックを適切な方向で購入する最小費用。

## API

`single_use_roundtrip_fuel(h, target, stations, max_cells=1000000)`。`FuelPackStop{position,price,liters}` は座標順で、すべて $0<x<target$。タンクは初め満タン、給油後は容量で切り詰める。容量は非負整数。片側 DP 表が `max_cells` を超えれば `length_error`。

## 計算量

$N$ スタンドに対し時間 $O((N+1)(H+1)^2)$、空間 $O((H+1)^2+N)$。スタンドや容量 0 を許す。

## なぜ正しいか

折り返し地点では行き・帰りの燃料が同じで費用 0。そこから外側へ区間を一つずつ伸ばす。外側の出発残量を固定すると、内側駅に着いた時の残量は距離を引いた値。内側駅で買わない・往路で買う・復路で買うの三つを別々に選び、既知の内側往復表から帰路をつなぐ。この三択がスタンド一回制約を漏れなく重複なく表す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleUseRoundtripFuel.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(single_use_roundtrip_fuel(6,4,{{2,5,2}})==5);
    assert(!single_use_roundtrip_fuel(5,4,{}));
}
~~~
{% endraw %}
