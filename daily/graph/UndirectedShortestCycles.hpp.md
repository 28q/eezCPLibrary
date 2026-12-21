---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_undirected_shortest_cycles.cpp
    title: tests/daily_undirected_shortest_cycles.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/UndirectedShortestCycles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/UndirectedShortestCycles.hpp
  bundledCode: "#line 2 \"daily/graph/UndirectedShortestCycles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/UndirectedShortestCycles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct UndirectedCycleEdge { int u,v; std::uint64_t weight;\
    \ };\nstruct MinimumUndirectedCycle {\n    std::uint64_t weight;\n    std::vector<int>\
    \ vertices; // Starts and ends at the requested vertex.\n    std::vector<std::size_t>\
    \ edge_ids;\n};\n\nclass UndirectedShortestCycles {\n    using W = std::uint64_t;\n\
    \    using Id = std::size_t;\n    using Label = std::tuple<W,Id,Id>; // distance,\
    \ edge count, first incident edge ID\n    std::vector<UndirectedCycleEdge> edges;\n\
    \    std::vector<std::vector<Id>> graph;\n\n    static std::size_t checked(int\
    \ n) {\n        if (n < 0) throw std::invalid_argument(\"negative undirected shortest\
    \ cycle graph size\");\n        return n;\n    }\n    void check(int v) const\
    \ {\n        if (v < 0 || static_cast<Id>(v) >= graph.size()) throw std::out_of_range(\"\
    cycle vertex\");\n    }\n    int other(Id e,int v) const {\n        const auto\
    \ a = edges[e];\n        return v == a.u ? a.v : a.u;\n    }\n\npublic:\n    UndirectedShortestCycles(int\
    \ n,std::span<const UndirectedCycleEdge> input)\n        : edges(input.begin(),input.end()),graph(checked(n))\
    \ {\n        for (Id e = 0; e < edges.size(); ++e) {\n            const auto [u,v,w]\
    \ = edges[e];\n            check(u); check(v);\n            graph[u].push_back(e);\n\
    \            if (u != v) graph[v].push_back(e);\n        }\n    }\n\n    std::optional<MinimumUndirectedCycle>\
    \ through(int source) const {\n        check(source);\n        constexpr W max\
    \ = std::numeric_limits<W>::max();\n        using Item = std::tuple<Label,int,Id>;\n\
    \        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;\n \
    \       std::vector<std::optional<Label>> dist(graph.size());\n        std::vector<Id>\
    \ pred(graph.size());\n        std::optional<std::pair<W,Id>> best;\n        int\
    \ a = source,b = source;\n        Id middle = 0;\n        auto consider = [&](W\
    \ cost,Id length,int u,int v,Id e) {\n            const auto m = std::pair{cost,length};\n\
    \            if (!best || m < *best) { best = m; a = u; b = v; middle = e; }\n\
    \        };\n        for (Id e : graph[source]) {\n            const int v = other(e,source);\n\
    \            if (v == source) consider(edges[e].weight,1,source,source,e);\n \
    \           else q.emplace(Label{edges[e].weight,1,e},v,e);\n        }\n     \
    \   // Think of every incident edge as ending in a distinct virtual leaf\n   \
    \     // at the removed source. Only the best-colored label is propagated.\n \
    \       while (!q.empty()) {\n            const auto [label,u,edge] = q.top();\
    \ q.pop();\n            if (dist[u]) continue;\n            dist[u] = label; pred[u]\
    \ = edge;\n            const auto [d,h,color] = label;\n            for (Id e\
    \ : graph[u]) {\n                const int v = other(e,u);\n                const\
    \ W w = edges[e].weight;\n                if (v != source && !dist[v] && w <=\
    \ max-d)\n                    q.emplace(Label{d+w,h+1,color},v,e);\n         \
    \   }\n        }\n        for (Id e = 0; e < edges.size(); ++e) {\n          \
    \  const auto [u,v,w] = edges[e];\n            if (u == source || v == source)\
    \ {\n                const int x = other(e,source);\n                if (!dist[x])\
    \ continue;\n                const auto [d,h,c] = *dist[x];\n                if\
    \ (c != e && w <= max-d) consider(d+w,h+1,x,source,e);\n            } else if\
    \ (dist[u] && dist[v]) {\n                const auto [du,hu,cu] = *dist[u];\n\
    \                const auto [dv,hv,cv] = *dist[v];\n                if (cu !=\
    \ cv && w <= max-du && dv <= max-du-w)\n                    consider(du+w+dv,hu+1+hv,u,v,e);\n\
    \            }\n        }\n        if (!best) return std::nullopt;\n        MinimumUndirectedCycle\
    \ result{best->first,{source},{}};\n        // Different colors have disjoint\
    \ predecessor paths, so the\n        // concatenation through their boundary edge\
    \ is a simple cycle.\n        while (a != source) {\n            const Id e =\
    \ pred[a];\n            result.edge_ids.push_back(e); a = other(e,a);\n      \
    \  }\n        std::reverse(result.edge_ids.begin(),result.edge_ids.end());\n \
    \       result.edge_ids.push_back(middle);\n        while (b != source) {\n  \
    \          const Id e = pred[b];\n            result.edge_ids.push_back(e); b\
    \ = other(e,b);\n        }\n        for (Id e : result.edge_ids) result.vertices.push_back(other(e,result.vertices.back()));\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/UndirectedShortestCycles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/UndirectedShortestCycles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct UndirectedCycleEdge { int u,v; std::uint64_t weight;\
    \ };\nstruct MinimumUndirectedCycle {\n    std::uint64_t weight;\n    std::vector<int>\
    \ vertices; // Starts and ends at the requested vertex.\n    std::vector<std::size_t>\
    \ edge_ids;\n};\n\nclass UndirectedShortestCycles {\n    using W = std::uint64_t;\n\
    \    using Id = std::size_t;\n    using Label = std::tuple<W,Id,Id>; // distance,\
    \ edge count, first incident edge ID\n    std::vector<UndirectedCycleEdge> edges;\n\
    \    std::vector<std::vector<Id>> graph;\n\n    static std::size_t checked(int\
    \ n) {\n        if (n < 0) throw std::invalid_argument(\"negative undirected shortest\
    \ cycle graph size\");\n        return n;\n    }\n    void check(int v) const\
    \ {\n        if (v < 0 || static_cast<Id>(v) >= graph.size()) throw std::out_of_range(\"\
    cycle vertex\");\n    }\n    int other(Id e,int v) const {\n        const auto\
    \ a = edges[e];\n        return v == a.u ? a.v : a.u;\n    }\n\npublic:\n    UndirectedShortestCycles(int\
    \ n,std::span<const UndirectedCycleEdge> input)\n        : edges(input.begin(),input.end()),graph(checked(n))\
    \ {\n        for (Id e = 0; e < edges.size(); ++e) {\n            const auto [u,v,w]\
    \ = edges[e];\n            check(u); check(v);\n            graph[u].push_back(e);\n\
    \            if (u != v) graph[v].push_back(e);\n        }\n    }\n\n    std::optional<MinimumUndirectedCycle>\
    \ through(int source) const {\n        check(source);\n        constexpr W max\
    \ = std::numeric_limits<W>::max();\n        using Item = std::tuple<Label,int,Id>;\n\
    \        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;\n \
    \       std::vector<std::optional<Label>> dist(graph.size());\n        std::vector<Id>\
    \ pred(graph.size());\n        std::optional<std::pair<W,Id>> best;\n        int\
    \ a = source,b = source;\n        Id middle = 0;\n        auto consider = [&](W\
    \ cost,Id length,int u,int v,Id e) {\n            const auto m = std::pair{cost,length};\n\
    \            if (!best || m < *best) { best = m; a = u; b = v; middle = e; }\n\
    \        };\n        for (Id e : graph[source]) {\n            const int v = other(e,source);\n\
    \            if (v == source) consider(edges[e].weight,1,source,source,e);\n \
    \           else q.emplace(Label{edges[e].weight,1,e},v,e);\n        }\n     \
    \   // Think of every incident edge as ending in a distinct virtual leaf\n   \
    \     // at the removed source. Only the best-colored label is propagated.\n \
    \       while (!q.empty()) {\n            const auto [label,u,edge] = q.top();\
    \ q.pop();\n            if (dist[u]) continue;\n            dist[u] = label; pred[u]\
    \ = edge;\n            const auto [d,h,color] = label;\n            for (Id e\
    \ : graph[u]) {\n                const int v = other(e,u);\n                const\
    \ W w = edges[e].weight;\n                if (v != source && !dist[v] && w <=\
    \ max-d)\n                    q.emplace(Label{d+w,h+1,color},v,e);\n         \
    \   }\n        }\n        for (Id e = 0; e < edges.size(); ++e) {\n          \
    \  const auto [u,v,w] = edges[e];\n            if (u == source || v == source)\
    \ {\n                const int x = other(e,source);\n                if (!dist[x])\
    \ continue;\n                const auto [d,h,c] = *dist[x];\n                if\
    \ (c != e && w <= max-d) consider(d+w,h+1,x,source,e);\n            } else if\
    \ (dist[u] && dist[v]) {\n                const auto [du,hu,cu] = *dist[u];\n\
    \                const auto [dv,hv,cv] = *dist[v];\n                if (cu !=\
    \ cv && w <= max-du && dv <= max-du-w)\n                    consider(du+w+dv,hu+1+hv,u,v,e);\n\
    \            }\n        }\n        if (!best) return std::nullopt;\n        MinimumUndirectedCycle\
    \ result{best->first,{source},{}};\n        // Different colors have disjoint\
    \ predecessor paths, so the\n        // concatenation through their boundary edge\
    \ is a simple cycle.\n        while (a != source) {\n            const Id e =\
    \ pred[a];\n            result.edge_ids.push_back(e); a = other(e,a);\n      \
    \  }\n        std::reverse(result.edge_ids.begin(),result.edge_ids.end());\n \
    \       result.edge_ids.push_back(middle);\n        while (b != source) {\n  \
    \          const Id e = pred[b];\n            result.edge_ids.push_back(e); b\
    \ = other(e,b);\n        }\n        for (Id e : result.edge_ids) result.vertices.push_back(other(e,result.vertices.back()));\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/UndirectedShortestCycles.hpp
  requiredBy:
  - tests/daily_undirected_shortest_cycles.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/UndirectedShortestCycles.hpp
layout: document
title: "\u6307\u5B9A\u9802\u70B9\u3092\u901A\u308B\u7121\u5411\u6700\u77ED\u9589\u8DEF\
  \ (UndirectedShortestCycles)"
---

非負重み付き無向グラフと頂点が与えられる。その頂点を通る単純閉路のうち、重みの総和が最小の閉路を求める。

## 問題例

ある地点から出発し、同じ道路や途中の地点を繰り返さずに出発点へ戻る最短の経路を求める。平行二辺は別々の道路として扱える。

## API

- `UndirectedShortestCycles(n,edges)`: 無向辺 `UndirectedCycleEdge{u,v,weight}` を受け取る。重みは非負の `uint64_t`。
- `through(v)`: 指定頂点を通る最小重みの閉路。重みが同じなら辺数を最小化する。`edge_ids` は入力順の辺 ID、`vertices` は始点を末尾にも含む巡回列。
- 自己ループ一本、異なる平行辺二本も閉路として扱う。同じ辺の往復は閉路ではない。解がないか、最小重みが `uint64_t` に収まらなければ `nullopt`。

## 計算量

構築 $O(N+M)$、一頂点のクエリ $O((N+M)\log M)$、領域 $O(N+M)$。辺数が $1$ 以下なら各照会は $O(N)$。
$N$ は頂点数、$M$ は辺数。指定頂点の各隣接辺ごとに最短路を解く必要はありません。 C++20、AVX2 不要です。

指定頂点を取り除く。元の各接続辺を異なる色の出発点として多始点 Dijkstra 法を実行し、異なる色の領域をつなぐ辺から最短閉路を復元する。

```cpp
#include "daily/graph/UndirectedShortestCycles.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<UndirectedCycleEdge> edges{ {0,1,2}, {0,1,4}, {1,2,3}, {2,0,7} };
        const UndirectedShortestCycles x(3,edges);
        assert(x.through(0)->weight==6 && x.through(0)->edge_ids.size()==2);
        assert(x.through(2)->weight==12);
}
```
