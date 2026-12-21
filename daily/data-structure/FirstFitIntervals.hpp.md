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
    - https://28q.github.io/eezCPLibrary/daily/data-structure/FirstFitIntervals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/FirstFitIntervals.hpp
  bundledCode: "#line 2 \"daily/data-structure/FirstFitIntervals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FirstFitIntervals.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <memory>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\n// Initially\
    \ free universe [0,n). Free components are maximal half-open ranges.\nclass FirstFitIntervals\
    \ {\npublic:\n    using Index=std::uint64_t;\nprivate:\n    struct Node;\n   \
    \ using Ptr=std::unique_ptr<Node>;\n    struct Node {\n        Index l,r,priority,longest;\n\
    \        Ptr left,right;\n        Node(Index a,Index b,Index p):l(a),r(b),priority(p),longest(b-a)\
    \ {}\n    };\n    Index n_,seed_;\n    Ptr root_;\n    static Index best(const\
    \ Ptr& p) { return p?p->longest:0; }\n    static void pull(Node& p) { p.longest=std::max({p.r-p.l,best(p.left),best(p.right)});\
    \ }\n    Index random() {\n        auto x=(seed_+=0x9e3779b97f4a7c15ULL);\n  \
    \      x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n        x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    static std::pair<Ptr,Ptr> split(Ptr p,Index\
    \ key) {\n        if (!p) return {};\n        if (p->l<key) {\n            auto\
    \ [a,b]=split(std::move(p->right),key);\n            p->right=std::move(a); pull(*p);\n\
    \            return {std::move(p),std::move(b)};\n        }\n        auto [a,b]=split(std::move(p->left),key);\n\
    \        p->left=std::move(b); pull(*p);\n        return {std::move(a),std::move(p)};\n\
    \    }\n    static Ptr join(Ptr a,Ptr b) {\n        if (!a || !b) return a?std::move(a):std::move(b);\n\
    \        if (a->priority>b->priority) {\n            a->right=join(std::move(a->right),std::move(b));\n\
    \            pull(*a);\n            return a;\n        }\n        b->left=join(std::move(a),std::move(b->left));\n\
    \        pull(*b);\n        return b;\n    }\n    static void erase(Ptr& p,Index\
    \ l) {\n        if (p->l==l) { p=join(std::move(p->left),std::move(p->right));\
    \ return; }\n        erase(l<p->l?p->left:p->right,l);\n        pull(*p);\n  \
    \  }\n    void insert(Index l,Index r) {\n        if (l>=r) return;\n        auto\
    \ next=std::make_unique<Node>(l,r,random());\n        auto [a,b]=split(std::move(root_),l);\n\
    \        root_=join(join(std::move(a),std::move(next)),std::move(b));\n    }\n\
    \    const Node* before(Index l) const {\n        const Node* p=root_.get();\n\
    \        const Node* ans=nullptr;\n        while (p) {\n            if (p->l<l)\
    \ { ans=p; p=p->right.get(); }\n            else p=p->left.get();\n        }\n\
    \        return ans;\n    }\n    const Node* at_or_after(Index l) const {\n  \
    \      const Node* p=root_.get();\n        const Node* ans=nullptr;\n        while\
    \ (p) {\n            if (p->l>=l) { ans=p; p=p->left.get(); }\n            else\
    \ p=p->right.get();\n        }\n        return ans;\n    }\n    static const Node*\
    \ fit(const Ptr& p,Index l,Index len) {\n        if (best(p)<len) return nullptr;\n\
    \        if (p->l<l) return fit(p->right,l,len);\n        if (const auto* x=fit(p->left,l,len))\
    \ return x;\n        if (p->r-p->l>=len) return p.get();\n        return fit(p->right,l,len);\n\
    \    }\n    void check(Index l,Index r) const {\n        if (l>r || r>n_) throw\
    \ std::out_of_range(\"FirstFitIntervals range\");\n    }\npublic:\n    explicit\
    \ FirstFitIntervals(Index n,Index seed=0x7618a702635e8af2ULL):n_(n),seed_(seed)\
    \ { insert(0,n); }\n    Index longest_free() const { return best(root_); }\n \
    \   std::optional<Index> first_fit(Index l,Index len) const {\n        check(l,l);\n\
    \        if (!len) throw std::invalid_argument(\"first fit requires positive length\"\
    );\n        const auto* prev=before(l);\n        if (prev && l<prev->r && prev->r-l>=len)\
    \ return l;\n        if (const auto* p=fit(root_,l,len)) return p->l;\n      \
    \  return std::nullopt;\n    }\n    bool reserve(Index l,Index r) {\n        check(l,r);\n\
    \        if (l==r) return true;\n        const auto* p=at_or_after(l);\n     \
    \   if (!p || p->l!=l) p=before(l);\n        if (!p || r>p->r) return false;\n\
    \        auto a=p->l,b=p->r;\n        erase(root_,a);\n        insert(a,l); insert(r,b);\n\
    \        return true;\n    }\n    bool release(Index l,Index r) {\n        check(l,r);\n\
    \        if (l==r) return true;\n        const auto* prev=before(l);\n       \
    \ const auto* next=at_or_after(l);\n        if ((prev && prev->r>l) || (next &&\
    \ next->l<r)) return false;\n        const bool join_left=prev && prev->r==l,join_right=next\
    \ && next->l==r;\n        if (join_left) { l=prev->l; erase(root_,l); }\n    \
    \    if (join_right) { auto a=next->l; r=next->r; erase(root_,a); }\n        insert(l,r);\n\
    \        return true;\n    }\n    std::optional<Index> allocate(Index l,Index\
    \ len) {\n        auto a=first_fit(l,len);\n        if (a) reserve(*a,*a+len);\n\
    \        return a;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/FirstFitIntervals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/FirstFitIntervals.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <memory>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\n// Initially\
    \ free universe [0,n). Free components are maximal half-open ranges.\nclass FirstFitIntervals\
    \ {\npublic:\n    using Index=std::uint64_t;\nprivate:\n    struct Node;\n   \
    \ using Ptr=std::unique_ptr<Node>;\n    struct Node {\n        Index l,r,priority,longest;\n\
    \        Ptr left,right;\n        Node(Index a,Index b,Index p):l(a),r(b),priority(p),longest(b-a)\
    \ {}\n    };\n    Index n_,seed_;\n    Ptr root_;\n    static Index best(const\
    \ Ptr& p) { return p?p->longest:0; }\n    static void pull(Node& p) { p.longest=std::max({p.r-p.l,best(p.left),best(p.right)});\
    \ }\n    Index random() {\n        auto x=(seed_+=0x9e3779b97f4a7c15ULL);\n  \
    \      x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n        x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    static std::pair<Ptr,Ptr> split(Ptr p,Index\
    \ key) {\n        if (!p) return {};\n        if (p->l<key) {\n            auto\
    \ [a,b]=split(std::move(p->right),key);\n            p->right=std::move(a); pull(*p);\n\
    \            return {std::move(p),std::move(b)};\n        }\n        auto [a,b]=split(std::move(p->left),key);\n\
    \        p->left=std::move(b); pull(*p);\n        return {std::move(a),std::move(p)};\n\
    \    }\n    static Ptr join(Ptr a,Ptr b) {\n        if (!a || !b) return a?std::move(a):std::move(b);\n\
    \        if (a->priority>b->priority) {\n            a->right=join(std::move(a->right),std::move(b));\n\
    \            pull(*a);\n            return a;\n        }\n        b->left=join(std::move(a),std::move(b->left));\n\
    \        pull(*b);\n        return b;\n    }\n    static void erase(Ptr& p,Index\
    \ l) {\n        if (p->l==l) { p=join(std::move(p->left),std::move(p->right));\
    \ return; }\n        erase(l<p->l?p->left:p->right,l);\n        pull(*p);\n  \
    \  }\n    void insert(Index l,Index r) {\n        if (l>=r) return;\n        auto\
    \ next=std::make_unique<Node>(l,r,random());\n        auto [a,b]=split(std::move(root_),l);\n\
    \        root_=join(join(std::move(a),std::move(next)),std::move(b));\n    }\n\
    \    const Node* before(Index l) const {\n        const Node* p=root_.get();\n\
    \        const Node* ans=nullptr;\n        while (p) {\n            if (p->l<l)\
    \ { ans=p; p=p->right.get(); }\n            else p=p->left.get();\n        }\n\
    \        return ans;\n    }\n    const Node* at_or_after(Index l) const {\n  \
    \      const Node* p=root_.get();\n        const Node* ans=nullptr;\n        while\
    \ (p) {\n            if (p->l>=l) { ans=p; p=p->left.get(); }\n            else\
    \ p=p->right.get();\n        }\n        return ans;\n    }\n    static const Node*\
    \ fit(const Ptr& p,Index l,Index len) {\n        if (best(p)<len) return nullptr;\n\
    \        if (p->l<l) return fit(p->right,l,len);\n        if (const auto* x=fit(p->left,l,len))\
    \ return x;\n        if (p->r-p->l>=len) return p.get();\n        return fit(p->right,l,len);\n\
    \    }\n    void check(Index l,Index r) const {\n        if (l>r || r>n_) throw\
    \ std::out_of_range(\"FirstFitIntervals range\");\n    }\npublic:\n    explicit\
    \ FirstFitIntervals(Index n,Index seed=0x7618a702635e8af2ULL):n_(n),seed_(seed)\
    \ { insert(0,n); }\n    Index longest_free() const { return best(root_); }\n \
    \   std::optional<Index> first_fit(Index l,Index len) const {\n        check(l,l);\n\
    \        if (!len) throw std::invalid_argument(\"first fit requires positive length\"\
    );\n        const auto* prev=before(l);\n        if (prev && l<prev->r && prev->r-l>=len)\
    \ return l;\n        if (const auto* p=fit(root_,l,len)) return p->l;\n      \
    \  return std::nullopt;\n    }\n    bool reserve(Index l,Index r) {\n        check(l,r);\n\
    \        if (l==r) return true;\n        const auto* p=at_or_after(l);\n     \
    \   if (!p || p->l!=l) p=before(l);\n        if (!p || r>p->r) return false;\n\
    \        auto a=p->l,b=p->r;\n        erase(root_,a);\n        insert(a,l); insert(r,b);\n\
    \        return true;\n    }\n    bool release(Index l,Index r) {\n        check(l,r);\n\
    \        if (l==r) return true;\n        const auto* prev=before(l);\n       \
    \ const auto* next=at_or_after(l);\n        if ((prev && prev->r>l) || (next &&\
    \ next->l<r)) return false;\n        const bool join_left=prev && prev->r==l,join_right=next\
    \ && next->l==r;\n        if (join_left) { l=prev->l; erase(root_,l); }\n    \
    \    if (join_right) { auto a=next->l; r=next->r; erase(root_,a); }\n        insert(l,r);\n\
    \        return true;\n    }\n    std::optional<Index> allocate(Index l,Index\
    \ len) {\n        auto a=first_fit(l,len);\n        if (a) reserve(*a,*a+len);\n\
    \        return a;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/FirstFitIntervals.hpp
  requiredBy:
  - tests/daily_allocation_and_retro.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/FirstFitIntervals.hpp
layout: document
title: "\u9023\u7D9A\u3057\u305F\u7A7A\u304D\u9818\u57DF\u306E\u6700\u521D\u306E\u5272\
  \u308A\u5F53\u3066"
---

整数区間 $[0,N)$ に空きと使用中の位置がある。
開始位置の下限 $l$ と必要な長さ $k$ が与えられたとき、
連続した $k$ 個の空き位置を確保できる最小の開始位置を求める。

## API

- `FirstFitIntervals(n,seed)`：初期状態はすべて空き。$N=0$ も可。`seed` は省略可。
- `first_fit(l,k)`：位置 $l$ 以上で必要な長さを確保できる最小の開始位置。なければ `nullopt`。状態は変更しない。
- `allocate(l,k)`：同じ照会を行い、成功時はその区間を使用中にする。
- `reserve(l,r)`：全体が空きのときだけ、指定区間 $[l,r)$ を使用中にする。
- `release(l,r)`：全体が使用中のときだけ、指定区間 $[l,r)$ を空きにする。
- `longest_free()`：最長の連続空き区間の長さ。

座席やメモリを小さい位置から連続して割り当てる問題に使える。
`reserve`、`release` は条件に反すると変更せず `false`。
予約 ID は管理しません。複数回の予約をまたぐ区間や、予約の一部だけでも、全体が使用中なら解放できます。
空区間の `reserve` / `release` は成功して状態を変えません。逆順・範囲外の端点は例外です。
添字・長さは `uint64_t`。`first_fit` と `allocate` で長さ $0$ は `std::invalid_argument`。
開始位置の下限として $l=N$ も有効だが、正の長さを確保できないため `nullopt`。照会は空き区間の端から始める必要はなく、既存の空き区間が $l$ をまたぎ長さが足りれば $l$ を返す。

## 計算量

空きの連結成分数を $M$ とすると記憶域 $O(M)$。
Treap の期待時間計算量は初期化・最長取得 $O(1)$、
その他の操作はランダムな優先度のモデルで期待 $O(\log M)$（最悪 $O(M)$、$M\le1$ なら定数時間）。空区間の確保・解放は定数時間。固定 seed を知る相手に対して木の均衡は保証しない。
