---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_maximum_weight_connected_subtree.cpp
    title: tests/daily_maximum_weight_connected_subtree.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/MaximumWeightConnectedSubtree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/MaximumWeightConnectedSubtree.hpp
  bundledCode: "#line 2 \"daily/tree/MaximumWeightConnectedSubtree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/MaximumWeightConnectedSubtree.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct ConnectedSubtreeEdge { int u,v; long long score;\
    \ };\nstruct WeightedConnectedSubtree {\n    long long score;\n    std::vector<int>\
    \ vertices;\n    std::vector<std::size_t> edge_ids;\n};\n\nclass MaximumWeightConnectedSubtree\
    \ {\n    using I = long long;\n    using U = unsigned long long;\n    using Id\
    \ = std::size_t;\n    using Link = std::pair<int,Id>;\n    std::vector<std::vector<Link>>\
    \ positive;\n    std::vector<I> vertex_best, edge_best;\n    std::vector<ConnectedSubtreeEdge>\
    \ edges;\n    int best = -1;\n\n    void check(int v) const {\n        if (v <\
    \ 0 || static_cast<Id>(v) >= vertex_best.size())\n            throw std::out_of_range(\"\
    connected subtree vertex\");\n    }\n    WeightedConnectedSubtree recover(I value,int\
    \ u,int v = -1,Id required = 0) const {\n        std::vector<std::pair<int,int>>\
    \ todo{ {u,v} };\n        WeightedConnectedSubtree ans{value,{},{}};\n       \
    \ if (v >= 0) { todo.emplace_back(v,u); ans.edge_ids.push_back(required); }\n\
    \        while (!todo.empty()) {\n            const auto [x,p] = todo.back();\
    \ todo.pop_back();\n            ans.vertices.push_back(x);\n            for (auto\
    \ [y,e] : positive[x]) if (y != p) {\n                todo.emplace_back(y,x);\n\
    \                ans.edge_ids.push_back(e);\n            }\n        }\n      \
    \  return ans;\n    }\n\npublic:\n    MaximumWeightConnectedSubtree(std::span<const\
    \ I> vertex_scores,\n                                  std::span<const ConnectedSubtreeEdge>\
    \ input)\n        : positive(vertex_scores.size()), vertex_best(vertex_scores.begin(),vertex_scores.end()),\n\
    \          edge_best(input.size()), edges(input.begin(),input.end()) {\n     \
    \   if (vertex_scores.size() > static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"connected subtree too large\");\n     \
    \   const int n = static_cast<int>(vertex_scores.size());\n        constexpr U\
    \ limit = static_cast<U>(std::numeric_limits<I>::max());\n        U total = 0;\n\
    \        auto validate = [&](I w) {\n            const U magnitude = w < 0 ? U{0}-static_cast<U>(w)\
    \ : static_cast<U>(w);\n            if (magnitude > limit-total) throw std::overflow_error(\"\
    sum of absolute subtree scores\");\n            total += magnitude;\n        };\n\
    \        for (I w : vertex_scores) validate(w);\n        std::vector<std::vector<Link>>\
    \ graph(n);\n        for (Id e = 0; e < edges.size(); ++e) {\n            const\
    \ auto [u,v,w] = edges[e];\n            check(u); check(v); validate(w);\n   \
    \         graph[u].emplace_back(v,e); graph[v].emplace_back(u,e);\n        }\n\
    \        std::vector<int> parent(n,-2), order;\n        std::vector<Id> incoming(n,edges.size());\n\
    \        for (int r = 0; r < n; ++r) if (parent[r] == -2) {\n            parent[r]\
    \ = -1;\n            Id i = order.size();\n            order.push_back(r);\n \
    \           while (i < order.size()) {\n                const int u = order[i++];\n\
    \                for (auto [v,e] : graph[u]) if (e != incoming[u]) {\n       \
    \             if (parent[v] != -2) throw std::invalid_argument(\"expected a forest\"\
    );\n                    parent[v] = u; incoming[v] = e;\n                    order.push_back(v);\n\
    \                }\n            }\n        }\n        std::vector<I> down(vertex_best);\n\
    \        for (auto it = order.rbegin(); it != order.rend(); ++it) {\n        \
    \    const int u = *it, p = parent[u];\n            if (p < 0) continue;\n   \
    \         const Id e = incoming[u];\n            const I gain = edges[e].score+down[u];\n\
    \            if (gain > 0) {\n                down[p] += gain;\n             \
    \   positive[p].emplace_back(u,e);\n            }\n        }\n        for (int\
    \ u : order) {\n            const int p = parent[u];\n            vertex_best[u]\
    \ = down[u];\n            if (p >= 0) {\n                const Id e = incoming[u];\n\
    \                const I w = edges[e].score;\n                const I outside\
    \ = vertex_best[p]-std::max<I>(0,w+down[u]);\n                const I gain = w+outside;\n\
    \                edge_best[e] = down[u]+gain;\n                if (gain > 0) {\n\
    \                    vertex_best[u] += gain;\n                    positive[u].emplace_back(p,e);\n\
    \                }\n            }\n            if (best < 0 || vertex_best[u]\
    \ > vertex_best[best]) best = u;\n        }\n    }\n\n    std::optional<I> maximum()\
    \ const {\n        return best < 0 ? std::nullopt : std::optional{vertex_best[best]};\n\
    \    }\n    I through_vertex(int v) const { check(v); return vertex_best[v]; }\n\
    \    I through_edge(Id e) const { return edge_best.at(e); }\n    WeightedConnectedSubtree\
    \ recover_vertex(int v) const { return recover(through_vertex(v),v); }\n    WeightedConnectedSubtree\
    \ recover_edge(Id e) const {\n        const auto w = through_edge(e);\n      \
    \  return recover(w,edges[e].u,edges[e].v,e);\n    }\n    std::optional<WeightedConnectedSubtree>\
    \ recover_maximum() const {\n        if (best < 0) return std::nullopt;\n    \
    \    return recover_vertex(best);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/MaximumWeightConnectedSubtree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/MaximumWeightConnectedSubtree.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct ConnectedSubtreeEdge { int u,v; long long score;\
    \ };\nstruct WeightedConnectedSubtree {\n    long long score;\n    std::vector<int>\
    \ vertices;\n    std::vector<std::size_t> edge_ids;\n};\n\nclass MaximumWeightConnectedSubtree\
    \ {\n    using I = long long;\n    using U = unsigned long long;\n    using Id\
    \ = std::size_t;\n    using Link = std::pair<int,Id>;\n    std::vector<std::vector<Link>>\
    \ positive;\n    std::vector<I> vertex_best, edge_best;\n    std::vector<ConnectedSubtreeEdge>\
    \ edges;\n    int best = -1;\n\n    void check(int v) const {\n        if (v <\
    \ 0 || static_cast<Id>(v) >= vertex_best.size())\n            throw std::out_of_range(\"\
    connected subtree vertex\");\n    }\n    WeightedConnectedSubtree recover(I value,int\
    \ u,int v = -1,Id required = 0) const {\n        std::vector<std::pair<int,int>>\
    \ todo{ {u,v} };\n        WeightedConnectedSubtree ans{value,{},{}};\n       \
    \ if (v >= 0) { todo.emplace_back(v,u); ans.edge_ids.push_back(required); }\n\
    \        while (!todo.empty()) {\n            const auto [x,p] = todo.back();\
    \ todo.pop_back();\n            ans.vertices.push_back(x);\n            for (auto\
    \ [y,e] : positive[x]) if (y != p) {\n                todo.emplace_back(y,x);\n\
    \                ans.edge_ids.push_back(e);\n            }\n        }\n      \
    \  return ans;\n    }\n\npublic:\n    MaximumWeightConnectedSubtree(std::span<const\
    \ I> vertex_scores,\n                                  std::span<const ConnectedSubtreeEdge>\
    \ input)\n        : positive(vertex_scores.size()), vertex_best(vertex_scores.begin(),vertex_scores.end()),\n\
    \          edge_best(input.size()), edges(input.begin(),input.end()) {\n     \
    \   if (vertex_scores.size() > static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"connected subtree too large\");\n     \
    \   const int n = static_cast<int>(vertex_scores.size());\n        constexpr U\
    \ limit = static_cast<U>(std::numeric_limits<I>::max());\n        U total = 0;\n\
    \        auto validate = [&](I w) {\n            const U magnitude = w < 0 ? U{0}-static_cast<U>(w)\
    \ : static_cast<U>(w);\n            if (magnitude > limit-total) throw std::overflow_error(\"\
    sum of absolute subtree scores\");\n            total += magnitude;\n        };\n\
    \        for (I w : vertex_scores) validate(w);\n        std::vector<std::vector<Link>>\
    \ graph(n);\n        for (Id e = 0; e < edges.size(); ++e) {\n            const\
    \ auto [u,v,w] = edges[e];\n            check(u); check(v); validate(w);\n   \
    \         graph[u].emplace_back(v,e); graph[v].emplace_back(u,e);\n        }\n\
    \        std::vector<int> parent(n,-2), order;\n        std::vector<Id> incoming(n,edges.size());\n\
    \        for (int r = 0; r < n; ++r) if (parent[r] == -2) {\n            parent[r]\
    \ = -1;\n            Id i = order.size();\n            order.push_back(r);\n \
    \           while (i < order.size()) {\n                const int u = order[i++];\n\
    \                for (auto [v,e] : graph[u]) if (e != incoming[u]) {\n       \
    \             if (parent[v] != -2) throw std::invalid_argument(\"expected a forest\"\
    );\n                    parent[v] = u; incoming[v] = e;\n                    order.push_back(v);\n\
    \                }\n            }\n        }\n        std::vector<I> down(vertex_best);\n\
    \        for (auto it = order.rbegin(); it != order.rend(); ++it) {\n        \
    \    const int u = *it, p = parent[u];\n            if (p < 0) continue;\n   \
    \         const Id e = incoming[u];\n            const I gain = edges[e].score+down[u];\n\
    \            if (gain > 0) {\n                down[p] += gain;\n             \
    \   positive[p].emplace_back(u,e);\n            }\n        }\n        for (int\
    \ u : order) {\n            const int p = parent[u];\n            vertex_best[u]\
    \ = down[u];\n            if (p >= 0) {\n                const Id e = incoming[u];\n\
    \                const I w = edges[e].score;\n                const I outside\
    \ = vertex_best[p]-std::max<I>(0,w+down[u]);\n                const I gain = w+outside;\n\
    \                edge_best[e] = down[u]+gain;\n                if (gain > 0) {\n\
    \                    vertex_best[u] += gain;\n                    positive[u].emplace_back(p,e);\n\
    \                }\n            }\n            if (best < 0 || vertex_best[u]\
    \ > vertex_best[best]) best = u;\n        }\n    }\n\n    std::optional<I> maximum()\
    \ const {\n        return best < 0 ? std::nullopt : std::optional{vertex_best[best]};\n\
    \    }\n    I through_vertex(int v) const { check(v); return vertex_best[v]; }\n\
    \    I through_edge(Id e) const { return edge_best.at(e); }\n    WeightedConnectedSubtree\
    \ recover_vertex(int v) const { return recover(through_vertex(v),v); }\n    WeightedConnectedSubtree\
    \ recover_edge(Id e) const {\n        const auto w = through_edge(e);\n      \
    \  return recover(w,edges[e].u,edges[e].v,e);\n    }\n    std::optional<WeightedConnectedSubtree>\
    \ recover_maximum() const {\n        if (best < 0) return std::nullopt;\n    \
    \    return recover_vertex(best);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/MaximumWeightConnectedSubtree.hpp
  requiredBy:
  - tests/daily_maximum_weight_connected_subtree.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/MaximumWeightConnectedSubtree.hpp
layout: document
title: "\u68EE\u306E\u6700\u5927\u9023\u7D50\u90E8\u5206\u6728\uFF08\u91CD\u307F\u548C\
  \u6700\u5927\u30FB\u5FC5\u9808\u9802\u70B9\uFF0F\u8FBA\u4ED8\u304D\uFF09"
---

符号付きの頂点重みと辺重みを持つ森に対し、空でない連結部分木の最大重み和、および各頂点・辺を必須とした最大重み和を求める。

## 問題例

正負頂点・辺重みを持つ森から重み和最大の非空連結部分木を求める。特定の頂点または辺を必須とした場合の最適値も得られる。

## API

- `MaximumWeightConnectedSubtree(vertex_scores,edges)`: 無向森を入力する。`ConnectedSubtreeEdge{u,v,score}` は辺の得点。
- `maximum()` は空でない連結部分木の最大得点（空の森なら `nullopt`）。`through_vertex(v)`、`through_edge(id)` は指定要素を必須とした最大得点。
- `recover_maximum()`、`recover_vertex(v)`、`recover_edge(id)` は対応する `score,vertices,edge_ids` を返す。辺 ID は $0$ 始まりの入力番号で、結果の並びは昇順とは限らない。累積寄与が 0 の任意の枝は省くが、必須指定した辺は得点に関係なく含む。空の森の `recover_maximum()` は `nullopt`。
- 負の得点も使える。頂点・辺すべての得点の絶対値の合計は `LLONG_MAX` 以下（超過は `std::overflow_error`）。閉路を持つ入力（自己ループ・平行辺を含む）、範囲外の頂点や辺 ID は例外。

## 計算量

構築 $O(N)$、得点取得 $O(1)$、復元 $O(S)$、領域 $O(N)$。
$N$ は頂点数、$S$ は復元する部分木の頂点数。閉路のない無向森に限ります。 C++20、AVX2 不要です。

辺の両側から得られる、接続点を含む最大得点を全方位 DP で求める。指定した部分から正の寄与を持つ枝だけをたどれば最適解の一例を復元できる。

```cpp
#include "daily/tree/MaximumWeightConnectedSubtree.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<long long> values{3,-1,4,5};
        const std::vector<ConnectedSubtreeEdge> edges{ {0,1,0}, {1,2,-1}, {1,3,-10} };
        const MaximumWeightConnectedSubtree x(values,edges);
        assert(x.maximum() == 5 && x.through_vertex(1) == 5 && x.through_edge(2) == 0);
}
```
