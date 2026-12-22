---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rollback_queues_and_rank.cpp
    title: tests/daily_rollback_queues_and_rank.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackFenwickTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackFenwickTree.hpp
  bundledCode: "#line 2 \"daily/data-structure/RollbackFenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackFenwickTree.hpp.html\n\
    #include <cassert>\n#include <cstddef>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nclass RollbackFenwickTree {\n \
    \   std::vector<T> tree_;\n    std::vector<std::pair<std::size_t, T>> history_;\n\
    \    std::vector<std::size_t> starts_;\n\n    static std::size_t lowbit(std::size_t\
    \ i) { return i & (std::size_t(0) - i); }\n\npublic:\n    explicit RollbackFenwickTree(std::size_t\
    \ n) : tree_(n, T{}) {}\n    std::size_t size() const { return tree_.size(); }\n\
    \    std::size_t snapshot() const { return starts_.size(); }\n\n    void add(std::size_t\
    \ i, const T& x) {\n        assert(i < size());\n        starts_.push_back(history_.size());\n\
    \        for (++i;;) {\n            auto& cell = tree_[i - 1];\n            history_.emplace_back(i\
    \ - 1, cell);\n            cell += x;\n            const auto step = lowbit(i);\n\
    \            if (step > size() - i) break;\n            i += step;\n        }\n\
    \    }\n\n    T prefix_sum(std::size_t r) const {\n        assert(r <= size());\n\
    \        T value{};\n        for (; r; r -= lowbit(r)) value += tree_[r - 1];\n\
    \        return value;\n    }\n\n    T sum(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= size());\n        return prefix_sum(r) - prefix_sum(l);\n\
    \    }\n\n    void rollback(std::size_t snapshot) {\n        assert(snapshot <=\
    \ starts_.size());\n        if (snapshot == starts_.size()) return;\n        const\
    \ auto limit = starts_[snapshot];\n        while (history_.size() > limit) {\n\
    \            auto& [i, value] = history_.back();\n            tree_[i] = std::move(value);\n\
    \            history_.pop_back();\n        }\n        starts_.resize(snapshot);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackFenwickTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackFenwickTree.hpp.html\n\
    #include <cassert>\n#include <cstddef>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nclass RollbackFenwickTree {\n \
    \   std::vector<T> tree_;\n    std::vector<std::pair<std::size_t, T>> history_;\n\
    \    std::vector<std::size_t> starts_;\n\n    static std::size_t lowbit(std::size_t\
    \ i) { return i & (std::size_t(0) - i); }\n\npublic:\n    explicit RollbackFenwickTree(std::size_t\
    \ n) : tree_(n, T{}) {}\n    std::size_t size() const { return tree_.size(); }\n\
    \    std::size_t snapshot() const { return starts_.size(); }\n\n    void add(std::size_t\
    \ i, const T& x) {\n        assert(i < size());\n        starts_.push_back(history_.size());\n\
    \        for (++i;;) {\n            auto& cell = tree_[i - 1];\n            history_.emplace_back(i\
    \ - 1, cell);\n            cell += x;\n            const auto step = lowbit(i);\n\
    \            if (step > size() - i) break;\n            i += step;\n        }\n\
    \    }\n\n    T prefix_sum(std::size_t r) const {\n        assert(r <= size());\n\
    \        T value{};\n        for (; r; r -= lowbit(r)) value += tree_[r - 1];\n\
    \        return value;\n    }\n\n    T sum(std::size_t l, std::size_t r) const\
    \ {\n        assert(l <= r && r <= size());\n        return prefix_sum(r) - prefix_sum(l);\n\
    \    }\n\n    void rollback(std::size_t snapshot) {\n        assert(snapshot <=\
    \ starts_.size());\n        if (snapshot == starts_.size()) return;\n        const\
    \ auto limit = starts_[snapshot];\n        while (history_.size() > limit) {\n\
    \            auto& [i, value] = history_.back();\n            tree_[i] = std::move(value);\n\
    \            history_.pop_back();\n        }\n        starts_.resize(snapshot);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RollbackFenwickTree.hpp
  requiredBy:
  - tests/daily_rollback_queues_and_rank.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RollbackFenwickTree.hpp
layout: document
title: "\u30ED\u30FC\u30EB\u30D0\u30C3\u30AF\u53EF\u80FD\u306A Fenwick \u6728"
---

ゼロ列に対して点加算と取り消しを行い、現在の列の区間和を求める。
記録した時点に戻って、別の更新を試すこともできる。

## API

- `RollbackFenwickTree<T>(n)`：長さ $N$ のゼロ列。`size()` は要素数。
- `add(i,x)`：点 $i$ に加算。`prefix_sum(r)` / `sum(l,r)`：$[0,r)$ / $[l,r)$ の和。
- `snapshot()`：現在残っている `add` の回数を返す。内部の節点変更数ではなく、木のコピーも行わない。
- `rollback(s)`：現在残っている点加算が $s$ 件になるまで取り消す。
  記録値はバージョン ID ではありません。取り消した枝の位置と同じ数値を渡しても、その枝は復元されません。

`T{}` はゼロ。型はコピー構築・代入と `+=`・減算を備え、中間値も表せるものとする。
点添字は $[0,N)$、区間は $0\le l\le r\le N$。現在より深いトークンも不正な入力で、これらはアサートによる検査のみ（例外は送出しない）。履歴には変更前の値を記録するため、取り消しに加算値の符号反転は不要です。

## 計算量

構築 $O(N)$。更新は償却 $O(\log N)$、照会は $O(\log N)$、記録は $O(1)$。
$K\ge1$ 件の取り消しは $O(K\log N)$、取り消しなしは $O(1)$。
ここで $N>1$ とします。$N=1$ なら更新・照会は定数時間、$K$ 件の取り消しは $O(K)$ です。$N=0$ で有効な照会は定数時間で、更新はできません。
未取消更新のピークを $Q$ として、$N>1$ なら領域 $O(N+Q\log N)$。$N=1$ なら $O(1+Q)$、$N=0$ なら定数。巻き戻しで履歴を減らしても確保済みの容量は保持する。
