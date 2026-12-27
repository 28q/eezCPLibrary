---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/cactus_vertex_failures.cpp
    title: benchmarks/cactus_vertex_failures.cpp
  - icon: ':warning:'
    path: daily/graph/BatchEdgeFailureConnectivity.hpp
    title: "\u8907\u6570\u8FBA\u3092\u540C\u6642\u306B\u9664\u3044\u305F\u9023\u7D50\
      \u6027"
  - icon: ':warning:'
    path: tests/daily_graph_resilience_and_cover.cpp
    title: tests/daily_graph_resilience_and_cover.cpp
  - icon: ':warning:'
    path: tests/daily_standard_structures.cpp
    title: tests/daily_standard_structures.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackUnionFind.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackUnionFind.hpp
  bundledCode: "#line 2 \"daily/data-structure/RollbackUnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackUnionFind.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass RollbackUnionFind {\n    struct Change { int\
    \ a, b, size_a, size_b; };\n    std::vector<int> parent_;\n    std::vector<Change>\
    \ history_;\n    int components_;\n\n    static std::size_t checked(int n) {\n\
    \        if (n < 0) throw std::invalid_argument(\"negative rollback DSU size\"\
    );\n        return std::size_t(n);\n    }\n\npublic:\n    explicit RollbackUnionFind(int\
    \ n) : parent_(checked(n), -1), components_(n) {}\n    int leader(int v) const\
    \ {\n        while (parent_.at(v) >= 0) v = parent_[v];\n        return v;\n \
    \   }\n    bool same(int a, int b) const { return leader(a) == leader(b); }\n\
    \    int size(int v) const { return -parent_[leader(v)]; }\n    int component_count()\
    \ const noexcept { return components_; }\n\n    bool merge(int a, int b) {\n \
    \       a = leader(a); b = leader(b);\n        if (a == b) return false;\n   \
    \     if (parent_[a] > parent_[b]) std::swap(a, b);\n        history_.push_back({a,\
    \ b, parent_[a], parent_[b]});\n        parent_[a] += parent_[b];\n        parent_[b]\
    \ = a;\n        --components_;\n        return true;\n    }\n    std::size_t snapshot()\
    \ const noexcept { return history_.size(); }\n    bool undo() {\n        if (history_.empty())\
    \ return false;\n        const auto [a, b, pa, pb] = history_.back();\n      \
    \  history_.pop_back();\n        parent_[a] = pa; parent_[b] = pb;\n        ++components_;\n\
    \        return true;\n    }\n    void rollback(std::size_t token) {\n       \
    \ if (token > snapshot()) throw std::out_of_range(\"rollback DSU depth\");\n \
    \       while (snapshot() > token) undo();\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackUnionFind.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackUnionFind.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass RollbackUnionFind {\n    struct Change { int\
    \ a, b, size_a, size_b; };\n    std::vector<int> parent_;\n    std::vector<Change>\
    \ history_;\n    int components_;\n\n    static std::size_t checked(int n) {\n\
    \        if (n < 0) throw std::invalid_argument(\"negative rollback DSU size\"\
    );\n        return std::size_t(n);\n    }\n\npublic:\n    explicit RollbackUnionFind(int\
    \ n) : parent_(checked(n), -1), components_(n) {}\n    int leader(int v) const\
    \ {\n        while (parent_.at(v) >= 0) v = parent_[v];\n        return v;\n \
    \   }\n    bool same(int a, int b) const { return leader(a) == leader(b); }\n\
    \    int size(int v) const { return -parent_[leader(v)]; }\n    int component_count()\
    \ const noexcept { return components_; }\n\n    bool merge(int a, int b) {\n \
    \       a = leader(a); b = leader(b);\n        if (a == b) return false;\n   \
    \     if (parent_[a] > parent_[b]) std::swap(a, b);\n        history_.push_back({a,\
    \ b, parent_[a], parent_[b]});\n        parent_[a] += parent_[b];\n        parent_[b]\
    \ = a;\n        --components_;\n        return true;\n    }\n    std::size_t snapshot()\
    \ const noexcept { return history_.size(); }\n    bool undo() {\n        if (history_.empty())\
    \ return false;\n        const auto [a, b, pa, pb] = history_.back();\n      \
    \  history_.pop_back();\n        parent_[a] = pa; parent_[b] = pb;\n        ++components_;\n\
    \        return true;\n    }\n    void rollback(std::size_t token) {\n       \
    \ if (token > snapshot()) throw std::out_of_range(\"rollback DSU depth\");\n \
    \       while (snapshot() > token) undo();\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RollbackUnionFind.hpp
  requiredBy:
  - tests/daily_standard_structures.cpp
  - tests/daily_graph_resilience_and_cover.cpp
  - benchmarks/cactus_vertex_failures.cpp
  - daily/graph/BatchEdgeFailureConnectivity.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RollbackUnionFind.hpp
layout: document
title: "\u5DFB\u304D\u623B\u3057\u4ED8\u304D Union-Find"
---

## 与えられるもの

頂点 $N$ 個からなる空の無向グラフに、辺の追加、状態の記録、過去の記録への巻き戻しが与えられます。

## 求めるもの

現在の二頂点の連結性、指定成分の大きさ、成分数を求めます。

## 制約（適用条件）

履歴はスタックです。記録値は成功した併合の件数であり、版番号ではありません。
同じ深さに別の併合が入ったあとで記録値を渡しても、元の分岐は復元できません。分岐を残すなら `PersistentUnionFind` を使います。
すでに連結だった二頂点に対する `merge` は、履歴に追加しません。

## API

- `RollbackUnionFind(n)`：$0$ 始まりの $n$ 頂点をすべて孤立させて構築します。負の頂点数は `std::invalid_argument`、範囲外の頂点 ID は `std::out_of_range`。
- `merge(u,v)`：併合できた場合だけ `true`。`same`、`leader`、`size`、`component_count`：通常の照会。
- `snapshot()`：現在の履歴の深さ。`rollback(token)`：その深さまで成功した併合を取り消します。現在の深さを超える値は `std::out_of_range`。
- `undo()`：直近の成功した併合を一つ取り消します。履歴が空なら `false`。

```cpp
#include "daily/data-structure/RollbackUnionFind.hpp"
#include <cassert>
int main() {
    eez::daily::RollbackUnionFind d(3);
    d.merge(0,1);
    const auto mark=d.snapshot();
    d.merge(1,2);
    d.rollback(mark);
    assert(d.same(0,1) && !d.same(0,2));
}
```

## 計算量

- 構築と領域：$O(N)$。
- 併合は償却 $O(\log N)$（履歴の動的配列が再確保される場合があるため）。連結性・代表元・サイズの照会は最悪 $O(\log N)$。
  $N=1$ の有効な操作は定数時間。$N=0$ の場合、頂点を指定しない操作だけが有効です。
- 成分数・状態記録・一回の取り消し：$O(1)$。巻き戻しは成功した併合の取り消し回数に比例します。
