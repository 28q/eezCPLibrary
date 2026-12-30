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
    path: tests/sequence_transport/batch2_05.cpp
    title: tests/sequence_transport/batch2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_05.cpp
    title: tests/sequence_transport/official2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RequiredTransferHubRoutes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RequiredTransferHubRoutes.hpp
  bundledCode: "#line 2 \"daily/algorithm/RequiredTransferHubRoutes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RequiredTransferHubRoutes.hpp.html\n\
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
    \ namespace eez::daily\n#line 6 \"daily/algorithm/RequiredTransferHubRoutes.hpp\"\
    \n\nnamespace eez::daily {\nstruct HubFareArc{int from,to;std::uint32_t cost;};\n\
    class RequiredTransferHubRoutes{\n    int n_;using I=std::optional<std::int64_t>;\n\
    \    std::vector<std::vector<I>>from_,to_;\npublic:\n    RequiredTransferHubRoutes(int\
    \ n,std::span<const HubFareArc>arcs,std::span<const int>hubs):n_(n){using namespace\
    \ transport_detail;check(n>=0);\n        WeightedDigraph g(n),r(n);for(auto [u,v,w]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});r[v].push_back({u,w});}\n\
    \        std::vector<int>h(hubs.begin(),hubs.end());for(int v:h)check(v>=0&&v<n);std::sort(h.begin(),h.end());h.erase(std::unique(h.begin(),h.end()),h.end());\n\
    \        for(int v:h){from_.push_back(dijkstra(g,v).dist);to_.push_back(dijkstra(r,v).dist);}}\n\
    \    std::optional<std::uint64_t> fare(int s,int t)const{using namespace transport_detail;check(s>=0&&s<n_&&t>=0&&t<n_);std::optional<U>best;\n\
    \        for(std::size_t i=0;i<from_.size();++i)if(to_[i][s]&&from_[i][t]){U val=U(*to_[i][s])+U(*from_[i][t]);if(!best||val<*best)best=val;}\n\
    \        return best;}\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RequiredTransferHubRoutes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RequiredTransferHubRoutes.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/ShortestPath.hpp\"\n\
    #include <optional>\n\nnamespace eez::daily {\nstruct HubFareArc{int from,to;std::uint32_t\
    \ cost;};\nclass RequiredTransferHubRoutes{\n    int n_;using I=std::optional<std::int64_t>;\n\
    \    std::vector<std::vector<I>>from_,to_;\npublic:\n    RequiredTransferHubRoutes(int\
    \ n,std::span<const HubFareArc>arcs,std::span<const int>hubs):n_(n){using namespace\
    \ transport_detail;check(n>=0);\n        WeightedDigraph g(n),r(n);for(auto [u,v,w]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});r[v].push_back({u,w});}\n\
    \        std::vector<int>h(hubs.begin(),hubs.end());for(int v:h)check(v>=0&&v<n);std::sort(h.begin(),h.end());h.erase(std::unique(h.begin(),h.end()),h.end());\n\
    \        for(int v:h){from_.push_back(dijkstra(g,v).dist);to_.push_back(dijkstra(r,v).dist);}}\n\
    \    std::optional<std::uint64_t> fare(int s,int t)const{using namespace transport_detail;check(s>=0&&s<n_&&t>=0&&t<n_);std::optional<U>best;\n\
    \        for(std::size_t i=0;i<from_.size();++i)if(to_[i][s]&&from_[i][t]){U val=U(*to_[i][s])+U(*from_[i][t]);if(!best||val<*best)best=val;}\n\
    \        return best;}\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: daily/algorithm/RequiredTransferHubRoutes.hpp
  requiredBy:
  - tests/sequence_transport/official2_05.cpp
  - tests/sequence_transport/batch2_05.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RequiredTransferHubRoutes.hpp
layout: document
title: "\u6307\u5B9A\u9802\u70B9\u96C6\u5408\u306E\u5C11\u306A\u304F\u3068\u3082\u4E00\
  \u9802\u70B9\u3092\u7D4C\u7531\u3059\u308B\u6700\u77ED\u8DDD\u96E2\u30AF\u30A8\u30EA"
---

## 問題

非負運賃の有向網と乗換都市集合がある。各旅程で少なくとも一つ乗換都市を経由する最少費用。

## API

`RequiredTransferHubRoutes(n,roads,hubs)` に `HubFareArc{from,to,cost}` の非負有向運賃を渡す。`fare(s,t)` は乗換点集合を必ず訪れる最小費用を返し、空集合・到達不能は `nullopt`。始点または終点が拠点でもよい。

## 計算量

拠点数 $H$ に対して前処理時間 $O(H(N+M)\log(N+M)+H\log H+N+M)$、格納空間 $O(HN+N+M)$、照会 $O(H)$。

## なぜ正しいか

任意の許される旅程を途中の一拠点で二分すると、それぞれの最短距離の和以上になる。逆に有限な二距離はその拠点で連結できる。各拠点から元グラフ・逆グラフで一度ずつ最短路を求めておけば、照会ごとにその和の最小だけを比較すればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RequiredTransferHubRoutes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<HubFareArc>e{{0,2,1},{0,1,3},{1,2,4}};std::vector<int>h{1};
    RequiredTransferHubRoutes r(3,e,h);assert(r.fare(0,2)==7 && !r.fare(2,0));
}
~~~
{% endraw %}
