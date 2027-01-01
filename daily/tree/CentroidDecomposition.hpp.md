---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/active_forest_best_pair.cpp
    title: benchmarks/active_forest_best_pair.cpp
  - icon: ':warning:'
    path: daily/tree/DynamicTreeDistanceMoments.hpp
    title: "\u9802\u70B9\u91CD\u307F\u306E\u66F4\u65B0\u3068\u68EE\u306E\u8DDD\u96E2\
      \u30E2\u30FC\u30E1\u30F3\u30C8 (DynamicTreeDistanceMoments)"
  - icon: ':warning:'
    path: daily/tree/DynamicTreeRadiusCount.hpp
    title: "\u68EE\u306E\u6709\u52B9\u9802\u70B9\u306E\u8DDD\u96E2\u7BC4\u56F2\u30FB\
      \u9806\u4F4D\u554F\u3044\u5408\u308F\u305B (DynamicTreeRadiusCount)"
  - icon: ':warning:'
    path: daily/tree/NearestActiveTreeVertex.hpp
    title: "\u68EE\u4E0A\u306E\u6700\u5BC4\u308A\u6709\u52B9\u9802\u70B9"
  - icon: ':warning:'
    path: daily/tree/NearestTreeColor.hpp
    title: "\u68EE\u306E\u6307\u5B9A\u8272\u3078\u306E\u6700\u8FD1\u508D (NearestTreeColor)"
  - icon: ':warning:'
    path: daily/tree/SignedActiveTreeExtrema.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u8FBA\u306E\u68EE\u3067\u306E\u6709\u52B9\u9802\
      \u70B9\u307E\u3067\u306E\u6700\u5C0F\u30FB\u6700\u5927\u91CD\u307F (SignedActiveTreeExtrema)"
  - icon: ':warning:'
    path: daily/tree/TreeRadiusCover.hpp
    title: "\u68EE\u306E\u6307\u5B9A\u9802\u70B9\u3092\u8986\u3046\u6700\u5C11\u306E\
      \u4E2D\u5FC3"
  - icon: ':warning:'
    path: fast/tree/ActiveForestBestPair.hpp
    title: "\u52D5\u7684\u306A\u6709\u52B9\u9802\u70B9\u5BFE\u306E\u30D1\u30B9\u91CD\
      \u307F\uFF0B\u4E21\u7AEF\u8CBB\u7528\u306E\u6700\u5C0F\u5024\u30FB\u6700\u5927\
      \u5024\uFF08\u68EE\uFF09"
  - icon: ':warning:'
    path: tests/active_forest_best_pair.cpp
    title: tests/active_forest_best_pair.cpp
  - icon: ':warning:'
    path: tests/daily_dynamic_tree_distance_moments.cpp
    title: tests/daily_dynamic_tree_distance_moments.cpp
  - icon: ':warning:'
    path: tests/daily_dynamic_tree_radius_count.cpp
    title: tests/daily_dynamic_tree_radius_count.cpp
  - icon: ':warning:'
    path: tests/daily_graph_batch_and_dynamic.cpp
    title: tests/daily_graph_batch_and_dynamic.cpp
  - icon: ':warning:'
    path: tests/daily_graph_resilience_and_cover.cpp
    title: tests/daily_graph_resilience_and_cover.cpp
  - icon: ':warning:'
    path: tests/daily_signed_active_tree_extrema.cpp
    title: tests/daily_signed_active_tree_extrema.cpp
  - icon: ':warning:'
    path: tests/daily_tree_color_and_cardinality.cpp
    title: tests/daily_tree_color_and_cardinality.cpp
  - icon: ':warning:'
    path: tests/linear_vertex_decomposition.cpp
    title: tests/linear_vertex_decomposition.cpp
  - icon: ':warning:'
    path: tests/standard_trees_undirected.cpp
    title: tests/standard_trees_undirected.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/CentroidDecomposition.hpp
  bundledCode: "#line 2 \"daily/tree/CentroidDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html\n\
    #include <algorithm>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Unweighted forest. dist[v][i]\
    \ is the original-tree distance to the\n// centroid ancestor at depth i (if distances\
    \ were requested).\nstruct CentroidDecomposition {\n    std::vector<int> parent,\
    \ level;\n    std::vector<std::vector<int>> dist;\n\n    CentroidDecomposition(int\
    \ n, std::span<const std::pair<int,int>> edges,\n                          bool\
    \ store_distances = false) {\n        if (n < 0 || edges.size() > (n ? std::size_t(n\
    \ - 1) : 0))\n            throw std::invalid_argument(\"expected a forest\");\n\
    \        std::vector<std::vector<int>> adj(n);\n        for (auto [u, v] : edges)\
    \ {\n            if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range(\"\
    forest endpoint\");\n            adj[u].push_back(v); adj[v].push_back(u);\n \
    \       }\n        parent.assign(n, -1); level.assign(n, -1);\n        if (store_distances)\
    \ dist.resize(n);\n        std::vector<int> tree_parent(n), sub(n), seen(n, -1),\
    \ order;\n        std::vector<std::pair<int,int>> todo;\n        int epoch = 0;\n\
    \        for (int root = 0; root < n; ++root) if (level[root] < 0) {\n       \
    \     todo.emplace_back(root, -1);\n            while (!todo.empty()) {\n    \
    \            auto [s, p] = todo.back(); todo.pop_back();\n                order.assign(1,\
    \ s); tree_parent[s] = -1; seen[s] = epoch;\n                for (std::size_t\
    \ k = 0; k < order.size(); ++k) {\n                    int u = order[k]; sub[u]\
    \ = 1;\n                    for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u])\
    \ {\n                        if (seen[v] == epoch) throw std::invalid_argument(\"\
    forest has a cycle\");\n                        seen[v] = epoch; tree_parent[v]\
    \ = u; order.push_back(v);\n                    }\n                }\n       \
    \         ++epoch;\n                const int count = int(order.size());\n   \
    \             // Follow the only child whose subtree exceeds half, if it exists.\n\
    \                int c = s;\n                for (auto it = order.rbegin(); it\
    \ != order.rend(); ++it) {\n                    int u = *it;\n               \
    \     if (tree_parent[u] >= 0) sub[tree_parent[u]] += sub[u];\n              \
    \      if (sub[u] > count / 2 && c == s) c = u;\n                }\n         \
    \       parent[c] = p; level[c] = p == -1 ? 0 : level[p] + 1;\n              \
    \  if (store_distances) {\n                    order.assign(1, c); tree_parent[c]\
    \ = -1; dist[c].push_back(0);\n                    for (std::size_t k = 0; k <\
    \ order.size(); ++k) {\n                        int u = order[k];\n          \
    \              for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u]) {\n\
    \                            tree_parent[v] = u; dist[v].push_back(dist[u].back()\
    \ + 1);\n                            order.push_back(v);\n                   \
    \     }\n                    }\n                }\n                for (int v\
    \ : adj[c]) if (level[v] < 0) todo.emplace_back(v, c);\n            }\n      \
    \  }\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/CentroidDecomposition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html\n\
    #include <algorithm>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Unweighted forest. dist[v][i]\
    \ is the original-tree distance to the\n// centroid ancestor at depth i (if distances\
    \ were requested).\nstruct CentroidDecomposition {\n    std::vector<int> parent,\
    \ level;\n    std::vector<std::vector<int>> dist;\n\n    CentroidDecomposition(int\
    \ n, std::span<const std::pair<int,int>> edges,\n                          bool\
    \ store_distances = false) {\n        if (n < 0 || edges.size() > (n ? std::size_t(n\
    \ - 1) : 0))\n            throw std::invalid_argument(\"expected a forest\");\n\
    \        std::vector<std::vector<int>> adj(n);\n        for (auto [u, v] : edges)\
    \ {\n            if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range(\"\
    forest endpoint\");\n            adj[u].push_back(v); adj[v].push_back(u);\n \
    \       }\n        parent.assign(n, -1); level.assign(n, -1);\n        if (store_distances)\
    \ dist.resize(n);\n        std::vector<int> tree_parent(n), sub(n), seen(n, -1),\
    \ order;\n        std::vector<std::pair<int,int>> todo;\n        int epoch = 0;\n\
    \        for (int root = 0; root < n; ++root) if (level[root] < 0) {\n       \
    \     todo.emplace_back(root, -1);\n            while (!todo.empty()) {\n    \
    \            auto [s, p] = todo.back(); todo.pop_back();\n                order.assign(1,\
    \ s); tree_parent[s] = -1; seen[s] = epoch;\n                for (std::size_t\
    \ k = 0; k < order.size(); ++k) {\n                    int u = order[k]; sub[u]\
    \ = 1;\n                    for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u])\
    \ {\n                        if (seen[v] == epoch) throw std::invalid_argument(\"\
    forest has a cycle\");\n                        seen[v] = epoch; tree_parent[v]\
    \ = u; order.push_back(v);\n                    }\n                }\n       \
    \         ++epoch;\n                const int count = int(order.size());\n   \
    \             // Follow the only child whose subtree exceeds half, if it exists.\n\
    \                int c = s;\n                for (auto it = order.rbegin(); it\
    \ != order.rend(); ++it) {\n                    int u = *it;\n               \
    \     if (tree_parent[u] >= 0) sub[tree_parent[u]] += sub[u];\n              \
    \      if (sub[u] > count / 2 && c == s) c = u;\n                }\n         \
    \       parent[c] = p; level[c] = p == -1 ? 0 : level[p] + 1;\n              \
    \  if (store_distances) {\n                    order.assign(1, c); tree_parent[c]\
    \ = -1; dist[c].push_back(0);\n                    for (std::size_t k = 0; k <\
    \ order.size(); ++k) {\n                        int u = order[k];\n          \
    \              for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u]) {\n\
    \                            tree_parent[v] = u; dist[v].push_back(dist[u].back()\
    \ + 1);\n                            order.push_back(v);\n                   \
    \     }\n                    }\n                }\n                for (int v\
    \ : adj[c]) if (level[v] < 0) todo.emplace_back(v, c);\n            }\n      \
    \  }\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/CentroidDecomposition.hpp
  requiredBy:
  - tests/daily_signed_active_tree_extrema.cpp
  - tests/linear_vertex_decomposition.cpp
  - tests/daily_graph_batch_and_dynamic.cpp
  - tests/active_forest_best_pair.cpp
  - tests/daily_dynamic_tree_distance_moments.cpp
  - tests/daily_dynamic_tree_radius_count.cpp
  - tests/daily_graph_resilience_and_cover.cpp
  - tests/standard_trees_undirected.cpp
  - tests/daily_tree_color_and_cardinality.cpp
  - benchmarks/active_forest_best_pair.cpp
  - daily/tree/SignedActiveTreeExtrema.hpp
  - daily/tree/NearestTreeColor.hpp
  - daily/tree/DynamicTreeRadiusCount.hpp
  - daily/tree/DynamicTreeDistanceMoments.hpp
  - daily/tree/TreeRadiusCover.hpp
  - daily/tree/NearestActiveTreeVertex.hpp
  - fast/tree/ActiveForestBestPair.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/CentroidDecomposition.hpp
layout: document
title: "\u91CD\u5FC3\u5206\u89E3\uFF08\u91CD\u5FC3\u6728\u30FB\u91CD\u5FC3\u7956\u5148\
  \u307E\u3067\u306E\u8DDD\u96E2\uFF09"
---

無向森に対し、各連結成分を重心で再帰的に分割した重心木を求める。
距離を保存する場合は、各頂点とその重心祖先との**元の森における距離**も求める。

## API

`CentroidDecomposition(n, edges, store_distances=false)`: 0 始まりの頂点番号の対を渡す。重心の判定基準は頂点数。
重心が二つある部分木では、どちらを選ぶかは規定しません。
空の森や孤立頂点を許し、自己ループ・平行辺を含む森でない入力には `std::invalid_argument`。範囲外の端点は `std::out_of_range`。

- `parent[v]`: 重心木の親。各成分の根では $-1$。
- `level[v]`: 成分の根を深さ 0 とする重心木の深さ。
- `dist[v][i]`: 深さ $i$ の重心祖先までの元の森での辺数。$0\le i\le \mathtt{level}[v]$。保存を指定しない場合は `dist` 自体が空。

```cpp
#include "daily/tree/CentroidDecomposition.hpp"
int main() {
    std::vector<std::pair<int, int>> e = { {0, 1}, {1, 2}, {1, 3} };
    eez::daily::CentroidDecomposition c(4, e, true);
    // 頂点 0 の重心祖先をたどり、元の木で 1 辺離れた重心を得る。
    for (int a = 0; a != -1; a = c.parent[a])
        if (c.dist[0][c.level[a]] == 1) return a != 1;
    return 1;
}
```

## 計算量

重心を取り除くと、残る各成分の頂点数は元の半分以下になる。
構築は $O(N\log N)$、親をたどる列挙は $O(\log N)$（$N\le1$ では定数時間）。
距離表を除いた作業領域は $O(N)$。距離表は各頂点につき重心木の深さに $1$ を足した要素数で、最悪 $O(N\log N)$（$N\leq 1$ では定数領域）。深い森でも再帰スタックは使いません。
