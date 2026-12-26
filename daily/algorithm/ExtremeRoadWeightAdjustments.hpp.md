---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_11.cpp
    title: tests/sequence_transport/batch2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_11.cpp
    title: tests/sequence_transport/official2_11.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExtremeRoadWeightAdjustments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExtremeRoadWeightAdjustments.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExtremeRoadWeightAdjustments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExtremeRoadWeightAdjustments.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ExtremeRoadWeightAdjustments.hpp\"\
    \n#include <array>\n#include <functional>\n#include <optional>\n#include <queue>\n\
    #include <tuple>\n#include <utility>\n\nnamespace eez::daily {\nstruct ExtremeFareRoad{int\
    \ a,b;std::uint32_t weight;};\ninline std::vector<std::optional<std::uint64_t>>\
    \ extreme_road_weight_adjustments(int n,const std::vector<ExtremeFareRoad>&road,int\
    \ s){\n    using namespace transport_detail;check(s>=0&&s<n);std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto\
    \ e:road){\n        check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.weight);g[e.b].emplace_back(e.a,e.weight);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<std::array<U,4>>d(n,{hi,hi,hi,hi});using\
    \ S=std::tuple<U,int,int>;\n    std::priority_queue<S,std::vector<S>,std::greater<S>>q;d[s][0]=0;q.emplace(0,s,0);while(!q.empty()){\n\
    \        auto[x,v,mask]=q.top();q.pop();if(x!=d[v][mask])continue;\n        for(auto[w,fee]:g[v])for(int\
    \ use=0;use<4;++use)if(!(mask&use)){U extra=U(fee)*(1-(use&1)+((use>>1)&1));auto&curr=d[w][mask|use];\n\
    \            if(extra<=hi-x&&x+extra<curr){curr=x+extra;q.emplace(curr,w,mask|use);}}}\n\
    \    std::vector<std::optional<U>>r(n);for(int i=0;i<n;++i)if(d[i][3]!=hi)r[i]=d[i][3];\n\
    \    r[s]=0;return r;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExtremeRoadWeightAdjustments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExtremeRoadWeightAdjustments.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <functional>\n\
    #include <optional>\n#include <queue>\n#include <tuple>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct ExtremeFareRoad{int a,b;std::uint32_t weight;};\n\
    inline std::vector<std::optional<std::uint64_t>> extreme_road_weight_adjustments(int\
    \ n,const std::vector<ExtremeFareRoad>&road,int s){\n    using namespace transport_detail;check(s>=0&&s<n);std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto\
    \ e:road){\n        check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.weight);g[e.b].emplace_back(e.a,e.weight);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<std::array<U,4>>d(n,{hi,hi,hi,hi});using\
    \ S=std::tuple<U,int,int>;\n    std::priority_queue<S,std::vector<S>,std::greater<S>>q;d[s][0]=0;q.emplace(0,s,0);while(!q.empty()){\n\
    \        auto[x,v,mask]=q.top();q.pop();if(x!=d[v][mask])continue;\n        for(auto[w,fee]:g[v])for(int\
    \ use=0;use<4;++use)if(!(mask&use)){U extra=U(fee)*(1-(use&1)+((use>>1)&1));auto&curr=d[w][mask|use];\n\
    \            if(extra<=hi-x&&x+extra<curr){curr=x+extra;q.emplace(curr,w,mask|use);}}}\n\
    \    std::vector<std::optional<U>>r(n);for(int i=0;i<n;++i)if(d[i][3]!=hi)r[i]=d[i][3];\n\
    \    r[s]=0;return r;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ExtremeRoadWeightAdjustments.hpp
  requiredBy:
  - tests/sequence_transport/batch2_11.cpp
  - tests/sequence_transport/official2_11.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExtremeRoadWeightAdjustments.hpp
layout: document
title: "\u65C5\u7A0B\u306E\u6700\u91CD\u8FBA\u3092\u7121\u6599\u30FB\u6700\u8EFD\u8FBA\
  \u3092\u500D\u984D\u306B\u3057\u3066\u6700\u5B89\u5024\u3092\u6C42\u3081\u308B"
---

## 問題

旅程の辺重み合計から最大重みを引き最小重みを足した値が最小となる、各都市への歩道費用を返す。

## API

`extreme_road_weight_adjustments(n, edges, s)`。`ExtremeFareRoad{a,b,weight}` は無向、非負の `uint32_t`。各都市について `optional<uint64_t>` を返す。始点自身は空の旅程の 0 も選べる。

## 計算量

$N$ 地点、$M$ 道路で時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

固定した歩道では、任意の一回を無料にして別の一回を倍額にする（同じ通過に両方適用可）最良の選び方は、最大重みを引き、最小重みを足すもの。無料・倍額を使ったかの二ビットと都市で状態を作れば、各遷移は 0、元の重み、その二倍のどれかで全て非負。両方を使い切った最短距離が答えである。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExtremeRoadWeightAdjustments.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=extreme_road_weight_adjustments(3,{{0,1,2},{1,2,8}},0);
    assert(r[0]==0 && r[1]==2 && r[2]==4);
}
~~~
{% endraw %}
