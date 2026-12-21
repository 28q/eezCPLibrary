---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/BellmanFord.hpp
    title: "\u8CA0\u8FBA\u3092\u542B\u3080\u5358\u4E00\u59CB\u70B9\u6700\u77ED\u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_witnesses.cpp
    title: tests/daily_graph_witnesses.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/NegativeCycle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/NegativeCycle.hpp
  bundledCode: "#line 2 \"daily/graph/NegativeCycle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/NegativeCycle.hpp.html\n\
    #line 2 \"daily/graph/BellmanFord.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BellmanFord.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct BellmanFordEdge\
    \ { int from, to; long long cost; };\n\nstruct BellmanFordResult {\n    enum class\
    \ State { unreachable, finite, negative_infinity };\n    int source;\n    std::vector<State>\
    \ state;\n    std::vector<long long> distance;\n    std::vector<int> parent;\n\
    \    std::vector<std::size_t> parent_edge;\n\n    // Empty for a nonfinite target\
    \ or the empty path to the source.\n    std::vector<std::size_t> edge_path(int\
    \ target) const {\n        if (state.at(target) != State::finite) return {};\n\
    \        std::vector<std::size_t> p;\n        for (int v = target; v != source;\
    \ v = parent[v]) p.push_back(parent_edge[v]);\n        std::reverse(p.begin(),\
    \ p.end());\n        return p;\n    }\n};\n\ninline BellmanFordResult bellman_ford(int\
    \ n, std::span<const BellmanFordEdge> edges, int source) {\n    using State =\
    \ BellmanFordResult::State;\n    if (n < 0 || source < 0 || source >= n) throw\
    \ std::invalid_argument(\"invalid graph size or source\");\n    const auto check\
    \ = [&](int v) {\n        if (v < 0 || v >= n) throw std::out_of_range(\"Bellman-Ford\
    \ vertex\");\n    };\n    std::vector<std::vector<int>> adj(n);\n    for (auto\
    \ [u, v, w] : edges) {\n        check(u); check(v);\n        adj[u].push_back(v);\n\
    \    }\n    BellmanFordResult res{source, std::vector<State>(n), std::vector<long\
    \ long>(n),\n                          std::vector<int>(n, -1), std::vector<std::size_t>(n,\
    \ edges.size())};\n    res.state[source] = State::finite;\n    std::vector<int>\
    \ affected;\n    for (int k = 0; k < n; ++k) {\n        bool changed = false;\n\
    \        for (std::size_t i = 0; i < edges.size(); ++i) {\n            auto [u,\
    \ v, w] = edges[i];\n            if (res.state[u] != State::finite || res.state[v]\
    \ == State::negative_infinity) continue;\n            auto d = res.distance[u];\n\
    \            if ((w > 0 && d > std::numeric_limits<long long>::max() - w) ||\n\
    \                (w < 0 && d < std::numeric_limits<long long>::min() - w))\n \
    \               throw std::overflow_error(\"Bellman-Ford relaxation overflow\"\
    );\n            d += w;\n            if (res.state[v] == State::unreachable ||\
    \ d < res.distance[v]) {\n                changed = true;\n                if\
    \ (k == n - 1) {\n                    // Mark on enqueue, including during this\
    \ scan, so a\n                    // vertex with many relaxable incoming edges\
    \ is visited once.\n                    res.state[v] = State::negative_infinity;\n\
    \                    affected.push_back(v);\n                } else {\n      \
    \              res.state[v] = State::finite;\n                    res.distance[v]\
    \ = d; res.parent[v] = u; res.parent_edge[v] = i;\n                }\n       \
    \     }\n        }\n        if (!changed) return res;\n    }\n    for (std::size_t\
    \ i = 0; i < affected.size(); ++i)\n        for (int v : adj[affected[i]])\n \
    \           if (res.state[v] != State::negative_infinity) {\n                res.state[v]\
    \ = State::negative_infinity;\n                affected.push_back(v);\n      \
    \      }\n    return res;\n}\n\n} // namespace eez::daily\n#line 7 \"daily/graph/NegativeCycle.hpp\"\
    \n#include <optional>\n#line 11 \"daily/graph/NegativeCycle.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct NegativeCycleWitness {\n    std::vector<int> vertices;\
    \ // Closed: vertices.front() == vertices.back().\n    std::vector<std::size_t>\
    \ edges;\n};\n\n// All vertices are initially reachable from a virtual source\
    \ at cost zero.\ninline std::optional<NegativeCycleWitness> find_negative_cycle(\n\
    \    int n,std::span<const BellmanFordEdge> edges) {\n    using Size=std::size_t;\n\
    \    if (n<0) throw std::invalid_argument(\"negative graph size\");\n    for (auto\
    \ [u,v,w]:edges) {\n        (void)w;\n        if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"negative cycle vertex\");\n    }\n    if (!n) return\
    \ std::nullopt;\n    std::vector<long long> dist(n,0);\n    std::vector<Size>\
    \ prev(n,edges.size());\n    int last=-1;\n    for (int round=0;round<n;++round)\
    \ {\n        last=-1;\n        for (Size i=0;i<edges.size();++i) {\n         \
    \   const auto [u,v,w]=edges[i];\n            if (w>0 && dist[u]>std::numeric_limits<long\
    \ long>::max()-w) continue;\n            if (w<0 && dist[u]<std::numeric_limits<long\
    \ long>::min()-w)\n                throw std::overflow_error(\"negative cycle\
    \ relaxation overflow\");\n            const auto x=dist[u]+w;\n            if\
    \ (x<dist[v]) { dist[v]=x; prev[v]=i; last=v; }\n        }\n        if (last==-1)\
    \ return std::nullopt;\n    }\n    for (int i=0;i<n;++i) last=edges[prev[last]].from;\n\
    \    const int start=last;\n    NegativeCycleWitness out{{start},{}};\n    do\
    \ {\n        const auto e=prev[last];\n        last=edges[e].from;\n        out.edges.push_back(e);\
    \ out.vertices.push_back(last);\n    } while (last!=start);\n    std::reverse(out.edges.begin(),out.edges.end());\n\
    \    std::reverse(out.vertices.begin(),out.vertices.end());\n    return out;\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/NegativeCycle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/NegativeCycle.hpp.html\n#include\
    \ \"BellmanFord.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct NegativeCycleWitness {\n    std::vector<int>\
    \ vertices; // Closed: vertices.front() == vertices.back().\n    std::vector<std::size_t>\
    \ edges;\n};\n\n// All vertices are initially reachable from a virtual source\
    \ at cost zero.\ninline std::optional<NegativeCycleWitness> find_negative_cycle(\n\
    \    int n,std::span<const BellmanFordEdge> edges) {\n    using Size=std::size_t;\n\
    \    if (n<0) throw std::invalid_argument(\"negative graph size\");\n    for (auto\
    \ [u,v,w]:edges) {\n        (void)w;\n        if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"negative cycle vertex\");\n    }\n    if (!n) return\
    \ std::nullopt;\n    std::vector<long long> dist(n,0);\n    std::vector<Size>\
    \ prev(n,edges.size());\n    int last=-1;\n    for (int round=0;round<n;++round)\
    \ {\n        last=-1;\n        for (Size i=0;i<edges.size();++i) {\n         \
    \   const auto [u,v,w]=edges[i];\n            if (w>0 && dist[u]>std::numeric_limits<long\
    \ long>::max()-w) continue;\n            if (w<0 && dist[u]<std::numeric_limits<long\
    \ long>::min()-w)\n                throw std::overflow_error(\"negative cycle\
    \ relaxation overflow\");\n            const auto x=dist[u]+w;\n            if\
    \ (x<dist[v]) { dist[v]=x; prev[v]=i; last=v; }\n        }\n        if (last==-1)\
    \ return std::nullopt;\n    }\n    for (int i=0;i<n;++i) last=edges[prev[last]].from;\n\
    \    const int start=last;\n    NegativeCycleWitness out{{start},{}};\n    do\
    \ {\n        const auto e=prev[last];\n        last=edges[e].from;\n        out.edges.push_back(e);\
    \ out.vertices.push_back(last);\n    } while (last!=start);\n    std::reverse(out.edges.begin(),out.edges.end());\n\
    \    std::reverse(out.vertices.begin(),out.vertices.end());\n    return out;\n\
    }\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/BellmanFord.hpp
  isVerificationFile: false
  path: daily/graph/NegativeCycle.hpp
  requiredBy:
  - tests/daily_graph_witnesses.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/NegativeCycle.hpp
layout: document
title: "\u8CA0\u9589\u8DEF\u306E\u5FA9\u5143"
---

重み付き有向グラフに対し、全頂点を対象として重み和が負の有向閉路を一本求める。最小重みの閉路や辺数最小の閉路を求めるわけではない。

自己ループ・並行辺を許し、頂点番号は 0 始まり。始点は指定しない。ベルマン–フォード法の緩和候補が符号付き64ビットの下限を下回ると、負閉路の有無にかかわらず例外。
例えば重みが最小値と $-1$ の二辺をたどる DAG でも起こる。

## API

`find_negative_cycle(n, edges)` の辺型は `BellmanFordEdge{from,to,cost}`。負閉路がなければ `nullopt`。重みが非負の閉路の有無は問わない。空グラフでも `nullopt`。負の頂点数は `std::invalid_argument`、範囲外の辺端点は `std::out_of_range`（緩和の前に全辺の端点を検査する）。
- `vertices`: 始点と終点が同じ閉路の頂点列。
- `edges`: 入力辺 ID 列。第 $i$ 辺は頂点列の第 $i$ 頂点から第 $i+1$ 頂点へ向かう。
  頂点列は辺列より 1 要素長い。負の自己ループは辺 1 本、同じ頂点 2 個になる。
- 負側の緩和が範囲外なら `std::overflow_error`。

## 計算量

最悪時間 $O(NM+N)$、追加領域 $O(N)$。辺を一巡して一度も更新がなければその時点で終了する。仮想始点を設け、$N$ 回目の緩和で更新した頂点から先行辺を遡って閉路を抽出する。

```cpp
#include "daily/graph/NegativeCycle.hpp"
int main() {
    std::vector<eez::daily::BellmanFordEdge> e = { {1,2,-2},{2,1,1}};
    auto c = eez::daily::find_negative_cycle(3,e);
    return !(c && c->edges.size()==2 && c->vertices.front()==c->vertices.back());
}
```
