---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_allocation_and_retro.cpp
    title: tests/daily_allocation_and_retro.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentMeldableHeap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentMeldableHeap.hpp
  bundledCode: "#line 2 \"daily/data-structure/PersistentMeldableHeap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentMeldableHeap.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <memory>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T,class Compare=std::less<T>>\nclass PersistentMeldableHeap\
    \ {\n    using ID=std::size_t;\n    struct Node { T value; ID left=0,right=0;\
    \ unsigned rank=1; };\n    struct Arena {\n        Compare cmp;\n        std::vector<Node>\
    \ nodes;\n        explicit Arena(Compare c):cmp(std::move(c)) {}\n        unsigned\
    \ rank(ID id) const { return id?get(id).rank:0; }\n        const Node& get(ID\
    \ id) const { return nodes[id-1]; }\n        ID add(Node n) { nodes.push_back(std::move(n));\
    \ return nodes.size(); }\n        ID join(ID a,ID b) {\n            if (!a ||\
    \ !b) return a?a:b;\n            if (cmp(get(b).value,get(a).value)) std::swap(a,b);\n\
    \            auto copy=get(a);\n            copy.right=join(copy.right,b);\n \
    \           if (rank(copy.left)<rank(copy.right)) std::swap(copy.left,copy.right);\n\
    \            copy.rank=rank(copy.right)+1;\n            return add(std::move(copy));\n\
    \        }\n    };\n    std::shared_ptr<Arena> arena_;\n    ID root_=0;\n    std::size_t\
    \ size_=0;\n    PersistentMeldableHeap(std::shared_ptr<Arena> a,ID root,std::size_t\
    \ n)\n        :arena_(std::move(a)),root_(root),size_(n) {}\npublic:\n    explicit\
    \ PersistentMeldableHeap(Compare cmp=Compare{}):arena_(std::make_shared<Arena>(std::move(cmp)))\
    \ {}\n    bool empty() const { return !size_; }\n    std::size_t size() const\
    \ { return size_; }\n    std::size_t allocated_nodes() const { return arena_->nodes.size();\
    \ }\n    PersistentMeldableHeap empty_version() const { return PersistentMeldableHeap(arena_,0,0);\
    \ }\n    T top() const {\n        if (empty()) throw std::out_of_range(\"empty\
    \ heap\");\n        return arena_->get(root_).value;\n    }\n    PersistentMeldableHeap\
    \ push(const T& value) const {\n        if (size_==std::numeric_limits<std::size_t>::max())\
    \ throw std::overflow_error(\"heap size\");\n        auto p=arena_->add(Node{value});\n\
    \        return PersistentMeldableHeap(arena_,arena_->join(root_,p),size_+1);\n\
    \    }\n    PersistentMeldableHeap pop() const {\n        if (empty()) throw std::out_of_range(\"\
    empty heap\");\n        const auto left=arena_->get(root_).left,right=arena_->get(root_).right;\n\
    \        return PersistentMeldableHeap(arena_,arena_->join(left,right),size_-1);\n\
    \    }\n    // Multiset sum, even when two branches share physical nodes.\n  \
    \  PersistentMeldableHeap meld(const PersistentMeldableHeap& other) const {\n\
    \        if (arena_!=other.arena_) throw std::invalid_argument(\"different heap\
    \ arenas\");\n        if (other.size_>std::numeric_limits<std::size_t>::max()-size_)\
    \ throw std::overflow_error(\"heap size\");\n        return PersistentMeldableHeap(arena_,arena_->join(root_,other.root_),size_+other.size_);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentMeldableHeap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentMeldableHeap.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <memory>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T,class Compare=std::less<T>>\nclass PersistentMeldableHeap\
    \ {\n    using ID=std::size_t;\n    struct Node { T value; ID left=0,right=0;\
    \ unsigned rank=1; };\n    struct Arena {\n        Compare cmp;\n        std::vector<Node>\
    \ nodes;\n        explicit Arena(Compare c):cmp(std::move(c)) {}\n        unsigned\
    \ rank(ID id) const { return id?get(id).rank:0; }\n        const Node& get(ID\
    \ id) const { return nodes[id-1]; }\n        ID add(Node n) { nodes.push_back(std::move(n));\
    \ return nodes.size(); }\n        ID join(ID a,ID b) {\n            if (!a ||\
    \ !b) return a?a:b;\n            if (cmp(get(b).value,get(a).value)) std::swap(a,b);\n\
    \            auto copy=get(a);\n            copy.right=join(copy.right,b);\n \
    \           if (rank(copy.left)<rank(copy.right)) std::swap(copy.left,copy.right);\n\
    \            copy.rank=rank(copy.right)+1;\n            return add(std::move(copy));\n\
    \        }\n    };\n    std::shared_ptr<Arena> arena_;\n    ID root_=0;\n    std::size_t\
    \ size_=0;\n    PersistentMeldableHeap(std::shared_ptr<Arena> a,ID root,std::size_t\
    \ n)\n        :arena_(std::move(a)),root_(root),size_(n) {}\npublic:\n    explicit\
    \ PersistentMeldableHeap(Compare cmp=Compare{}):arena_(std::make_shared<Arena>(std::move(cmp)))\
    \ {}\n    bool empty() const { return !size_; }\n    std::size_t size() const\
    \ { return size_; }\n    std::size_t allocated_nodes() const { return arena_->nodes.size();\
    \ }\n    PersistentMeldableHeap empty_version() const { return PersistentMeldableHeap(arena_,0,0);\
    \ }\n    T top() const {\n        if (empty()) throw std::out_of_range(\"empty\
    \ heap\");\n        return arena_->get(root_).value;\n    }\n    PersistentMeldableHeap\
    \ push(const T& value) const {\n        if (size_==std::numeric_limits<std::size_t>::max())\
    \ throw std::overflow_error(\"heap size\");\n        auto p=arena_->add(Node{value});\n\
    \        return PersistentMeldableHeap(arena_,arena_->join(root_,p),size_+1);\n\
    \    }\n    PersistentMeldableHeap pop() const {\n        if (empty()) throw std::out_of_range(\"\
    empty heap\");\n        const auto left=arena_->get(root_).left,right=arena_->get(root_).right;\n\
    \        return PersistentMeldableHeap(arena_,arena_->join(left,right),size_-1);\n\
    \    }\n    // Multiset sum, even when two branches share physical nodes.\n  \
    \  PersistentMeldableHeap meld(const PersistentMeldableHeap& other) const {\n\
    \        if (arena_!=other.arena_) throw std::invalid_argument(\"different heap\
    \ arenas\");\n        if (other.size_>std::numeric_limits<std::size_t>::max()-size_)\
    \ throw std::overflow_error(\"heap size\");\n        return PersistentMeldableHeap(arena_,arena_->join(root_,other.root_),size_+other.size_);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/PersistentMeldableHeap.hpp
  requiredBy:
  - tests/daily_allocation_and_retro.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/PersistentMeldableHeap.hpp
layout: document
title: "\u5206\u5C90\u3068\u4F75\u5408\u304C\u3067\u304D\u308B\u6C38\u7D9A\u512A\u5148\
  \u5EA6\u4ED8\u304D\u30AD\u30E5\u30FC"
---

比較可能な値の優先度付きキューと、過去の版に対する追加・先頭削除・併合が与えられる。
それぞれの操作後の版と、任意の版の先頭を求める。

## API

- `PersistentMeldableHeap<T,Compare>(cmp)`：新しい共有アリーナと空の版。既定は最小値優先。
- `empty_version()`：同じアリーナの空の版。独立したキューを後で併合するなら、この空の版から別々に始める。
- `push(x)`、`pop()`：変更後の版を返す。元の版は変えません。`pop()` の戻り値は先頭を除いた版で、取り出す値は事前に `top()` から取得します。
- `meld(other)`：同じアリーナの二つの版の多重集合和を表す版を返す。共通祖先由来の要素も両方の出現を残します。自分自身との併合で全要素の多重度が 2 倍になります。
- `top()`、`size()`、`empty()`：値をコピーして取得、要素数、空判定。
- `allocated_nodes()`：同じアリーナに累積されたノード数。

過去の候補集合を保持したまま二つの DP 状態を併合するなどに使える。
空の `top`・`pop` は `std::out_of_range`、異なるアリーナの併合は `std::invalid_argument`、
要素数が `size_t` を超える場合は `std::overflow_error`。比較は狭義弱順序で、同値キー同士の先頭順は指定しない。値はコピー可能とする。
同じアリーナへの並行した変更には対応しない。

## 計算量

演算対象の要素数の合計を $M$ とすると、併合・追加・先頭削除は償却 $O(\log M)$（アリーナの拡張を含む）。$M\le1$ では償却定数時間。新規ノード数も同じ上界。空の版との同一アリーナ内の併合ではノード追加なしで $O(1)$。
版のコピー構築と照会は $O(1)$（比較・値コピー・移動を定数時間とする）。
同じアリーナの最後のハンドルを破棄、または別アリーナの版で上書きすると全構築ノードを解放する。この場合は解放するノード数に比例した破棄費用がかかる。
