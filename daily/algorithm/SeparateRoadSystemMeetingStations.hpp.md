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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SeparateRoadSystemMeetingStations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparateRoadSystemMeetingStations.hpp
  bundledCode: "#line 2 \"daily/algorithm/SeparateRoadSystemMeetingStations.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SeparateRoadSystemMeetingStations.hpp.html\n\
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
    \ namespace eez::daily\n#line 6 \"daily/algorithm/SeparateRoadSystemMeetingStations.hpp\"\
    \n\nnamespace eez::daily {\nstruct SeparateRoadSystemMeetingStations {\n    struct\
    \ Arc{int from,to;std::uint32_t cost;};struct Result{std::uint64_t cost;std::vector<int>\
    \ stations;};\n    static std::optional<Result> best(int n,const std::vector<Arc>&\
    \ first,const std::vector<Arc>& second,int s,int t) {\n        using namespace\
    \ transport_detail;check(n>0&&0<=s&&s<n&&0<=t&&t<n);\n        auto reach=[&](const\
    \ auto& e,int start){WeightedDigraph g(n);for(auto [u,v,w]:e){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});}return\
    \ dijkstra(g,start).dist;};\n        auto a=reach(first,s),b=reach(second,t);std::optional<Result>best;for(int\
    \ v=0;v<n;++v)if(a[v]&&b[v]){U cost=U(*a[v])+U(*b[v]);\n            if(!best||cost<best->cost)best=Result{cost,{v}};else\
    \ if(cost==best->cost)best->stations.push_back(v);}\n        return best;\n  \
    \  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparateRoadSystemMeetingStations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SeparateRoadSystemMeetingStations.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/ShortestPath.hpp\"\n\
    #include <optional>\n\nnamespace eez::daily {\nstruct SeparateRoadSystemMeetingStations\
    \ {\n    struct Arc{int from,to;std::uint32_t cost;};struct Result{std::uint64_t\
    \ cost;std::vector<int> stations;};\n    static std::optional<Result> best(int\
    \ n,const std::vector<Arc>& first,const std::vector<Arc>& second,int s,int t)\
    \ {\n        using namespace transport_detail;check(n>0&&0<=s&&s<n&&0<=t&&t<n);\n\
    \        auto reach=[&](const auto& e,int start){WeightedDigraph g(n);for(auto\
    \ [u,v,w]:e){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});}return dijkstra(g,start).dist;};\n\
    \        auto a=reach(first,s),b=reach(second,t);std::optional<Result>best;for(int\
    \ v=0;v<n;++v)if(a[v]&&b[v]){U cost=U(*a[v])+U(*b[v]);\n            if(!best||cost<best->cost)best=Result{cost,{v}};else\
    \ if(cost==best->cost)best->stations.push_back(v);}\n        return best;\n  \
    \  }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: daily/algorithm/SeparateRoadSystemMeetingStations.hpp
  requiredBy:
  - tests/sequence_transport/official2_39.cpp
  - tests/sequence_transport/batch2_39.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SeparateRoadSystemMeetingStations.hpp
layout: document
title: "\u5225\u3005\u306E\u30B0\u30E9\u30D5\u306E\u4E8C\u59CB\u70B9\u304B\u3089\u306E\
  \u8DDD\u96E2\u548C\u304C\u6700\u5C0F\u306E\u5168\u9802\u70B9"
---

## 問題

二人に異なる使用可能な有向道路網と出発駅が与えられる。二人の移動費用の和が最小となる合流駅をすべて求める。

## API

`SeparateRoadSystemMeetingStations::best(n,first,second,s,t)`。`Arc{from,to,cost}` は有向で `uint32_t` の非負料金を持つ。両者は独立に移動でき、待ち時間の費用はない。駅番号は 0 始まり。

## 計算量

二網の合計辺数を $M$ として時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

合流する頂点を固定すると、二人の移動は独立で、それぞれ自分の網で最安の経路を採ればよい。各始点から別々に距離を求め、両者から届く全駅で和を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SeparateRoadSystemMeetingStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=SeparateRoadSystemMeetingStations;
    std::vector<A::Arc> x{{0,2,3}},y{{1,2,4}};
    auto z=A::best(3,x,y,0,1);
    assert(z && z->cost==7 && z->stations==std::vector<int>({2}));
}
~~~
{% endraw %}
