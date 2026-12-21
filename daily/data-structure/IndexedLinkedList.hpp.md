---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_indexed_linked_list.cpp
    title: tests/daily_indexed_linked_list.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedLinkedList.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IndexedLinkedList.hpp
  bundledCode: "#line 2 \"daily/data-structure/IndexedLinkedList.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedLinkedList.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// One doubly linked order over reusable integer handles. Links use a\n\
    // circular sentinel, and reversing the logical direction is constant time.\n\
    class IndexedLinkedList {\npublic:\n    using Id=std::uint32_t;\nprivate:\n  \
    \  struct Link { Id prev,next; };\n    Id head_;\n    std::vector<Link> links_;\n\
    \    std::size_t size_=0;\n    bool reversed_=false;\n\n    static Id check_capacity(std::size_t\
    \ n) {\n        if (n>=std::numeric_limits<Id>::max()) throw std::length_error(\"\
    indexed list capacity\");\n        return static_cast<Id>(n);\n    }\n    void\
    \ check(Id i) const {\n        if (i>=head_) throw std::out_of_range(\"indexed\
    \ list handle\");\n    }\n    bool linked(Id i) const { return links_[i].next!=i;\
    \ }\n    Id forward(Id i) const { return reversed_?links_[i].prev:links_[i].next;\
    \ }\n    Id backward(Id i) const { return reversed_?links_[i].next:links_[i].prev;\
    \ }\n    void connect(Id a,Id b) {\n        if (reversed_) { links_[a].prev=b;\
    \ links_[b].next=a; }\n        else { links_[a].next=b; links_[b].prev=a; }\n\
    \    }\n    void unlink(Id i) {\n        connect(backward(i),forward(i));\n  \
    \      links_[i]={i,i};\n    }\n    void link_after(Id pos,Id i) {\n        const\
    \ auto next=forward(pos);\n        connect(pos,i);\n        connect(i,next);\n\
    \    }\n    bool add_after(Id pos,Id i) {\n        if (linked(i)) return false;\n\
    \        link_after(pos,i);\n        ++size_;\n        return true;\n    }\n \
    \   std::optional<Id> item(Id i) const { return i==head_?std::nullopt:std::optional<Id>(i);\
    \ }\npublic:\n    explicit IndexedLinkedList(std::size_t capacity,std::span<const\
    \ Id> initial={})\n        :head_(check_capacity(capacity)),links_(capacity+1)\
    \ {\n        for(Id i=0;i<=head_;++i) links_[i]={i,i};\n        for(Id i:initial)\n\
    \            if(!push_back(i)) throw std::invalid_argument(\"repeated indexed\
    \ list handle\");\n    }\n    std::size_t capacity() const { return head_; }\n\
    \    std::size_t size() const { return size_; }\n    bool empty() const { return\
    \ size_==0; }\n    bool contains(Id i) const { check(i); return linked(i); }\n\
    \    std::optional<Id> first() const { return item(forward(head_)); }\n    std::optional<Id>\
    \ last() const { return item(backward(head_)); }\n    std::optional<Id> next(Id\
    \ i) const { check(i); return linked(i)?item(forward(i)):std::nullopt; }\n   \
    \ std::optional<Id> previous(Id i) const { check(i); return linked(i)?item(backward(i)):std::nullopt;\
    \ }\n    bool push_front(Id i) { check(i); return add_after(head_,i); }\n    bool\
    \ push_back(Id i) { check(i); return add_after(backward(head_),i); }\n    bool\
    \ insert_after(Id pos,Id i) {\n        check(pos); check(i);\n        return linked(pos)\
    \ && add_after(pos,i);\n    }\n    bool insert_before(Id pos,Id i) {\n       \
    \ check(pos); check(i);\n        return linked(pos) && add_after(backward(pos),i);\n\
    \    }\n    bool erase(Id i) {\n        check(i);\n        if (!linked(i)) return\
    \ false;\n        unlink(i);\n        --size_;\n        return true;\n    }\n\
    \    bool move_after(Id pos,Id i) {\n        check(pos); check(i);\n        if\
    \ (pos==i || !linked(pos) || !linked(i) || forward(pos)==i) return false;\n  \
    \      unlink(i);\n        link_after(pos,i);\n        return true;\n    }\n \
    \   bool move_before(Id pos,Id i) {\n        check(pos); check(i);\n        if\
    \ (pos==i || !linked(pos) || !linked(i) || backward(pos)==i) return false;\n \
    \       unlink(i);\n        link_after(backward(pos),i);\n        return true;\n\
    \    }\n    void reverse() { reversed_=!reversed_; }\n    bool rotate_to(Id i)\
    \ {\n        check(i);\n        if (!linked(i) || forward(head_)==i) return false;\n\
    \        unlink(head_);\n        link_after(backward(i),head_);\n        return\
    \ true;\n    }\n    std::vector<Id> materialize() const {\n        std::vector<Id>\
    \ a;\n        a.reserve(size_);\n        for(auto i=forward(head_);i!=head_;i=forward(i))\
    \ a.push_back(i);\n        return a;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IndexedLinkedList.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedLinkedList.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// One doubly linked order over reusable integer handles. Links use a\n\
    // circular sentinel, and reversing the logical direction is constant time.\n\
    class IndexedLinkedList {\npublic:\n    using Id=std::uint32_t;\nprivate:\n  \
    \  struct Link { Id prev,next; };\n    Id head_;\n    std::vector<Link> links_;\n\
    \    std::size_t size_=0;\n    bool reversed_=false;\n\n    static Id check_capacity(std::size_t\
    \ n) {\n        if (n>=std::numeric_limits<Id>::max()) throw std::length_error(\"\
    indexed list capacity\");\n        return static_cast<Id>(n);\n    }\n    void\
    \ check(Id i) const {\n        if (i>=head_) throw std::out_of_range(\"indexed\
    \ list handle\");\n    }\n    bool linked(Id i) const { return links_[i].next!=i;\
    \ }\n    Id forward(Id i) const { return reversed_?links_[i].prev:links_[i].next;\
    \ }\n    Id backward(Id i) const { return reversed_?links_[i].next:links_[i].prev;\
    \ }\n    void connect(Id a,Id b) {\n        if (reversed_) { links_[a].prev=b;\
    \ links_[b].next=a; }\n        else { links_[a].next=b; links_[b].prev=a; }\n\
    \    }\n    void unlink(Id i) {\n        connect(backward(i),forward(i));\n  \
    \      links_[i]={i,i};\n    }\n    void link_after(Id pos,Id i) {\n        const\
    \ auto next=forward(pos);\n        connect(pos,i);\n        connect(i,next);\n\
    \    }\n    bool add_after(Id pos,Id i) {\n        if (linked(i)) return false;\n\
    \        link_after(pos,i);\n        ++size_;\n        return true;\n    }\n \
    \   std::optional<Id> item(Id i) const { return i==head_?std::nullopt:std::optional<Id>(i);\
    \ }\npublic:\n    explicit IndexedLinkedList(std::size_t capacity,std::span<const\
    \ Id> initial={})\n        :head_(check_capacity(capacity)),links_(capacity+1)\
    \ {\n        for(Id i=0;i<=head_;++i) links_[i]={i,i};\n        for(Id i:initial)\n\
    \            if(!push_back(i)) throw std::invalid_argument(\"repeated indexed\
    \ list handle\");\n    }\n    std::size_t capacity() const { return head_; }\n\
    \    std::size_t size() const { return size_; }\n    bool empty() const { return\
    \ size_==0; }\n    bool contains(Id i) const { check(i); return linked(i); }\n\
    \    std::optional<Id> first() const { return item(forward(head_)); }\n    std::optional<Id>\
    \ last() const { return item(backward(head_)); }\n    std::optional<Id> next(Id\
    \ i) const { check(i); return linked(i)?item(forward(i)):std::nullopt; }\n   \
    \ std::optional<Id> previous(Id i) const { check(i); return linked(i)?item(backward(i)):std::nullopt;\
    \ }\n    bool push_front(Id i) { check(i); return add_after(head_,i); }\n    bool\
    \ push_back(Id i) { check(i); return add_after(backward(head_),i); }\n    bool\
    \ insert_after(Id pos,Id i) {\n        check(pos); check(i);\n        return linked(pos)\
    \ && add_after(pos,i);\n    }\n    bool insert_before(Id pos,Id i) {\n       \
    \ check(pos); check(i);\n        return linked(pos) && add_after(backward(pos),i);\n\
    \    }\n    bool erase(Id i) {\n        check(i);\n        if (!linked(i)) return\
    \ false;\n        unlink(i);\n        --size_;\n        return true;\n    }\n\
    \    bool move_after(Id pos,Id i) {\n        check(pos); check(i);\n        if\
    \ (pos==i || !linked(pos) || !linked(i) || forward(pos)==i) return false;\n  \
    \      unlink(i);\n        link_after(pos,i);\n        return true;\n    }\n \
    \   bool move_before(Id pos,Id i) {\n        check(pos); check(i);\n        if\
    \ (pos==i || !linked(pos) || !linked(i) || backward(pos)==i) return false;\n \
    \       unlink(i);\n        link_after(backward(pos),i);\n        return true;\n\
    \    }\n    void reverse() { reversed_=!reversed_; }\n    bool rotate_to(Id i)\
    \ {\n        check(i);\n        if (!linked(i) || forward(head_)==i) return false;\n\
    \        unlink(head_);\n        link_after(backward(i),head_);\n        return\
    \ true;\n    }\n    std::vector<Id> materialize() const {\n        std::vector<Id>\
    \ a;\n        a.reserve(size_);\n        for(auto i=forward(head_);i!=head_;i=forward(i))\
    \ a.push_back(i);\n        return a;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/IndexedLinkedList.hpp
  requiredBy:
  - tests/daily_indexed_linked_list.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/IndexedLinkedList.hpp
layout: document
title: "\u6574\u6570\u30CF\u30F3\u30C9\u30EB\u3067\u7DE8\u96C6\u3059\u308B\u53CC\u65B9\
  \u5411\u30EA\u30B9\u30C8"
---

相異なる整数ハンドルを並べた列と、要素の前後への挿入・削除・移動が与えられる。
各操作後に、指定したハンドルの隣接要素や列の順序を求める。

## API

- `IndexedLinkedList(capacity,initial)`：$0$ 以上 `capacity` 未満のハンドルを用意する。`initial` の既定値は空。
- `push_front(i)`、`push_back(i)`、`insert_before(pos,i)`、`insert_after(pos,i)`：未挿入のハンドルを指定箇所へ入れる。
- `erase(i)`：指定ハンドルを取り除く。取り除いたハンドルは再挿入できる。
- `move_before(pos,i)`、`move_after(pos,i)`：リスト内の一要素を指定要素の前後へ移す。
- `reverse()`：全体の見かけの順を反転する。`rotate_to(i)`：循環順は変えずに指定ハンドルを先頭にする。
- `first()`、`last()`、`next(i)`、`previous(i)`：端と隣接ハンドル。端から反対側には循環しない。有効だが未挿入のハンドルや端で隣接がなければ `nullopt`。
- `size()`、`empty()`、`contains(i)`、`capacity()`、`materialize()`：長さ、空判定、存在判定、容量、現在の順序の復元。

操作の引数は位置の順位ではなく、移動や再挿入で変わらないハンドル。
挿入・削除・move・rotate_to は順序や所属が変われば真。挿入済みハンドルの再挿入や、挿入位置を指定するハンドル自体が列にない場合などは変更なしで `false`。
自己への移動、すでに目的位置にある移動、先頭への rotate_to も変更なしで false。
範囲外の番号は不在ではなく std::out_of_range。初期列に同じハンドルを複数置くと std::invalid_argument。
[ABC344 E](https://atcoder.jp/contests/abc344/tasks/abc344_e) のように要素の実値が疎な場合、別に値から整数ハンドルへの対応を持つ。

## 計算量

容量 $N$ に対して構築・領域 $O(N)$。各編集や隣接照会は $O(1)$ で、編集時の動的割り当てはない。
全体の列挙は、現在長を $M$ として $O(M)$。
各ハンドルは 32 ビットの前後リンクを二つ持つ。容量は `2^32-1` 未満。範囲外のハンドルは例外を投げる。順位による照会は行わない。
