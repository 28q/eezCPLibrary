---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_split_graph_editing.cpp
    title: tests/daily_split_graph_editing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/SplitGraphEditing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SplitGraphEditing.hpp
  bundledCode: "#line 2 \"daily/graph/SplitGraphEditing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/SplitGraphEditing.hpp.html\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct SplitGraphEditing {\n    std::vector<int> clique;\n\
    \    std::vector<int> independent;\n    long long add = 0, remove = 0;\n    long\
    \ long edit_count() const { return add + remove; }\n    bool is_split() const\
    \ { return edit_count() == 0; }\n};\n\n// Loops are ignored and repeated edges\
    \ are treated as a single simple edge.\ninline SplitGraphEditing minimum_split_graph_editing(\n\
    \    int n, std::span<const std::pair<int,int>> edges) {\n    if (n < 0) throw\
    \ std::invalid_argument(\"negative split graph size\");\n    std::vector<std::vector<int>>\
    \ rows(n);\n    for (auto [u,v] : edges) {\n        if (u < 0 || u >= n || v <\
    \ 0 || v >= n)\n            throw std::out_of_range(\"split graph endpoint\");\n\
    \        if (u > v) std::swap(u,v);\n        if (u != v) rows[u].push_back(v);\n\
    \    }\n    std::vector<int> seen(n,-1), degree(n);\n    for (int u = 0; u < n;\
    \ ++u) {\n        std::size_t unique = 0;\n        for (int v : rows[u]) if (seen[v]\
    \ != u) {\n            seen[v] = u;\n            rows[u][unique++] = v;\n    \
    \        ++degree[u]; ++degree[v];\n        }\n        rows[u].resize(unique);\n\
    \    }\n\n    std::vector<int> head(n,-1), next(n);\n    for (int u = n; u > 0;)\
    \ {\n        --u;\n        next[u] = head[degree[u]];\n        head[degree[u]]\
    \ = u;\n    }\n    SplitGraphEditing result;\n    std::vector<bool> in_clique(n);\n\
    \    int k = 0;\n    for (int d = n; d > 0;) {\n        --d;\n        for (int\
    \ u = head[d]; u != -1; u = next[u]) {\n            if (d >= k) {\n          \
    \      ++k;\n                result.clique.push_back(u);\n                in_clique[u]\
    \ = true;\n            } else {\n                result.independent.push_back(u);\n\
    \            }\n        }\n    }\n    // By the degree-order splittance identity,\
    \ this split minimizes the edits.\n    result.add = 1LL*k*(k-1)/2;\n    for (int\
    \ u = 0; u < n; ++u) for (int v : rows[u]) {\n        if (in_clique[u] && in_clique[v])\
    \ --result.add;\n        if (!in_clique[u] && !in_clique[v]) ++result.remove;\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SplitGraphEditing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/SplitGraphEditing.hpp.html\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct SplitGraphEditing {\n    std::vector<int> clique;\n\
    \    std::vector<int> independent;\n    long long add = 0, remove = 0;\n    long\
    \ long edit_count() const { return add + remove; }\n    bool is_split() const\
    \ { return edit_count() == 0; }\n};\n\n// Loops are ignored and repeated edges\
    \ are treated as a single simple edge.\ninline SplitGraphEditing minimum_split_graph_editing(\n\
    \    int n, std::span<const std::pair<int,int>> edges) {\n    if (n < 0) throw\
    \ std::invalid_argument(\"negative split graph size\");\n    std::vector<std::vector<int>>\
    \ rows(n);\n    for (auto [u,v] : edges) {\n        if (u < 0 || u >= n || v <\
    \ 0 || v >= n)\n            throw std::out_of_range(\"split graph endpoint\");\n\
    \        if (u > v) std::swap(u,v);\n        if (u != v) rows[u].push_back(v);\n\
    \    }\n    std::vector<int> seen(n,-1), degree(n);\n    for (int u = 0; u < n;\
    \ ++u) {\n        std::size_t unique = 0;\n        for (int v : rows[u]) if (seen[v]\
    \ != u) {\n            seen[v] = u;\n            rows[u][unique++] = v;\n    \
    \        ++degree[u]; ++degree[v];\n        }\n        rows[u].resize(unique);\n\
    \    }\n\n    std::vector<int> head(n,-1), next(n);\n    for (int u = n; u > 0;)\
    \ {\n        --u;\n        next[u] = head[degree[u]];\n        head[degree[u]]\
    \ = u;\n    }\n    SplitGraphEditing result;\n    std::vector<bool> in_clique(n);\n\
    \    int k = 0;\n    for (int d = n; d > 0;) {\n        --d;\n        for (int\
    \ u = head[d]; u != -1; u = next[u]) {\n            if (d >= k) {\n          \
    \      ++k;\n                result.clique.push_back(u);\n                in_clique[u]\
    \ = true;\n            } else {\n                result.independent.push_back(u);\n\
    \            }\n        }\n    }\n    // By the degree-order splittance identity,\
    \ this split minimizes the edits.\n    result.add = 1LL*k*(k-1)/2;\n    for (int\
    \ u = 0; u < n; ++u) for (int v : rows[u]) {\n        if (in_clique[u] && in_clique[v])\
    \ --result.add;\n        if (!in_clique[u] && !in_clique[v]) ++result.remove;\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/SplitGraphEditing.hpp
  requiredBy:
  - tests/daily_split_graph_editing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/SplitGraphEditing.hpp
layout: document
title: "\u5206\u5272\u30B0\u30E9\u30D5\u3078\u306E\u6700\u5C0F\u8FBA\u7DE8\u96C6 (SplitGraphEditing)"
---

無向グラフが与えられる。頂点をクリークと独立集合に分けられるようにするための、辺追加・削除の合計回数の最小値と、その頂点分割を求める。

## 問題例

クリーク側では欠けた辺を追加し、独立集合側では存在する辺を削除する。二つの集合をまたぐ辺は変更しない。

## API

- `minimum_split_graph_editing(n,edges)`: 頂点は `0..n-1`。自己ループを無視し、重複辺と逆順の同じ辺はまとめる。頂点数が負なら `std::invalid_argument`、範囲外の辺端点は `std::out_of_range`（自己ループの端点も検査）。
- `clique`、`independent` は編集後の二つの頂点集合。`add` はクリーク側の欠けた辺数、`remove` は独立集合側に存在する辺数。
- `edit_count()` は最小編集回数。`is_split()` は編集なしで分割グラフなら真。追加・削除する辺の一覧は作らない。入力のループ・重複辺を整理した単純グラフに対する答えであり、それらを消す回数は数えない。

## 計算量

時間 $O(N+M)$、領域 $O(N+M)$。
$N$ は頂点数、$M$ は重複を含む入力辺数。次数列の並べ替えにはバケットを使います。 C++20、AVX2 不要です。

[Hammer–Simeone の定理](https://doi.org/10.1007/BF02579333) により、次数降順の頂点列のうち、第 $i$ 位の次数が $i-1$ 以上である最大の位置までをクリーク側にすると最小になる。

```cpp
#include "daily/graph/SplitGraphEditing.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,3}, {3,0} };
        const auto a = minimum_split_graph_editing(4,edges);
        assert(!a.is_split() && a.edit_count() == 1);
}
```
