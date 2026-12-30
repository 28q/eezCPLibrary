---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_15.cpp
    title: tests/sequence_transport/batch2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_15.cpp
    title: tests/sequence_transport/official2_15.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalStationLevelDifferences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalStationLevelDifferences.hpp
  bundledCode: "#line 2 \"daily/algorithm/IntervalStationLevelDifferences.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalStationLevelDifferences.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/IntervalStationLevelDifferences.hpp\"\
    \n#include <array>\n#include <utility>\n\nnamespace eez::daily {\nstruct StationDifferencePlan\
    \ { std::uint64_t score;std::vector<std::int32_t> level; };\ninline StationDifferencePlan\
    \ interval_station_level_differences(const std::vector<int>& p,const std::vector<std::pair<std::int32_t,std::int32_t>>&\
    \ bounds){\n    using namespace transport_detail;\n    Tree t(p);check(p.size()==bounds.size());\n\
    \    for(auto [a,b]:bounds)check(a<=b);\n    auto level=[&](int v,int x){return\
    \ x?bounds[v].second:bounds[v].first;};\n    auto diff=[](std::int32_t x,std::int32_t\
    \ y)->U{std::int64_t z=std::int64_t(x)-y;return U(z>=0?z:-z);};\n    std::vector<std::array<U,2>>\
    \ dp(t.n);std::vector<std::array<int,2>> pick(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;\n        for(int u:t.child[v])for(int i=0;i<2;++i){U a=dp[u][0]+diff(level(v,i),level(u,0)),b=dp[u][1]+diff(level(v,i),level(u,1));\n\
    \            pick[u][i]=b>a;dp[v][i]+=std::max(a,b);}\n    }\n    std::vector<int>\
    \ side(t.n);side[t.root]=dp[t.root][1]>dp[t.root][0];\n    StationDifferencePlan\
    \ plan{dp[t.root][side[t.root]],std::vector<std::int32_t>(t.n)};\n    for(int\
    \ v:t.order){if(v!=t.root)side[v]=pick[v][side[p[v]]];plan.level[v]=level(v,side[v]);}\n\
    \    return plan;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalStationLevelDifferences.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalStationLevelDifferences.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct StationDifferencePlan { std::uint64_t score;std::vector<std::int32_t>\
    \ level; };\ninline StationDifferencePlan interval_station_level_differences(const\
    \ std::vector<int>& p,const std::vector<std::pair<std::int32_t,std::int32_t>>&\
    \ bounds){\n    using namespace transport_detail;\n    Tree t(p);check(p.size()==bounds.size());\n\
    \    for(auto [a,b]:bounds)check(a<=b);\n    auto level=[&](int v,int x){return\
    \ x?bounds[v].second:bounds[v].first;};\n    auto diff=[](std::int32_t x,std::int32_t\
    \ y)->U{std::int64_t z=std::int64_t(x)-y;return U(z>=0?z:-z);};\n    std::vector<std::array<U,2>>\
    \ dp(t.n);std::vector<std::array<int,2>> pick(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;\n        for(int u:t.child[v])for(int i=0;i<2;++i){U a=dp[u][0]+diff(level(v,i),level(u,0)),b=dp[u][1]+diff(level(v,i),level(u,1));\n\
    \            pick[u][i]=b>a;dp[v][i]+=std::max(a,b);}\n    }\n    std::vector<int>\
    \ side(t.n);side[t.root]=dp[t.root][1]>dp[t.root][0];\n    StationDifferencePlan\
    \ plan{dp[t.root][side[t.root]],std::vector<std::int32_t>(t.n)};\n    for(int\
    \ v:t.order){if(v!=t.root)side[v]=pick[v][side[p[v]]];plan.level[v]=level(v,side[v]);}\n\
    \    return plan;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/IntervalStationLevelDifferences.hpp
  requiredBy:
  - tests/sequence_transport/official2_15.cpp
  - tests/sequence_transport/batch2_15.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntervalStationLevelDifferences.hpp
layout: document
title: "\u6728\u306E\u5404\u9802\u70B9\u306B\u533A\u9593\u5185\u5024\u3092\u5272\u308A\
  \u5F53\u3066\u308B\u96A3\u63A5\u7D76\u5BFE\u5DEE\u548C\u306E\u6700\u5927\u5316"
---

## 問題

木の各駅で許容整数区間から値を選び、隣接駅の値の絶対差の総和を最大化する。最大値と割当を求める。

## API

`interval_station_level_differences(parent, bounds)`。頂点ごとに `pair<int32_t,int32_t>` の閉区間を渡し、`{score,level}` を返す。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

他駅の値を全て固定すると一駅の寄与は絶対値の和で凸。各座標を順次いずれかの端点に寄せても総和は下がらない。親子で選んだ端点の二状態木 DP と復元で最適割当を得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IntervalStationLevelDifferences.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto plan=interval_station_level_differences({-1,0,0},{{0,2},{0,0},{3,3}});
    assert(plan.score==3 && plan.level.size()==3);
}
~~~
{% endraw %}
