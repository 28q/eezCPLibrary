---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_interval_majority_mo.cpp
    title: tests/daily_interval_majority_mo.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/MeldableHeap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MeldableHeap.hpp
  bundledCode: "#line 2 \"daily/data-structure/MeldableHeap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/MeldableHeap.hpp.html\n\
    #include <cassert>\n#include <cstddef>\n#include <functional>\n#include <memory>\n\
    #include <utility>\n\nnamespace eez::daily {\n\ntemplate<class T, class Compare\
    \ = std::less<T>>\nclass MeldableHeap {\n    struct Node {\n        T value;\n\
    \        Node *left = nullptr, *right = nullptr;\n        unsigned rank = 1;\n\
    \    };\n\n    [[no_unique_address]] Compare cmp_;\n    Node* root_ = nullptr;\n\
    \    std::size_t size_ = 0;\n\n    static unsigned rank(Node* n) { return n ?\
    \ n->rank : 0; }\n\n    Node* join(Node* a, Node* b) {\n        if (!a) return\
    \ b;\n        if (!b) return a;\n        if (cmp_(b->value, a->value)) std::swap(a,\
    \ b);\n        a->right = join(a->right, b);\n        if (rank(a->left) < rank(a->right))\
    \ std::swap(a->left, a->right);\n        a->rank = rank(a->right) + 1;\n     \
    \   return a;\n    }\n\npublic:\n    explicit MeldableHeap(Compare cmp = Compare{})\
    \ : cmp_(std::move(cmp)) {}\n    MeldableHeap(const MeldableHeap&) = delete;\n\
    \    MeldableHeap& operator=(const MeldableHeap&) = delete;\n    MeldableHeap(MeldableHeap&&\
    \ other)\n        : cmp_(std::move(other.cmp_)), root_(std::exchange(other.root_,\
    \ nullptr)),\n          size_(std::exchange(other.size_, 0)) {}\n    ~MeldableHeap()\
    \ { clear(); }\n\n    bool empty() const { return root_ == nullptr; }\n    std::size_t\
    \ size() const { return size_; }\n    const T& top() const { assert(root_); return\
    \ root_->value; }\n\n    void push(T value) {\n        auto node = std::unique_ptr<Node>(new\
    \ Node{std::move(value)});\n        root_ = join(root_, node.get());\n       \
    \ node.release();\n        ++size_;\n    }\n\n    void meld(MeldableHeap& other)\
    \ {\n        if (this == &other) return;\n        root_ = join(root_, other.root_);\n\
    \        other.root_ = nullptr;\n        size_ += std::exchange(other.size_, 0);\n\
    \    }\n\n    T pop() {\n        assert(root_);\n        Node* old = root_;\n\
    \        T value = std::move(old->value);\n        root_ = join(old->left, old->right);\n\
    \        delete old;\n        --size_;\n        return value;\n    }\n\n    void\
    \ clear() {\n        // Rotate away left links to destroy even a long left spine\
    \ iteratively.\n        while (root_) {\n            Node* next = root_->left;\n\
    \            if (next) {\n                root_->left = next->right;\n       \
    \         next->right = root_;\n            } else {\n                next = root_->right;\n\
    \                delete root_;\n            }\n            root_ = next;\n   \
    \     }\n        size_ = 0;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MeldableHeap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/MeldableHeap.hpp.html\n\
    #include <cassert>\n#include <cstddef>\n#include <functional>\n#include <memory>\n\
    #include <utility>\n\nnamespace eez::daily {\n\ntemplate<class T, class Compare\
    \ = std::less<T>>\nclass MeldableHeap {\n    struct Node {\n        T value;\n\
    \        Node *left = nullptr, *right = nullptr;\n        unsigned rank = 1;\n\
    \    };\n\n    [[no_unique_address]] Compare cmp_;\n    Node* root_ = nullptr;\n\
    \    std::size_t size_ = 0;\n\n    static unsigned rank(Node* n) { return n ?\
    \ n->rank : 0; }\n\n    Node* join(Node* a, Node* b) {\n        if (!a) return\
    \ b;\n        if (!b) return a;\n        if (cmp_(b->value, a->value)) std::swap(a,\
    \ b);\n        a->right = join(a->right, b);\n        if (rank(a->left) < rank(a->right))\
    \ std::swap(a->left, a->right);\n        a->rank = rank(a->right) + 1;\n     \
    \   return a;\n    }\n\npublic:\n    explicit MeldableHeap(Compare cmp = Compare{})\
    \ : cmp_(std::move(cmp)) {}\n    MeldableHeap(const MeldableHeap&) = delete;\n\
    \    MeldableHeap& operator=(const MeldableHeap&) = delete;\n    MeldableHeap(MeldableHeap&&\
    \ other)\n        : cmp_(std::move(other.cmp_)), root_(std::exchange(other.root_,\
    \ nullptr)),\n          size_(std::exchange(other.size_, 0)) {}\n    ~MeldableHeap()\
    \ { clear(); }\n\n    bool empty() const { return root_ == nullptr; }\n    std::size_t\
    \ size() const { return size_; }\n    const T& top() const { assert(root_); return\
    \ root_->value; }\n\n    void push(T value) {\n        auto node = std::unique_ptr<Node>(new\
    \ Node{std::move(value)});\n        root_ = join(root_, node.get());\n       \
    \ node.release();\n        ++size_;\n    }\n\n    void meld(MeldableHeap& other)\
    \ {\n        if (this == &other) return;\n        root_ = join(root_, other.root_);\n\
    \        other.root_ = nullptr;\n        size_ += std::exchange(other.size_, 0);\n\
    \    }\n\n    T pop() {\n        assert(root_);\n        Node* old = root_;\n\
    \        T value = std::move(old->value);\n        root_ = join(old->left, old->right);\n\
    \        delete old;\n        --size_;\n        return value;\n    }\n\n    void\
    \ clear() {\n        // Rotate away left links to destroy even a long left spine\
    \ iteratively.\n        while (root_) {\n            Node* next = root_->left;\n\
    \            if (next) {\n                root_->left = next->right;\n       \
    \         next->right = root_;\n            } else {\n                next = root_->right;\n\
    \                delete root_;\n            }\n            root_ = next;\n   \
    \     }\n        size_ = 0;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/MeldableHeap.hpp
  requiredBy:
  - tests/daily_interval_majority_mo.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/MeldableHeap.hpp
layout: document
title: "\u4F75\u5408\u3067\u304D\u308B\u512A\u5148\u5EA6\u4ED8\u304D\u30AD\u30E5\u30FC\
  \uFF08\u5DE6\u504F\u6728\uFF09"
---

複数の優先度付きキューへの追加・取り出しと、キュー同士の併合が与えられる。
どの時点でも、各キューで優先度が最も高い要素を求める。

## API

- `MeldableHeap<T,Compare>()`：既定では最小値優先。比較オブジェクトも指定できます。
- `push(value)`：追加。`top()` は先頭を `const T&` で参照し、`pop()` は先頭を削除して値を返します。
  空のときの `top()`・`pop()` は `assert` の対象で、例外による検査ではありません。
- `a.meld(b)`：`b` の要素をすべて `a` に移し、`b` を空にする。同じ型の比較関数でも、設定値が異なる場合があります。両キューが同じ狭義弱順序で比較することが必要です。
  自分自身との併合は何もしません。
- `empty()`、`size()`、`clear()`：空判定、件数、全削除。キューはコピー不可、ムーブ構築可。

併合で値をコピーしません。同じ優先度の要素の順序は未規定です。

## 計算量

対象の要素数（併合なら 2 キューの合計）を $N$ として、併合・追加・取り出しは $O(\log N)$（$N\le1$ は定数時間）。
先頭参照は $O(1)$、領域は $O(N)$。併合の再帰の深さは $O(\log N)$。全削除は $O(N)$ で、再帰を使いません。
