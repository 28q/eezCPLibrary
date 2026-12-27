---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: daily/graph/GraphAlgorithms.hpp
    title: "\u5171\u901A\u30B0\u30E9\u30D5\u304B\u3089\u63A2\u7D22\u30FB\u7D4C\u8DEF\
      \u5FA9\u5143\u30FB\u9023\u7D50\u6027\u30FB\u5168\u57DF\u68EE\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: tests/graph_template.cpp
    title: tests/graph_template.cpp
  - icon: ':warning:'
    path: tests/standard_trees_undirected.cpp
    title: tests/standard_trees_undirected.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/BipartiteColoring.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteColoring.hpp
  bundledCode: "#line 2 \"daily/graph/BipartiteColoring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteColoring.hpp.html\n\
    #include <algorithm>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct BipartiteColoring\
    \ {\n    std::vector<int> color;                 // present on success\n    std::vector<int>\
    \ odd_vertices, odd_edges; // cyclic order on failure\n    bool bipartite() const\
    \ { return odd_edges.empty(); }\n};\n\ninline BipartiteColoring bipartite_coloring(int\
    \ n, std::span<const std::pair<int,int>> edges) {\n    if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many graph edges\");\n    std::vector<std::vector<std::pair<int,int>>>\
    \ adj(n);\n    for (int id = 0; id < int(edges.size()); ++id) {\n        auto\
    \ [u, v] = edges[id];\n        if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range(\"\
    graph endpoint\");\n        adj[u].push_back({v, id}); adj[v].push_back({u, id});\n\
    \    }\n    BipartiteColoring ans;\n    ans.color.assign(n, -1);\n    std::vector<int>\
    \ parent(n), edge(n), q;\n    for (int s = 0; s < n; ++s) if (ans.color[s] < 0)\
    \ {\n        ans.color[s] = 0; q.assign(1, s);\n        for (std::size_t i = 0;\
    \ i < q.size(); ++i) {\n            int u = q[i];\n            for (auto [v, id]\
    \ : adj[u]) {\n                if (ans.color[v] < 0) {\n                    ans.color[v]\
    \ = ans.color[u] ^ 1;\n                    parent[v] = u; edge[v] = id; q.push_back(v);\n\
    \                } else if (ans.color[v] == ans.color[u]) {\n                \
    \    // Same-colored BFS neighbors are on the same level.\n                  \
    \  std::vector<int> rv, re;\n                    for (; u != v; u = parent[u],\
    \ v = parent[v]) {\n                        ans.odd_vertices.push_back(u); ans.odd_edges.push_back(edge[u]);\n\
    \                        rv.push_back(v); re.push_back(edge[v]);\n           \
    \         }\n                    ans.odd_vertices.push_back(u);\n            \
    \        ans.odd_vertices.insert(ans.odd_vertices.end(), rv.rbegin(), rv.rend());\n\
    \                    ans.odd_edges.insert(ans.odd_edges.end(), re.rbegin(), re.rend());\n\
    \                    ans.odd_edges.push_back(id); ans.color.clear();\n       \
    \             return ans;\n                }\n            }\n        }\n    }\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipartiteColoring.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/BipartiteColoring.hpp.html\n\
    #include <algorithm>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct BipartiteColoring\
    \ {\n    std::vector<int> color;                 // present on success\n    std::vector<int>\
    \ odd_vertices, odd_edges; // cyclic order on failure\n    bool bipartite() const\
    \ { return odd_edges.empty(); }\n};\n\ninline BipartiteColoring bipartite_coloring(int\
    \ n, std::span<const std::pair<int,int>> edges) {\n    if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many graph edges\");\n    std::vector<std::vector<std::pair<int,int>>>\
    \ adj(n);\n    for (int id = 0; id < int(edges.size()); ++id) {\n        auto\
    \ [u, v] = edges[id];\n        if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range(\"\
    graph endpoint\");\n        adj[u].push_back({v, id}); adj[v].push_back({u, id});\n\
    \    }\n    BipartiteColoring ans;\n    ans.color.assign(n, -1);\n    std::vector<int>\
    \ parent(n), edge(n), q;\n    for (int s = 0; s < n; ++s) if (ans.color[s] < 0)\
    \ {\n        ans.color[s] = 0; q.assign(1, s);\n        for (std::size_t i = 0;\
    \ i < q.size(); ++i) {\n            int u = q[i];\n            for (auto [v, id]\
    \ : adj[u]) {\n                if (ans.color[v] < 0) {\n                    ans.color[v]\
    \ = ans.color[u] ^ 1;\n                    parent[v] = u; edge[v] = id; q.push_back(v);\n\
    \                } else if (ans.color[v] == ans.color[u]) {\n                \
    \    // Same-colored BFS neighbors are on the same level.\n                  \
    \  std::vector<int> rv, re;\n                    for (; u != v; u = parent[u],\
    \ v = parent[v]) {\n                        ans.odd_vertices.push_back(u); ans.odd_edges.push_back(edge[u]);\n\
    \                        rv.push_back(v); re.push_back(edge[v]);\n           \
    \         }\n                    ans.odd_vertices.push_back(u);\n            \
    \        ans.odd_vertices.insert(ans.odd_vertices.end(), rv.rbegin(), rv.rend());\n\
    \                    ans.odd_edges.insert(ans.odd_edges.end(), re.rbegin(), re.rend());\n\
    \                    ans.odd_edges.push_back(id); ans.color.clear();\n       \
    \             return ans;\n                }\n            }\n        }\n    }\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/BipartiteColoring.hpp
  requiredBy:
  - tests/standard_trees_undirected.cpp
  - tests/graph_template.cpp
  - daily/graph/GraphAlgorithms.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
documentation_of: daily/graph/BipartiteColoring.hpp
layout: document
title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u4E8C\u90E8\u5F69\u8272\u30FB\u5947\u9589\
  \u8DEF\u306E\u5FA9\u5143"
---

無向グラフに対し、各辺の両端が異なる色になる 2 彩色を求める。
彩色できないときは、その証拠となる奇数長の単純閉路を一つ求める。

## API

`bipartite_coloring(n, edges)`: $0$ 始まりの頂点対の列を受け取ります。辺番号は入力順の $0$ 始まり。非連結・自己ループ・多重辺に対応。

- `bipartite()` が真なら、`color[v]` は $0$ または $1$。各成分の最小番号の頂点は $0$。
  空グラフでも真となり、この場合は `color` も空です。
- 偽なら `color` は空。奇閉路は最短とは限りません。`odd_vertices[i]` から次の頂点（最後なら先頭）への入力辺番号が `odd_edges[i]`。先頭頂点は末尾に繰り返さない。自己ループは長さ 1 の閉路になる。

```cpp
#include "daily/graph/BipartiteColoring.hpp"
int main() {
    std::vector<std::pair<int, int>> e = { {0, 1}, {1, 2}, {2, 0} };
    auto r = eez::daily::bipartite_coloring(3, e);
    return r.bipartite() || r.odd_edges.size() != 3;
}
```

## 計算量

頂点数 $N$、辺数 $M$ に対し、時間・空間ともに $O(N+M)$。
幅優先探索の深さの偶奇で彩色する。同色を結ぶ辺の両端は同じ深さにあるので、
探索木の親を共通祖先まで同時にたどると奇閉路を復元できる。
