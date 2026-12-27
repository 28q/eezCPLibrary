---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/graph/GraphAdapters.hpp
    title: "\u5171\u901A\u30B0\u30E9\u30D5\u3092\u8CA0\u8FBA\u6700\u77ED\u8DEF\u30FB\
      \u5168\u70B9\u5BFE\u6700\u77ED\u8DEF\u30FB\u30D5\u30ED\u30FC\u306B\u63A5\u7D9A\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/graph/NegativeCycle.hpp
    title: "\u8CA0\u9589\u8DEF\u306E\u5FA9\u5143"
  - icon: ':warning:'
    path: tests/daily_classic_graph.cpp
    title: tests/daily_classic_graph.cpp
  - icon: ':warning:'
    path: tests/daily_graph_toolbox.cpp
    title: tests/daily_graph_toolbox.cpp
  - icon: ':warning:'
    path: tests/daily_graph_witnesses.cpp
    title: tests/daily_graph_witnesses.cpp
  - icon: ':warning:'
    path: tests/daily_structured_graph.cpp
    title: tests/daily_structured_graph.cpp
  - icon: ':warning:'
    path: tests/graph_template.cpp
    title: tests/graph_template.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/BellmanFord.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BellmanFord.hpp
  bundledCode: "#line 2 \"daily/graph/BellmanFord.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BellmanFord.hpp.html\n\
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
    \      }\n    return res;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BellmanFord.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/BellmanFord.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct BellmanFordEdge\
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
    \      }\n    return res;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/BellmanFord.hpp
  requiredBy:
  - daily/graph/GraphAdapters.hpp
  - daily/graph/NegativeCycle.hpp
  - tests/graph_template.cpp
  - tests/daily_graph_toolbox.cpp
  - tests/daily_graph_witnesses.cpp
  - tests/daily_classic_graph.cpp
  - tests/daily_structured_graph.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/BellmanFord.hpp
layout: document
title: "\u8CA0\u8FBA\u3092\u542B\u3080\u5358\u4E00\u59CB\u70B9\u6700\u77ED\u8DEF"
---

負の辺長を許す有向グラフに対し、始点から各頂点までの最短距離を求める。到達不能と負閉路を経由して距離をいくらでも小さくできる場合を区別する。

頂点・辺番号は $0$ 始まり。辺長は `long long`。有効な始点が必要なので、空グラフは対象外です。

## API

`bellman_ford(n, edges, s)` に `BellmanFordEdge{from,to,cost}` の列を渡す。

- `state[v]`: `unreachable`、`finite`、`negative_infinity` のいずれか。負の無限大になるのは、始点から到達できる負閉路からさらに到達できる頂点のみ。
- `distance[v]` は `long long` の配列の要素です。有限かどうかは必ず `state[v]` で判定します。
  有限でない頂点の `distance`、`parent`、`parent_edge` の値に意味はありません。
  始点以外の有限頂点では最短路の直前頂点と入力辺番号も参照できます。
- `edge_path(v)`: 始点から頂点 $v$ までの最短路を入力辺番号の列で返す。有限でない場合と、始点自身への空の経路では空列になる。

負の頂点数や存在しない始点は std::invalid_argument。辺端点と edge_path の復元先が範囲外なら std::out_of_range。
試した緩和の候補値が `long long` の範囲外なら `std::overflow_error`。
  実際に距離を改善しない候補や、負閉路の影響を受ける中間値にもこの条件が適用されます。

## 計算量

頂点数 $N$、辺数 $M$ として、時間 $O(NM)$、領域 $O(N+M)$。辺がない場合は時間 $O(N)$。
経路の復元は返す辺数 $L$ に対して $O(L)$（空なら定数時間）。
緩和が止まれば早期終了する。$N$ 回目にも緩和される頂点からの到達範囲で負閉路の影響を判定する。

```cpp
#include "daily/graph/BellmanFord.hpp"
int main() {
    using namespace eez::daily;
    std::vector<BellmanFordEdge> edges = { {0, 1, 5}, {1, 2, -2}, {0, 2, 4} };
    auto r = bellman_ford(3, edges, 0);
    return !(r.distance[2] == 3 && r.edge_path(2).size() == 2);
}
```
