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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MovableHubStops.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovableHubStops.hpp
  bundledCode: "#line 2 \"daily/algorithm/MovableHubStops.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MovableHubStops.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MovableHubStops.hpp\"\
    \n#include <queue>\n#include <utility>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ movable_hub_stops(int n,std::span<const std::pair<int,int>> edges,\n       \
    \                                   std::span<const int> loose,int s,int t) {\n\
    \    auto valid=[&](int v){return 0<=v && v<n;};\n    transport_detail::check(valid(s)\
    \ && valid(t)); std::vector<std::vector<int>> adj(n);\n    for(auto [a,b]:edges)\
    \ {transport_detail::check(valid(a)&&valid(b));adj[a].push_back(b);adj[b].push_back(a);}\n\
    \    for(int v:loose) transport_detail::check(valid(v));\n    auto bfs=[&](int\
    \ u){\n        std::vector<int> d(n,n);std::queue<int> q;d[u]=0;q.push(u);\n \
    \       while(!q.empty()){int v=q.front();q.pop();for(int w:adj[v])if(d[w]==n){d[w]=d[v]+1;q.push(w);}}\n\
    \        return d;\n    };\n    auto a=bfs(s),b=bfs(t);int da=n,db=n;\n    for(int\
    \ v:loose) {if(a[v]<n) da=std::min(da,a[v]+1);if(b[v]<n) db=std::min(db,b[v]+1);}\n\
    \    std::vector<int> ans(n);\n    for(int i=0;i<n;++i) {\n        auto walk=static_cast<std::int64_t>(std::min(a[i],da))+std::min(b[i],db);\n\
    \        ans[i]=static_cast<int>(std::min<std::int64_t>(a[t],walk));\n       \
    \ if(ans[i]==n) ans[i]=-1;\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovableHubStops.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MovableHubStops.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n#include <utility>\n\n\
    namespace eez::daily {\ninline std::vector<int> movable_hub_stops(int n,std::span<const\
    \ std::pair<int,int>> edges,\n                                          std::span<const\
    \ int> loose,int s,int t) {\n    auto valid=[&](int v){return 0<=v && v<n;};\n\
    \    transport_detail::check(valid(s) && valid(t)); std::vector<std::vector<int>>\
    \ adj(n);\n    for(auto [a,b]:edges) {transport_detail::check(valid(a)&&valid(b));adj[a].push_back(b);adj[b].push_back(a);}\n\
    \    for(int v:loose) transport_detail::check(valid(v));\n    auto bfs=[&](int\
    \ u){\n        std::vector<int> d(n,n);std::queue<int> q;d[u]=0;q.push(u);\n \
    \       while(!q.empty()){int v=q.front();q.pop();for(int w:adj[v])if(d[w]==n){d[w]=d[v]+1;q.push(w);}}\n\
    \        return d;\n    };\n    auto a=bfs(s),b=bfs(t);int da=n,db=n;\n    for(int\
    \ v:loose) {if(a[v]<n) da=std::min(da,a[v]+1);if(b[v]<n) db=std::min(db,b[v]+1);}\n\
    \    std::vector<int> ans(n);\n    for(int i=0;i<n;++i) {\n        auto walk=static_cast<std::int64_t>(std::min(a[i],da))+std::min(b[i],db);\n\
    \        ans[i]=static_cast<int>(std::min<std::int64_t>(a[t],walk));\n       \
    \ if(ans[i]==n) ans[i]=-1;\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MovableHubStops.hpp
  requiredBy:
  - tests/sequence_transport/batch2_01.cpp
  - tests/sequence_transport/official2_01.cpp
  timestamp: '2026-12-27 01:59:52+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MovableHubStops.hpp
layout: document
title: "\u672A\u5B9A\u7AEF\u70B9\u3092\u4E00\u9802\u70B9\u306B\u307E\u3068\u3081\u3066\
  \u8FFD\u52A0\u3057\u305F\u30B0\u30E9\u30D5\u306E\u5168\u5019\u88DC\u6700\u77ED\u8DDD\
  \u96E2"
---

## 問題

無向交通網と、片方の駅だけが決まっている路線のリストが与えられる。未定端点をすべて同じ候補駅に置いたとき、始点から終点への最少移動回数を全候補駅について求める。

対応する競技問題: [ABC257F](https://atcoder.jp/contests/abc257/tasks/abc257_f)。

## API

`movable_hub_stops(n,edges,loose,s,t)` の `loose` は未定路線の固定端。既存辺も追加辺も無向・長さ1。0始まりの全候補駅について距離を返し、到達不能は −1。多重辺と自己ループ可。

## 計算量

$O(N+M+K)$ 時間・領域。$K$ は未定路線数。

## なぜ正しいか

候補駅 $i$ を通らない経路は元の交通網に含まれる。$i$ を通る単純路では、$i$ までの区間において追加辺は高々最後の1本だけ、$i$ から先でも最初の1本だけ。両側の選択を独立に最小化でき、結合が歩道になっても有効な到達距離上界を与える。2回の BFS で全候補に必要な距離がそろう。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MovableHubStops.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> roads{{0,1},{3,4}};
    std::vector<int> loose{1,3};
    assert(movable_hub_stops(5,roads,loose,0,4)==std::vector<int>({2,3,4,3,2}));
}
~~~
{% endraw %}
