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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RouteExcludingEveryShortestRoad.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RouteExcludingEveryShortestRoad.hpp
  bundledCode: "#line 2 \"daily/algorithm/RouteExcludingEveryShortestRoad.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RouteExcludingEveryShortestRoad.hpp.html\n\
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
    \ namespace eez::daily\n#line 6 \"daily/algorithm/RouteExcludingEveryShortestRoad.hpp\"\
    \n\nnamespace eez::daily {\nstruct RouteExcludingEveryShortestRoad {\n    struct\
    \ Arc{int u,v;std::uint32_t length;};struct Result{std::vector<int>removed;std::optional<std::int64_t>distance;};\n\
    \    static Result solve(int n,const std::vector<Arc>& arcs,int s,int t){\n  \
    \      using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);int m=size(arcs.size());WeightedDigraph\
    \ g(n),rev(n);\n        for(auto [u,v,w]:arcs){check(u>=0&&u<n&&v>=0&&v<n&&w>0);g[u].push_back({v,w});rev[v].push_back({u,w});}\n\
    \        auto a=dijkstra(g,s).dist;if(!a[t])return {{},std::nullopt};auto b=dijkstra(rev,t).dist;Result\
    \ r;WeightedDigraph keep(n);\n        for(int i=0;i<m;++i){auto [u,v,w]=arcs[i];if(a[u]&&b[v]&&*a[u]<=*a[t]&&w<=*a[t]-*a[u]&&*b[v]==*a[t]-*a[u]-w)r.removed.push_back(i);\n\
    \            else keep[u].push_back({v,w});}\n        r.distance=dijkstra(keep,s).dist[t];return\
    \ r;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RouteExcludingEveryShortestRoad.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RouteExcludingEveryShortestRoad.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/ShortestPath.hpp\"\n\
    #include <optional>\n\nnamespace eez::daily {\nstruct RouteExcludingEveryShortestRoad\
    \ {\n    struct Arc{int u,v;std::uint32_t length;};struct Result{std::vector<int>removed;std::optional<std::int64_t>distance;};\n\
    \    static Result solve(int n,const std::vector<Arc>& arcs,int s,int t){\n  \
    \      using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);int m=size(arcs.size());WeightedDigraph\
    \ g(n),rev(n);\n        for(auto [u,v,w]:arcs){check(u>=0&&u<n&&v>=0&&v<n&&w>0);g[u].push_back({v,w});rev[v].push_back({u,w});}\n\
    \        auto a=dijkstra(g,s).dist;if(!a[t])return {{},std::nullopt};auto b=dijkstra(rev,t).dist;Result\
    \ r;WeightedDigraph keep(n);\n        for(int i=0;i<m;++i){auto [u,v,w]=arcs[i];if(a[u]&&b[v]&&*a[u]<=*a[t]&&w<=*a[t]-*a[u]&&*b[v]==*a[t]-*a[u]-w)r.removed.push_back(i);\n\
    \            else keep[u].push_back({v,w});}\n        r.distance=dijkstra(keep,s).dist[t];return\
    \ r;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: daily/algorithm/RouteExcludingEveryShortestRoad.hpp
  requiredBy:
  - tests/sequence_transport/batch2_39.cpp
  - tests/sequence_transport/official2_39.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RouteExcludingEveryShortestRoad.hpp
layout: document
title: "\u3069\u306E\u6700\u77ED\u884C\u7A0B\u306E\u9053\u8DEF\u3082\u4F7F\u308F\u306A\
  \u3044\u6700\u77ED\u8FC2\u56DE\u8DEF"
---

## 問題

正の長さを持つ有向網が与えられる。指定駅間のどれかの最短路に使われる道路をすべて同時に外し、その後の最短距離を求める。

## API

`RouteExcludingEveryShortestRoad::solve(n,arcs,s,t)` は `{removed,distance}` を返す。`Arc{u,v,length}` は有向で長さは正の `uint32_t`。並列辺は入力番号で区別する。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

道路 $u\to v$ が最短路上にあるのは、始点から $u$ までと $v$ から終点までの最短距離に辺長を足した値が始終点の最短距離と一致するときに限る。辺長が正なのでこの連結に閉路は生じない。該当する全辺を一度に除いた網上で再び最短路を求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RouteExcludingEveryShortestRoad.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=RouteExcludingEveryShortestRoad;
    std::vector<A::Arc> e{{0,1,1},{1,2,1},{0,2,4}};
    auto r=A::solve(3,e,0,2);
    assert(r.removed.size()==2 && r.distance==4);
}
~~~
{% endraw %}
