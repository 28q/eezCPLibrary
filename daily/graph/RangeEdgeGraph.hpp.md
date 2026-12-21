---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/range_edge_graph.cpp
    title: tests/range_edge_graph.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/RangeEdgeGraph.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/RangeEdgeGraph.hpp
  bundledCode: "#line 2 \"daily/graph/RangeEdgeGraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/RangeEdgeGraph.hpp.html\n\
    \n#include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Directed Cartesian interval edges. Original vertices\
    \ retain IDs [0,n).\n// Preserves paths' weights between original vertices, not\
    \ arc capacities.\nclass RangeEdgeGraph {\npublic:\n    using Graph = std::vector<std::vector<std::pair<int,long\
    \ long>>>;\n\nprivate:\n    int n;\n    Graph edges;\n\n    int up(int i) const\
    \ { return i >= n ? i-n : n+i-1; }\n    int down(int i) const { return i >= n\
    \ ? i-n : 2*n+i-2; }\n\n    template<class F>\n    void cover(int l, int r, F\
    \ use) const {\n        for (l+=n, r+=n; l<r; l/=2, r/=2) {\n            if (l%2)\
    \ use(l++);\n            if (r%2) use(--r);\n        }\n    }\n\npublic:\n   \
    \ explicit RangeEdgeGraph(int vertices) : n(vertices) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative vertex count\");\n        if (n > std::numeric_limits<int>::max()/3)\n\
    \            throw std::length_error(\"too many vertices\");\n        if (n ==\
    \ 0) return;\n        edges.resize(3*n-2);\n        for (int i=1; i<n; ++i) {\n\
    \            for (int c : {2*i, 2*i+1}) {\n                edges[up(c)].emplace_back(up(i),0);\n\
    \                edges[down(i)].emplace_back(down(c),0);\n            }\n    \
    \    }\n    }\n\n    // Add u -> v of weight w for every u in [l0,r0) and v in\
    \ [l1,r1).\n    // Signed weights are supported by the representation, not by\
    \ Dijkstra.\n    void add(int l0, int r0, int l1, int r1, long long w) {\n   \
    \     if (l0 < 0 || r0 < l0 || r0 > n || l1 < 0 || r1 < l1 || r1 > n)\n      \
    \      throw std::out_of_range(\"invalid range\");\n        if (l0 == r0 || l1\
    \ == r1) return;\n        if (edges.size() >= std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many auxiliary vertices\");\n     \
    \   const int hub = int(edges.size());\n        edges.emplace_back();\n      \
    \  cover(l0,r0,[&](int i) { edges[up(i)].emplace_back(hub,0); });\n        cover(l1,r1,[&](int\
    \ i) { edges[hub].emplace_back(down(i),w); });\n    }\n\n    int original_vertices()\
    \ const { return n; }\n    const Graph& graph() const { return edges; }\n};\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/RangeEdgeGraph.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/RangeEdgeGraph.hpp.html\n\n\
    #include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Directed Cartesian interval edges. Original vertices\
    \ retain IDs [0,n).\n// Preserves paths' weights between original vertices, not\
    \ arc capacities.\nclass RangeEdgeGraph {\npublic:\n    using Graph = std::vector<std::vector<std::pair<int,long\
    \ long>>>;\n\nprivate:\n    int n;\n    Graph edges;\n\n    int up(int i) const\
    \ { return i >= n ? i-n : n+i-1; }\n    int down(int i) const { return i >= n\
    \ ? i-n : 2*n+i-2; }\n\n    template<class F>\n    void cover(int l, int r, F\
    \ use) const {\n        for (l+=n, r+=n; l<r; l/=2, r/=2) {\n            if (l%2)\
    \ use(l++);\n            if (r%2) use(--r);\n        }\n    }\n\npublic:\n   \
    \ explicit RangeEdgeGraph(int vertices) : n(vertices) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative vertex count\");\n        if (n > std::numeric_limits<int>::max()/3)\n\
    \            throw std::length_error(\"too many vertices\");\n        if (n ==\
    \ 0) return;\n        edges.resize(3*n-2);\n        for (int i=1; i<n; ++i) {\n\
    \            for (int c : {2*i, 2*i+1}) {\n                edges[up(c)].emplace_back(up(i),0);\n\
    \                edges[down(i)].emplace_back(down(c),0);\n            }\n    \
    \    }\n    }\n\n    // Add u -> v of weight w for every u in [l0,r0) and v in\
    \ [l1,r1).\n    // Signed weights are supported by the representation, not by\
    \ Dijkstra.\n    void add(int l0, int r0, int l1, int r1, long long w) {\n   \
    \     if (l0 < 0 || r0 < l0 || r0 > n || l1 < 0 || r1 < l1 || r1 > n)\n      \
    \      throw std::out_of_range(\"invalid range\");\n        if (l0 == r0 || l1\
    \ == r1) return;\n        if (edges.size() >= std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many auxiliary vertices\");\n     \
    \   const int hub = int(edges.size());\n        edges.emplace_back();\n      \
    \  cover(l0,r0,[&](int i) { edges[up(i)].emplace_back(hub,0); });\n        cover(l1,r1,[&](int\
    \ i) { edges[hub].emplace_back(down(i),w); });\n    }\n\n    int original_vertices()\
    \ const { return n; }\n    const Graph& graph() const { return edges; }\n};\n\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/RangeEdgeGraph.hpp
  requiredBy:
  - tests/range_edge_graph.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/RangeEdgeGraph.hpp
layout: document
title: "\u533A\u9593\u304B\u3089\u533A\u9593\u3078\u306E\u6709\u5411\u8FBA\u3092\u5727\
  \u7E2E\u3059\u308B (RangeEdgeGraph)"
---

順序付き頂点と、遷移元・遷移先の半開区間および共通重みの指定に対し、各区間対の全ての辺を表す圧縮グラフを構成する。遷移元または遷移先だけが区間の場合も、
もう片方を長さ 1 の区間にすれば同じ API で扱えます。

元の頂点同士の到達可能性と最短距離が保たれるので、
区間遷移つきのグラフを構成した後に、通常のグラフアルゴリズムを適用できます。
補助頂点により元グラフの頂点素性・辺素性は保たれない。容量を設定したフロー、単純パスの本数や構造の計算にはこの変換を使わない。

```cpp
#include "daily/graph/RangeEdgeGraph.hpp"

int main() {
    eez::daily::RangeEdgeGraph g(6);
    g.add(0, 2, 3, 6, 7); // 0, 1 のどちらからも 3, 4, 5 へ重み 7
    const auto& adj = g.graph();
    return g.original_vertices() != 6 || adj.size() != 17;
}
```

## API

名前空間は `eez::daily` です。

- `RangeEdgeGraph(int n)`: 元の頂点を n 個用意します。n = 0 も有効です。
- `void add(int l0, int r0, int l1, int r1, long long w)`:
  `[l0,r0)` の各頂点から `[l1,r1)` の各頂点へ重み w の有向辺を追加します。
  両方の区間を元の頂点の範囲で指定する。両区間の境界を検査してから、どちらかが空なら何もしない。
- `int original_vertices() const`: 元の頂点数。
- `const Graph& graph() const`:
  圧縮後の隣接リスト。型は `std::vector<std::vector<std::pair<int, long long>>>` で、
  辺は「終点、重み」の順です。元の頂点 ID は 0 以上 n 未満のままです。
  補助頂点は n 以降にあり、外側の配列長が補助頂点も含めた頂点数です。
  各行への参照・イテレータは、次の追加で無効になることがあります。

重みには負数も使えますが、負辺があるときに Dijkstra は使えません。
距離の加算とオーバーフローの扱いは、別に使うグラフアルゴリズムの責任です。
負の `n` は `std::invalid_argument`、不正な区間は `std::out_of_range`。`n > INT_MAX/3` の構築、または圧縮後の頂点 ID 上限を超える追加は `std::length_error`。

## 仕組みと計算量

セグメント木を 2 組使います。片方は子から親へ、もう片方は親から子への重み 0 の辺を持ち、
葉に対応する元の頂点だけを共有します。追加ごとに中継頂点を 1 個作り、
遷移元区間の節を前者から中継頂点へ、中継頂点を後者の遷移先区間の節へ結びます。
その通過時に 1 回だけ重み w を払うので、元の頂点間の各遷移を表せます。

元の頂点数を $N$、非空の追加回数を $Q$ とする。構築は $O(N)$、空区間の追加は $O(1)$。
非空の追加は $N\ge2$ で 1 件あたり償却 $O(\log N)$。$N\ge1$ では初期頂点数 $3N-2$、初期辺数 $4(N-1)$。$Q$ 回の非空追加で頂点数はちょうど $3N-2+Q$、辺数は $N\ge2$ で $O(N+Q\log N)$。$N=0$ の初期グラフは空。頂点が $1$ 個なら追加は定数時間、辺数は $O(Q)$（追加がなければ $0$ 本）。
$N=1$ でも非空の追加ごとに中継頂点と辺を作る。
C++20 で動作し、AVX2 は不要です。
