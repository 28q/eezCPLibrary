---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_batch_and_dynamic.cpp
    title: tests/daily_graph_batch_and_dynamic.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/ShortestWalkCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ShortestWalkCount.hpp
  bundledCode: "#line 2 \"daily/graph/ShortestWalkCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestWalkCount.hpp.html\n\
    #line 2 \"daily/graph/ShortestPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n\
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
    \ namespace eez::daily\n#line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #line 7 \"daily/graph/StronglyConnectedComponents.hpp\"\n\nnamespace eez::daily\
    \ {\n// Vertices are 0..n-1. IDs increase along every edge between distinct SCCs.\n\
    struct SCCIds { int count; std::vector<int> id; };\n\ninline SCCIds scc_ids(const\
    \ std::vector<std::vector<int>>& g) {\n    const int n = static_cast<int>(g.size());\n\
    \    std::vector<std::vector<int>> rev(n);\n    for (int v = 0; v < n; ++v) for\
    \ (int u : g[v]) rev.at(u).push_back(v);\n    std::vector<int> order, stack, id(n,\
    \ -1);\n    std::vector<unsigned char> seen(n);\n    std::vector<std::size_t>\
    \ next(n);\n    for (int s = 0; s < n; ++s) if (!seen[s]) {\n        seen[s] =\
    \ 1; stack.push_back(s);\n        while (!stack.empty()) {\n            int v\
    \ = stack.back();\n            if (next[v] == g[v].size()) { order.push_back(v);\
    \ stack.pop_back(); }\n            else if (int u = g[v][next[v]++]; !seen[u])\
    \ {\n                seen[u] = 1; stack.push_back(u);\n            }\n       \
    \ }\n    }\n    int k = 0;\n    std::reverse(order.begin(), order.end());\n  \
    \  for (int s : order) if (id[s] < 0) {\n        id[s] = k; stack.push_back(s);\n\
    \        while (!stack.empty()) {\n            int v = stack.back(); stack.pop_back();\n\
    \            for (int u : rev[v]) if (id[u] < 0) { id[u] = k; stack.push_back(u);\
    \ }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n}\n\nstruct\
    \ SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 11 \"daily/graph/ShortestWalkCount.hpp\"\n\
    \nnamespace eez::daily {\n\nstruct ShortestWalkCounts {\n    ShortestPaths paths;\n\
    \    std::vector<std::uint64_t> count;  // 0 if unreachable or infinite.\n   \
    \ std::vector<bool> infinite;\n};\n\ninline ShortestWalkCounts count_shortest_walks(\n\
    \    const WeightedDigraph& graph,int source,std::uint64_t modulus) {\n    if\
    \ (!modulus) throw std::invalid_argument(\"zero count modulus\");\n    if (graph.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many walk count vertices\");\n    const\
    \ int n=static_cast<int>(graph.size());\n    if (source<0 || source>=n) throw\
    \ std::out_of_range(\"walk count source\");\n    for (const auto& adj:graph) for\
    \ (auto [v,w]:adj) {\n        if (v<0 || v>=n) throw std::out_of_range(\"walk\
    \ count edge\");\n        if (w<0) throw std::invalid_argument(\"negative shortest-walk\
    \ edge\");\n    }\n    auto paths=dijkstra(graph,source);\n    std::vector<std::vector<int>>\
    \ tight(n);\n    std::vector<bool> loop(n);\n    for (int u=0;u<n;++u) if (paths.dist[u])\
    \ {\n        for (auto [v,w]:graph[u]) if (paths.dist[v] && *paths.dist[v]>=*paths.dist[u]\
    \ &&\n                                     w==*paths.dist[v]-*paths.dist[u]) {\n\
    \            tight[u].push_back(v);\n            if (u==v) loop[u]=true;\n   \
    \     }\n    }\n    const auto scc=strongly_connected_components(tight);\n   \
    \ ShortestWalkCounts out{std::move(paths),std::vector<std::uint64_t>(n),std::vector<bool>(n)};\n\
    \    out.count[source]=1%modulus;\n    auto add=[&](std::uint64_t a,std::uint64_t\
    \ b) {\n        return a>=modulus-b ? a-(modulus-b) : a+b;\n    };\n    for (const\
    \ auto& group:scc.groups) {\n        bool bad=group.size()>1;\n        for (int\
    \ u:group) if (loop[u] || out.infinite[u]) bad=true;\n        for (int u:group)\
    \ {\n            if (bad) { out.infinite[u]=true; out.count[u]=0; }\n        \
    \    for (int v:tight[u]) {\n                if (bad) out.infinite[v]=true;\n\
    \                else out.count[v]=add(out.count[v],out.count[u]);\n         \
    \   }\n        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ShortestWalkCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/ShortestWalkCount.hpp.html\n\
    #include \"ShortestPath.hpp\"\n#include \"StronglyConnectedComponents.hpp\"\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct ShortestWalkCounts\
    \ {\n    ShortestPaths paths;\n    std::vector<std::uint64_t> count;  // 0 if\
    \ unreachable or infinite.\n    std::vector<bool> infinite;\n};\n\ninline ShortestWalkCounts\
    \ count_shortest_walks(\n    const WeightedDigraph& graph,int source,std::uint64_t\
    \ modulus) {\n    if (!modulus) throw std::invalid_argument(\"zero count modulus\"\
    );\n    if (graph.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many walk count vertices\");\n    const\
    \ int n=static_cast<int>(graph.size());\n    if (source<0 || source>=n) throw\
    \ std::out_of_range(\"walk count source\");\n    for (const auto& adj:graph) for\
    \ (auto [v,w]:adj) {\n        if (v<0 || v>=n) throw std::out_of_range(\"walk\
    \ count edge\");\n        if (w<0) throw std::invalid_argument(\"negative shortest-walk\
    \ edge\");\n    }\n    auto paths=dijkstra(graph,source);\n    std::vector<std::vector<int>>\
    \ tight(n);\n    std::vector<bool> loop(n);\n    for (int u=0;u<n;++u) if (paths.dist[u])\
    \ {\n        for (auto [v,w]:graph[u]) if (paths.dist[v] && *paths.dist[v]>=*paths.dist[u]\
    \ &&\n                                     w==*paths.dist[v]-*paths.dist[u]) {\n\
    \            tight[u].push_back(v);\n            if (u==v) loop[u]=true;\n   \
    \     }\n    }\n    const auto scc=strongly_connected_components(tight);\n   \
    \ ShortestWalkCounts out{std::move(paths),std::vector<std::uint64_t>(n),std::vector<bool>(n)};\n\
    \    out.count[source]=1%modulus;\n    auto add=[&](std::uint64_t a,std::uint64_t\
    \ b) {\n        return a>=modulus-b ? a-(modulus-b) : a+b;\n    };\n    for (const\
    \ auto& group:scc.groups) {\n        bool bad=group.size()>1;\n        for (int\
    \ u:group) if (loop[u] || out.infinite[u]) bad=true;\n        for (int u:group)\
    \ {\n            if (bad) { out.infinite[u]=true; out.count[u]=0; }\n        \
    \    for (int v:tight[u]) {\n                if (bad) out.infinite[v]=true;\n\
    \                else out.count[v]=add(out.count[v],out.count[u]);\n         \
    \   }\n        }\n    }\n    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/ShortestPath.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: daily/graph/ShortestWalkCount.hpp
  requiredBy:
  - tests/daily_graph_batch_and_dynamic.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/ShortestWalkCount.hpp
layout: document
title: "\u6700\u77ED\u30A6\u30A9\u30FC\u30AF\u306E\u500B\u6570\u3068\u7121\u9650\u5224\
  \u5B9A"
---

非負重み付き有向グラフと始点に対し、各頂点への最短距離と、その距離を実現するウォークの個数を求める。

辺・頂点の再訪を認め、平行辺の選択は別の方法とする。最短の途中に閉路を何度でも通れる場合は無限とする。距離は符号付き64ビットに収まる経路を対象にする。

## API

`count_shortest_walks(graph, source, modulus)` に `WeightedDigraph` と正の符号なし64ビット法を渡す。
- `paths.dist[v]`：最短距離の `optional<int64_t>`。到達不能または距離が型の上限を超える場合は `nullopt`。
  `paths.path(v)` で最短路を一つ復元できます。個数が無限でも最短距離が有限なら復元できます。
- `infinite[v]`: 最短ウォークが無限個なら真。
- `count[v]`：有限のときの剰余。未到達・無限のときも $0$ なので、この値だけで区別しないでください。
  初期の空ウォークも数え、法 $1$ では有限の答えも常に $0$ です。

法 $0$ や負辺は `std::invalid_argument`、範囲外の始点・辺端点は `std::out_of_range`。始点から到達できない成分の辺も検査します。

## 計算量

時間 $O((N+M)\log(N+M+2))$、追加領域 $O(N+M)$。Dijkstra の距離を実現する辺だけを残し、強連結成分で閉路を識別して縮約 DAG 上で伝播する。

```cpp
#include "daily/graph/ShortestWalkCount.hpp"
int main() {
    eez::daily::WeightedDigraph g={ { {1,0},{2,2} },{ {1,0},{2,2} },{} };
    auto r=eez::daily::count_shortest_walks(g,0,998244353);
    return !(!r.infinite[0] && r.infinite[1] && r.infinite[2]);
}
```
