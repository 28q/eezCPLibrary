---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_17.cpp
    title: tests/sequence_transport/batch2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_17.cpp
    title: tests/sequence_transport/official2_17.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OpposingShortestRoutesNoCollision.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OpposingShortestRoutesNoCollision.hpp
  bundledCode: "#line 2 \"daily/algorithm/OpposingShortestRoutesNoCollision.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OpposingShortestRoutesNoCollision.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OpposingShortestRoutesNoCollision.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct OpposingTripRoad{int u,v;std::uint32_t length;};\ninline std::uint32_t\
    \ opposing_shortest_routes_no_collision(int n,const std::vector<OpposingTripRoad>&\
    \ roads,int a,int b,std::uint32_t mod){\n    using namespace transport_detail;check(a>=0\
    \ && a<n && b>=0 && b<n && a!=b && mod>0);\n    using E=std::pair<int,std::uint32_t>;using\
    \ Q=std::pair<U,int>;\n    std::vector<std::vector<E>> g(n);for(auto[u,v,w]:roads){check(u>=0\
    \ && u<n && v>=0 && v<n && w>0);g[u].emplace_back(v,w);g[v].emplace_back(u,w);}\n\
    \    const U inf=std::numeric_limits<U>::max();\n    auto run=[&](int start){std::vector<U>d(n,inf),ways(n);std::priority_queue<Q,std::vector<Q>,std::greater<Q>>\
    \ q;d[start]=0;ways[start]=1%mod;q.emplace(0,start);\n        while(!q.empty()){auto\
    \ [dist,u]=q.top();q.pop();if(d[u]!=dist)continue;\n            for(auto[v,w]:g[u]){U\
    \ next=dist+w;if(next<d[v]){d[v]=next;ways[v]=ways[u];q.emplace(next,v);}else\
    \ if(next==d[v])ways[v]=(ways[v]+ways[u])%mod;}}\n        return std::pair{std::move(d),std::move(ways)};};\n\
    \    auto [da,wa]=run(a);if(da[b]==inf)return 0;auto [db,wb]=run(b);\n    U D=da[b],ans=wa[b]*wa[b]%mod;\n\
    \    auto exclude=[&](U count){count%=mod;U x=count*count%mod;ans=(ans+mod-x)%mod;};\n\
    \    for(int v=0;v<n;++v)if(da[v]!=inf && da[v]==db[v] && da[v]*2==D)exclude(wa[v]*wb[v]);\n\
    \    auto edge=[&](int u,int v,U w){if(da[u]>=D || db[v]>=D || w>D-da[u])return;\n\
    \        if(db[v]==D-da[u]-w && da[u]*2<D && db[v]*2<D)exclude(wa[u]*wb[v]);};\n\
    \    for(auto[u,v,w]:roads){edge(u,v,w);edge(v,u,w);}\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OpposingShortestRoutesNoCollision.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OpposingShortestRoutesNoCollision.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct OpposingTripRoad{int u,v;std::uint32_t\
    \ length;};\ninline std::uint32_t opposing_shortest_routes_no_collision(int n,const\
    \ std::vector<OpposingTripRoad>& roads,int a,int b,std::uint32_t mod){\n    using\
    \ namespace transport_detail;check(a>=0 && a<n && b>=0 && b<n && a!=b && mod>0);\n\
    \    using E=std::pair<int,std::uint32_t>;using Q=std::pair<U,int>;\n    std::vector<std::vector<E>>\
    \ g(n);for(auto[u,v,w]:roads){check(u>=0 && u<n && v>=0 && v<n && w>0);g[u].emplace_back(v,w);g[v].emplace_back(u,w);}\n\
    \    const U inf=std::numeric_limits<U>::max();\n    auto run=[&](int start){std::vector<U>d(n,inf),ways(n);std::priority_queue<Q,std::vector<Q>,std::greater<Q>>\
    \ q;d[start]=0;ways[start]=1%mod;q.emplace(0,start);\n        while(!q.empty()){auto\
    \ [dist,u]=q.top();q.pop();if(d[u]!=dist)continue;\n            for(auto[v,w]:g[u]){U\
    \ next=dist+w;if(next<d[v]){d[v]=next;ways[v]=ways[u];q.emplace(next,v);}else\
    \ if(next==d[v])ways[v]=(ways[v]+ways[u])%mod;}}\n        return std::pair{std::move(d),std::move(ways)};};\n\
    \    auto [da,wa]=run(a);if(da[b]==inf)return 0;auto [db,wb]=run(b);\n    U D=da[b],ans=wa[b]*wa[b]%mod;\n\
    \    auto exclude=[&](U count){count%=mod;U x=count*count%mod;ans=(ans+mod-x)%mod;};\n\
    \    for(int v=0;v<n;++v)if(da[v]!=inf && da[v]==db[v] && da[v]*2==D)exclude(wa[v]*wb[v]);\n\
    \    auto edge=[&](int u,int v,U w){if(da[u]>=D || db[v]>=D || w>D-da[u])return;\n\
    \        if(db[v]==D-da[u]-w && da[u]*2<D && db[v]*2<D)exclude(wa[u]*wb[v]);};\n\
    \    for(auto[u,v,w]:roads){edge(u,v,w);edge(v,u,w);}\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OpposingShortestRoutesNoCollision.hpp
  requiredBy:
  - tests/sequence_transport/official2_17.cpp
  - tests/sequence_transport/batch2_17.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OpposingShortestRoutesNoCollision.hpp
layout: document
title: "\u9006\u5411\u304D\u306B\u9032\u3080\u4E8C\u3064\u306E\u6700\u77ED\u8DEF\u304C\
  \u540C\u6642\u523B\u306B\u4EA4\u5DEE\u3057\u306A\u3044\u7D44\u6570"
---

## 問題

二地点から同時に互いの目的地へ向かう二人に対し、等速でそれぞれ最短路を歩いて駅でも道路の途中でも衝突しない経路対を数える。

## API

`opposing_shortest_routes_no_collision(n, roads, a, b, mod)`。互いに異なる出発駅、正の整数辺長、無向道路。平行道路は別の線路として扱う。到達不能は 0。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

最短路上では A からの距離が移動時間と一致するので、対向する二人が会うのは全長の半分の時刻だけ。各経路はちょうど一つの中点駅または中点を内部に持つ道路を通る。同じ中点を通る経路の本数を両端からの最短路数の積で数え、その二乗だけ全組数から引く。正の辺長により同距離辺の数え落としはない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OpposingShortestRoutesNoCollision.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(opposing_shortest_routes_no_collision(4,{{0,1,1},{1,3,1},{0,2,1},{2,3,1}},0,3,100)==2);
}
~~~
{% endraw %}
