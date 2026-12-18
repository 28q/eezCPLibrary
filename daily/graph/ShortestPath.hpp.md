---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/graph/ShortestPathCriticality.hpp
    title: "\u6700\u77ED\u7D4C\u8DEF\u306E\u5FC5\u9808\u9802\u70B9\u30FB\u8FBA (ShortestPathCriticality)"
  - icon: ':warning:'
    path: daily/graph/ShortestWalkCount.hpp
    title: "\u6700\u77ED\u30A6\u30A9\u30FC\u30AF\u306E\u500B\u6570\u3068\u7121\u9650\
      \u5224\u5B9A"
  - icon: ':warning:'
    path: tests/daily_directed_core.cpp
    title: tests/daily_directed_core.cpp
  - icon: ':warning:'
    path: tests/daily_graph_batch_and_dynamic.cpp
    title: tests/daily_graph_batch_and_dynamic.cpp
  - icon: ':warning:'
    path: tests/daily_graph_constrained_spanning.cpp
    title: tests/daily_graph_constrained_spanning.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-shortest-path.test.cpp
    title: verify/verify-yosupo-graph/yosupo-shortest-path.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://github.com/28q/eezCPLibrary
  bundledCode: "#line 2 \"daily/graph/ShortestPath.hpp\"\n// eez CP Library: https://github.com/28q/eezCPLibrary\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <functional>\n#include <limits>\n#include <optional>\n#include <queue>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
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
    \ namespace eez::daily\n"
  code: "#pragma once\n// eez CP Library: https://github.com/28q/eezCPLibrary\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n#include\
    \ <functional>\n#include <limits>\n#include <optional>\n#include <queue>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct WeightedArc { int to; std::int64_t cost; };\nusing WeightedDigraph = std::vector<std::vector<WeightedArc>>;\n\
    struct ShortestPaths {\n    std::vector<std::optional<std::int64_t>> dist;\n \
    \   std::vector<int> parent; // -1 at sources and unreachable vertices\n    std::vector<int>\
    \ path(int to) const {\n        if (!dist.at(to)) return {};\n        std::vector<int>\
    \ vs;\n        for (int v = to; v != -1; v = parent[v]) vs.push_back(v);\n   \
    \     std::reverse(vs.begin(), vs.end()); return vs;\n    }\n};\n\ninline ShortestPaths\
    \ bfs(const std::vector<std::vector<int>>& g, const std::vector<int>& sources)\
    \ {\n    ShortestPaths r; r.dist.resize(g.size()); r.parent.assign(g.size(), -1);\n\
    \    std::queue<int> q;\n    for (int s : sources) if (!r.dist.at(s)) { r.dist[s]\
    \ = 0; q.push(s); }\n    while (!q.empty()) {\n        int v = q.front(); q.pop();\n\
    \        for (int u : g[v]) if (!r.dist.at(u)) {\n            r.dist[u] = *r.dist[v]+1;\
    \ r.parent[u] = v; q.push(u);\n        }\n    }\n    return r;\n}\ninline ShortestPaths\
    \ bfs(const std::vector<std::vector<int>>& g, int source) {\n    return bfs(g,\
    \ std::vector<int>{source});\n}\n\nnamespace shortest_path_detail {\nusing Item\
    \ = std::pair<std::int64_t,int>;\ntemplate<class Push, class Pop, class Empty>\n\
    ShortestPaths search(const WeightedDigraph& g, const std::vector<int>& sources,\n\
    \                     bool binary, Push push, Pop pop, Empty empty) {\n    ShortestPaths\
    \ r; r.dist.resize(g.size()); r.parent.assign(g.size(), -1);\n    for (int s :\
    \ sources) if (!r.dist.at(s)) { r.dist[s] = 0; push(Item{0,s}, 0); }\n    while\
    \ (!empty()) {\n        auto [d,v] = pop();\n        if (d != *r.dist[v]) continue;\n\
    \        for (auto [w,c] : g[v]) {\n            auto& best = r.dist.at(w);\n \
    \           if (c < 0 || (binary && c > 1)) throw std::invalid_argument(\"edge\
    \ cost\");\n            if (c > std::numeric_limits<std::int64_t>::max() - d)\
    \ continue;\n            if (!best || d+c < *best) {\n                best = d+c;\
    \ r.parent[w] = v; push(Item{*best,w}, c);\n            }\n        }\n    }\n\
    \    return r;\n}\n} // namespace shortest_path_detail\n\ninline ShortestPaths\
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
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/ShortestPath.hpp
  requiredBy:
  - daily/graph/ShortestPathCriticality.hpp
  - daily/graph/ShortestWalkCount.hpp
  - tests/daily_graph_batch_and_dynamic.cpp
  - tests/daily_graph_constrained_spanning.cpp
  - tests/daily_directed_core.cpp
  timestamp: '2026-12-18 18:23:49+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-shortest-path.test.cpp
documentation_of: daily/graph/ShortestPath.hpp
layout: document
title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
  Dijkstra"
---

## API

- 全辺を 1 歩と数える場合は、通常の隣接リスト `vector<vector<int>>` と始点を `bfs(g, s)` に渡す。
- `WeightedDigraph g(n)`。辺は `g[u].push_back({v, cost})` で追加する。
- `dijkstra(g, s)`、`zero_one_bfs(g, s)`：`s` は頂点、または `vector<int>`。始点リストは空でも重複してもよい。
- `dist[v]` は `optional<int64_t>`。経路がない場合と、最短距離が表現上限を超える場合は `nullopt`。
- `parent[v]` は親頂点（始点と未到達は −1）。`path(v)` は始点からの頂点列。未到達なら空、始点なら 1 頂点。

## 計算量

Dijkstra $\mathrm{O}(S+(N+M)\log(N+M))$、BFS・0–1 BFS $\mathrm{O}(S+N+M)$。

始点リストの長さを $S$ とする。探索の補助領域は $\mathrm{O}(N+M)$、経路復元は出力長に比例する。Dijkstra は平行辺も許すため、ヒープのサイズを辺数込みで評価している。

```cpp
#include "daily/graph/ShortestPath.hpp"
#include <cassert>
using namespace eez::daily;
int main() {
    WeightedDigraph g(3); g[0].push_back({1, 0}); g[1].push_back({2, 1});
    auto r = zero_one_bfs(g, 0);
    assert(r.dist[2] == 1 && (r.path(2) == std::vector<int>{0, 1, 2}));
}
```
