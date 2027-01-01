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
    path: tests/sequence_transport/batch2_39.cpp
    title: tests/sequence_transport/batch2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_39.cpp
    title: tests/sequence_transport/official2_39.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BestAdditionalServiceDepot.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestAdditionalServiceDepot.hpp
  bundledCode: "#line 2 \"daily/algorithm/BestAdditionalServiceDepot.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BestAdditionalServiceDepot.hpp.html\n\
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
    \ namespace eez::daily\n#line 6 \"daily/algorithm/BestAdditionalServiceDepot.hpp\"\
    \n\nnamespace eez::daily {\nstruct BestAdditionalServiceDepot {\n    struct Road{int\
    \ u,v;std::uint32_t length;};struct Plan{int station;std::int64_t radius;};\n\
    \    static std::optional<Plan> choose(int n,const std::vector<Road>& roads,const\
    \ std::vector<int>& existing) {\n        using namespace transport_detail;check(n>0);WeightedDigraph\
    \ g(n);\n        for(auto [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});g[v].push_back({u,w});}for(int\
    \ v:existing)check(v>=0&&v<n);\n        auto base=dijkstra(g,existing).dist;std::optional<Plan>best;\n\
    \        for(int c=0;c<n;++c){auto d=dijkstra(g,c).dist;std::int64_t radius=0;bool\
    \ ok=true;for(int v=0;v<n;++v){\n                if(base[v]&&(!d[v]||*base[v]<*d[v]))d[v]=base[v];\n\
    \                if(!d[v]){ok=false;break;}radius=std::max(radius,*d[v]);}\n \
    \           if(ok&&(!best||radius<best->radius))best=Plan{c,radius};}\n      \
    \  return best;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestAdditionalServiceDepot.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BestAdditionalServiceDepot.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/ShortestPath.hpp\"\n\
    #include <optional>\n\nnamespace eez::daily {\nstruct BestAdditionalServiceDepot\
    \ {\n    struct Road{int u,v;std::uint32_t length;};struct Plan{int station;std::int64_t\
    \ radius;};\n    static std::optional<Plan> choose(int n,const std::vector<Road>&\
    \ roads,const std::vector<int>& existing) {\n        using namespace transport_detail;check(n>0);WeightedDigraph\
    \ g(n);\n        for(auto [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});g[v].push_back({u,w});}for(int\
    \ v:existing)check(v>=0&&v<n);\n        auto base=dijkstra(g,existing).dist;std::optional<Plan>best;\n\
    \        for(int c=0;c<n;++c){auto d=dijkstra(g,c).dist;std::int64_t radius=0;bool\
    \ ok=true;for(int v=0;v<n;++v){\n                if(base[v]&&(!d[v]||*base[v]<*d[v]))d[v]=base[v];\n\
    \                if(!d[v]){ok=false;break;}radius=std::max(radius,*d[v]);}\n \
    \           if(ok&&(!best||radius<best->radius))best=Plan{c,radius};}\n      \
    \  return best;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: daily/algorithm/BestAdditionalServiceDepot.hpp
  requiredBy:
  - tests/sequence_transport/official2_39.cpp
  - tests/sequence_transport/batch2_39.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BestAdditionalServiceDepot.hpp
layout: document
title: "\u4E00\u62E0\u70B9\u8FFD\u52A0\u3067\u5168\u9802\u70B9\u304B\u3089\u6700\u8FD1\
  \u508D\u62E0\u70B9\u3078\u306E\u6700\u5927\u8DDD\u96E2\u3092\u6700\u5C0F\u5316"
---

## 問題

無向道路網と既存拠点が与えられる。一駅を拠点として追加し、各駅から最寄りの拠点への距離の最大値を最小化する。

## API

`BestAdditionalServiceDepot::choose(n,roads,existing)`。無向 `Road{u,v,length}`、料金は `uint32_t`。既存拠点への重複設置、既存集合が空の場合も許す。どの追加位置でも全駅を覆えない場合は `nullopt`。

## 計算量

時間 $O(N(N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

既存集合までの最短距離は全拠点を始点にした探索で得られる。新設候補を一つ固定し、各駅で既存距離と候補までの距離の小さい方を採用する。その最大値を全候補で比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BestAdditionalServiceDepot.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using F=BestAdditionalServiceDepot;
    std::vector<F::Road> r{{0,1,1},{1,2,1},{2,3,1}};
    auto z=F::choose(4,r,{0});
    assert(z && z->station==2 && z->radius==1);
}
~~~
{% endraw %}
