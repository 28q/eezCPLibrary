---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_persistent_statistics.cpp
    title: tests/daily_sparse_persistent_statistics.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/SparseSegmentTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SparseSegmentTree.hpp
  bundledCode: "#line 2 \"daily/data-structure/SparseSegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SparseSegmentTree.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Op>\nclass SparseSegmentTree {\n    using S = std::size_t;\n\
    \    using X = std::int64_t;\n    struct Node { T value; S left = 0, right = 0;\
    \ };\n    static constexpr X lo = std::numeric_limits<X>::min(), hi = std::numeric_limits<X>::max();\n\
    \    [[no_unique_address]] Op op_;\n    std::vector<Node> nodes_;\n    std::vector<S>\
    \ free_;\n    S root_ = 0, live_ = 0;\n\n    S make(T value) {\n        ++live_;\n\
    \        if (free_.empty()) {\n            nodes_.push_back({std::move(value)});\n\
    \            return nodes_.size() - 1;\n        }\n        S p = free_.back();\n\
    \        free_.pop_back();\n        nodes_[p] = Node{std::move(value)};\n    \
    \    return p;\n    }\n    void drop(S p) {\n        free_.push_back(p);\n   \
    \     nodes_[p] = Node{nodes_[0].value};\n        --live_;\n    }\n    S update(S\
    \ p, X l, X r, X x, const T* value) {\n        if (!p && !value) return 0;\n \
    \       if (l == r) {\n            if (value) {\n                if (!p) return\
    \ make(*value);\n                nodes_[p].value = *value;\n                return\
    \ p;\n            }\n            drop(p);\n            return 0;\n        }\n\
    \        S a = nodes_[p].left, b = nodes_[p].right;\n        const X m = std::midpoint(l,\
    \ r);\n        if (x <= m) a = update(a, l, m, x, value);\n        else b = update(b,\
    \ m + 1, r, x, value);\n        if (!a && !b) { if (p) drop(p); return 0; }\n\
    \        T total = op_(nodes_[a].value, nodes_[b].value);\n        if (!p) p =\
    \ make(std::move(total));\n        else nodes_[p].value = std::move(total);\n\
    \        nodes_[p].left = a; nodes_[p].right = b;\n        return p;\n    }\n\
    \    T query(S p, X l, X r, X a, X b) const {\n        if (!p || r < a || b <\
    \ l) return nodes_[0].value;\n        if (a <= l && r <= b) return nodes_[p].value;\n\
    \        const X m = std::midpoint(l, r);\n        return op_(query(nodes_[p].left,\
    \ l, m, a, b), query(nodes_[p].right, m + 1, r, a, b));\n    }\n\npublic:\n  \
    \  explicit SparseSegmentTree(T identity, Op op) : op_(std::move(op)), nodes_{{std::move(identity)}}\
    \ {}\n    void set(X x, const T& value) { root_ = update(root_, lo, hi, x, &value);\
    \ }\n    void erase(X x) { root_ = update(root_, lo, hi, x, nullptr); }\n    T\
    \ get(X x) const { return fold_closed(x, x); }\n    T fold_closed(X a, X b) const\
    \ {\n        if (a > b) throw std::out_of_range(\"SparseSegmentTree closed range\"\
    );\n        return query(root_, lo, hi, a, b);\n    }\n    T fold(X a, X b) const\
    \ {\n        if (a > b) throw std::out_of_range(\"SparseSegmentTree range\");\n\
    \        if (a == b) return nodes_[0].value;\n        return fold_closed(a, b\
    \ - 1);\n    }\n    T all_fold() const { return nodes_[root_].value; }\n    S\
    \ live_nodes() const { return live_; }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SparseSegmentTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/SparseSegmentTree.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Op>\nclass SparseSegmentTree {\n    using S = std::size_t;\n\
    \    using X = std::int64_t;\n    struct Node { T value; S left = 0, right = 0;\
    \ };\n    static constexpr X lo = std::numeric_limits<X>::min(), hi = std::numeric_limits<X>::max();\n\
    \    [[no_unique_address]] Op op_;\n    std::vector<Node> nodes_;\n    std::vector<S>\
    \ free_;\n    S root_ = 0, live_ = 0;\n\n    S make(T value) {\n        ++live_;\n\
    \        if (free_.empty()) {\n            nodes_.push_back({std::move(value)});\n\
    \            return nodes_.size() - 1;\n        }\n        S p = free_.back();\n\
    \        free_.pop_back();\n        nodes_[p] = Node{std::move(value)};\n    \
    \    return p;\n    }\n    void drop(S p) {\n        free_.push_back(p);\n   \
    \     nodes_[p] = Node{nodes_[0].value};\n        --live_;\n    }\n    S update(S\
    \ p, X l, X r, X x, const T* value) {\n        if (!p && !value) return 0;\n \
    \       if (l == r) {\n            if (value) {\n                if (!p) return\
    \ make(*value);\n                nodes_[p].value = *value;\n                return\
    \ p;\n            }\n            drop(p);\n            return 0;\n        }\n\
    \        S a = nodes_[p].left, b = nodes_[p].right;\n        const X m = std::midpoint(l,\
    \ r);\n        if (x <= m) a = update(a, l, m, x, value);\n        else b = update(b,\
    \ m + 1, r, x, value);\n        if (!a && !b) { if (p) drop(p); return 0; }\n\
    \        T total = op_(nodes_[a].value, nodes_[b].value);\n        if (!p) p =\
    \ make(std::move(total));\n        else nodes_[p].value = std::move(total);\n\
    \        nodes_[p].left = a; nodes_[p].right = b;\n        return p;\n    }\n\
    \    T query(S p, X l, X r, X a, X b) const {\n        if (!p || r < a || b <\
    \ l) return nodes_[0].value;\n        if (a <= l && r <= b) return nodes_[p].value;\n\
    \        const X m = std::midpoint(l, r);\n        return op_(query(nodes_[p].left,\
    \ l, m, a, b), query(nodes_[p].right, m + 1, r, a, b));\n    }\n\npublic:\n  \
    \  explicit SparseSegmentTree(T identity, Op op) : op_(std::move(op)), nodes_{{std::move(identity)}}\
    \ {}\n    void set(X x, const T& value) { root_ = update(root_, lo, hi, x, &value);\
    \ }\n    void erase(X x) { root_ = update(root_, lo, hi, x, nullptr); }\n    T\
    \ get(X x) const { return fold_closed(x, x); }\n    T fold_closed(X a, X b) const\
    \ {\n        if (a > b) throw std::out_of_range(\"SparseSegmentTree closed range\"\
    );\n        return query(root_, lo, hi, a, b);\n    }\n    T fold(X a, X b) const\
    \ {\n        if (a > b) throw std::out_of_range(\"SparseSegmentTree range\");\n\
    \        if (a == b) return nodes_[0].value;\n        return fold_closed(a, b\
    \ - 1);\n    }\n    T all_fold() const { return nodes_[root_].value; }\n    S\
    \ live_nodes() const { return live_; }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/SparseSegmentTree.hpp
  requiredBy:
  - tests/daily_sparse_persistent_statistics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/SparseSegmentTree.hpp
layout: document
title: "\u7B26\u53F7\u4ED8\u304D64\u30D3\u30C3\u30C8\u5168\u57DF\u306E\u758E\u306A\
  \u533A\u9593\u96C6\u7D04"
---

整数座標へのオンライン点代入・削除が与えられる。指定区間にある値を座標の昇順に畳み込んだ結果を求める。

## API

- `SparseSegmentTree<T,Op>(identity,op)`：空の構造を作る。$op$ は結合的で指定値は両側単位元。
- `set(x,v)` / `erase(x)`：未登録座標にも点代入できます。削除後の値は単位元です。`set(x,identity)` は `erase(x)` と異なり、座標を保持します。
- `get(x)`、`fold(l,r)`、`fold_closed(l,r)`：点、半開区間、閉区間をそれぞれ集約。
- `all_fold()`：全体の集約。`live_nodes()`：再利用待ちを除いたノード数。

演算順は座標の昇順。演算が可換でなくてもよい。
$$\mathrm{INT64\_MAX}$$ の座標も扱えます。最大座標まで含める場合は閉区間 API を使います。
  半開区間の空区間は単位元。閉区間の同じ端点は一点です。逆順はどちらも `std::out_of_range`。照会では演算を `const` から呼べる必要があります。

## 計算量

座標ビット数 $W=64$ として、新規座標の代入と削除は償却 $O(W)$。新規ノードの配列や、解放ノードの再利用リストの再確保により、単発ではこれを超える場合があります。
既存座標の値の代入と区間照会は最悪 $O(W)$、全体集約と生存ノード数の取得は $O(1)$。
過去同時に代入されていた座標数の最大値を $P$ として領域 $O(PW)$。$P=0$ のときは定数領域。
