---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_incremental_weighted_forest.cpp
    title: tests/daily_incremental_weighted_forest.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/IncrementalWeightedForest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/IncrementalWeightedForest.hpp
  bundledCode: "#line 2 \"daily/tree/IncrementalWeightedForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/IncrementalWeightedForest.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct WeightedForestDiameter\
    \ { int u,v; std::int64_t distance; };\nstruct WeightedForestFarthest { int vertex;\
    \ std::int64_t distance; };\n\n// Only links between distinct components. Existing\
    \ edges never change.\nclass IncrementalWeightedForest {\n    using I = std::int64_t;\n\
    \    int columns;\n    std::vector<int> component,parent_size,level,up;\n    std::vector<I>\
    \ depth,total;\n    std::vector<WeightedForestDiameter> diam;\n    std::vector<std::vector<std::pair<int,I>>>\
    \ adj;\n\n    static std::size_t valid(int n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative incremental forest size\");\n        return static_cast<std::size_t>(n);\n\
    \    }\n    void check(int u) const {\n        if (u < 0 || static_cast<std::size_t>(u)\
    \ >= component.size())\n            throw std::out_of_range(\"incremental forest\
    \ vertex\");\n    }\n    int& ancestor(int u,int j) { return up[static_cast<std::size_t>(u)*columns+j];\
    \ }\n    int ancestor(int u,int j) const { return up[static_cast<std::size_t>(u)*columns+j];\
    \ }\n    int root(int u) const {\n        while (component[u] != u) u = component[u];\n\
    \        return u;\n    }\n    int climb(int u,int steps) const {\n        for\
    \ (int j = 0; steps; ++j,steps >>= 1) if (steps&1) u = ancestor(u,j);\n      \
    \  return u;\n    }\n    int lca(int u,int v) const {\n        if (level[u] <\
    \ level[v]) std::swap(u,v);\n        u = climb(u,level[u]-level[v]);\n       \
    \ if (u == v) return u;\n        for (int j = columns; j-- > 0;) if (ancestor(u,j)\
    \ != ancestor(v,j)) {\n            u = ancestor(u,j); v = ancestor(v,j);\n   \
    \     }\n        return ancestor(u,0);\n    }\n    I distance_in_tree(int u,int\
    \ v) const {\n        const I h = depth[lca(u,v)];\n        return (depth[u]-h)+(depth[v]-h);\n\
    \    }\n    WeightedForestFarthest far(int u,const WeightedForestDiameter& a)\
    \ const {\n        const auto x = distance_in_tree(u,a.u), y = distance_in_tree(u,a.v);\n\
    \        return x >= y ? WeightedForestFarthest{a.u,x} : WeightedForestFarthest{a.v,y};\n\
    \    }\n\npublic:\n    explicit IncrementalWeightedForest(int n)\n        : columns(std::max(1,static_cast<int>(std::bit_width(static_cast<unsigned>(valid(n)))))),\n\
    \          component(n),parent_size(n,1),level(n),depth(n),total(n),diam(n),adj(n)\
    \ {\n        if (static_cast<std::size_t>(n) > up.max_size()/columns)\n      \
    \      throw std::length_error(\"incremental forest lifting table\");\n      \
    \  up.resize(static_cast<std::size_t>(n)*columns);\n        std::iota(component.begin(),component.end(),0);\n\
    \        for (int v = 0; v < n; ++v) {\n            diam[v] = {v,v,0};\n     \
    \       for (int j = 0; j < columns; ++j) ancestor(v,j) = v;\n        }\n    }\n\
    \    bool connected(int u,int v) const { check(u); check(v); return root(u) ==\
    \ root(v); }\n    int component_size(int v) const { check(v); return parent_size[root(v)];\
    \ }\n    WeightedForestDiameter diameter(int v) const { check(v); return diam[root(v)];\
    \ }\n    WeightedForestFarthest farthest(int v) const { return far(v,diameter(v));\
    \ }\n\n    bool link(int u,int v,I length = 1) {\n        check(u); check(v);\n\
    \        if (length < 0) throw std::invalid_argument(\"negative forest edge length\"\
    );\n        int a = root(u), b = root(v);\n        if (a == b) return false;\n\
    \        constexpr I limit = std::numeric_limits<I>::max();\n        if (length\
    \ > limit-total[a] || total[b] > limit-total[a]-length)\n            throw std::overflow_error(\"\
    sum of component edge lengths\");\n        if (parent_size[a] < parent_size[b])\
    \ { std::swap(a,b); std::swap(u,v); }\n\n        const auto x = far(u,diam[a]),\
    \ y = far(v,diam[b]);\n        WeightedForestDiameter d{x.vertex,y.vertex,x.distance+length+y.distance};\n\
    \        if (diam[a].distance > d.distance) d = diam[a];\n        if (diam[b].distance\
    \ > d.distance) d = diam[b];\n\n        // Rebuild rooted information in the smaller\
    \ component, starting at\n        // the new attachment vertex, before adding\
    \ the bridge to adjacency.\n        struct Visit { int x,p; I edge; };\n     \
    \   std::vector<Visit> queue{ {v,u,length} };\n        queue.reserve(parent_size[b]);\n\
    \        for (std::size_t i = 0; i < queue.size(); ++i) {\n            const auto\
    \ [z,p,w] = queue[i];\n            level[z] = level[p]+1;\n            depth[z]\
    \ = depth[p]+w;\n            ancestor(z,0) = p;\n            for (int j = 1; j\
    \ < columns; ++j)\n                ancestor(z,j) = ancestor(ancestor(z,j-1),j-1);\n\
    \            for (auto [next,cost] : adj[z]) if (next != p) queue.push_back({next,z,cost});\n\
    \        }\n        adj[u].emplace_back(v,length); adj[v].emplace_back(u,length);\n\
    \        component[b] = a; parent_size[a] += parent_size[b];\n        total[a]\
    \ += total[b]+length; diam[a] = d;\n        return true;\n    }\n    std::optional<I>\
    \ distance(int u,int v) const {\n        if (!connected(u,v)) return std::nullopt;\n\
    \        return distance_in_tree(u,v);\n    }\n    std::optional<int> kth_on_path(int\
    \ u,int v,int k) const {\n        if (!connected(u,v) || k < 0) return std::nullopt;\n\
    \        const int a = lca(u,v),l = level[u]-level[a],r = level[v]-level[a];\n\
    \        if (k > l+r) return std::nullopt;\n        return k <= l ? climb(u,k)\
    \ : climb(v,l+r-k);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/IncrementalWeightedForest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/IncrementalWeightedForest.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct WeightedForestDiameter\
    \ { int u,v; std::int64_t distance; };\nstruct WeightedForestFarthest { int vertex;\
    \ std::int64_t distance; };\n\n// Only links between distinct components. Existing\
    \ edges never change.\nclass IncrementalWeightedForest {\n    using I = std::int64_t;\n\
    \    int columns;\n    std::vector<int> component,parent_size,level,up;\n    std::vector<I>\
    \ depth,total;\n    std::vector<WeightedForestDiameter> diam;\n    std::vector<std::vector<std::pair<int,I>>>\
    \ adj;\n\n    static std::size_t valid(int n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative incremental forest size\");\n        return static_cast<std::size_t>(n);\n\
    \    }\n    void check(int u) const {\n        if (u < 0 || static_cast<std::size_t>(u)\
    \ >= component.size())\n            throw std::out_of_range(\"incremental forest\
    \ vertex\");\n    }\n    int& ancestor(int u,int j) { return up[static_cast<std::size_t>(u)*columns+j];\
    \ }\n    int ancestor(int u,int j) const { return up[static_cast<std::size_t>(u)*columns+j];\
    \ }\n    int root(int u) const {\n        while (component[u] != u) u = component[u];\n\
    \        return u;\n    }\n    int climb(int u,int steps) const {\n        for\
    \ (int j = 0; steps; ++j,steps >>= 1) if (steps&1) u = ancestor(u,j);\n      \
    \  return u;\n    }\n    int lca(int u,int v) const {\n        if (level[u] <\
    \ level[v]) std::swap(u,v);\n        u = climb(u,level[u]-level[v]);\n       \
    \ if (u == v) return u;\n        for (int j = columns; j-- > 0;) if (ancestor(u,j)\
    \ != ancestor(v,j)) {\n            u = ancestor(u,j); v = ancestor(v,j);\n   \
    \     }\n        return ancestor(u,0);\n    }\n    I distance_in_tree(int u,int\
    \ v) const {\n        const I h = depth[lca(u,v)];\n        return (depth[u]-h)+(depth[v]-h);\n\
    \    }\n    WeightedForestFarthest far(int u,const WeightedForestDiameter& a)\
    \ const {\n        const auto x = distance_in_tree(u,a.u), y = distance_in_tree(u,a.v);\n\
    \        return x >= y ? WeightedForestFarthest{a.u,x} : WeightedForestFarthest{a.v,y};\n\
    \    }\n\npublic:\n    explicit IncrementalWeightedForest(int n)\n        : columns(std::max(1,static_cast<int>(std::bit_width(static_cast<unsigned>(valid(n)))))),\n\
    \          component(n),parent_size(n,1),level(n),depth(n),total(n),diam(n),adj(n)\
    \ {\n        if (static_cast<std::size_t>(n) > up.max_size()/columns)\n      \
    \      throw std::length_error(\"incremental forest lifting table\");\n      \
    \  up.resize(static_cast<std::size_t>(n)*columns);\n        std::iota(component.begin(),component.end(),0);\n\
    \        for (int v = 0; v < n; ++v) {\n            diam[v] = {v,v,0};\n     \
    \       for (int j = 0; j < columns; ++j) ancestor(v,j) = v;\n        }\n    }\n\
    \    bool connected(int u,int v) const { check(u); check(v); return root(u) ==\
    \ root(v); }\n    int component_size(int v) const { check(v); return parent_size[root(v)];\
    \ }\n    WeightedForestDiameter diameter(int v) const { check(v); return diam[root(v)];\
    \ }\n    WeightedForestFarthest farthest(int v) const { return far(v,diameter(v));\
    \ }\n\n    bool link(int u,int v,I length = 1) {\n        check(u); check(v);\n\
    \        if (length < 0) throw std::invalid_argument(\"negative forest edge length\"\
    );\n        int a = root(u), b = root(v);\n        if (a == b) return false;\n\
    \        constexpr I limit = std::numeric_limits<I>::max();\n        if (length\
    \ > limit-total[a] || total[b] > limit-total[a]-length)\n            throw std::overflow_error(\"\
    sum of component edge lengths\");\n        if (parent_size[a] < parent_size[b])\
    \ { std::swap(a,b); std::swap(u,v); }\n\n        const auto x = far(u,diam[a]),\
    \ y = far(v,diam[b]);\n        WeightedForestDiameter d{x.vertex,y.vertex,x.distance+length+y.distance};\n\
    \        if (diam[a].distance > d.distance) d = diam[a];\n        if (diam[b].distance\
    \ > d.distance) d = diam[b];\n\n        // Rebuild rooted information in the smaller\
    \ component, starting at\n        // the new attachment vertex, before adding\
    \ the bridge to adjacency.\n        struct Visit { int x,p; I edge; };\n     \
    \   std::vector<Visit> queue{ {v,u,length} };\n        queue.reserve(parent_size[b]);\n\
    \        for (std::size_t i = 0; i < queue.size(); ++i) {\n            const auto\
    \ [z,p,w] = queue[i];\n            level[z] = level[p]+1;\n            depth[z]\
    \ = depth[p]+w;\n            ancestor(z,0) = p;\n            for (int j = 1; j\
    \ < columns; ++j)\n                ancestor(z,j) = ancestor(ancestor(z,j-1),j-1);\n\
    \            for (auto [next,cost] : adj[z]) if (next != p) queue.push_back({next,z,cost});\n\
    \        }\n        adj[u].emplace_back(v,length); adj[v].emplace_back(u,length);\n\
    \        component[b] = a; parent_size[a] += parent_size[b];\n        total[a]\
    \ += total[b]+length; diam[a] = d;\n        return true;\n    }\n    std::optional<I>\
    \ distance(int u,int v) const {\n        if (!connected(u,v)) return std::nullopt;\n\
    \        return distance_in_tree(u,v);\n    }\n    std::optional<int> kth_on_path(int\
    \ u,int v,int k) const {\n        if (!connected(u,v) || k < 0) return std::nullopt;\n\
    \        const int a = lca(u,v),l = level[u]-level[a],r = level[v]-level[a];\n\
    \        if (k > l+r) return std::nullopt;\n        return k <= l ? climb(u,k)\
    \ : climb(v,l+r-k);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/IncrementalWeightedForest.hpp
  requiredBy:
  - tests/daily_incremental_weighted_forest.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/IncrementalWeightedForest.hpp
layout: document
title: "\u8FBA\u8FFD\u52A0\u3067\u6210\u9577\u3059\u308B\u68EE\u306E\u8DDD\u96E2\u3068\
  \u76F4\u5F84 (IncrementalWeightedForest)"
---

初めは辺がない無向グラフに、非負長の辺を追加する操作が与えられる。異なる成分を結ぶ辺だけを追加しながら、頂点間距離や各成分の直径を求める。

## 問題例

道路を一本ずつ建設する。建設済みの道路では閉路ができないとき、同じ成分の二地点間の距離や、成分内で最も離れた二地点を問い合わせる。

## API

- `IncrementalWeightedForest(n)`: 頂点 `0..n-1`、初めは全頂点が孤立。
- `link(u,v,length=1)` は異なる成分にだけ非負長の辺を追加し、追加したかを返す。同一成分なら偽。負の長さは `std::invalid_argument`、追加後の成分の辺長合計が符号付き64ビットを超える場合は `std::overflow_error`。いずれも追加は行わない。
- `distance(u,v)` は距離、`kth_on_path(u,v,k)` は辺数で数えたパス上の 0 始まりの頂点。非連結や負の順位を含む順位範囲外では `nullopt`。
- `diameter(v)` は成分の両端と長さ、`farthest(v)` は `v` から最も遠い頂点の一つと距離。`connected(u,v)`、`component_size(v)` も使える。距離が同じ候補間の端点番号順は保証しない。孤立点の直径と最遠距離は 0。無効な頂点番号は `std::out_of_range`。辺の削除・長さ変更は扱わない。

## 計算量

$N\ge2$ で初期化と全追加の合計 $O(N\log^2 N+Q\log N)$、各クエリ $O(\log N)$、領域 $O(N\log N)$。
初期化だけなら $O(N\log N)$。小さい側に $S$ 頂点ある成功追加は $O(S\log N)$。$N$ は頂点数、$Q$ は試した辺追加の回数。空でない森では成功した辺追加は高々 $N-1$ 回。 $N\le1$ での初期化・各照会は定数時間、辺追加の試行が $Q$ 件なら試行全体で $O(Q)$。C++20、AVX2 不要です。

成分を結合するとき、小さい側だけを付け直して二分累乗の表を更新する。新しい直径は旧直径二つと、追加した辺を通る最長パスの最大値。

```cpp
#include "daily/tree/IncrementalWeightedForest.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        IncrementalWeightedForest f(4);
        assert(f.link(0,1,3) && f.link(2,3,7));
        assert(!f.distance(0,3));
        assert(f.link(1,2,5));
        assert(f.diameter(1).distance == 15 && f.kth_on_path(3,0,2) == 1);
}
```
