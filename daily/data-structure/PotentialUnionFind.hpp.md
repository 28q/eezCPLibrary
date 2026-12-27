---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/edge_range_connectivity.cpp
    title: benchmarks/edge_range_connectivity.cpp
  - icon: ':warning:'
    path: fast/graph/EdgeRangeConnectivity.hpp
    title: "\u8FBA\u5217\u306E\u533A\u9593\u306B\u304A\u3051\u308B\u9023\u7D50\u6210\
      \u5206\u6570\u30FB\u4E8C\u90E8\u6027"
  - icon: ':warning:'
    path: tests/daily_standard_structures.cpp
    title: tests/daily_standard_structures.cpp
  - icon: ':warning:'
    path: tests/fast_edge_range_connectivity.cpp
    title: tests/fast_edge_range_connectivity.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-unionfind-with-potential.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-unionfind-with-potential.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/PotentialUnionFind.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PotentialUnionFind.hpp
  bundledCode: "#line 2 \"daily/data-structure/PotentialUnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PotentialUnionFind.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// An accepted\
    \ constraint impose(u,v,x) means A_u = A_v * x.\ntemplate<class T, class Op, class\
    \ Inv, class Eq = std::equal_to<T>>\nclass PotentialUnionFind {\n    std::vector<int>\
    \ parent_;\n    std::vector<T> link_; // inverse(A_parent[v]) * A_v\n    [[no_unique_address]]\
    \ Op op_;\n    [[no_unique_address]] Inv inv_;\n    [[no_unique_address]] Eq eq_;\n\
    \    int components_;\n\n    static std::size_t checked(int n) {\n        if (n\
    \ < 0) throw std::invalid_argument(\"negative potential DSU size\");\n       \
    \ return std::size_t(n);\n    }\n\npublic:\n    PotentialUnionFind(int n, T identity,\
    \ Op op, Inv inverse, Eq equal = {})\n        : parent_(checked(n), -1), link_(parent_.size(),\
    \ identity),\n          op_(std::move(op)), inv_(std::move(inverse)), eq_(std::move(equal)),\
    \ components_(n) {}\n\n    int leader(int v) {\n        const int p = parent_.at(v);\n\
    \        if (p < 0) return v;\n        const int root = leader(p);\n        link_[v]\
    \ = op_(link_[p], link_[v]);\n        return parent_[v] = root;\n    }\n    bool\
    \ same(int u, int v) { return leader(u) == leader(v); }\n    int size(int v) {\
    \ return -parent_[leader(v)]; }\n    int component_count() const noexcept { return\
    \ components_; }\n\n    std::optional<T> relation(int u, int v) {\n        if\
    \ (!same(u, v)) return std::nullopt;\n        return op_(inv_(link_[v]), link_[u]);\n\
    \    }\n\n    // Return false and do not retain the new constraint if it contradicts\
    \ the old ones.\n    bool impose(int u, int v, const T& x) {\n        int ru =\
    \ leader(u), rv = leader(v);\n        if (ru == rv) return eq_(link_[u], op_(link_[v],\
    \ x));\n        T shift = op_(op_(link_[v], x), inv_(link_[u]));\n        if (parent_[rv]\
    \ > parent_[ru]) {\n            std::swap(ru, rv);\n            shift = inv_(shift);\n\
    \        }\n        parent_[rv] += parent_[ru];\n        parent_[ru] = rv;\n \
    \       link_[ru] = std::move(shift);\n        --components_;\n        return\
    \ true;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PotentialUnionFind.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/PotentialUnionFind.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// An accepted\
    \ constraint impose(u,v,x) means A_u = A_v * x.\ntemplate<class T, class Op, class\
    \ Inv, class Eq = std::equal_to<T>>\nclass PotentialUnionFind {\n    std::vector<int>\
    \ parent_;\n    std::vector<T> link_; // inverse(A_parent[v]) * A_v\n    [[no_unique_address]]\
    \ Op op_;\n    [[no_unique_address]] Inv inv_;\n    [[no_unique_address]] Eq eq_;\n\
    \    int components_;\n\n    static std::size_t checked(int n) {\n        if (n\
    \ < 0) throw std::invalid_argument(\"negative potential DSU size\");\n       \
    \ return std::size_t(n);\n    }\n\npublic:\n    PotentialUnionFind(int n, T identity,\
    \ Op op, Inv inverse, Eq equal = {})\n        : parent_(checked(n), -1), link_(parent_.size(),\
    \ identity),\n          op_(std::move(op)), inv_(std::move(inverse)), eq_(std::move(equal)),\
    \ components_(n) {}\n\n    int leader(int v) {\n        const int p = parent_.at(v);\n\
    \        if (p < 0) return v;\n        const int root = leader(p);\n        link_[v]\
    \ = op_(link_[p], link_[v]);\n        return parent_[v] = root;\n    }\n    bool\
    \ same(int u, int v) { return leader(u) == leader(v); }\n    int size(int v) {\
    \ return -parent_[leader(v)]; }\n    int component_count() const noexcept { return\
    \ components_; }\n\n    std::optional<T> relation(int u, int v) {\n        if\
    \ (!same(u, v)) return std::nullopt;\n        return op_(inv_(link_[v]), link_[u]);\n\
    \    }\n\n    // Return false and do not retain the new constraint if it contradicts\
    \ the old ones.\n    bool impose(int u, int v, const T& x) {\n        int ru =\
    \ leader(u), rv = leader(v);\n        if (ru == rv) return eq_(link_[u], op_(link_[v],\
    \ x));\n        T shift = op_(op_(link_[v], x), inv_(link_[u]));\n        if (parent_[rv]\
    \ > parent_[ru]) {\n            std::swap(ru, rv);\n            shift = inv_(shift);\n\
    \        }\n        parent_[rv] += parent_[ru];\n        parent_[ru] = rv;\n \
    \       link_[ru] = std::move(shift);\n        --components_;\n        return\
    \ true;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/PotentialUnionFind.hpp
  requiredBy:
  - tests/daily_standard_structures.cpp
  - tests/fast_edge_range_connectivity.cpp
  - fast/graph/EdgeRangeConnectivity.hpp
  - benchmarks/edge_range_connectivity.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-daily-unionfind-with-potential.test.cpp
documentation_of: daily/data-structure/PotentialUnionFind.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D Union-Find\uFF08\u5DEE\u30FB\u76F8\u5BFE\u95A2\u4FC2\
  \u3068\u77DB\u76FE\u5224\u5B9A\uFF09"
---

## 与えられるもの

未知の群要素 $A_v$ に対し、相対関係 $A_u=A_v\cdot x$ が一つずつ与えられます。

## 求めるもの

新しい制約が既知の制約と両立するか判定し、関係が決まる二頂点では $A_v^{-1}A_u$ を求めます。

## 制約（適用条件）

- 結合演算、両側単位元、両側逆元、等値判定が必要です。群は非可換でも構いません。
- 矛盾した制約は採用しません。制約の削除・巻き戻しは扱いません。

## API

- `PotentialUnionFind(n,id,op,inv)`：必要なら最後に等値判定を指定します。負の頂点数は `std::invalid_argument`、範囲外の頂点 ID は `std::out_of_range`。
- `impose(u,v,x)`：両立すれば `true`。すでに同じ関係が分かっている場合も `true`。
- `relation(u,v)`：$A_v^{-1}A_u$。引数の順を逆にすると逆元になります。
  加法群であれば $A_u-A_v$。別成分なら `nullopt`、同じ頂点なら単位元。群要素 $A_v$ 自体は返しません。
- `same`、`leader`、`size`、`component_count`：関係制約が結んだ成分を照会します。
  `component_count` 以外は探索時に経路を短縮するため、非 `const` です。

```cpp
#include "daily/data-structure/PotentialUnionFind.hpp"
#include <cassert>
#include <functional>
int main() {
    eez::daily::PotentialUnionFind uf(3,0LL,std::plus<>{},std::negate<>{});
    assert(uf.impose(1,0,4) && uf.impose(2,1,3));
    assert(uf.relation(2,0) == 7);
    assert(!uf.impose(2,0,6));
}
```

## 計算量

- 構築と領域：$O(N)$。
- 照会・制約追加は償却 $O(\alpha(N))$ 回の群演算。成分数の取得は $O(1)$。
