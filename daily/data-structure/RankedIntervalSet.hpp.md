---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_ranked_coverage_and_gaps.cpp
    title: tests/daily_ranked_coverage_and_gaps.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RankedIntervalSet.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RankedIntervalSet.hpp
  bundledCode: "#line 2 \"daily/data-structure/RankedIntervalSet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RankedIntervalSet.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <memory>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\n// Dynamic set of integer cells in [0,n); coordinates and counts are exact.\n\
    class RankedIntervalSet {\npublic:\n    using Index=std::uint64_t;\nprivate:\n\
    \    struct Node;\n    using Ptr=std::unique_ptr<Node>;\n    struct Node {\n \
    \       Index l,r,priority,total;\n        Ptr left,right;\n        Node(Index\
    \ a,Index b,Index p):l(a),r(b),priority(p),total(b-a) {}\n    };\n    Index n_,rng_;\n\
    \    Ptr root_;\n    static Index weight(const Ptr& p) { return p?p->total:0;\
    \ }\n    static void pull(Node& p) { p.total=(p.r-p.l)+weight(p.left)+weight(p.right);\
    \ }\n    Index random() {\n        auto x=(rng_+=0x9e3779b97f4a7c15ULL);\n   \
    \     x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n        x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    static const Node* last(const Ptr& p) {\n\
    \        const auto* x=p.get();\n        if (x) while (x->right) x=x->right.get();\n\
    \        return x;\n    }\n    static std::pair<Ptr,Ptr> split(Ptr p,Index x)\
    \ {\n        if (!p) return {};\n        if (p->l<x) {\n            auto [a,b]=split(std::move(p->right),x);\n\
    \            p->right=std::move(a); pull(*p);\n            return {std::move(p),std::move(b)};\n\
    \        }\n        auto [a,b]=split(std::move(p->left),x);\n        p->left=std::move(b);\
    \ pull(*p);\n        return {std::move(a),std::move(p)};\n    }\n    static Ptr\
    \ join(Ptr a,Ptr b) {\n        if (!a || !b) return a?std::move(a):std::move(b);\n\
    \        if (a->priority>b->priority) {\n            a->right=join(std::move(a->right),std::move(b));\n\
    \            pull(*a);\n            return a;\n        }\n        b->left=join(std::move(a),std::move(b->left));\n\
    \        pull(*b);\n        return b;\n    }\n    Ptr node(Index a,Index b) {\
    \ return std::make_unique<Node>(a,b,random()); }\n    void check(Index l,Index\
    \ r) const {\n        if (l>r || r>n_) throw std::out_of_range(\"RankedIntervalSet\
    \ range\");\n    }\npublic:\n    explicit RankedIntervalSet(Index n,Index seed=0x757110cd22f9356aULL):n_(n),rng_(seed)\
    \ {}\n    void add(Index l,Index r) {\n        check(l,r);\n        if (l==r)\
    \ return;\n        auto [a,b]=split(std::move(root_),l);\n        const auto*\
    \ p=last(a);\n        if (p && p->r>=l) {\n            l=p->l; r=std::max(r,p->r);\n\
    \            a=split(std::move(a),l).first;\n        }\n        const Index u=r==std::numeric_limits<Index>::max()?r:r+1;\n\
    \        auto [middle,c]=split(std::move(b),u);\n        if (const auto* q=last(middle))\
    \ r=std::max(r,q->r);\n        root_=join(join(std::move(a),node(l,r)),std::move(c));\n\
    \    }\n    void erase(Index l,Index r) {\n        check(l,r);\n        if (l==r)\
    \ return;\n        auto [a,b]=split(std::move(root_),l);\n        Index tail=r;\n\
    \        const auto* p=last(a);\n        if (p && p->r>l) {\n            const\
    \ auto left=p->l;\n            tail=std::max(tail,p->r);\n            a=split(std::move(a),left).first;\n\
    \            a=join(std::move(a),node(left,l));\n        }\n        auto [middle,c]=split(std::move(b),r);\n\
    \        if (const auto* q=last(middle)) tail=std::max(tail,q->r);\n        if\
    \ (tail>r) c=join(node(r,tail),std::move(c));\n        root_=join(std::move(a),std::move(c));\n\
    \    }\n    Index size() const { return weight(root_); }\n    Index rank(Index\
    \ x) const {\n        check(x,x);\n        Index result=0;\n        const auto*\
    \ p=root_.get();\n        while (p) {\n            if (x<=p->l) p=p->left.get();\n\
    \            else {\n                result+=weight(p->left)+(std::min(x,p->r)-p->l);\n\
    \                if (x<=p->r) break;\n                p=p->right.get();\n    \
    \        }\n        }\n        return result;\n    }\n    Index count(Index l,Index\
    \ r) const { check(l,r); return rank(r)-rank(l); }\n    std::optional<Index> kth(Index\
    \ k) const {\n        if (k>=size()) return std::nullopt;\n        const auto*\
    \ p=root_.get();\n        while (p) {\n            if (k<weight(p->left)) { p=p->left.get();\
    \ continue; }\n            k-=weight(p->left);\n            if (k<p->r-p->l) return\
    \ p->l+k;\n            k-=p->r-p->l;\n            p=p->right.get();\n        }\n\
    \        return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RankedIntervalSet.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RankedIntervalSet.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <memory>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\n// Dynamic set of integer cells in [0,n); coordinates and counts are exact.\n\
    class RankedIntervalSet {\npublic:\n    using Index=std::uint64_t;\nprivate:\n\
    \    struct Node;\n    using Ptr=std::unique_ptr<Node>;\n    struct Node {\n \
    \       Index l,r,priority,total;\n        Ptr left,right;\n        Node(Index\
    \ a,Index b,Index p):l(a),r(b),priority(p),total(b-a) {}\n    };\n    Index n_,rng_;\n\
    \    Ptr root_;\n    static Index weight(const Ptr& p) { return p?p->total:0;\
    \ }\n    static void pull(Node& p) { p.total=(p.r-p.l)+weight(p.left)+weight(p.right);\
    \ }\n    Index random() {\n        auto x=(rng_+=0x9e3779b97f4a7c15ULL);\n   \
    \     x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n        x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    static const Node* last(const Ptr& p) {\n\
    \        const auto* x=p.get();\n        if (x) while (x->right) x=x->right.get();\n\
    \        return x;\n    }\n    static std::pair<Ptr,Ptr> split(Ptr p,Index x)\
    \ {\n        if (!p) return {};\n        if (p->l<x) {\n            auto [a,b]=split(std::move(p->right),x);\n\
    \            p->right=std::move(a); pull(*p);\n            return {std::move(p),std::move(b)};\n\
    \        }\n        auto [a,b]=split(std::move(p->left),x);\n        p->left=std::move(b);\
    \ pull(*p);\n        return {std::move(a),std::move(p)};\n    }\n    static Ptr\
    \ join(Ptr a,Ptr b) {\n        if (!a || !b) return a?std::move(a):std::move(b);\n\
    \        if (a->priority>b->priority) {\n            a->right=join(std::move(a->right),std::move(b));\n\
    \            pull(*a);\n            return a;\n        }\n        b->left=join(std::move(a),std::move(b->left));\n\
    \        pull(*b);\n        return b;\n    }\n    Ptr node(Index a,Index b) {\
    \ return std::make_unique<Node>(a,b,random()); }\n    void check(Index l,Index\
    \ r) const {\n        if (l>r || r>n_) throw std::out_of_range(\"RankedIntervalSet\
    \ range\");\n    }\npublic:\n    explicit RankedIntervalSet(Index n,Index seed=0x757110cd22f9356aULL):n_(n),rng_(seed)\
    \ {}\n    void add(Index l,Index r) {\n        check(l,r);\n        if (l==r)\
    \ return;\n        auto [a,b]=split(std::move(root_),l);\n        const auto*\
    \ p=last(a);\n        if (p && p->r>=l) {\n            l=p->l; r=std::max(r,p->r);\n\
    \            a=split(std::move(a),l).first;\n        }\n        const Index u=r==std::numeric_limits<Index>::max()?r:r+1;\n\
    \        auto [middle,c]=split(std::move(b),u);\n        if (const auto* q=last(middle))\
    \ r=std::max(r,q->r);\n        root_=join(join(std::move(a),node(l,r)),std::move(c));\n\
    \    }\n    void erase(Index l,Index r) {\n        check(l,r);\n        if (l==r)\
    \ return;\n        auto [a,b]=split(std::move(root_),l);\n        Index tail=r;\n\
    \        const auto* p=last(a);\n        if (p && p->r>l) {\n            const\
    \ auto left=p->l;\n            tail=std::max(tail,p->r);\n            a=split(std::move(a),left).first;\n\
    \            a=join(std::move(a),node(left,l));\n        }\n        auto [middle,c]=split(std::move(b),r);\n\
    \        if (const auto* q=last(middle)) tail=std::max(tail,q->r);\n        if\
    \ (tail>r) c=join(node(r,tail),std::move(c));\n        root_=join(std::move(a),std::move(c));\n\
    \    }\n    Index size() const { return weight(root_); }\n    Index rank(Index\
    \ x) const {\n        check(x,x);\n        Index result=0;\n        const auto*\
    \ p=root_.get();\n        while (p) {\n            if (x<=p->l) p=p->left.get();\n\
    \            else {\n                result+=weight(p->left)+(std::min(x,p->r)-p->l);\n\
    \                if (x<=p->r) break;\n                p=p->right.get();\n    \
    \        }\n        }\n        return result;\n    }\n    Index count(Index l,Index\
    \ r) const { check(l,r); return rank(r)-rank(l); }\n    std::optional<Index> kth(Index\
    \ k) const {\n        if (k>=size()) return std::nullopt;\n        const auto*\
    \ p=root_.get();\n        while (p) {\n            if (k<weight(p->left)) { p=p->left.get();\
    \ continue; }\n            k-=weight(p->left);\n            if (k<p->r-p->l) return\
    \ p->l+k;\n            k-=p->r-p->l;\n            p=p->right.get();\n        }\n\
    \        return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RankedIntervalSet.hpp
  requiredBy:
  - tests/daily_ranked_coverage_and_gaps.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RankedIntervalSet.hpp
layout: document
title: "\u52D5\u7684\u306A\u533A\u9593\u88AB\u8986\u306E\u9577\u3055\u30FB\u9806\u4F4D\
  \u30FB\u9078\u629E"
---

整数位置 $0,\dots,N-1$ は初期状態では集合に含まれない。
区間単位の追加と削除が与えられる。
指定範囲に含まれる位置の個数や、小さい方から $k$ 番目の位置を求める。

## API

- `RankedIntervalSet(n,seed)`：空の集合を作る。乱数シードは省略可能。
- `add(l,r)`、`erase(l,r)`：半開区間に含まれる位置をまとめて追加・削除する。
- `size()`、`count(l,r)`：全体または指定範囲の位置数。
- `rank(x)`：$[0,x)$ に含まれる位置数。右端として $x=N$ も指定できます。
- `kth(k)`：$0$ 始まりの順位で座標を取得し、範囲外なら `nullopt`。

同じ位置への複数回の追加は重複しない。削除は、その位置を集合から除く。
重なっている区間の個数を管理するものではない。
添字・個数は `uint64_t`。$N=2^{64}-1$ なら、全域を追加しても個数を正確に返せます。
  位置 $N$ 自体は集合に含まれません。逆順・範囲外の端点は `std::out_of_range`。

## 計算量

$M$ を現時点の連結成分数とする。`size` は $O(1)$、その他の照会は期待 $O(\log(M+1))$（$M=0$ は定数時間）。
更新で消える成分が $K$ 個なら、1 回の更新は期待 $O(\log(M+1)+K+1)$。毎回高々二つしか成分を作らないため、解放にかかる追加時間は更新列全体で償却 $O(1)$。一度に全成分を消す更新は、木が均衡していても $K=M$ 個を解放します。
領域 $O(M)$。乱数木が偏ったときの最悪時間は $O(M)$。
