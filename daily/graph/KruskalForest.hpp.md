---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/SkybridgeStairIndex.hpp
    title: "\u9AD8\u5C64\u8857\u306E\u7A7A\u4E2D\u901A\u8DEF\u3092\u4F7F\u3046\u968E\
      \u6BB5\u306E\u6700\u5C11\u6BB5\u6570\u3092\u4E8C\u70B9\u9593\u3067\u5F15\u304F"
  - icon: ':warning:'
    path: daily/algorithm/StraightArchipelagoSpanning.hpp
    title: "\u5168\u3066\u306E\u5CF6\u3092\u9577\u3055\u4E8C\u4EE5\u4E0A\u306E\u76F4\
      \u7DDA\u6A4B\u3067\u6700\u5C0F\u7DCF\u8DDD\u96E2\u306B\u7D50\u3076"
  - icon: ':heavy_check_mark:'
    path: daily/graph/GraphAlgorithms.hpp
    title: "\u5171\u901A\u30B0\u30E9\u30D5\u304B\u3089\u63A2\u7D22\u30FB\u7D4C\u8DEF\
      \u5FA9\u5143\u30FB\u9023\u7D50\u6027\u30FB\u5168\u57DF\u68EE\u3092\u6C42\u3081\
      \u308B"
  - icon: ':heavy_check_mark:'
    path: daily/graph/KBestSpanningTrees.hpp
    title: "\u91CD\u307F\u9806\u306E\u4E0A\u4F4D K \u5168\u57DF\u6728 (KBestSpanningTrees)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MinimumSpanningForestCount.hpp
    title: "\u6700\u5C0F\u5168\u57DF\u68EE\u306E\u500B\u6570"
  - icon: ':warning:'
    path: tests/daily_graph_constrained_spanning.cpp
    title: tests/daily_graph_constrained_spanning.cpp
  - icon: ':warning:'
    path: tests/daily_graph_optimal_certificates.cpp
    title: tests/daily_graph_optimal_certificates.cpp
  - icon: ':warning:'
    path: tests/graph_template.cpp
    title: tests/graph_template.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_26.cpp
    title: tests/sequence_grid2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_26_samples.cpp
    title: tests/sequence_grid2_26_samples.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_27.cpp
    title: tests/sequence_grid2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_27_samples.cpp
    title: tests/sequence_grid2_27_samples.cpp
  - icon: ':warning:'
    path: tests/standard_trees_undirected.cpp
    title: tests/standard_trees_undirected.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/k_best_spanning_trees_mst_projection.test.cpp
    title: verify/verify-yosupo-graph/k_best_spanning_trees_mst_projection.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-count-spanning-tree-kruskal.test.cpp
    title: verify/verify-yosupo-graph/yosupo-count-spanning-tree-kruskal.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
    title: verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/KruskalForest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KruskalForest.hpp
  bundledCode: "#line 2 \"daily/graph/KruskalForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KruskalForest.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 12 \"daily/graph/KruskalForest.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct KruskalEdge { int u, v; std::int64_t weight;\
    \ };\nstruct KruskalForest { int components; std::vector<int> edge_ids; };\n\n\
    // Equal-weight edges are considered in input order. Sum only if needed, in\n\
    // a type appropriate for the caller's constraints.\ntemplate<class Compare =\
    \ std::less<>>\nKruskalForest kruskal_forest(int n, std::span<const KruskalEdge>\
    \ edges, Compare before = {}) {\n    if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many graph edges\");\n    for (const auto&\
    \ e : edges)\n        if (e.u < 0 || e.v < 0 || e.u >= n || e.v >= n) throw std::out_of_range(\"\
    graph endpoint\");\n    std::vector<int> ids(edges.size());\n    std::iota(ids.begin(),\
    \ ids.end(), 0);\n    std::sort(ids.begin(), ids.end(), [&](int a, int b) {\n\
    \        if (before(edges[a].weight, edges[b].weight)) return true;\n        if\
    \ (before(edges[b].weight, edges[a].weight)) return false;\n        return a <\
    \ b;\n    });\n    ::UnionFind uf(n);\n    KruskalForest ans{n, {}};\n    for\
    \ (int i : ids) if (uf.merge(edges[i].u, edges[i].v)) {\n        ans.edge_ids.push_back(i);\
    \ --ans.components;\n    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KruskalForest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/KruskalForest.hpp.html\n#include\
    \ <algorithm>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    #include \"../data-structure/UnionFind.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ KruskalEdge { int u, v; std::int64_t weight; };\nstruct KruskalForest { int\
    \ components; std::vector<int> edge_ids; };\n\n// Equal-weight edges are considered\
    \ in input order. Sum only if needed, in\n// a type appropriate for the caller's\
    \ constraints.\ntemplate<class Compare = std::less<>>\nKruskalForest kruskal_forest(int\
    \ n, std::span<const KruskalEdge> edges, Compare before = {}) {\n    if (n < 0)\
    \ throw std::invalid_argument(\"negative graph size\");\n    if (edges.size()\
    \ > std::size_t(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    too many graph edges\");\n    for (const auto& e : edges)\n        if (e.u < 0\
    \ || e.v < 0 || e.u >= n || e.v >= n) throw std::out_of_range(\"graph endpoint\"\
    );\n    std::vector<int> ids(edges.size());\n    std::iota(ids.begin(), ids.end(),\
    \ 0);\n    std::sort(ids.begin(), ids.end(), [&](int a, int b) {\n        if (before(edges[a].weight,\
    \ edges[b].weight)) return true;\n        if (before(edges[b].weight, edges[a].weight))\
    \ return false;\n        return a < b;\n    });\n    ::UnionFind uf(n);\n    KruskalForest\
    \ ans{n, {}};\n    for (int i : ids) if (uf.merge(edges[i].u, edges[i].v)) {\n\
    \        ans.edge_ids.push_back(i); --ans.components;\n    }\n    return ans;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/graph/KruskalForest.hpp
  requiredBy:
  - daily/algorithm/StraightArchipelagoSpanning.hpp
  - daily/algorithm/SkybridgeStairIndex.hpp
  - daily/graph/MinimumSpanningForestCount.hpp
  - daily/graph/GraphAlgorithms.hpp
  - daily/graph/KBestSpanningTrees.hpp
  - tests/daily_graph_optimal_certificates.cpp
  - tests/graph_template.cpp
  - tests/sequence_grid2_26.cpp
  - tests/sequence_grid2_26_samples.cpp
  - tests/daily_graph_constrained_spanning.cpp
  - tests/sequence_grid2_27.cpp
  - tests/sequence_grid2_27_samples.cpp
  - tests/standard_trees_undirected.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-count-spanning-tree-kruskal.test.cpp
  - verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
  - verify/verify-yosupo-graph/k_best_spanning_trees_mst_projection.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
documentation_of: daily/graph/KruskalForest.hpp
layout: document
title: "Kruskal \u6CD5\u306B\u3088\u308B\u6700\u5C0F\u30FB\u6700\u5927\u5168\u57DF\
  \u68EE"
---

重み付き無向グラフに対し、各連結成分を張り、選んだ辺の重みの総和が最小になる森を求める。
重みの順序を逆にすると最大全域森を求める。

## API

`kruskal_forest(n, edges)` に `KruskalEdge{u,v,weight}` の列を渡す。頂点は 0 始まり、重みは符号付き64ビット整数。
`kruskal_forest(n, edges, std::greater<>{})` は最大全域森。比較には狭義弱順序を指定する。符号付き整数の通常の最小・最大総和を求めるなら、重みの大小をそのまま昇順・降順で比較します。異なる重みを同順位とする比較では、入力順で選ぶため通常の最小総和は保証しません。

- `edge_ids`: 採用順の入力辺番号。同じ優先度では入力順を優先する。自己ループ・平行辺・負の重みも扱える。
- `components`: 孤立点を含む連結成分数。返る辺数は $N-\mathtt{components}$。空グラフでは成分数 0。
- 辺数が `INT_MAX` を超えれば `std::length_error`、範囲外の端点は `std::out_of_range`。
- 総重みは返さない。必要な場合は、入力の制約に合わせた整数型で採用辺の重みを加算する。

```cpp
#include "daily/graph/KruskalForest.hpp"
int main() {
    using namespace eez::daily;
    std::vector<KruskalEdge> e = { {0, 1, 8}, {1, 2, -2}, {0, 2, 4} };
    auto f = kruskal_forest(4, e);  // 頂点 3 は孤立点
    return !(f.components == 2 && f.edge_ids == std::vector<int>{1, 2});
}
```

## 計算量

頂点数 $N$、辺数 $M$ に対し、構築は $O(N+M\log M)$ 時間、$O(N+M)$ 空間。
$M\le1$ のときは構築 $O(N)$（空グラフは定数時間）。
既存の Union-Find で、別成分を結ぶ辺だけを採用する。1 辺の強制・禁止の影響まで必要な場合は `SpanningForestSensitivity` を使う。
