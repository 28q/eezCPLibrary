---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_01.cpp
    title: tests/sequence_transport/batch2_01.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_01.cpp
    title: tests/sequence_transport/official2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReciprocalDelayRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReciprocalDelayRoute.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReciprocalDelayRoute.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReciprocalDelayRoute.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ReciprocalDelayRoute.hpp\"\
    \n#include <cmath>\n#include <functional>\n#include <queue>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct ReciprocalDelayArc { int from,to; std::int32_t\
    \ base,delay; };\ninline std::vector<std::int64_t> reciprocal_delay_arrival(int\
    \ n,std::span<const ReciprocalDelayArc> arcs,int s,std::uint32_t start=0) {\n\
    \    using I=std::int64_t;\n    transport_detail::check(n>0 && 0<=s && s<n);\n\
    \    struct Edge {int to; I c,d,k;};\n    std::vector<std::vector<Edge>> adj(n);\n\
    \    for(auto [a,b,c,d]:arcs) {\n        transport_detail::check(0<=a && a<n &&\
    \ 0<=b && b<n && c>=0 && d>=0);\n        I k=static_cast<I>(std::sqrt(static_cast<double>(d)));\n\
    \        while((k+1)*(k+1)<=d) ++k;\n        while(k*k>d) --k;\n        adj[a].push_back({b,c,d,k});\n\
    \    }\n    using Item=std::pair<I,int>;\n    std::priority_queue<Item,std::vector<Item>,std::greater<>>\
    \ q;\n    std::vector<I> dist(n,-1);\n    dist[s]=start; q.push({start,s});\n\
    \    while(!q.empty()) {\n        auto [t,v]=q.top(); q.pop(); if(t!=dist[v])\
    \ continue;\n        for(auto [u,c,d,k]:adj[v]) {\n            I best=t+c+d/(t+1);\n\
    \            for(I x:{k,k+1}) if(x>t) best=std::min(best,x-1+c+d/x);\n       \
    \     if(dist[u]<0 || best<dist[u]) {dist[u]=best;q.push({best,u});}\n       \
    \ }\n    }\n    return dist;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReciprocalDelayRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReciprocalDelayRoute.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <cmath>\n#include <functional>\n\
    #include <queue>\n#include <utility>\n\nnamespace eez::daily {\nstruct ReciprocalDelayArc\
    \ { int from,to; std::int32_t base,delay; };\ninline std::vector<std::int64_t>\
    \ reciprocal_delay_arrival(int n,std::span<const ReciprocalDelayArc> arcs,int\
    \ s,std::uint32_t start=0) {\n    using I=std::int64_t;\n    transport_detail::check(n>0\
    \ && 0<=s && s<n);\n    struct Edge {int to; I c,d,k;};\n    std::vector<std::vector<Edge>>\
    \ adj(n);\n    for(auto [a,b,c,d]:arcs) {\n        transport_detail::check(0<=a\
    \ && a<n && 0<=b && b<n && c>=0 && d>=0);\n        I k=static_cast<I>(std::sqrt(static_cast<double>(d)));\n\
    \        while((k+1)*(k+1)<=d) ++k;\n        while(k*k>d) --k;\n        adj[a].push_back({b,c,d,k});\n\
    \    }\n    using Item=std::pair<I,int>;\n    std::priority_queue<Item,std::vector<Item>,std::greater<>>\
    \ q;\n    std::vector<I> dist(n,-1);\n    dist[s]=start; q.push({start,s});\n\
    \    while(!q.empty()) {\n        auto [t,v]=q.top(); q.pop(); if(t!=dist[v])\
    \ continue;\n        for(auto [u,c,d,k]:adj[v]) {\n            I best=t+c+d/(t+1);\n\
    \            for(I x:{k,k+1}) if(x>t) best=std::min(best,x-1+c+d/x);\n       \
    \     if(dist[u]<0 || best<dist[u]) {dist[u]=best;q.push({best,u});}\n       \
    \ }\n    }\n    return dist;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ReciprocalDelayRoute.hpp
  requiredBy:
  - tests/sequence_transport/batch2_01.cpp
  - tests/sequence_transport/official2_01.cpp
  timestamp: '2026-12-27 01:59:52+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReciprocalDelayRoute.hpp
layout: document
title: "\u5F85\u3064\u3068\u901A\u884C\u6642\u9593\u304C\u77ED\u304F\u306A\u308B\u9053\
  \u8DEF\u306E\u6700\u65E9\u5230\u7740"
---

## 問題

有向道を整数時刻 $t$ に発つと $c+\lfloor d/(t+1)\rfloor$ 時間かかる。各頂点で自由に待機できるとき、指定始点から各地点への最早到着時刻を求める。

対応する競技問題: [ABC204E](https://atcoder.jp/contests/abc204/tasks/abc204_e)。

## API

`reciprocal_delay_arrival(n,arcs,source,start=0)` は各駅の最早時刻、到達不能なら −1 を返す。各辺 `ReciprocalDelayArc{from,to,base,delay}` は有向で費用係数は非負の符号付き32ビット。`start` は非負の32ビット時刻。距離は符号付き64ビット。

## 計算量

$N$ 頂点、$M$ 辺に対し $O(N+M\log M)$ 時間、$O(N+M)$ 領域（整数は固定長）。

## なぜ正しいか

$x=t+1$ とし $k=\lfloor\sqrt d\rfloor$ とする。$x<k$ では $d/(x(x+1))\ge1$ なので $x+\lfloor d/x\rfloor$ は増えず、$x>k$ では差が1未満なので減らない。よって今すぐと $x=k,k+1$ のうち実行可能な候補を比較すればよい。早く着けば遅い到着を待って再現できるため Dijkstra 法の確定順が成り立つ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ReciprocalDelayRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<ReciprocalDelayArc> a{{0,1,2,3}};
    assert(reciprocal_delay_arrival(2,a,0)[1]==4);
}
~~~
{% endraw %}
