---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_12.cpp
    title: tests/sequence_transport/batch2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_12.cpp
    title: tests/sequence_transport/official2_12.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepairOnlyOneShortestRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepairOnlyOneShortestRoute.hpp
  bundledCode: "#line 2 \"daily/algorithm/RepairOnlyOneShortestRoute.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RepairOnlyOneShortestRoute.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RepairOnlyOneShortestRoute.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct RepairableRouteEdge{int\
    \ a,b;bool open;};\nstruct RouteRepairPlan{std::vector<int>route;std::vector<std::pair<int,bool>>edits;};\n\
    inline std::optional<RouteRepairPlan> repair_only_one_shortest_route(int n,const\
    \ std::vector<RepairableRouteEdge>&road,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);int\
    \ m=size(road.size());std::vector<std::vector<std::pair<int,int>>>g(n);\n    for(int\
    \ i=0;i<m;++i){auto e=road[i];check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,i);g[e.b].emplace_back(e.a,i);}\n\
    \    std::vector<int>d(n,-1),q{s},saved(n,-1),last(n,-1);d[s]=saved[s]=0;\n  \
    \  for(std::size_t i=0;i<q.size();++i){int v=q[i];for(auto[w,id]:g[v]){\n    \
    \    if(d[w]<0){d[w]=d[v]+1;q.push_back(w);}int score=saved[v]+road[id].open;if(d[w]==d[v]+1&&score>saved[w]){saved[w]=score;last[w]=id;}}}\n\
    \    if(d[t]<0)return std::nullopt;\n    RouteRepairPlan r;std::vector<bool>on(m);for(int\
    \ v=t;v!=s;){int id=last[v];on[id]=true;r.route.push_back(id);auto e=road[id];v=e.a==v?e.b:e.a;}\n\
    \    std::reverse(r.route.begin(),r.route.end());for(int i=0;i<m;++i)if(on[i]!=road[i].open)r.edits.emplace_back(i,on[i]);return\
    \ r;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepairOnlyOneShortestRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepairOnlyOneShortestRoute.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct RepairableRouteEdge{int a,b;bool open;};\nstruct\
    \ RouteRepairPlan{std::vector<int>route;std::vector<std::pair<int,bool>>edits;};\n\
    inline std::optional<RouteRepairPlan> repair_only_one_shortest_route(int n,const\
    \ std::vector<RepairableRouteEdge>&road,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);int\
    \ m=size(road.size());std::vector<std::vector<std::pair<int,int>>>g(n);\n    for(int\
    \ i=0;i<m;++i){auto e=road[i];check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,i);g[e.b].emplace_back(e.a,i);}\n\
    \    std::vector<int>d(n,-1),q{s},saved(n,-1),last(n,-1);d[s]=saved[s]=0;\n  \
    \  for(std::size_t i=0;i<q.size();++i){int v=q[i];for(auto[w,id]:g[v]){\n    \
    \    if(d[w]<0){d[w]=d[v]+1;q.push_back(w);}int score=saved[v]+road[id].open;if(d[w]==d[v]+1&&score>saved[w]){saved[w]=score;last[w]=id;}}}\n\
    \    if(d[t]<0)return std::nullopt;\n    RouteRepairPlan r;std::vector<bool>on(m);for(int\
    \ v=t;v!=s;){int id=last[v];on[id]=true;r.route.push_back(id);auto e=road[id];v=e.a==v?e.b:e.a;}\n\
    \    std::reverse(r.route.begin(),r.route.end());for(int i=0;i<m;++i)if(on[i]!=road[i].open)r.edits.emplace_back(i,on[i]);return\
    \ r;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RepairOnlyOneShortestRoute.hpp
  requiredBy:
  - tests/sequence_transport/batch2_12.cpp
  - tests/sequence_transport/official2_12.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepairOnlyOneShortestRoute.hpp
layout: document
title: "\u6700\u77ED\u7D4C\u8DEF\u3060\u3051\u3092\u958B\u901A\u3055\u305B\u308B\u305F\
  \u3081\u306E\u6700\u5C11\u306E\u958B\u9589\u5207\u66FF\u3092\u69CB\u6210\u3059\u308B"
---

## 問題

無向辺の初期開閉状態に対し、元のグラフの最少辺数の道一本だけを開け残りを閉じる。必要な状態変更が最少の操作列。

## API

`repair_only_one_shortest_route(n, roads, s, t)`。`RepairableRouteEdge{a,b,open}` の `open` は真偽。`RouteRepairPlan{route,edits}` の `route` は順序付き辺 ID、`edits` は `(辺 ID,変更後の状態)`。到達不能は `nullopt`。

## 計算量

$N$ 都市・$M$ 道路で時間・空間 $O(N+M)$。

## なぜ正しいか

辺数最短路の長さ $L$ はどれを選んでも同じ。初めに開いている辺の数を $B$、選択経路内で開いている辺の数を $A$ とすると、開ける変更と閉める変更は合計 $L+B-2A$ 回。BFS の距離が一段増える辺だけの DAG で $A$ を最大化し、その経路上だけを開通状態に合わせればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RepairOnlyOneShortestRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=repair_only_one_shortest_route(3,{{0,1,true},{1,2,false},{0,2,false}},0,2);
    assert(p && p->route==std::vector<int>({2}) && p->edits.size()==2);
}
~~~
{% endraw %}
