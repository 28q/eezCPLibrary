---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/cactus_distance_extrema.cpp
    title: benchmarks/cactus_distance_extrema.cpp
  - icon: ':warning:'
    path: benchmarks/cactus_vertex_failures.cpp
    title: benchmarks/cactus_vertex_failures.cpp
  - icon: ':warning:'
    path: daily/algorithm/SingleToggleComponentProfile.hpp
    title: "\u4EFB\u610F\u306E\u4E00\u30DE\u30B9\u3092\u53CD\u8EE2\u3057\u305F\u5F8C\
      \u306E\u9023\u7D50\u6210\u5206\u6570\u3092\u5168\u3066\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/graph/CactusConvexFlow.hpp
    title: "\u30AB\u30AF\u30BF\u30B9\u4E0A\u306E\u51F8\u8CBB\u7528\u30D5\u30ED\u30FC"
  - icon: ':warning:'
    path: daily/graph/CactusIndependentSet.hpp
    title: "\u30AB\u30AF\u30BF\u30B9\u30B0\u30E9\u30D5\u306E\u6700\u5927\u91CD\u307F\
      \u72EC\u7ACB\u96C6\u5408 (CactusIndependentSet)"
  - icon: ':warning:'
    path: daily/graph/CactusPathFold.hpp
    title: "\u30AB\u30AF\u30BF\u30B9\u4E0A\u306E\u5358\u7D14\u8DEF\u7A4D\u548C"
  - icon: ':warning:'
    path: fast/graph/CactusDistanceExtrema.hpp
    title: "\u30AB\u30AF\u30BF\u30B9\u68EE\u306E\u5168\u9802\u70B9\u304B\u3089\u306E\
      \u8DDD\u96E2\uFF0B\u9802\u70B9\u91CD\u307F\u306E\u6700\u5C0F\u5024\u30FB\u6700\
      \u5927\u5024"
  - icon: ':warning:'
    path: fast/graph/CactusVertexFailureIndex.hpp
    title: "\u30AB\u30AF\u30BF\u30B9\u30B0\u30E9\u30D5\u306E\u9AD8\u30052\u9802\u70B9\
      \u524A\u9664\u5F8C\u306E\u9023\u7D50\u6027\u30FB\u6210\u5206\u30B5\u30A4\u30BA"
  - icon: ':warning:'
    path: tests/block_cut_forest.cpp
    title: tests/block_cut_forest.cpp
  - icon: ':warning:'
    path: tests/cactus_convex_flow.cpp
    title: tests/cactus_convex_flow.cpp
  - icon: ':warning:'
    path: tests/cactus_distance_extrema.cpp
    title: tests/cactus_distance_extrema.cpp
  - icon: ':warning:'
    path: tests/cactus_path_fold.cpp
    title: tests/cactus_path_fold.cpp
  - icon: ':warning:'
    path: tests/daily_cactus_independent_set.cpp
    title: tests/daily_cactus_independent_set.cpp
  - icon: ':warning:'
    path: tests/fast_cactus_vertex_failure_index.cpp
    title: tests/fast_cactus_vertex_failure_index.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20.cpp
    title: tests/sequence_grid2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20_samples.cpp
    title: tests/sequence_grid2_20_samples.cpp
  - icon: ':warning:'
    path: verify/custom/cactus_convex_flow.cpp
    title: verify/custom/cactus_convex_flow.cpp
  - icon: ':warning:'
    path: verify/custom/cactus_path_fold.cpp
    title: verify/custom/cactus_path_fold.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-biconnected-components.test.cpp
    title: verify/verify-yosupo-graph/yosupo-biconnected-components.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/BlockCutForest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BlockCutForest.hpp
  bundledCode: "#line 2 \"daily/graph/BlockCutForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BlockCutForest.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass BlockCutForest {\n    std::vector<std::vector<int>> blocks_, cuts_;\n\
    \    std::vector<std::size_t> edge_block_;\n    std::vector<int> tin_, tout_,\
    \ component_;\n    int components_ = 0;\n\n    void check(int v) const {\n   \
    \     if (v < 0 || static_cast<std::size_t>(v) >= tin_.size())\n            throw\
    \ std::out_of_range(\"block-cut forest vertex outside graph\");\n    }\n\n   \
    \ int part(int v, int x) const {\n        const auto& children = cuts_[x];\n \
    \       auto it = std::upper_bound(children.begin(), children.end(), tin_[v],\n\
    \                                   [&](int time, int child) { return time < tin_[child];\
    \ });\n        if (it != children.begin() && tin_[v] < tout_[*--it]) return *it;\n\
    \        return -1;\n    }\n\n    int local_parts(int x) const {\n        return\
    \ static_cast<int>(cuts_[x].size()) + (component_[x] != x);\n    }\n\npublic:\n\
    \    BlockCutForest(int n, std::span<const std::pair<int, int>> edges) {\n   \
    \     if (n < 0) throw std::invalid_argument(\"negative block-cut forest size\"\
    );\n        if (edges.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many block-cut forest edges\");\n \
    \       tin_.assign(n, -1);\n        tout_.resize(n);\n        component_.resize(n);\n\
    \        cuts_.resize(n);\n        edge_block_.resize(edges.size());\n\n     \
    \   std::vector<std::vector<int>> adjacency(n);\n        for (int i = 0; i < static_cast<int>(edges.size());\
    \ ++i) {\n            const auto [u, v] = edges[i];\n            check(u); check(v);\n\
    \            if (u == v) throw std::invalid_argument(\"block-cut forest does not\
    \ accept self-loops\");\n            adjacency[u].push_back(i);\n            adjacency[v].push_back(i);\n\
    \        }\n        // An edge stack stores exactly the discovered edges not yet\
    \ assigned to a block.\n        struct Frame { int v, parent_edge; std::size_t\
    \ next = 0; };\n        std::vector<Frame> dfs;\n        std::vector<int> pending,\
    \ low(n), stamp(n, -1);\n        int timer = 0;\n        for (int root = 0; root\
    \ < n; ++root) {\n            if (tin_[root] != -1) continue;\n            ++components_;\n\
    \            tin_[root] = low[root] = timer++;\n            component_[root] =\
    \ root;\n            if (adjacency[root].empty()) {\n                blocks_.push_back({root});\n\
    \                tout_[root] = timer;\n                continue;\n           \
    \ }\n            dfs.push_back({root, -1});\n            while (!dfs.empty())\
    \ {\n                const int v = dfs.back().v, parent_edge = dfs.back().parent_edge;\n\
    \                if (dfs.back().next < adjacency[v].size()) {\n              \
    \      const int e = adjacency[v][dfs.back().next++];\n                    if\
    \ (e == parent_edge) continue;\n                    const auto [a, b] = edges[e];\n\
    \                    const int w = a == v ? b : a;\n                    if (tin_[w]\
    \ == -1) {\n                        pending.push_back(e);\n                  \
    \      tin_[w] = low[w] = timer++;\n                        component_[w] = root;\n\
    \                        dfs.push_back({w, e});\n                    } else if\
    \ (tin_[w] < tin_[v]) {\n                        pending.push_back(e);\n     \
    \                   low[v] = std::min(low[v], tin_[w]);\n                    }\n\
    \                    continue;\n                }\n\n                tout_[v]\
    \ = timer;\n                dfs.pop_back();\n                if (parent_edge ==\
    \ -1) continue;\n                const int parent = dfs.back().v;\n          \
    \      low[parent] = std::min(low[parent], low[v]);\n                if (low[v]\
    \ < tin_[parent]) continue;\n                cuts_[parent].push_back(v);\n   \
    \             // Use the triggering edge ID as a unique stamp, even with singleton\
    \ blocks.\n                const auto id = blocks_.size();\n                blocks_.emplace_back();\n\
    \                auto& block = blocks_.back();\n                for (int e = -1;\
    \ e != parent_edge;) {\n                    e = pending.back();\n            \
    \        pending.pop_back();\n                    edge_block_[e] = id;\n     \
    \               const auto [a, b] = edges[e];\n                    for (int x\
    \ : {a, b})\n                        if (stamp[x] != parent_edge) {\n        \
    \                    stamp[x] = parent_edge;\n                            block.push_back(x);\n\
    \                        }\n                }\n            }\n        }\n    }\n\
    \n    const std::vector<std::vector<int>>& blocks() const { return blocks_; }\n\
    \    const std::vector<std::size_t>& edge_blocks() const { return edge_block_;\
    \ }\n    int components() const { return components_; }\n\n    bool is_articulation(int\
    \ v) const { check(v); return local_parts(v) > 1; }\n\n    int components_without(int\
    \ v) const { check(v); return components_ - 1 + local_parts(v); }\n\n    bool\
    \ connected_without(int u, int v, int removed) const {\n        check(u); check(v);\
    \ check(removed);\n        if (u == removed || v == removed || component_[u] !=\
    \ component_[v]) return false;\n        return component_[u] != component_[removed]\
    \ || part(u, removed) == part(v, removed);\n    }\n\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> incidence_edges() const {\n        std::vector<std::pair<std::size_t,\
    \ std::size_t>> out;\n        for (std::size_t i = 0; i < blocks_.size(); ++i)\n\
    \            for (int v : blocks_[i]) out.emplace_back(v, tin_.size() + i);\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BlockCutForest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/BlockCutForest.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass BlockCutForest {\n    std::vector<std::vector<int>> blocks_, cuts_;\n\
    \    std::vector<std::size_t> edge_block_;\n    std::vector<int> tin_, tout_,\
    \ component_;\n    int components_ = 0;\n\n    void check(int v) const {\n   \
    \     if (v < 0 || static_cast<std::size_t>(v) >= tin_.size())\n            throw\
    \ std::out_of_range(\"block-cut forest vertex outside graph\");\n    }\n\n   \
    \ int part(int v, int x) const {\n        const auto& children = cuts_[x];\n \
    \       auto it = std::upper_bound(children.begin(), children.end(), tin_[v],\n\
    \                                   [&](int time, int child) { return time < tin_[child];\
    \ });\n        if (it != children.begin() && tin_[v] < tout_[*--it]) return *it;\n\
    \        return -1;\n    }\n\n    int local_parts(int x) const {\n        return\
    \ static_cast<int>(cuts_[x].size()) + (component_[x] != x);\n    }\n\npublic:\n\
    \    BlockCutForest(int n, std::span<const std::pair<int, int>> edges) {\n   \
    \     if (n < 0) throw std::invalid_argument(\"negative block-cut forest size\"\
    );\n        if (edges.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many block-cut forest edges\");\n \
    \       tin_.assign(n, -1);\n        tout_.resize(n);\n        component_.resize(n);\n\
    \        cuts_.resize(n);\n        edge_block_.resize(edges.size());\n\n     \
    \   std::vector<std::vector<int>> adjacency(n);\n        for (int i = 0; i < static_cast<int>(edges.size());\
    \ ++i) {\n            const auto [u, v] = edges[i];\n            check(u); check(v);\n\
    \            if (u == v) throw std::invalid_argument(\"block-cut forest does not\
    \ accept self-loops\");\n            adjacency[u].push_back(i);\n            adjacency[v].push_back(i);\n\
    \        }\n        // An edge stack stores exactly the discovered edges not yet\
    \ assigned to a block.\n        struct Frame { int v, parent_edge; std::size_t\
    \ next = 0; };\n        std::vector<Frame> dfs;\n        std::vector<int> pending,\
    \ low(n), stamp(n, -1);\n        int timer = 0;\n        for (int root = 0; root\
    \ < n; ++root) {\n            if (tin_[root] != -1) continue;\n            ++components_;\n\
    \            tin_[root] = low[root] = timer++;\n            component_[root] =\
    \ root;\n            if (adjacency[root].empty()) {\n                blocks_.push_back({root});\n\
    \                tout_[root] = timer;\n                continue;\n           \
    \ }\n            dfs.push_back({root, -1});\n            while (!dfs.empty())\
    \ {\n                const int v = dfs.back().v, parent_edge = dfs.back().parent_edge;\n\
    \                if (dfs.back().next < adjacency[v].size()) {\n              \
    \      const int e = adjacency[v][dfs.back().next++];\n                    if\
    \ (e == parent_edge) continue;\n                    const auto [a, b] = edges[e];\n\
    \                    const int w = a == v ? b : a;\n                    if (tin_[w]\
    \ == -1) {\n                        pending.push_back(e);\n                  \
    \      tin_[w] = low[w] = timer++;\n                        component_[w] = root;\n\
    \                        dfs.push_back({w, e});\n                    } else if\
    \ (tin_[w] < tin_[v]) {\n                        pending.push_back(e);\n     \
    \                   low[v] = std::min(low[v], tin_[w]);\n                    }\n\
    \                    continue;\n                }\n\n                tout_[v]\
    \ = timer;\n                dfs.pop_back();\n                if (parent_edge ==\
    \ -1) continue;\n                const int parent = dfs.back().v;\n          \
    \      low[parent] = std::min(low[parent], low[v]);\n                if (low[v]\
    \ < tin_[parent]) continue;\n                cuts_[parent].push_back(v);\n   \
    \             // Use the triggering edge ID as a unique stamp, even with singleton\
    \ blocks.\n                const auto id = blocks_.size();\n                blocks_.emplace_back();\n\
    \                auto& block = blocks_.back();\n                for (int e = -1;\
    \ e != parent_edge;) {\n                    e = pending.back();\n            \
    \        pending.pop_back();\n                    edge_block_[e] = id;\n     \
    \               const auto [a, b] = edges[e];\n                    for (int x\
    \ : {a, b})\n                        if (stamp[x] != parent_edge) {\n        \
    \                    stamp[x] = parent_edge;\n                            block.push_back(x);\n\
    \                        }\n                }\n            }\n        }\n    }\n\
    \n    const std::vector<std::vector<int>>& blocks() const { return blocks_; }\n\
    \    const std::vector<std::size_t>& edge_blocks() const { return edge_block_;\
    \ }\n    int components() const { return components_; }\n\n    bool is_articulation(int\
    \ v) const { check(v); return local_parts(v) > 1; }\n\n    int components_without(int\
    \ v) const { check(v); return components_ - 1 + local_parts(v); }\n\n    bool\
    \ connected_without(int u, int v, int removed) const {\n        check(u); check(v);\
    \ check(removed);\n        if (u == removed || v == removed || component_[u] !=\
    \ component_[v]) return false;\n        return component_[u] != component_[removed]\
    \ || part(u, removed) == part(v, removed);\n    }\n\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> incidence_edges() const {\n        std::vector<std::pair<std::size_t,\
    \ std::size_t>> out;\n        for (std::size_t i = 0; i < blocks_.size(); ++i)\n\
    \            for (int v : blocks_[i]) out.emplace_back(v, tin_.size() + i);\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/BlockCutForest.hpp
  requiredBy:
  - fast/graph/CactusVertexFailureIndex.hpp
  - fast/graph/CactusDistanceExtrema.hpp
  - benchmarks/cactus_distance_extrema.cpp
  - benchmarks/cactus_vertex_failures.cpp
  - daily/algorithm/SingleToggleComponentProfile.hpp
  - daily/graph/CactusIndependentSet.hpp
  - daily/graph/CactusPathFold.hpp
  - daily/graph/CactusConvexFlow.hpp
  - verify/custom/cactus_path_fold.cpp
  - verify/custom/cactus_convex_flow.cpp
  - tests/sequence_grid2_20.cpp
  - tests/daily_cactus_independent_set.cpp
  - tests/fast_cactus_vertex_failure_index.cpp
  - tests/cactus_path_fold.cpp
  - tests/block_cut_forest.cpp
  - tests/cactus_distance_extrema.cpp
  - tests/cactus_convex_flow.cpp
  - tests/sequence_grid2_20_samples.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-biconnected-components.test.cpp
documentation_of: daily/graph/BlockCutForest.hpp
layout: document
title: "\u4E8C\u91CD\u9023\u7D50\u6210\u5206\u30FB\u95A2\u7BC0\u70B9\u30FB1\u9802\u70B9\
  \u524A\u9664\u5F8C\u306E\u9023\u7D50\u6027"
---

無向グラフに対して、頂点二重連結成分と、指定した一頂点を除いた後の連結性を求める。
平行辺は扱えますが、自己ループは受け付けません。孤立点は 1 頂点、橋は 2 頂点の成分になります。

## API

`eez::daily::BlockCutForest(n, edges)` で構築します。
頂点番号は `0..n-1`、辺は `std::span<const std::pair<int,int>>` で渡します。
辺数は `int` に収まる必要があります。末端の頂点番号が範囲外なら `std::out_of_range`、
負の頂点数や自己ループは `std::invalid_argument` です。

- `blocks()`：二重連結成分ごとの頂点列。頂点列の順や成分の並びは未規定。内部の列への読み取り専用参照を返す。
- `edge_blocks()`：入力した各辺に対して、その辺が含まれる `blocks()` の添字を返す。辺の入力順に対応する内部配列への読み取り専用参照。
- `incidence_edges()`：元の頂点 $v$ と、それを含む成分 $i$ を `(v,n+i)` で結んだ森の辺列です。
  関節点だけでなく、元グラフのすべての頂点を含む形式です。
- `components()`：構築したグラフ全体の連結成分数。
- `is_articulation(v)`：頂点 v の削除で連結成分数が増えるかを返します。
- `components_without(v)`：頂点 v と接続辺を除いた残りのグラフ全体の連結成分数。
- `connected_without(u, v, removed)`：指定の1頂点を除いた場合の u と v の連結性。
  照会は毎回元のグラフから独立に行います。u または v が削除点なら `false`。$u=v$ で削除対象でなければ `true`。三つの頂点を事前に検査するため範囲外は `std::out_of_range`。

```cpp
#include "daily/graph/BlockCutForest.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    const std::vector<std::pair<int, int>> edges{ {0, 1}, {0, 1}, {1, 2} };
    const eez::daily::BlockCutForest forest(4, edges); // 3 は孤立点
    assert(forest.components() == 2);
    assert(forest.is_articulation(1) && forest.components_without(1) == 3);
    assert(!forest.connected_without(0, 2, 1));
    assert(forest.connected_without(0, 2, 3));
    assert(forest.edge_blocks()[0] == forest.edge_blocks()[1]);
}
```

## 計算量

前処理時間・領域は $O(N+M)$。DFS は再帰を使いません。
`components()`、`is_articulation`、`components_without` は $O(1)$。`incidence_edges()` は $O(N+M)$。
`connected_without` は削除点 $x$ の切断される DFS 子部分木の数を $S_x$ として $O(\log S_x)$。異なる元成分の頂点対、端点自体の削除、削除点が別成分の場合は定数時間。切断される子部分木が $1$ 個以下なら連結性判定も定数時間。
`low[child] >= tin[x]` を満たす子の DFS 部分木は、x の削除でそれぞれ別の成分になります。
部分木の区間を二分探索し、区間外の頂点は同じ残り側として判定します。

参考：[Tarjan, Depth-First Search and Linear Graph Algorithms](https://doi.org/10.1137/0201010)。
検証：[Biconnected Components](https://judge.yosupo.jp/problem/biconnected_components)（成分の頂点列）。
