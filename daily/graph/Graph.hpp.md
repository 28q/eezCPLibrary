---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/graph/GraphAdapters.hpp
    title: "\u5171\u901A\u30B0\u30E9\u30D5\u306E\u8CA0\u8FBA\u6700\u77ED\u8DEF\u30FB\
      \u5168\u70B9\u5BFE\u6700\u77ED\u8DEF\u30FB\u30D5\u30ED\u30FC\u7528\u30A2\u30C0\
      \u30D7\u30BF"
  - icon: ':heavy_check_mark:'
    path: daily/graph/GraphAlgorithms.hpp
    title: "\u5171\u901A\u30B0\u30E9\u30D5\u306E\u63A2\u7D22\u30FB\u7D4C\u8DEF\u5FA9\
      \u5143\u30FB\u9023\u7D50\u6210\u5206\u30FB\u5168\u57DF\u68EE"
  - icon: ':warning:'
    path: tests/graph_template.cpp
    title: tests/graph_template.cpp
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
    - https://28q.github.io/eezCPLibrary/daily/graph/Graph.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/Graph.hpp
  bundledCode: "#line 2 \"daily/graph/Graph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/Graph.hpp.html\n\
    #include <cstddef>\n#include <istream>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Each logical edge has one stable ID and one authoritative cost.\n// An undirected\
    \ self-loop has two adjacency entries, both with the same ID.\ntemplate<class\
    \ Cost = long long, bool Directed = false>\nclass Graph {\npublic:\n    using\
    \ cost_type = Cost;\n    static constexpr bool directed = Directed;\n    struct\
    \ Edge { int from, to; Cost cost; int id; };\n    struct Arc { int to, id; };\n\
    \nprivate:\n    std::vector<Edge> edges_;\n    std::vector<std::vector<Arc>> adj_;\n\
    \n    void check(int v) const {\n        if (v < 0 || v >= size()) throw std::out_of_range(\"\
    Graph vertex\");\n    }\n\npublic:\n    explicit Graph(int n = 0) {\n        if\
    \ (n < 0) throw std::invalid_argument(\"negative Graph size\");\n        adj_.resize(n);\n\
    \    }\n    int size() const { return static_cast<int>(adj_.size()); }\n    int\
    \ edge_count() const { return static_cast<int>(edges_.size()); }\n    const std::vector<Arc>&\
    \ operator[](int v) const { check(v); return adj_[v]; }\n    const std::vector<Edge>&\
    \ edges() const { return edges_; }\n    const Edge& edge(int id) const { return\
    \ edges_.at(id); }\n    const Cost& cost(const Arc& a) const { return edge(a.id).cost;\
    \ }\n    void set_cost(int id, const Cost& cost) { edges_.at(id).cost = cost;\
    \ }\n    void reserve_edges(int m) {\n        if (m < 0) throw std::invalid_argument(\"\
    negative edge reservation\");\n        edges_.reserve(m);\n    }\n    int add_vertex()\
    \ {\n        if (size() == std::numeric_limits<int>::max()) throw std::length_error(\"\
    Graph size\");\n        adj_.emplace_back();\n        return size() - 1;\n   \
    \ }\n    int add_edge(int u, int v, const Cost& cost = Cost{1}) {\n        check(u);\
    \ check(v);\n        if (edge_count() == std::numeric_limits<int>::max()) throw\
    \ std::length_error(\"Graph edges\");\n        int id = edge_count();\n      \
    \  // Roll back appended entries if an allocation or a Cost copy throws.\n   \
    \     edges_.push_back({u, v, cost, id});\n        try {\n            adj_[u].push_back({v,\
    \ id});\n            if constexpr (!Directed) {\n                try { adj_[v].push_back({u,\
    \ id}); }\n                catch (...) { adj_[u].pop_back(); throw; }\n      \
    \      }\n        } catch (...) { edges_.pop_back(); throw; }\n        return\
    \ id;\n    }\n    std::vector<std::size_t> out_degrees() const {\n        std::vector<std::size_t>\
    \ d(size());\n        for (int v = 0; v < size(); ++v) d[v] = adj_[v].size();\n\
    \        return d;\n    }\n    std::vector<std::size_t> in_degrees() const {\n\
    \        if constexpr (!Directed) return out_degrees();\n        std::vector<std::size_t>\
    \ d(size());\n        for (const auto& e : edges_) ++d[e.to];\n        return\
    \ d;\n    }\n    std::vector<std::pair<int, int>> endpoints() const {\n      \
    \  std::vector<std::pair<int, int>> result;\n        result.reserve(edges_.size());\n\
    \        for (const auto& e : edges_) result.emplace_back(e.from, e.to);\n   \
    \     return result;\n    }\n    std::vector<std::vector<int>> adjacency() const\
    \ {\n        std::vector<std::vector<int>> result(size());\n        for (int v\
    \ = 0; v < size(); ++v) {\n            result[v].reserve(adj_[v].size());\n  \
    \          for (auto a : adj_[v]) result[v].push_back(a.to);\n        }\n    \
    \    return result;\n    }\n    std::vector<std::vector<std::pair<int, Cost>>>\
    \ weighted_adjacency() const {\n        std::vector<std::vector<std::pair<int,\
    \ Cost>>> result(size());\n        for (int v = 0; v < size(); ++v) {\n      \
    \      result[v].reserve(adj_[v].size());\n            for (auto a : adj_[v])\
    \ result[v].emplace_back(a.to, cost(a));\n        }\n        return result;\n\
    \    }\n    // CSR is an independent snapshot. Iterate csr[v] just like g[v].\n\
    \    struct CSR {\n        std::vector<std::size_t> offsets;\n        std::vector<Arc>\
    \ arcs;\n        int size() const { return static_cast<int>(offsets.size()) -\
    \ 1; }\n        std::span<const Arc> operator[](int v) const {\n            if\
    \ (v < 0 || v >= size()) throw std::out_of_range(\"CSR vertex\");\n          \
    \  return std::span<const Arc>(arcs).subspan(offsets[v], offsets[v+1]-offsets[v]);\n\
    \        }\n    };\n    CSR csr() const {\n        CSR result;\n        result.offsets.push_back(0);\n\
    \        for (const auto& row : adj_) result.offsets.push_back(result.offsets.back()\
    \ + row.size());\n        result.arcs.reserve(result.offsets.back());\n      \
    \  for (const auto& row : adj_) result.arcs.insert(result.arcs.end(), row.begin(),\
    \ row.end());\n        return result;\n    }\n    // Reversal and forgetting directions\
    \ preserve logical edge IDs.\n    Graph reversed() const {\n        if constexpr\
    \ (!Directed) return *this;\n        Graph result(size()); result.reserve_edges(edge_count());\n\
    \        for (const auto& e : edges_) result.add_edge(e.to, e.from, e.cost);\n\
    \        return result;\n    }\n    Graph<Cost, false> as_undirected() const {\n\
    \        Graph<Cost, false> result(size()); result.reserve_edges(edge_count());\n\
    \        for (const auto& e : edges_) result.add_edge(e.from, e.to, e.cost);\n\
    \        return result;\n    }\n    // The new vertex i corresponds to vertices[i].\
    \ New edge i maps to edge_ids[i].\n    // Duplicate vertices are rejected; edge\
    \ order follows the original IDs.\n    Graph induced(std::span<const int> vertices,\
    \ std::vector<int>& edge_ids) const {\n        std::vector<int> index(size(),\
    \ -1), mapping;\n        for (std::size_t i = 0; i < vertices.size(); ++i) {\n\
    \            int v = vertices[i]; check(v);\n            if (index[v] != -1) throw\
    \ std::invalid_argument(\"duplicate induced vertex\");\n            index[v] =\
    \ static_cast<int>(i);\n        }\n        Graph result(static_cast<int>(vertices.size()));\n\
    \        for (const auto& e : edges_) if (index[e.from] >= 0 && index[e.to] >=\
    \ 0) {\n            result.add_edge(index[e.from], index[e.to], e.cost);\n   \
    \         mapping.push_back(e.id);\n        }\n        edge_ids = std::move(mapping);\n\
    \        return result;\n    }\n    // Reads exactly m edges; base is 0 or 1.\
    \ Failure throws, with no partial graph returned.\n    static Graph read(std::istream&\
    \ in, int n, int m, bool weighted = false, int base = 1) {\n        if (m < 0\
    \ || (base != 0 && base != 1)) throw std::invalid_argument(\"Graph input options\"\
    );\n        Graph result(n); result.reserve_edges(m);\n        for (int i = 0;\
    \ i < m; ++i) {\n            long long u, v;\n            Cost w{1};\n       \
    \     if (!(in >> u >> v) || (weighted && !(in >> w))) throw std::runtime_error(\"\
    Graph input\");\n            if (u < base || v < base || u - base >= n || v -\
    \ base >= n)\n                throw std::out_of_range(\"Graph input vertex\");\n\
    \            result.add_edge(static_cast<int>(u - base), static_cast<int>(v -\
    \ base), w);\n        }\n        return result;\n    }\n};\n\ntemplate<class Cost\
    \ = long long> using DirectedGraph = Graph<Cost, true>;\ntemplate<class Cost =\
    \ long long> using UndirectedGraph = Graph<Cost, false>;\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/Graph.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/Graph.hpp.html\n#include <cstddef>\n\
    #include <istream>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Each logical\
    \ edge has one stable ID and one authoritative cost.\n// An undirected self-loop\
    \ has two adjacency entries, both with the same ID.\ntemplate<class Cost = long\
    \ long, bool Directed = false>\nclass Graph {\npublic:\n    using cost_type =\
    \ Cost;\n    static constexpr bool directed = Directed;\n    struct Edge { int\
    \ from, to; Cost cost; int id; };\n    struct Arc { int to, id; };\n\nprivate:\n\
    \    std::vector<Edge> edges_;\n    std::vector<std::vector<Arc>> adj_;\n\n  \
    \  void check(int v) const {\n        if (v < 0 || v >= size()) throw std::out_of_range(\"\
    Graph vertex\");\n    }\n\npublic:\n    explicit Graph(int n = 0) {\n        if\
    \ (n < 0) throw std::invalid_argument(\"negative Graph size\");\n        adj_.resize(n);\n\
    \    }\n    int size() const { return static_cast<int>(adj_.size()); }\n    int\
    \ edge_count() const { return static_cast<int>(edges_.size()); }\n    const std::vector<Arc>&\
    \ operator[](int v) const { check(v); return adj_[v]; }\n    const std::vector<Edge>&\
    \ edges() const { return edges_; }\n    const Edge& edge(int id) const { return\
    \ edges_.at(id); }\n    const Cost& cost(const Arc& a) const { return edge(a.id).cost;\
    \ }\n    void set_cost(int id, const Cost& cost) { edges_.at(id).cost = cost;\
    \ }\n    void reserve_edges(int m) {\n        if (m < 0) throw std::invalid_argument(\"\
    negative edge reservation\");\n        edges_.reserve(m);\n    }\n    int add_vertex()\
    \ {\n        if (size() == std::numeric_limits<int>::max()) throw std::length_error(\"\
    Graph size\");\n        adj_.emplace_back();\n        return size() - 1;\n   \
    \ }\n    int add_edge(int u, int v, const Cost& cost = Cost{1}) {\n        check(u);\
    \ check(v);\n        if (edge_count() == std::numeric_limits<int>::max()) throw\
    \ std::length_error(\"Graph edges\");\n        int id = edge_count();\n      \
    \  // Roll back appended entries if an allocation or a Cost copy throws.\n   \
    \     edges_.push_back({u, v, cost, id});\n        try {\n            adj_[u].push_back({v,\
    \ id});\n            if constexpr (!Directed) {\n                try { adj_[v].push_back({u,\
    \ id}); }\n                catch (...) { adj_[u].pop_back(); throw; }\n      \
    \      }\n        } catch (...) { edges_.pop_back(); throw; }\n        return\
    \ id;\n    }\n    std::vector<std::size_t> out_degrees() const {\n        std::vector<std::size_t>\
    \ d(size());\n        for (int v = 0; v < size(); ++v) d[v] = adj_[v].size();\n\
    \        return d;\n    }\n    std::vector<std::size_t> in_degrees() const {\n\
    \        if constexpr (!Directed) return out_degrees();\n        std::vector<std::size_t>\
    \ d(size());\n        for (const auto& e : edges_) ++d[e.to];\n        return\
    \ d;\n    }\n    std::vector<std::pair<int, int>> endpoints() const {\n      \
    \  std::vector<std::pair<int, int>> result;\n        result.reserve(edges_.size());\n\
    \        for (const auto& e : edges_) result.emplace_back(e.from, e.to);\n   \
    \     return result;\n    }\n    std::vector<std::vector<int>> adjacency() const\
    \ {\n        std::vector<std::vector<int>> result(size());\n        for (int v\
    \ = 0; v < size(); ++v) {\n            result[v].reserve(adj_[v].size());\n  \
    \          for (auto a : adj_[v]) result[v].push_back(a.to);\n        }\n    \
    \    return result;\n    }\n    std::vector<std::vector<std::pair<int, Cost>>>\
    \ weighted_adjacency() const {\n        std::vector<std::vector<std::pair<int,\
    \ Cost>>> result(size());\n        for (int v = 0; v < size(); ++v) {\n      \
    \      result[v].reserve(adj_[v].size());\n            for (auto a : adj_[v])\
    \ result[v].emplace_back(a.to, cost(a));\n        }\n        return result;\n\
    \    }\n    // CSR is an independent snapshot. Iterate csr[v] just like g[v].\n\
    \    struct CSR {\n        std::vector<std::size_t> offsets;\n        std::vector<Arc>\
    \ arcs;\n        int size() const { return static_cast<int>(offsets.size()) -\
    \ 1; }\n        std::span<const Arc> operator[](int v) const {\n            if\
    \ (v < 0 || v >= size()) throw std::out_of_range(\"CSR vertex\");\n          \
    \  return std::span<const Arc>(arcs).subspan(offsets[v], offsets[v+1]-offsets[v]);\n\
    \        }\n    };\n    CSR csr() const {\n        CSR result;\n        result.offsets.push_back(0);\n\
    \        for (const auto& row : adj_) result.offsets.push_back(result.offsets.back()\
    \ + row.size());\n        result.arcs.reserve(result.offsets.back());\n      \
    \  for (const auto& row : adj_) result.arcs.insert(result.arcs.end(), row.begin(),\
    \ row.end());\n        return result;\n    }\n    // Reversal and forgetting directions\
    \ preserve logical edge IDs.\n    Graph reversed() const {\n        if constexpr\
    \ (!Directed) return *this;\n        Graph result(size()); result.reserve_edges(edge_count());\n\
    \        for (const auto& e : edges_) result.add_edge(e.to, e.from, e.cost);\n\
    \        return result;\n    }\n    Graph<Cost, false> as_undirected() const {\n\
    \        Graph<Cost, false> result(size()); result.reserve_edges(edge_count());\n\
    \        for (const auto& e : edges_) result.add_edge(e.from, e.to, e.cost);\n\
    \        return result;\n    }\n    // The new vertex i corresponds to vertices[i].\
    \ New edge i maps to edge_ids[i].\n    // Duplicate vertices are rejected; edge\
    \ order follows the original IDs.\n    Graph induced(std::span<const int> vertices,\
    \ std::vector<int>& edge_ids) const {\n        std::vector<int> index(size(),\
    \ -1), mapping;\n        for (std::size_t i = 0; i < vertices.size(); ++i) {\n\
    \            int v = vertices[i]; check(v);\n            if (index[v] != -1) throw\
    \ std::invalid_argument(\"duplicate induced vertex\");\n            index[v] =\
    \ static_cast<int>(i);\n        }\n        Graph result(static_cast<int>(vertices.size()));\n\
    \        for (const auto& e : edges_) if (index[e.from] >= 0 && index[e.to] >=\
    \ 0) {\n            result.add_edge(index[e.from], index[e.to], e.cost);\n   \
    \         mapping.push_back(e.id);\n        }\n        edge_ids = std::move(mapping);\n\
    \        return result;\n    }\n    // Reads exactly m edges; base is 0 or 1.\
    \ Failure throws, with no partial graph returned.\n    static Graph read(std::istream&\
    \ in, int n, int m, bool weighted = false, int base = 1) {\n        if (m < 0\
    \ || (base != 0 && base != 1)) throw std::invalid_argument(\"Graph input options\"\
    );\n        Graph result(n); result.reserve_edges(m);\n        for (int i = 0;\
    \ i < m; ++i) {\n            long long u, v;\n            Cost w{1};\n       \
    \     if (!(in >> u >> v) || (weighted && !(in >> w))) throw std::runtime_error(\"\
    Graph input\");\n            if (u < base || v < base || u - base >= n || v -\
    \ base >= n)\n                throw std::out_of_range(\"Graph input vertex\");\n\
    \            result.add_edge(static_cast<int>(u - base), static_cast<int>(v -\
    \ base), w);\n        }\n        return result;\n    }\n};\n\ntemplate<class Cost\
    \ = long long> using DirectedGraph = Graph<Cost, true>;\ntemplate<class Cost =\
    \ long long> using UndirectedGraph = Graph<Cost, false>;\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/Graph.hpp
  requiredBy:
  - tests/graph_template.cpp
  - daily/graph/GraphAdapters.hpp
  - daily/graph/GraphAlgorithms.hpp
  timestamp: '2026-12-27 01:42:57+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
documentation_of: daily/graph/Graph.hpp
layout: document
title: "\u8FBA ID \u3068\u91CD\u307F\u3092\u4E00\u5143\u7BA1\u7406\u3059\u308B\u30B0\
  \u30E9\u30D5\u30C6\u30F3\u30D7\u30EC\u30FC\u30C8"
---

重み付き・重みなし、有向・無向のグラフを同じ操作で構築する。
平行辺と自己ループを許し、入力順の辺 ID を経路復元や橋・最小全域森の結果と共有する。

## 最初に使うもの

- `Graph<Cost = long long, Directed = false> g(n)`：頂点番号は `0..n-1`。
- `UndirectedGraph<Cost>` / `DirectedGraph<Cost>`：向きが分かる別名。
- `g.add_edge(u,v,w)`：辺を追加し、`0` 始まりの辺 ID を返す。省略した重みは `Cost{1}`。
- `g[v]`：`Arc{to,id}` の読み取り専用隣接リスト。重みは `g.cost(arc)`。
- `g.edge(id)` / `g.edges()`：`Edge{from,to,cost,id}` の読み取り専用参照。
- `g.set_cost(id,w)`：重みを一度だけ変更する。無向辺の両方向から同じ重みが見える。
- `g.size()` / `g.edge_count()`：頂点数・論理的な辺数。
- `g.add_vertex()`：末尾に孤立頂点を追加し、その番号を返す。
- `g.reserve_edges(m)`：辺本体の領域を予約する。隣接リストの領域は各頂点で確保する。

`Cost` は保存・コピー可能な重み型。以下の例では整数を使う。
重み付き最短路には数値型、64 ビットの既存実装への変換には整数型を使う。
`Graph.hpp` 単体にはアルゴリズムの依存を含めていない。

## 辺 ID と向き

有向辺 `u -> v` は `g[u]` に一度現れる。
無向辺は `g[u]` と `g[v]` に一度ずつ現れ、両者が同じ ID を持つ。
無向自己ループは同じ隣接リストに二度現れ、次数に 2 を加える。
`edges()` では無向辺も自己ループも一度だけ数える。平行辺は異なる ID を持つ。

辺の追加・頂点の追加では既存の ID は変わらない。
グラフを壊す変更を防ぐため、隣接リストや端点の直接書き換えは提供しない。
辺削除は提供しない。必要な頂点・辺で別のグラフを構築する。
参照・イテレータは対応する vector の再確保で無効になるため、追加操作をまたぐ用途には ID を保存する。
探索結果は計算時点の結果であり、重みを変えたら再計算する。

## 入力と変換

| API | 結果・条件 |
| --- | --- |
| `Graph<...>::read(in,n,m,weighted=false,base=1)` | `u v [w]` を m 辺読む。`base` は 0 または 1。重みなしでは全辺が 1。 |
| `g.endpoints()` | `vector<pair<int,int>>`。元の ID 順で辺を一度ずつ返す。 |
| `g.adjacency()` | `vector<vector<int>>`。無向辺は両方向。 |
| `g.weighted_adjacency()` | `vector<vector<pair<int,Cost>>>`。無向辺は両方向。 |
| `g.out_degrees()` / `g.in_degrees()` | `vector<size_t>`。無向の場合はどちらも通常の次数。 |
| `g.csr()` | 連続領域の隣接リストのスナップショット。`csr[v]` は `span<const Arc>`。 |
| `g.reversed()` | 有向辺を反転する。無向の場合はコピー。辺 ID を保存する。 |
| `g.as_undirected()` | 各辺をそれぞれ無向辺にする。辺 ID を保存する。 |
| `g.induced(vertices,edge_ids)` | 誘導部分グラフ。新頂点 i は `vertices[i]`、新辺 i は元の `edge_ids[i]`。 |

変換結果は独立したコピー。CSR は隣接情報だけを保存するため、重みは含まない。
元のグラフで重みを変更した後に `g.cost(csr[v][i])` を使うと、変更後の重みを読む。
`as_undirected()` は逆向きの辺もまとめない。たとえば `u -> v` と `v -> u` は無向の平行 2 辺になる。
誘導部分グラフの頂点リストは任意の順序でよいが、重複は許さない。辺は元の ID 順に採用する。

## エラーと計算量

負の頂点数・予約数・辺数、不正な入力オプション、誘導頂点の重複は `invalid_argument`。
範囲外の頂点・辺は `out_of_range`、入力不足や重みの読み取り失敗は `runtime_error`。
`int` の上限を超える頂点数・辺数の追加は `length_error`。
`read` が失敗しても部分的なグラフを返さない。入力ストリームの位置は戻さない。

頂点数 N、論理的な辺数 M とする。重みのコピー等を O(1) とした場合、
構築は O(N)、追加は償却 O(1)、重みの参照・変更は O(1)。記憶量は O(N+M)。
次数の取得は O(N+M)、各変換・CSR・誘導部分グラフは O(N+M)、追加領域も O(N+M)。
`endpoints()` は O(M)。`read` は入力処理を含め O(N+M)。

## 使用例

```cpp
#include "daily/graph/Graph.hpp"
#include <cassert>
#include <sstream>
using namespace eez::daily;
int main() {
    std::istringstream input("1 2 4\n2 3 7\n1 1 2\n");
    auto g = UndirectedGraph<>::read(input, 3, 3, true);
    g.set_cost(0, 5);
    assert(g.edge_count() == 3 && g.cost(g[1][0]) == 5);
    assert(g.out_degrees()[0] == 3); // 0--1 と自己ループの両方向。
    auto csr = g.csr();
    assert(csr[0].size() == 3);
    std::vector<int> old_edges;
    std::vector<int> vertices{2, 1};
    auto h = g.induced(vertices, old_edges);
    assert(h.edge_count() == 1 && old_edges[0] == 1);
    assert(h.edge(0).from == 1 && h.edge(0).to == 0);
}
```

探索は [GraphAlgorithms](https://28q.github.io/eezCPLibrary/daily/graph/GraphAlgorithms.hpp.html)、負辺・全点対最短路・フローへの接続は
[GraphAdapters](https://28q.github.io/eezCPLibrary/daily/graph/GraphAdapters.hpp.html) を使う。
