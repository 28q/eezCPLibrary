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
    path: tests/sequence_transport/batch2_42.cpp
    title: tests/sequence_transport/batch2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_42.cpp
    title: tests/sequence_transport/official2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RegrowingCropsDailyReturnRadius.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RegrowingCropsDailyReturnRadius.hpp
  bundledCode: "#line 2 \"daily/algorithm/RegrowingCropsDailyReturnRadius.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RegrowingCropsDailyReturnRadius.hpp.html\n\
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
    \ namespace eez::daily\n#line 5 \"daily/algorithm/RegrowingCropsDailyReturnRadius.hpp\"\
    \n\nnamespace eez::daily {\nstruct RegrowingCropsDailyReturnRadius {\n    struct\
    \ Road{int a,b;std::uint32_t length;};\n    static std::optional<std::uint64_t>\
    \ minimum(int n,const std::vector<Road>& roads,int home,const std::vector<int>&\
    \ crops,\n                                                 std::uint32_t k,std::uint32_t\
    \ days){\n        using transport_detail::check;auto legal=[n](int v){return v>=0&&v<n;};check(legal(home)&&k>0);\n\
    \        WeightedDigraph g(n);for(auto[a,b,w]:roads){check(legal(a)&&legal(b));g[a].push_back({b,w});g[b].push_back({a,w});}\n\
    \        std::vector<bool> seen(n);for(int v:crops){check(legal(v)&&!seen[v]);seen[v]=true;}\n\
    \        if(!days)return 0;\n        auto d=dijkstra(g,home);std::vector<std::uint64_t>\
    \ dist;for(int v:crops)if(d.dist[v])dist.push_back(*d.dist[v]);\n        auto\
    \ want=std::min(k,days);if(dist.size()<want)return std::nullopt;\n        std::sort(dist.begin(),dist.end());return\
    \ 2*dist[want-1];\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RegrowingCropsDailyReturnRadius.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RegrowingCropsDailyReturnRadius.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/ShortestPath.hpp\"\n\
    \nnamespace eez::daily {\nstruct RegrowingCropsDailyReturnRadius {\n    struct\
    \ Road{int a,b;std::uint32_t length;};\n    static std::optional<std::uint64_t>\
    \ minimum(int n,const std::vector<Road>& roads,int home,const std::vector<int>&\
    \ crops,\n                                                 std::uint32_t k,std::uint32_t\
    \ days){\n        using transport_detail::check;auto legal=[n](int v){return v>=0&&v<n;};check(legal(home)&&k>0);\n\
    \        WeightedDigraph g(n);for(auto[a,b,w]:roads){check(legal(a)&&legal(b));g[a].push_back({b,w});g[b].push_back({a,w});}\n\
    \        std::vector<bool> seen(n);for(int v:crops){check(legal(v)&&!seen[v]);seen[v]=true;}\n\
    \        if(!days)return 0;\n        auto d=dijkstra(g,home);std::vector<std::uint64_t>\
    \ dist;for(int v:crops)if(d.dist[v])dist.push_back(*d.dist[v]);\n        auto\
    \ want=std::min(k,days);if(dist.size()<want)return std::nullopt;\n        std::sort(dist.begin(),dist.end());return\
    \ 2*dist[want-1];\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: daily/algorithm/RegrowingCropsDailyReturnRadius.hpp
  requiredBy:
  - tests/sequence_transport/official2_42.cpp
  - tests/sequence_transport/batch2_42.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RegrowingCropsDailyReturnRadius.hpp
layout: document
title: "\u518D\u8A2A\u9593\u9694\u5236\u7D04\u4ED8\u304D\u5404\u6642\u523B\u4E00\u6307\
  \u5B9A\u70B9\u8A2A\u554F\u306E\u6700\u5927\u5F80\u5FA9\u8DDD\u96E2\u6700\u5C0F\u5316"
---

## 問題

道路と採集地点が与えられる。各日必ず一箇所で収穫して自宅に戻り、採集場所ごとに再生待ち日数がある（全地点で共通）。日ごとの最大移動距離を最小化する。

## API

`minimum(n,roads,home,crops,k,days)`。`Road{a,b,length}` は非負長の双方向路。収穫地点は相異なり、一度収穫すると $K$ 日後に再使用可能。日数 0 は距離 0。続行不能は `nullopt`。

## 計算量

時間 $O((N+M)\log(N+M)+C\log C)$、空間 $O(N+M+C)$。

## なぜ正しいか

最初の $\min(K,D)$ 日ではすべて異なる採集地が必要。この数だけ近い到達可能な地点を選んで順番に使えば、$D>K$ なら $K$ 日ごとの循環で採集を続けられる。従って選んだ中の最遠地点までの往復距離が答え。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RegrowingCropsDailyReturnRadius.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=RegrowingCropsDailyReturnRadius;
    assert(A::minimum(3,{{0,1,1},{1,2,1}},0,{1,2},2,4)==4);
}
~~~
{% endraw %}
