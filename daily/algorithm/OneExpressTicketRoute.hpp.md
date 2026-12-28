---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_40.cpp
    title: tests/sequence_transport/batch2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_40.cpp
    title: tests/sequence_transport/official2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneExpressTicketRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneExpressTicketRoute.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneExpressTicketRoute.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneExpressTicketRoute.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/ShortestPath.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n#line\
    \ 4 \"daily/graph/ShortestPath.hpp\"\n#include <cstddef>\n#line 6 \"daily/graph/ShortestPath.hpp\"\
    \n#include <deque>\n#include <functional>\n#line 9 \"daily/graph/ShortestPath.hpp\"\
    \n#include <optional>\n#include <queue>\n#line 12 \"daily/graph/ShortestPath.hpp\"\
    \n#include <utility>\n#line 14 \"daily/graph/ShortestPath.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct WeightedArc { int to; std::int64_t cost; };\nusing WeightedDigraph\
    \ = std::vector<std::vector<WeightedArc>>;\nstruct ShortestPaths {\n    std::vector<std::optional<std::int64_t>>\
    \ dist;\n    std::vector<int> parent; // -1 at sources and unreachable vertices\n\
    \    std::vector<int> path(int to) const {\n        if (!dist.at(to)) return {};\n\
    \        std::vector<int> vs;\n        for (int v = to; v != -1; v = parent[v])\
    \ vs.push_back(v);\n        std::reverse(vs.begin(), vs.end()); return vs;\n \
    \   }\n};\n\ninline ShortestPaths bfs(const std::vector<std::vector<int>>& g,\
    \ const std::vector<int>& sources) {\n    ShortestPaths r; r.dist.resize(g.size());\
    \ r.parent.assign(g.size(), -1);\n    std::queue<int> q;\n    for (int s : sources)\
    \ if (!r.dist.at(s)) { r.dist[s] = 0; q.push(s); }\n    while (!q.empty()) {\n\
    \        int v = q.front(); q.pop();\n        for (int u : g[v]) if (!r.dist.at(u))\
    \ {\n            r.dist[u] = *r.dist[v]+1; r.parent[u] = v; q.push(u);\n     \
    \   }\n    }\n    return r;\n}\ninline ShortestPaths bfs(const std::vector<std::vector<int>>&\
    \ g, int source) {\n    return bfs(g, std::vector<int>{source});\n}\n\nnamespace\
    \ shortest_path_detail {\nusing Item = std::pair<std::int64_t,int>;\ntemplate<class\
    \ Push, class Pop, class Empty>\nShortestPaths search(const WeightedDigraph& g,\
    \ const std::vector<int>& sources,\n                     bool binary, Push push,\
    \ Pop pop, Empty empty) {\n    ShortestPaths r; r.dist.resize(g.size()); r.parent.assign(g.size(),\
    \ -1);\n    for (int s : sources) if (!r.dist.at(s)) { r.dist[s] = 0; push(Item{0,s},\
    \ 0); }\n    while (!empty()) {\n        auto [d,v] = pop();\n        if (d !=\
    \ *r.dist[v]) continue;\n        for (auto [w,c] : g[v]) {\n            auto&\
    \ best = r.dist.at(w);\n            if (c < 0 || (binary && c > 1)) throw std::invalid_argument(\"\
    edge cost\");\n            if (c > std::numeric_limits<std::int64_t>::max() -\
    \ d) continue;\n            if (!best || d+c < *best) {\n                best\
    \ = d+c; r.parent[w] = v; push(Item{*best,w}, c);\n            }\n        }\n\
    \    }\n    return r;\n}\n} // namespace shortest_path_detail\n\ninline ShortestPaths\
    \ dijkstra(const WeightedDigraph& g, const std::vector<int>& sources) {\n    using\
    \ namespace shortest_path_detail;\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n    return search(g, sources, false, [&](Item x, auto){q.push(x);},\n  \
    \                [&]{auto x = q.top(); q.pop(); return x;}, [&]{return q.empty();});\n\
    }\ninline ShortestPaths dijkstra(const WeightedDigraph& g, int source) {\n   \
    \ return dijkstra(g, std::vector<int>{source});\n}\ninline ShortestPaths zero_one_bfs(const\
    \ WeightedDigraph& g, const std::vector<int>& sources) {\n    using namespace\
    \ shortest_path_detail;\n    std::deque<Item> q;\n    return search(g, sources,\
    \ true, [&](Item x, auto c){if (c) q.push_back(x); else q.push_front(x);},\n \
    \                 [&]{auto x = q.front(); q.pop_front(); return x;}, [&]{return\
    \ q.empty();});\n}\ninline ShortestPaths zero_one_bfs(const WeightedDigraph& g,\
    \ int source) {\n    return zero_one_bfs(g, std::vector<int>{source});\n}\n} //\
    \ namespace eez::daily\n#line 5 \"daily/algorithm/OneExpressTicketRoute.hpp\"\n\
    \nnamespace eez::daily {\nstruct OneExpressTicketRoute {\n    struct Edge {int\
    \ u,v;std::uint32_t time;};\n    struct Result {std::uint64_t time;std::vector<int>\
    \ stations;int ticket,board;};\n    static std::optional<Result> shortest(int\
    \ n,const std::vector<Edge>& common,const std::vector<Edge>& express,int s,int\
    \ t) {\n        using transport_detail::check;using U=std::uint64_t;\n       \
    \ auto legal=[n](int v){return 0<=v && v<n;};check(legal(s)&&legal(t));WeightedDigraph\
    \ g(n);\n        for(auto [u,v,w]:common){check(legal(u)&&legal(v));g[u].push_back({v,w});g[v].push_back({u,w});}\n\
    \        auto a=dijkstra(g,s),b=dijkstra(g,t);int num=transport_detail::size(express.size());\n\
    \        U inf=std::numeric_limits<U>::max(),best=a.dist[t]?static_cast<U>(*a.dist[t]):inf;\n\
    \        int ticket=-1,board=-1,exit=-1;\n        for(int j=0;j<num;++j){\n  \
    \          auto [u,v,w]=express[j];check(legal(u)&&legal(v));\n            for(int\
    \ k=0;k<2;++k){\n                if(a.dist[u] && b.dist[v]){\n               \
    \     U cost=static_cast<U>(*a.dist[u])+static_cast<U>(*b.dist[v]);\n        \
    \            if(w<=inf-cost && cost+w<best){best=cost+w;ticket=j;board=u;exit=v;}\n\
    \                }\n                std::swap(u,v);\n            }\n        }\n\
    \        if(best==inf)return std::nullopt;\n        if(ticket<0)return Result{best,a.path(t),-1,-1};\n\
    \        auto path=a.path(board),end=b.path(exit);path.insert(path.end(),end.rbegin(),end.rend());\n\
    \        return Result{best,std::move(path),ticket,board};\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneExpressTicketRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneExpressTicketRoute.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/ShortestPath.hpp\"\n\
    \nnamespace eez::daily {\nstruct OneExpressTicketRoute {\n    struct Edge {int\
    \ u,v;std::uint32_t time;};\n    struct Result {std::uint64_t time;std::vector<int>\
    \ stations;int ticket,board;};\n    static std::optional<Result> shortest(int\
    \ n,const std::vector<Edge>& common,const std::vector<Edge>& express,int s,int\
    \ t) {\n        using transport_detail::check;using U=std::uint64_t;\n       \
    \ auto legal=[n](int v){return 0<=v && v<n;};check(legal(s)&&legal(t));WeightedDigraph\
    \ g(n);\n        for(auto [u,v,w]:common){check(legal(u)&&legal(v));g[u].push_back({v,w});g[v].push_back({u,w});}\n\
    \        auto a=dijkstra(g,s),b=dijkstra(g,t);int num=transport_detail::size(express.size());\n\
    \        U inf=std::numeric_limits<U>::max(),best=a.dist[t]?static_cast<U>(*a.dist[t]):inf;\n\
    \        int ticket=-1,board=-1,exit=-1;\n        for(int j=0;j<num;++j){\n  \
    \          auto [u,v,w]=express[j];check(legal(u)&&legal(v));\n            for(int\
    \ k=0;k<2;++k){\n                if(a.dist[u] && b.dist[v]){\n               \
    \     U cost=static_cast<U>(*a.dist[u])+static_cast<U>(*b.dist[v]);\n        \
    \            if(w<=inf-cost && cost+w<best){best=cost+w;ticket=j;board=u;exit=v;}\n\
    \                }\n                std::swap(u,v);\n            }\n        }\n\
    \        if(best==inf)return std::nullopt;\n        if(ticket<0)return Result{best,a.path(t),-1,-1};\n\
    \        auto path=a.path(board),end=b.path(exit);path.insert(path.end(),end.rbegin(),end.rend());\n\
    \        return Result{best,std::move(path),ticket,board};\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: daily/algorithm/OneExpressTicketRoute.hpp
  requiredBy:
  - tests/sequence_transport/batch2_40.cpp
  - tests/sequence_transport/official2_40.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneExpressTicketRoute.hpp
layout: document
title: "\u666E\u901A\u8DEF\u7DDA\u3068\u4E00\u56DE\u9650\u308A\u306E\u7279\u6025\u5238\
  \u3067\u6700\u77ED\u884C\u7A0B\u3092\u5FA9\u5143"
---

## 問題

普通の無向路線と、一回だけ利用できる別の特急路線群が与えられる。最速行程と、乗ったなら特急の乗車駅を求める。

## API

`shortest(n, common, express, s, t)`。両路線群の `Edge{u,v,time}` は双方向、非負整数。到着不能は `nullopt`。`Result{time,stations,ticket,board}` の後ろ二つは使用した特急の入力番号と乗車駅（未使用は −1）。同着は普通路線のみを優先する。

## 計算量

普通辺 $M$、特急辺 $K$ に対し時間 $O((N+M)\log(N+M)+K)$、空間 $O(N+M)$（出力を含む）。

## なぜ正しいか

特急を使う行程は、その前後の普通路線の部分と一本の特急で構成される。始点・終点からの普通路線最短距離で、各特急を両向きに試し、普通路線だけの候補と比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneExpressTicketRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=OneExpressTicketRoute;
    auto r=P::shortest(3,{{0,1,8},{1,2,8}},{{0,2,3}},0,2);
    assert(r && r->time==3 && r->board==0 && r->stations.size()==2);
}
~~~
{% endraw %}
