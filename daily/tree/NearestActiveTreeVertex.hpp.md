---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/CentroidDecomposition.hpp
    title: "\u91CD\u5FC3\u5206\u89E3\uFF08\u91CD\u5FC3\u6728\u30FB\u91CD\u5FC3\u7956\
      \u5148\u307E\u3067\u306E\u8DDD\u96E2\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/tree/TreeRadiusCover.hpp
    title: "\u68EE\u306E\u6307\u5B9A\u9802\u70B9\u3092\u8986\u3046\u6700\u5C11\u306E\
      \u4E2D\u5FC3"
  - icon: ':warning:'
    path: tests/daily_graph_batch_and_dynamic.cpp
    title: tests/daily_graph_batch_and_dynamic.cpp
  - icon: ':warning:'
    path: tests/daily_graph_resilience_and_cover.cpp
    title: tests/daily_graph_resilience_and_cover.cpp
  - icon: ':warning:'
    path: tests/linear_vertex_decomposition.cpp
    title: tests/linear_vertex_decomposition.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/NearestActiveTreeVertex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/NearestActiveTreeVertex.hpp
  bundledCode: "#line 2 \"daily/tree/NearestActiveTreeVertex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/NearestActiveTreeVertex.hpp.html\n\
    #line 2 \"daily/tree/CentroidDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html\n\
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
    \  }\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/tree/NearestActiveTreeVertex.hpp\"\
    \n#include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <set>\n\
    #line 12 \"daily/tree/NearestActiveTreeVertex.hpp\"\n\nnamespace eez::daily {\n\
    \nstruct NearestActiveTreeHit { int vertex; std::int64_t distance; };\n\nclass\
    \ NearestActiveTreeVertex {\n    CentroidDecomposition tree_;\n    std::vector<std::set<std::pair<int,int>>>\
    \ available_;\n    std::vector<bool> active_;\n\n    void check(int v) const {\n\
    \        if (v<0 || static_cast<std::size_t>(v)>=active_.size()) throw std::out_of_range(\"\
    active tree vertex\");\n    }\n\npublic:\n    NearestActiveTreeVertex(int n,std::span<const\
    \ std::pair<int,int>> edges)\n        :tree_(n,edges,true),available_(n),active_(n)\
    \ {}\n    bool active(int v) const { check(v); return active_[v]; }\n    bool\
    \ set_active(int v,bool value=true) {\n        check(v);\n        if (active_[v]==value)\
    \ return false;\n        active_[v]=value;\n        for (int c=v;c!=-1;c=tree_.parent[c])\
    \ {\n            const std::pair key{tree_.dist[v][tree_.level[c]],v};\n     \
    \       if (value) available_[c].insert(key);\n            else available_[c].erase(key);\n\
    \        }\n        return true;\n    }\n    std::optional<NearestActiveTreeHit>\
    \ nearest(int v) const {\n        check(v);\n        std::optional<std::pair<std::int64_t,int>>\
    \ best;\n        for (int c=v;c!=-1;c=tree_.parent[c]) if (!available_[c].empty())\
    \ {\n            const auto [d,w]=*available_[c].begin();\n            const std::pair\
    \ candidate{std::int64_t(d)+tree_.dist[v][tree_.level[c]],w};\n            if\
    \ (!best || candidate<*best) best=candidate;\n        }\n        if (!best) return\
    \ std::nullopt;\n        return NearestActiveTreeHit{best->second,best->first};\n\
    \    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/NearestActiveTreeVertex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/NearestActiveTreeVertex.hpp.html\n\
    #include \"CentroidDecomposition.hpp\"\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct NearestActiveTreeHit\
    \ { int vertex; std::int64_t distance; };\n\nclass NearestActiveTreeVertex {\n\
    \    CentroidDecomposition tree_;\n    std::vector<std::set<std::pair<int,int>>>\
    \ available_;\n    std::vector<bool> active_;\n\n    void check(int v) const {\n\
    \        if (v<0 || static_cast<std::size_t>(v)>=active_.size()) throw std::out_of_range(\"\
    active tree vertex\");\n    }\n\npublic:\n    NearestActiveTreeVertex(int n,std::span<const\
    \ std::pair<int,int>> edges)\n        :tree_(n,edges,true),available_(n),active_(n)\
    \ {}\n    bool active(int v) const { check(v); return active_[v]; }\n    bool\
    \ set_active(int v,bool value=true) {\n        check(v);\n        if (active_[v]==value)\
    \ return false;\n        active_[v]=value;\n        for (int c=v;c!=-1;c=tree_.parent[c])\
    \ {\n            const std::pair key{tree_.dist[v][tree_.level[c]],v};\n     \
    \       if (value) available_[c].insert(key);\n            else available_[c].erase(key);\n\
    \        }\n        return true;\n    }\n    std::optional<NearestActiveTreeHit>\
    \ nearest(int v) const {\n        check(v);\n        std::optional<std::pair<std::int64_t,int>>\
    \ best;\n        for (int c=v;c!=-1;c=tree_.parent[c]) if (!available_[c].empty())\
    \ {\n            const auto [d,w]=*available_[c].begin();\n            const std::pair\
    \ candidate{std::int64_t(d)+tree_.dist[v][tree_.level[c]],w};\n            if\
    \ (!best || candidate<*best) best=candidate;\n        }\n        if (!best) return\
    \ std::nullopt;\n        return NearestActiveTreeHit{best->second,best->first};\n\
    \    }\n};\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/tree/CentroidDecomposition.hpp
  isVerificationFile: false
  path: daily/tree/NearestActiveTreeVertex.hpp
  requiredBy:
  - daily/tree/TreeRadiusCover.hpp
  - tests/linear_vertex_decomposition.cpp
  - tests/daily_graph_batch_and_dynamic.cpp
  - tests/daily_graph_resilience_and_cover.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/NearestActiveTreeVertex.hpp
layout: document
title: "\u68EE\u4E0A\u306E\u6700\u5BC4\u308A\u6709\u52B9\u9802\u70B9"
---

無向・辺重みなしの森と頂点の有効化・無効化に対し、指定頂点に最も近い有効頂点とその距離を求める。

初期状態では全頂点が無効。距離は辺数で、同距離なら頂点番号の小さい方を返します。
他の木の頂点は候補に含めず、照会点そのものが有効なら距離 $0$ で返ります。

## API

`NearestActiveTreeVertex(n, edges)` に無向森の辺を渡す。自己ループ・平行辺・閉路は `std::invalid_argument`、範囲外の辺端点は `std::out_of_range`。空の森は構築できるが、頂点照会はできない。
- `set_active(v, value=true)`：状態を指定値に設定する（反転ではありません）。前と同じ状態なら何もせず偽、変化したら真。
- `active(v)`: 有効状態を返す。
- `nearest(v)`: `{vertex,distance}` の `optional`。同じ木に有効頂点がなければ `nullopt`。各 API の頂点番号は $0$ 始まりで、範囲外は `std::out_of_range`。

## 計算量

構築時間と最大領域 $O(N\log N)$、更新 $O(\log^2 N)$、照会 $O(\log N)$。状態が変わらない `set_active` と `active` は $O(1)$。重心分解の祖先ごとに、有効頂点への距離の最小値を保つ。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。

```cpp
#include "daily/tree/NearestActiveTreeVertex.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{1,2} };
    eez::daily::NearestActiveTreeVertex x(3,e);
    x.set_active(0); x.set_active(2);
    auto p=x.nearest(1);
    return !(p && p->vertex==0 && p->distance==1);
}
```
