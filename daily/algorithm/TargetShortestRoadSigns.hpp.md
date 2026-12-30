---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_03.cpp
    title: tests/sequence_transport/batch2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_03.cpp
    title: tests/sequence_transport/official2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TargetShortestRoadSigns.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetShortestRoadSigns.hpp
  bundledCode: "#line 2 \"daily/algorithm/TargetShortestRoadSigns.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TargetShortestRoadSigns.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TargetShortestRoadSigns.hpp\"\
    \n#include <optional>\n#include <queue>\n#include <functional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct AdjustableRoad { int u,v; std::uint32_t fare;\
    \ };\ninline std::optional<std::vector<std::uint64_t>> fit_shortest_road_length(int\
    \ n,std::span<const AdjustableRoad>roads,int s,int t,std::uint32_t target){\n\
    \    using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);\n    int\
    \ m=size(roads.size());U high=U(target)+1;std::vector<U>w;std::vector<std::vector<std::pair<int,int>>>g(n);\n\
    \    for(int i=0;i<m;++i){auto [u,v,c]=roads[i];check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,i});g[v].push_back({u,i});w.push_back(c?U(c):high);}\n\
    \    auto dist=[&](){using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \        std::vector<U>d(n,high);d[s]=0;q.emplace(0,s);while(!q.empty()){auto\
    \ [v,u]=q.top();q.pop();\n            if(v!=d[u])continue;\n            if(u==t)break;\n\
    \            for(auto [z,id]:g[u])if(v+w[id]<d[z]){d[z]=v+w[id];q.emplace(d[z],z);}}\n\
    \        return d[t];};\n    auto first=dist();if(first<target)return {};if(first==target)return\
    \ w;\n    for(int i=0;i<m;++i)if(!roads[i].fare){w[i]=1;auto d=dist();if(d<=target){w[i]+=U(target)-d;return\
    \ w;}}\n    return {};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetShortestRoadSigns.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TargetShortestRoadSigns.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <queue>\n\
    #include <functional>\n#include <utility>\n\nnamespace eez::daily {\nstruct AdjustableRoad\
    \ { int u,v; std::uint32_t fare; };\ninline std::optional<std::vector<std::uint64_t>>\
    \ fit_shortest_road_length(int n,std::span<const AdjustableRoad>roads,int s,int\
    \ t,std::uint32_t target){\n    using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);\n\
    \    int m=size(roads.size());U high=U(target)+1;std::vector<U>w;std::vector<std::vector<std::pair<int,int>>>g(n);\n\
    \    for(int i=0;i<m;++i){auto [u,v,c]=roads[i];check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,i});g[v].push_back({u,i});w.push_back(c?U(c):high);}\n\
    \    auto dist=[&](){using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \        std::vector<U>d(n,high);d[s]=0;q.emplace(0,s);while(!q.empty()){auto\
    \ [v,u]=q.top();q.pop();\n            if(v!=d[u])continue;\n            if(u==t)break;\n\
    \            for(auto [z,id]:g[u])if(v+w[id]<d[z]){d[z]=v+w[id];q.emplace(d[z],z);}}\n\
    \        return d[t];};\n    auto first=dist();if(first<target)return {};if(first==target)return\
    \ w;\n    for(int i=0;i<m;++i)if(!roads[i].fare){w[i]=1;auto d=dist();if(d<=target){w[i]+=U(target)-d;return\
    \ w;}}\n    return {};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TargetShortestRoadSigns.hpp
  requiredBy:
  - tests/sequence_transport/official2_03.cpp
  - tests/sequence_transport/batch2_03.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TargetShortestRoadSigns.hpp
layout: document
title: "\u91CD\u307F\u672A\u5B9A\u8FBA\u306B\u6574\u6570\u91CD\u307F\u3092\u5272\u308A\
  \u5F53\u3066\u3066\u6307\u5B9A\u6700\u77ED\u8DDD\u96E2\u3092\u5B9F\u73FE\u3059\u308B\
  \u69CB\u6210"
---

## 問題

複数の重み未定の正重み道路に整数料金を設定し、最短距離を指定値に一致させる。

## API

`fit_shortest_road_length(n,roads,s,t,target)`。`AdjustableRoad{u,v,fare}` の `fare=0` が未設定、正値は固定。`target` は `uint32_t`。返り値の各料金は元の辺順、追加料金は $1$ から $target+1$。到達不能・実現不能は `nullopt`。

## 計算量

未設定辺数を $K$ として時間 $O((K+1)(N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

全未設定辺を目標値より高くしてから、一つずつ料金を 1 に下げる。初めて最短距離が目標以下になったとき、それ以前の経路はすべて目標より長い。したがって目標以下の全経路は今回の辺を通る。正料金なので最短路は単純であり、この辺の料金に不足分を加えると最短距離がちょうど目標になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TargetShortestRoadSigns.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<AdjustableRoad> e{{0,1,0},{1,2,3},{0,2,9}};
    auto w=fit_shortest_road_length(3,e,0,2,7);assert(w && (*w)[0]==4);
}
~~~
{% endraw %}
