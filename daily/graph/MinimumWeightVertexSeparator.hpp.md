---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_minimum_weight_vertex_separator.cpp
    title: tests/daily_minimum_weight_vertex_separator.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/MinimumWeightVertexSeparator.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumWeightVertexSeparator.hpp
  bundledCode: "#line 2 \"daily/graph/MinimumWeightVertexSeparator.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinimumWeightVertexSeparator.hpp.html\n\
    #line 2 \"daily/graph/MaxFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <queue>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Dinic's\
    \ algorithm with an explicit DFS stack.\nclass MaxFlow {\n    struct Arc { int\
    \ to; long long cap; };\n    std::vector<std::vector<std::size_t>> adj_;\n   \
    \ std::vector<Arc> arcs_;\n\n    void check(int v) const {\n        if (v < 0\
    \ || static_cast<std::size_t>(v) >= adj_.size())\n            throw std::out_of_range(\"\
    max-flow vertex\");\n    }\n\npublic:\n    struct Edge { int from, to; long long\
    \ capacity, flow; };\n\n    explicit MaxFlow(int n) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative graph size\");\n        adj_.resize(n);\n \
    \   }\n\n    std::size_t add_edge(int u, int v, long long cap) {\n        check(u);\
    \ check(v);\n        if (cap < 0) throw std::invalid_argument(\"negative capacity\"\
    );\n        const auto i = arcs_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i\
    \ + 1);\n        arcs_.push_back({v, cap}); arcs_.push_back({u, 0});\n       \
    \ return i / 2;\n    }\n\n    std::size_t edge_count() const { return arcs_.size()\
    \ / 2; }\n    Edge edge(std::size_t i) const {\n        if (i >= edge_count())\
    \ throw std::out_of_range(\"max-flow edge\");\n        const auto &a = arcs_[2\
    \ * i], &b = arcs_[2 * i + 1];\n        return {b.to, a.to, a.cap + b.cap, b.cap};\n\
    \    }\n\n    // Returns the additional flow, up to limit, in the current residual\
    \ network.\n    long long flow(int s, int t, long long limit = std::numeric_limits<long\
    \ long>::max()) {\n        check(s); check(t);\n        if (s == t || limit <\
    \ 0) throw std::invalid_argument(\"invalid max-flow terminals or limit\");\n \
    \       std::vector<int> level(adj_.size());\n        std::vector<std::size_t>\
    \ next(adj_.size()), path;\n        std::vector<long long> cap;\n        long\
    \ long sent = 0;\n        while (sent < limit) {\n            std::fill(level.begin(),\
    \ level.end(), -1);\n            std::queue<int> q;\n            q.push(s); level[s]\
    \ = 0;\n            while (!q.empty()) {\n                const int u = q.front();\
    \ q.pop();\n                for (auto i : adj_[u]) {\n                    auto\
    \ [v, c] = arcs_[i];\n                    if (c > 0 && level[v] == -1) {\n   \
    \                     level[v] = level[u] + 1;\n                        q.push(v);\n\
    \                    }\n                }\n            }\n            if (level[t]\
    \ == -1) break;\n            std::fill(next.begin(), next.end(), 0);\n       \
    \     while (sent < limit) {\n                path.clear(); cap.clear(); cap.push_back(limit\
    \ - sent);\n                int u = s;\n                while (u != t) {\n   \
    \                 auto& p = next[u];\n                    while (p < adj_[u].size())\
    \ {\n                        auto [v, c] = arcs_[adj_[u][p]];\n              \
    \          if (c > 0 && level[v] == level[u] + 1) break;\n                   \
    \     ++p;\n                    }\n                    if (p == adj_[u].size())\
    \ {\n                        if (path.empty()) break;\n                      \
    \  u = arcs_[path.back() ^ 1].to;\n                        path.pop_back(); cap.pop_back();\n\
    \                        ++next[u];\n                    } else {\n          \
    \              auto i = adj_[u][p];\n                        path.push_back(i);\n\
    \                        cap.push_back(std::min(cap.back(), arcs_[i].cap));\n\
    \                        u = arcs_[i].to;\n                    }\n           \
    \     }\n                if (u != t) break;\n                const auto f = cap.back();\n\
    \                for (auto i : path) {\n                    arcs_[i].cap -= f;\n\
    \                    arcs_[i ^ 1].cap += f;\n                }\n             \
    \   sent += f;\n            }\n        }\n        return sent;\n    }\n\n    //\
    \ Source-side reachability in the current residual graph.\n    std::vector<bool>\
    \ min_cut(int s) const {\n        check(s);\n        std::vector<bool> reachable(adj_.size());\n\
    \        std::queue<int> q;\n        q.push(s); reachable[s] = true;\n       \
    \ while (!q.empty()) {\n            int u = q.front(); q.pop();\n            for\
    \ (auto i : adj_[u]) {\n                auto [v, c] = arcs_[i];\n            \
    \    if (c > 0 && !reachable[v]) {\n                    reachable[v] = true;\n\
    \                    q.push(v);\n                }\n            }\n        }\n\
    \        return reachable;\n    }\n};\n\n} // namespace eez::daily\n#line 6 \"\
    daily/graph/MinimumWeightVertexSeparator.hpp\"\n#include <optional>\n#line 8 \"\
    daily/graph/MinimumWeightVertexSeparator.hpp\"\n#include <span>\n#line 10 \"daily/graph/MinimumWeightVertexSeparator.hpp\"\
    \n#include <utility>\n#line 12 \"daily/graph/MinimumWeightVertexSeparator.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct VertexSeparator {\n    long long cost = 0;\n\
    \    std::vector<int> removed;\n    std::vector<bool> reachable;\n    // Empty\
    \ for feasible instances; otherwise an S-to-T path with protected vertices only.\n\
    \    std::vector<int> protected_path;\n    bool feasible() const { return protected_path.empty();\
    \ }\n};\n\ninline VertexSeparator minimum_weight_vertex_separator(\n    std::span<const\
    \ std::optional<long long>> weights,\n    std::span<const std::pair<int, int>>\
    \ arcs,\n    std::span<const int> sources, std::span<const int> sinks) {\n   \
    \ if (weights.size() > (std::numeric_limits<int>::max() - 2u) / 2u)\n        throw\
    \ std::length_error(\"vertex separator graph too large\");\n    const int n =\
    \ static_cast<int>(weights.size());\n    auto check = [&](int v) {\n        if\
    \ (v < 0 || v >= n) throw std::out_of_range(\"vertex separator endpoint\");\n\
    \    };\n    std::vector<bool> source(n), sink(n), removable(n);\n    for (int\
    \ v : sources) { check(v); source[v] = true; }\n    for (int v : sinks) { check(v);\
    \ sink[v] = true; }\n    for (int v = 0; v < n; ++v) {\n        if (weights[v]\
    \ && *weights[v] < 0)\n            throw std::invalid_argument(\"negative vertex\
    \ separator cost\");\n        removable[v] = weights[v].has_value() && !source[v]\
    \ && !sink[v];\n    }\n    std::vector<std::vector<int>> graph(n);\n    for (auto\
    \ [u, v] : arcs) { check(u); check(v); graph[u].push_back(v); }\n    auto bfs\
    \ = [&](const std::vector<bool>& blocked) {\n        std::vector<int> parent(n,\
    \ -1);\n        std::queue<int> todo;\n        for (int v = 0; v < n; ++v) if\
    \ (source[v]) {\n            parent[v] = v; todo.push(v);\n        }\n       \
    \ while (!todo.empty()) {\n            const int u = todo.front(); todo.pop();\n\
    \            for (int v : graph[u]) if (!blocked[v] && parent[v] == -1) {\n  \
    \              parent[v] = u; todo.push(v);\n            }\n        }\n      \
    \  return parent;\n    };\n    VertexSeparator result;\n    const auto protected_parent\
    \ = bfs(removable);\n    for (int v = 0; v < n; ++v) if (sink[v] && protected_parent[v]\
    \ != -1) {\n        while (true) {\n            result.protected_path.push_back(v);\n\
    \            if (protected_parent[v] == v) break;\n            v = protected_parent[v];\n\
    \        }\n        std::reverse(result.protected_path.begin(), result.protected_path.end());\n\
    \        return result;\n    }\n\n    long long fixed = 1;\n    for (int v = 0;\
    \ v < n; ++v) if (removable[v]) {\n        if (*weights[v] > std::numeric_limits<long\
    \ long>::max() - fixed)\n            throw std::overflow_error(\"sum of removable\
    \ vertex costs too large\");\n        fixed += *weights[v];\n    }\n    MaxFlow\
    \ flow(2 * n + 2);\n    const int s = 2 * n, t = s + 1;\n    for (int v = 0; v\
    \ < n; ++v) {\n        flow.add_edge(2 * v, 2 * v + 1, removable[v] ? *weights[v]\
    \ : fixed);\n        if (source[v]) flow.add_edge(s, 2 * v, fixed);\n        if\
    \ (sink[v]) flow.add_edge(2 * v + 1, t, fixed);\n    }\n    for (auto [u, v] :\
    \ arcs) if (u != v) flow.add_edge(2 * u + 1, 2 * v, fixed);\n    result.cost =\
    \ flow.flow(s, t, fixed);\n    const auto side = flow.min_cut(s);\n    std::vector<bool>\
    \ removed(n);\n    for (int v = 0; v < n; ++v) if (removable[v] && side[2*v] &&\
    \ !side[2*v+1]) {\n        removed[v] = true;\n        result.removed.push_back(v);\n\
    \    }\n    const auto parent = bfs(removed);\n    result.reachable.resize(n);\n\
    \    for (int v = 0; v < n; ++v) result.reachable[v] = parent[v] != -1;\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumWeightVertexSeparator.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/MinimumWeightVertexSeparator.hpp.html\n\
    #include \"MaxFlow.hpp\"\n#include <algorithm>\n#include <limits>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct VertexSeparator {\n    long\
    \ long cost = 0;\n    std::vector<int> removed;\n    std::vector<bool> reachable;\n\
    \    // Empty for feasible instances; otherwise an S-to-T path with protected\
    \ vertices only.\n    std::vector<int> protected_path;\n    bool feasible() const\
    \ { return protected_path.empty(); }\n};\n\ninline VertexSeparator minimum_weight_vertex_separator(\n\
    \    std::span<const std::optional<long long>> weights,\n    std::span<const std::pair<int,\
    \ int>> arcs,\n    std::span<const int> sources, std::span<const int> sinks) {\n\
    \    if (weights.size() > (std::numeric_limits<int>::max() - 2u) / 2u)\n     \
    \   throw std::length_error(\"vertex separator graph too large\");\n    const\
    \ int n = static_cast<int>(weights.size());\n    auto check = [&](int v) {\n \
    \       if (v < 0 || v >= n) throw std::out_of_range(\"vertex separator endpoint\"\
    );\n    };\n    std::vector<bool> source(n), sink(n), removable(n);\n    for (int\
    \ v : sources) { check(v); source[v] = true; }\n    for (int v : sinks) { check(v);\
    \ sink[v] = true; }\n    for (int v = 0; v < n; ++v) {\n        if (weights[v]\
    \ && *weights[v] < 0)\n            throw std::invalid_argument(\"negative vertex\
    \ separator cost\");\n        removable[v] = weights[v].has_value() && !source[v]\
    \ && !sink[v];\n    }\n    std::vector<std::vector<int>> graph(n);\n    for (auto\
    \ [u, v] : arcs) { check(u); check(v); graph[u].push_back(v); }\n    auto bfs\
    \ = [&](const std::vector<bool>& blocked) {\n        std::vector<int> parent(n,\
    \ -1);\n        std::queue<int> todo;\n        for (int v = 0; v < n; ++v) if\
    \ (source[v]) {\n            parent[v] = v; todo.push(v);\n        }\n       \
    \ while (!todo.empty()) {\n            const int u = todo.front(); todo.pop();\n\
    \            for (int v : graph[u]) if (!blocked[v] && parent[v] == -1) {\n  \
    \              parent[v] = u; todo.push(v);\n            }\n        }\n      \
    \  return parent;\n    };\n    VertexSeparator result;\n    const auto protected_parent\
    \ = bfs(removable);\n    for (int v = 0; v < n; ++v) if (sink[v] && protected_parent[v]\
    \ != -1) {\n        while (true) {\n            result.protected_path.push_back(v);\n\
    \            if (protected_parent[v] == v) break;\n            v = protected_parent[v];\n\
    \        }\n        std::reverse(result.protected_path.begin(), result.protected_path.end());\n\
    \        return result;\n    }\n\n    long long fixed = 1;\n    for (int v = 0;\
    \ v < n; ++v) if (removable[v]) {\n        if (*weights[v] > std::numeric_limits<long\
    \ long>::max() - fixed)\n            throw std::overflow_error(\"sum of removable\
    \ vertex costs too large\");\n        fixed += *weights[v];\n    }\n    MaxFlow\
    \ flow(2 * n + 2);\n    const int s = 2 * n, t = s + 1;\n    for (int v = 0; v\
    \ < n; ++v) {\n        flow.add_edge(2 * v, 2 * v + 1, removable[v] ? *weights[v]\
    \ : fixed);\n        if (source[v]) flow.add_edge(s, 2 * v, fixed);\n        if\
    \ (sink[v]) flow.add_edge(2 * v + 1, t, fixed);\n    }\n    for (auto [u, v] :\
    \ arcs) if (u != v) flow.add_edge(2 * u + 1, 2 * v, fixed);\n    result.cost =\
    \ flow.flow(s, t, fixed);\n    const auto side = flow.min_cut(s);\n    std::vector<bool>\
    \ removed(n);\n    for (int v = 0; v < n; ++v) if (removable[v] && side[2*v] &&\
    \ !side[2*v+1]) {\n        removed[v] = true;\n        result.removed.push_back(v);\n\
    \    }\n    const auto parent = bfs(removed);\n    result.reachable.resize(n);\n\
    \    for (int v = 0; v < n; ++v) result.reachable[v] = parent[v] != -1;\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/graph/MinimumWeightVertexSeparator.hpp
  requiredBy:
  - tests/daily_minimum_weight_vertex_separator.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/MinimumWeightVertexSeparator.hpp
layout: document
title: "\u6700\u5C0F\u91CD\u307F\u9802\u70B9\u5206\u96E2\u96C6\u5408 (MinimumWeightVertexSeparator)"
---

有向グラフ、各頂点の削除費用、削除できない頂点、始点集合と終点集合が与えられる。全ての始点から全ての終点への経路を遮断する、削除費用の総和が最小の頂点集合を求める。

## 問題例

複数の入口から出口へ通じる有向回路が与えられる。保護された中継点を残したまま、最小費用で入口から出口への全経路を遮断する。

## API

- `minimum_weight_vertex_separator(weights, arcs, sources, sinks)`: `weights[v]` は非負費用、`nullopt` は削除禁止。始点・終点は費用の指定に関係なく削除禁止。
- `VertexSeparator::feasible()`: 遮断可能なら真。`cost`、昇順の `removed`、削除後に始点集合から到達できる頂点のビット列 `reachable` を返す。
- 遮断不能なら `protected_path` が始点から終点への削除禁止頂点だけを通る頂点列、他の出力は空または 0。始点と終点を兼ねる頂点は長さ 0 の経路が証拠になる。
- 自己ループと多重辺を許す。無向辺は両向きを入れる。始点列・終点列の重複は同じ一頂点として扱う。遮断可能な場合、削除可能な全頂点の費用合計が `LLONG_MAX - 1` を超えると `std::overflow_error`。削除禁止の経路で遮断不能と確定した場合、この総和は検査しない。

## 計算量

時間 $O(N^2(N+M)+S+T)$、領域 $O(N+M)$（$N\geq 1$）。
$N$ は頂点数、$M$ は辺数、$S,T$ は始点・終点の入力件数（重複込み）。遮断不能な場合は最大流を行わず、時間 $O(N+M+S+T)$。すべて空なら定数時間・領域です。 C++20、AVX2 不要です。

各頂点を入側と出側に分け、その間の辺の容量を削除費用とする。削除可能な全頂点を取り除いても残る経路があれば、遮断不能の証拠になる。

```cpp
#include "daily/graph/MinimumWeightVertexSeparator.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;

        const std::vector<std::optional<long long>> costs{std::nullopt, 4, 2, std::nullopt};
        const std::vector<std::pair<int,int>> arcs{ {0,1}, {1,2}, {2,3} };
        const std::vector<int> sources{0}, sinks{3};
        const auto a = minimum_weight_vertex_separator(costs, arcs, sources, sinks);
        assert(a.feasible() && a.cost == 2 && a.removed == std::vector<int>{2});
}
```
