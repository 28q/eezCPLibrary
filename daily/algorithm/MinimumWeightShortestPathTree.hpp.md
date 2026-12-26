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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWeightShortestPathTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumWeightShortestPathTree.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumWeightShortestPathTree.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWeightShortestPathTree.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MinimumWeightShortestPathTree.hpp\"\
    \n#include <functional>\n#include <optional>\n#include <queue>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct RouteTreeRoad{int a,b;std::uint32_t length;};\n\
    struct CheapestShortestTree{std::uint64_t weight;std::vector<int>parent_edge;};\n\
    inline std::optional<CheapestShortestTree> minimum_weight_shortest_path_tree(int\
    \ n,const std::vector<RouteTreeRoad>&roads,int capital){\n    using namespace\
    \ transport_detail;check(capital>=0&&capital<n);int m=size(roads.size());std::vector<std::vector<std::pair<int,int>>>g(n);\n\
    \    for(int i=0;i<m;++i){auto e=roads[i];check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n&&e.length);g[e.a].emplace_back(e.b,i);g[e.b].emplace_back(e.a,i);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \    std::vector<U>d(n,hi);CheapestShortestTree r{0,std::vector<int>(n,-1)};d[capital]=0;q.emplace(0,capital);while(!q.empty()){\n\
    \        auto[x,v]=q.top();q.pop();if(x!=d[v])continue;for(auto[w,id]:g[v]){U\
    \ val=x+roads[id].length;int old=r.parent_edge[w];\n            if(val<d[w]){d[w]=val;r.parent_edge[w]=id;q.emplace(val,w);}\n\
    \            else if(val==d[w]&&(old<0||std::pair(roads[id].length,id)<std::pair(roads[old].length,old)))r.parent_edge[w]=id;}}\n\
    \    for(int i=0;i<n;++i)if(i!=capital){int id=r.parent_edge[i];if(id<0)return\
    \ std::nullopt;r.weight+=roads[id].length;}\n    return r;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumWeightShortestPathTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWeightShortestPathTree.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <optional>\n\
    #include <queue>\n#include <utility>\n\nnamespace eez::daily {\nstruct RouteTreeRoad{int\
    \ a,b;std::uint32_t length;};\nstruct CheapestShortestTree{std::uint64_t weight;std::vector<int>parent_edge;};\n\
    inline std::optional<CheapestShortestTree> minimum_weight_shortest_path_tree(int\
    \ n,const std::vector<RouteTreeRoad>&roads,int capital){\n    using namespace\
    \ transport_detail;check(capital>=0&&capital<n);int m=size(roads.size());std::vector<std::vector<std::pair<int,int>>>g(n);\n\
    \    for(int i=0;i<m;++i){auto e=roads[i];check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n&&e.length);g[e.a].emplace_back(e.b,i);g[e.b].emplace_back(e.a,i);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \    std::vector<U>d(n,hi);CheapestShortestTree r{0,std::vector<int>(n,-1)};d[capital]=0;q.emplace(0,capital);while(!q.empty()){\n\
    \        auto[x,v]=q.top();q.pop();if(x!=d[v])continue;for(auto[w,id]:g[v]){U\
    \ val=x+roads[id].length;int old=r.parent_edge[w];\n            if(val<d[w]){d[w]=val;r.parent_edge[w]=id;q.emplace(val,w);}\n\
    \            else if(val==d[w]&&(old<0||std::pair(roads[id].length,id)<std::pair(roads[old].length,old)))r.parent_edge[w]=id;}}\n\
    \    for(int i=0;i<n;++i)if(i!=capital){int id=r.parent_edge[i];if(id<0)return\
    \ std::nullopt;r.weight+=roads[id].length;}\n    return r;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MinimumWeightShortestPathTree.hpp
  requiredBy:
  - tests/sequence_transport/batch2_12.cpp
  - tests/sequence_transport/official2_12.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumWeightShortestPathTree.hpp
layout: document
title: "\u5168\u90FD\u5E02\u3078\u306E\u6700\u77ED\u8DDD\u96E2\u3092\u4FDD\u5B58\u3059\
  \u308B\u6728\u306E\u5EFA\u8A2D\u8CBB\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

## 問題

路線費用が移動距離でも建設費でもある正重み無向網から、首都への全距離を保存した最安の辺部分集合を選ぶ。

## API

`minimum_weight_shortest_path_tree(n, roads, capital)`。`RouteTreeRoad{a,b,length}` は **正** の `uint32_t` 長。戻り値は `{weight, parent_edge}`、首都の辺は −1。同じ条件なら小さい辺 ID 優先。非連結なら `nullopt`。

## 計算量

$N$ 都市・$M$ 道路で時間 $O(N+M\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

最短路木で各非根頂点 $v$ の最後に使えるのは $d_u+w=d_v$ の辺だけ。正の辺長により、この条件を満たす辺を一つずつ選ぶだけで親へ進むたび距離が厳密に減り、必ず根へ届く。従って全体の和を最小化するには、各頂点の候補の最小重みを独立に選べばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumWeightShortestPathTree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=minimum_weight_shortest_path_tree(3,{{0,1,3},{0,2,5},{1,2,2}},0);
    assert(r && r->weight==5 && r->parent_edge[2]==2);
}
~~~
{% endraw %}
