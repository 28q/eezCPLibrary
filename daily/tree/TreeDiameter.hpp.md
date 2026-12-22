---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/cactus_distance_extrema.cpp
    title: benchmarks/cactus_distance_extrema.cpp
  - icon: ':warning:'
    path: daily/graph/UnicyclicGraphDiameter.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u5358\u9589\u8DEF\u30B0\u30E9\u30D5\u306E\u76F4\
      \u5F84 (UnicyclicGraphDiameter)"
  - icon: ':warning:'
    path: daily/tree/ActiveTreeDiameter.hpp
    title: "\u6709\u52B9\u306A\u9802\u70B9\u96C6\u5408\u306E\u6728\u4E0A\u76F4\u5F84\
      \ (ActiveTreeDiameter)"
  - icon: ':warning:'
    path: daily/tree/DynamicTreeTransport.hpp
    title: "\u4F9B\u7D66\u91CF\u3092\u66F4\u65B0\u3067\u304D\u308B\u6728\u306E\u6700\
      \u5C0F\u8F38\u9001\u8CBB (DynamicTreeTransport)"
  - icon: ':warning:'
    path: daily/tree/EqualDistanceTreeVertices.hpp
    title: "\u6728\u306E\u4E8C\u9802\u70B9\u304B\u3089\u7B49\u8DDD\u96E2\u306B\u3042\
      \u308B\u9802\u70B9 (EqualDistanceTreeVertices)"
  - icon: ':warning:'
    path: daily/tree/SignedMaximumTreePath.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u68EE\u306E\u6700\u5927\u91CD\u307F\u30D1\u30B9\
      \ (SignedMaximumTreePath)"
  - icon: ':warning:'
    path: daily/tree/TreeDiameterPartition.hpp
    title: "\u76F4\u5F84\u4E0A\u9650\u3092\u6E80\u305F\u3059\u6700\u5C11\u8FBA\u5207\
      \u65AD"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeEdgeCutMetrics.hpp
    title: "\u6728\u306E\u5404\u8FBA\u3092\u5207\u3063\u305F\u4E21\u5074\u306E\u76F4\
      \u5F84\u3068\u30B5\u30A4\u30BA (TreeEdgeCutMetrics)"
  - icon: ':warning:'
    path: tests/daily_active_tree_diameter.cpp
    title: tests/daily_active_tree_diameter.cpp
  - icon: ':warning:'
    path: tests/daily_dynamic_tree_transport.cpp
    title: tests/daily_dynamic_tree_transport.cpp
  - icon: ':warning:'
    path: tests/daily_equal_distance_tree_vertices.cpp
    title: tests/daily_equal_distance_tree_vertices.cpp
  - icon: ':warning:'
    path: tests/daily_graph_constrained_spanning.cpp
    title: tests/daily_graph_constrained_spanning.cpp
  - icon: ':warning:'
    path: tests/daily_graph_resilience_and_cover.cpp
    title: tests/daily_graph_resilience_and_cover.cpp
  - icon: ':warning:'
    path: tests/daily_tree_edge_cut_metrics.cpp
    title: tests/daily_tree_edge_cut_metrics.cpp
  - icon: ':warning:'
    path: tests/daily_unicyclic_graph_diameter.cpp
    title: tests/daily_unicyclic_graph_diameter.cpp
  - icon: ':warning:'
    path: tests/standard_trees_undirected.cpp
    title: tests/standard_trees_undirected.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/edge-cut-metrics-diameter-projection.test.cpp
    title: verify/verify-yosupo-tree/edge-cut-metrics-diameter-projection.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-tree-diameter.test.cpp
    title: verify/verify-yosupo-tree/yosupo-tree-diameter.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDiameter.hpp
  bundledCode: "#line 2 \"daily/tree/TreeDiameter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct TreeLengthEdge { int u, v; std::int64_t length = 1; };\nstruct TreeDiameter\
    \ {\n    std::int64_t length = 0, radius = 0;\n    std::vector<int> path, centers;\n\
    \    std::vector<std::int64_t> eccentricity;\n};\n\n// Nonnegative lengths. A\
    \ zero-edge path is allowed; centers are vertices.\ninline TreeDiameter tree_diameter(int\
    \ n, std::span<const TreeLengthEdge> edges) {\n    if (n < 0 || edges.size() !=\
    \ (n ? std::size_t(n - 1) : 0))\n        throw std::invalid_argument(\"expected\
    \ a tree\");\n    if (!n) return {};\n    std::vector<std::vector<std::pair<int,\
    \ std::int64_t>>> adj(n);\n    for (auto [u, v, w] : edges) {\n        if (u <\
    \ 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"tree endpoint\");\n\
    \        if (w < 0) throw std::invalid_argument(\"negative tree length\");\n \
    \       adj[u].push_back({v, w}); adj[v].push_back({u, w});\n    }\n    std::vector<int>\
    \ parent(n), order;\n    auto sweep = [&](int s, std::vector<std::int64_t>& d)\
    \ {\n        std::fill(parent.begin(), parent.end(), -2);\n        parent[s] =\
    \ -1; d[s] = 0; order.assign(1, s);\n        int far = s;\n        for (std::size_t\
    \ i = 0; i < order.size(); ++i) {\n            int u = order[i];\n           \
    \ if (d[u] > d[far]) far = u;\n            for (auto [v, w] : adj[u]) if (parent[v]\
    \ == -2) {\n                if (d[u] > std::numeric_limits<std::int64_t>::max()\
    \ - w)\n                    throw std::overflow_error(\"tree distance exceeds\
    \ int64\");\n                parent[v] = u; d[v] = d[u] + w; order.push_back(v);\n\
    \            }\n        }\n        if (int(order.size()) != n) throw std::invalid_argument(\"\
    tree disconnected\");\n        return far;\n    };\n    TreeDiameter ans;\n  \
    \  auto& da = ans.eccentricity;\n    da.resize(n);\n    int a = sweep(0, da),\
    \ b = sweep(a, da);\n    ans.length = da[b];\n    for (int u = b; u != -1; u =\
    \ parent[u]) ans.path.push_back(u);\n    std::reverse(ans.path.begin(), ans.path.end());\n\
    \    std::vector<std::int64_t> db(n);\n    sweep(b, db);\n    for (int u = 0;\
    \ u < n; ++u) da[u] = std::max(da[u], db[u]);\n    ans.radius = *std::min_element(da.begin(),\
    \ da.end());\n    for (int u = 0; u < n; ++u) if (da[u] == ans.radius) ans.centers.push_back(u);\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDiameter.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html\n#include\
    \ <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct TreeLengthEdge { int u, v; std::int64_t length = 1; };\nstruct TreeDiameter\
    \ {\n    std::int64_t length = 0, radius = 0;\n    std::vector<int> path, centers;\n\
    \    std::vector<std::int64_t> eccentricity;\n};\n\n// Nonnegative lengths. A\
    \ zero-edge path is allowed; centers are vertices.\ninline TreeDiameter tree_diameter(int\
    \ n, std::span<const TreeLengthEdge> edges) {\n    if (n < 0 || edges.size() !=\
    \ (n ? std::size_t(n - 1) : 0))\n        throw std::invalid_argument(\"expected\
    \ a tree\");\n    if (!n) return {};\n    std::vector<std::vector<std::pair<int,\
    \ std::int64_t>>> adj(n);\n    for (auto [u, v, w] : edges) {\n        if (u <\
    \ 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"tree endpoint\");\n\
    \        if (w < 0) throw std::invalid_argument(\"negative tree length\");\n \
    \       adj[u].push_back({v, w}); adj[v].push_back({u, w});\n    }\n    std::vector<int>\
    \ parent(n), order;\n    auto sweep = [&](int s, std::vector<std::int64_t>& d)\
    \ {\n        std::fill(parent.begin(), parent.end(), -2);\n        parent[s] =\
    \ -1; d[s] = 0; order.assign(1, s);\n        int far = s;\n        for (std::size_t\
    \ i = 0; i < order.size(); ++i) {\n            int u = order[i];\n           \
    \ if (d[u] > d[far]) far = u;\n            for (auto [v, w] : adj[u]) if (parent[v]\
    \ == -2) {\n                if (d[u] > std::numeric_limits<std::int64_t>::max()\
    \ - w)\n                    throw std::overflow_error(\"tree distance exceeds\
    \ int64\");\n                parent[v] = u; d[v] = d[u] + w; order.push_back(v);\n\
    \            }\n        }\n        if (int(order.size()) != n) throw std::invalid_argument(\"\
    tree disconnected\");\n        return far;\n    };\n    TreeDiameter ans;\n  \
    \  auto& da = ans.eccentricity;\n    da.resize(n);\n    int a = sweep(0, da),\
    \ b = sweep(a, da);\n    ans.length = da[b];\n    for (int u = b; u != -1; u =\
    \ parent[u]) ans.path.push_back(u);\n    std::reverse(ans.path.begin(), ans.path.end());\n\
    \    std::vector<std::int64_t> db(n);\n    sweep(b, db);\n    for (int u = 0;\
    \ u < n; ++u) da[u] = std::max(da[u], db[u]);\n    ans.radius = *std::min_element(da.begin(),\
    \ da.end());\n    for (int u = 0; u < n; ++u) if (da[u] == ans.radius) ans.centers.push_back(u);\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/TreeDiameter.hpp
  requiredBy:
  - benchmarks/cactus_distance_extrema.cpp
  - daily/tree/SignedMaximumTreePath.hpp
  - daily/tree/TreeDiameterPartition.hpp
  - daily/tree/DynamicTreeTransport.hpp
  - daily/tree/EqualDistanceTreeVertices.hpp
  - daily/tree/TreeEdgeCutMetrics.hpp
  - daily/tree/ActiveTreeDiameter.hpp
  - daily/graph/UnicyclicGraphDiameter.hpp
  - tests/daily_unicyclic_graph_diameter.cpp
  - tests/daily_tree_edge_cut_metrics.cpp
  - tests/daily_equal_distance_tree_vertices.cpp
  - tests/daily_dynamic_tree_transport.cpp
  - tests/daily_graph_constrained_spanning.cpp
  - tests/daily_graph_resilience_and_cover.cpp
  - tests/daily_active_tree_diameter.cpp
  - tests/standard_trees_undirected.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/edge-cut-metrics-diameter-projection.test.cpp
  - verify/verify-yosupo-tree/yosupo-tree-diameter.test.cpp
documentation_of: daily/tree/TreeDiameter.hpp
layout: document
title: "\u6728\u306E\u76F4\u5F84\u30FB\u5404\u9802\u70B9\u306E\u6700\u9060\u8DDD\u96E2"
---

非負の辺長をもつ木に対し、最長の単純パスを一つと、その長さを求める。
あわせて、各頂点からの最遠距離と、その値を最小にする**頂点**をすべて求める。

## API

`tree_diameter(n, edges)` に `TreeLengthEdge{u,v,length}` の列を渡す。
頂点は 0 始まりで、辺長を省略すると 1。返り値の各フィールドは次の通り。

- `length`, `path`: 木の直径と、一方の端点から他方までの頂点列。最長パスが複数あるときはその一つ。
- `eccentricity[v]`: 頂点 $v$ から最も遠い頂点への距離。
- `radius`, `centers`: 最遠距離の最小値と、それを達成する頂点番号の昇順列。辺の途中にある連続的な中心は対象外。

```cpp
#include "daily/tree/TreeDiameter.hpp"
int main() {
    using namespace eez::daily;
    std::vector<TreeLengthEdge> e = { {0, 1, 5}, {1, 2, 2}, {1, 3, 1} };
    auto d = tree_diameter(4, e);
    return !(d.length == 7 && d.centers == std::vector<int>{1} && d.radius == 5);
}
```

## 制約・計算量

距離は符号付き64ビット整数。負の辺長、または木でない入力は受け付けない。
最大のパス長（直径）が `int64_t` に収まらなければ `std::overflow_error`。
全辺長の総和が `int64_t` を超えても、直径が収まれば計算できます。
辺を通らない単一頂点のパスを許します。たとえば全辺長が $0$ なら、非空の木でも直径の復元結果は単一頂点になり得ます。
空木では直径・半径を $0$ とし、結果の列はすべて空になります。

頂点数を $N$ として時間・補助空間ともに $O(N)$。
任意の頂点から最遠の端点 $a$ を探し、$a$ の最遠頂点を $b$ とする。
各頂点 $v$ の最遠距離は $\max(d(v,a),d(v,b))$ に等しく、3 回の反復走査で全結果が得られる。
