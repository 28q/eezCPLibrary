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
    - https://28q.github.io/eezCPLibrary/daily/data-structure/CyclicGapIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/CyclicGapIndex.hpp
  bundledCode: "#line 2 \"daily/data-structure/CyclicGapIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/CyclicGapIndex.hpp.html\n\
    #include <compare>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <memory>\n#include <optional>\n#include <set>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\n\nclass CyclicGapIndex {\npublic:\n\
    \    using Index=std::uint64_t;\n    struct Gap {\n        Index length,from,to;\n\
    \        auto operator<=>(const Gap&) const=default;\n    };\nprivate:\n    struct\
    \ Node;\n    using Ptr=std::unique_ptr<Node>;\n    struct Node {\n        Gap\
    \ gap;\n        Index priority;\n        std::size_t size=1;\n        Ptr left,right;\n\
    \        Node(Gap x,Index p):gap(x),priority(p) {}\n    };\n    Index period_,rng_;\n\
    \    std::set<Index> points_;\n    Ptr root_;\n    static std::size_t size(const\
    \ Ptr& p) { return p?p->size:0; }\n    static void pull(Node& p) { p.size=1+size(p.left)+size(p.right);\
    \ }\n    Index random() {\n        auto x=(rng_+=0x9e3779b97f4a7c15ULL);\n   \
    \     x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n        x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    Gap gap(Index a,Index b) const { return\
    \ {a<b?b-a:period_-(a-b),a,b}; }\n    static void rotate(Ptr& p,bool right) {\n\
    \        auto x=std::move(right?p->left:p->right);\n        if (right) { p->left=std::move(x->right);\
    \ pull(*p); x->right=std::move(p); }\n        else { p->right=std::move(x->left);\
    \ pull(*p); x->left=std::move(p); }\n        pull(*x); p=std::move(x);\n    }\n\
    \    static void add(Ptr& p,Ptr x) {\n        if (!p) { p=std::move(x); return;\
    \ }\n        const bool left=x->gap<p->gap;\n        auto& q=left?p->left:p->right;\n\
    \        add(q,std::move(x));\n        if (q->priority>p->priority) rotate(p,left);\n\
    \        else pull(*p);\n    }\n    static Ptr join(Ptr a,Ptr b) {\n        if\
    \ (!a || !b) return a?std::move(a):std::move(b);\n        if (a->priority>b->priority)\
    \ {\n            a->right=join(std::move(a->right),std::move(b));\n          \
    \  pull(*a);\n            return a;\n        }\n        b->left=join(std::move(a),std::move(b->left));\n\
    \        pull(*b);\n        return b;\n    }\n    static void remove(Ptr& p,Gap\
    \ x) {\n        if (p->gap==x) { p=join(std::move(p->left),std::move(p->right));\
    \ return; }\n        remove(x<p->gap?p->left:p->right,x);\n        pull(*p);\n\
    \    }\n    void check(Index x) const { if (x>=period_) throw std::out_of_range(\"\
    cyclic point\"); }\n    void add_gap(Index a,Index b) { add(root_,std::make_unique<Node>(gap(a,b),random()));\
    \ }\npublic:\n    explicit CyclicGapIndex(Index period,Index seed=0xbbf1b17dcd033750ULL):period_(period),rng_(seed)\
    \ {\n        if (!period_) throw std::invalid_argument(\"cyclic period\");\n \
    \   }\n    std::size_t size() const { return points_.size(); }\n    bool contains(Index\
    \ x) const { check(x); return points_.contains(x); }\n    bool insert(Index x)\
    \ {\n        check(x);\n        auto b=points_.lower_bound(x);\n        if (b!=points_.end()\
    \ && *b==x) return false;\n        if (points_.empty()) add_gap(x,x);\n      \
    \  else {\n            auto a=b==points_.begin()?*points_.rbegin():*std::prev(b);\n\
    \            auto z=b==points_.end()?*points_.begin():*b;\n            remove(root_,gap(a,z));\n\
    \            add_gap(a,x); add_gap(x,z);\n        }\n        points_.emplace_hint(b,x);\n\
    \        return true;\n    }\n    bool erase(Index x) {\n        check(x);\n \
    \       auto i=points_.find(x);\n        if (i==points_.end()) return false;\n\
    \        if (points_.size()==1) remove(root_,gap(x,x));\n        else {\n    \
    \        auto a=i==points_.begin()?*points_.rbegin():*std::prev(i);\n        \
    \    auto b=std::next(i);\n            auto z=b==points_.end()?*points_.begin():*b;\n\
    \            remove(root_,gap(a,x)); remove(root_,gap(x,z));\n            add_gap(a,z);\n\
    \        }\n        points_.erase(i);\n        return true;\n    }\n    std::optional<Gap>\
    \ kth(std::size_t k) const {\n        if (k>=size()) return std::nullopt;\n  \
    \      const auto* p=root_.get();\n        while (p) {\n            auto a=size(p->left);\n\
    \            if (k==a) return p->gap;\n            if (k<a) p=p->left.get();\n\
    \            else { k-=a+1; p=p->right.get(); }\n        }\n        return std::nullopt;\n\
    \    }\n    std::optional<Gap> minimum() const { return kth(0); }\n    // Both\
    \ extrema use the same lexicographic (length,from,to) order.\n    std::optional<Gap>\
    \ maximum() const { return size()?kth(size()-1):std::nullopt; }\n    std::size_t\
    \ count_shorter(Index len) const {\n        std::size_t total=0;\n        const\
    \ auto* p=root_.get();\n        while (p) {\n            if (p->gap.length>=len)\
    \ p=p->left.get();\n            else { total+=size(p->left)+1; p=p->right.get();\
    \ }\n        }\n        return total;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/CyclicGapIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/CyclicGapIndex.hpp.html\n\
    #include <compare>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <memory>\n#include <optional>\n#include <set>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\n\nclass CyclicGapIndex {\npublic:\n\
    \    using Index=std::uint64_t;\n    struct Gap {\n        Index length,from,to;\n\
    \        auto operator<=>(const Gap&) const=default;\n    };\nprivate:\n    struct\
    \ Node;\n    using Ptr=std::unique_ptr<Node>;\n    struct Node {\n        Gap\
    \ gap;\n        Index priority;\n        std::size_t size=1;\n        Ptr left,right;\n\
    \        Node(Gap x,Index p):gap(x),priority(p) {}\n    };\n    Index period_,rng_;\n\
    \    std::set<Index> points_;\n    Ptr root_;\n    static std::size_t size(const\
    \ Ptr& p) { return p?p->size:0; }\n    static void pull(Node& p) { p.size=1+size(p.left)+size(p.right);\
    \ }\n    Index random() {\n        auto x=(rng_+=0x9e3779b97f4a7c15ULL);\n   \
    \     x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n        x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    Gap gap(Index a,Index b) const { return\
    \ {a<b?b-a:period_-(a-b),a,b}; }\n    static void rotate(Ptr& p,bool right) {\n\
    \        auto x=std::move(right?p->left:p->right);\n        if (right) { p->left=std::move(x->right);\
    \ pull(*p); x->right=std::move(p); }\n        else { p->right=std::move(x->left);\
    \ pull(*p); x->left=std::move(p); }\n        pull(*x); p=std::move(x);\n    }\n\
    \    static void add(Ptr& p,Ptr x) {\n        if (!p) { p=std::move(x); return;\
    \ }\n        const bool left=x->gap<p->gap;\n        auto& q=left?p->left:p->right;\n\
    \        add(q,std::move(x));\n        if (q->priority>p->priority) rotate(p,left);\n\
    \        else pull(*p);\n    }\n    static Ptr join(Ptr a,Ptr b) {\n        if\
    \ (!a || !b) return a?std::move(a):std::move(b);\n        if (a->priority>b->priority)\
    \ {\n            a->right=join(std::move(a->right),std::move(b));\n          \
    \  pull(*a);\n            return a;\n        }\n        b->left=join(std::move(a),std::move(b->left));\n\
    \        pull(*b);\n        return b;\n    }\n    static void remove(Ptr& p,Gap\
    \ x) {\n        if (p->gap==x) { p=join(std::move(p->left),std::move(p->right));\
    \ return; }\n        remove(x<p->gap?p->left:p->right,x);\n        pull(*p);\n\
    \    }\n    void check(Index x) const { if (x>=period_) throw std::out_of_range(\"\
    cyclic point\"); }\n    void add_gap(Index a,Index b) { add(root_,std::make_unique<Node>(gap(a,b),random()));\
    \ }\npublic:\n    explicit CyclicGapIndex(Index period,Index seed=0xbbf1b17dcd033750ULL):period_(period),rng_(seed)\
    \ {\n        if (!period_) throw std::invalid_argument(\"cyclic period\");\n \
    \   }\n    std::size_t size() const { return points_.size(); }\n    bool contains(Index\
    \ x) const { check(x); return points_.contains(x); }\n    bool insert(Index x)\
    \ {\n        check(x);\n        auto b=points_.lower_bound(x);\n        if (b!=points_.end()\
    \ && *b==x) return false;\n        if (points_.empty()) add_gap(x,x);\n      \
    \  else {\n            auto a=b==points_.begin()?*points_.rbegin():*std::prev(b);\n\
    \            auto z=b==points_.end()?*points_.begin():*b;\n            remove(root_,gap(a,z));\n\
    \            add_gap(a,x); add_gap(x,z);\n        }\n        points_.emplace_hint(b,x);\n\
    \        return true;\n    }\n    bool erase(Index x) {\n        check(x);\n \
    \       auto i=points_.find(x);\n        if (i==points_.end()) return false;\n\
    \        if (points_.size()==1) remove(root_,gap(x,x));\n        else {\n    \
    \        auto a=i==points_.begin()?*points_.rbegin():*std::prev(i);\n        \
    \    auto b=std::next(i);\n            auto z=b==points_.end()?*points_.begin():*b;\n\
    \            remove(root_,gap(a,x)); remove(root_,gap(x,z));\n            add_gap(a,z);\n\
    \        }\n        points_.erase(i);\n        return true;\n    }\n    std::optional<Gap>\
    \ kth(std::size_t k) const {\n        if (k>=size()) return std::nullopt;\n  \
    \      const auto* p=root_.get();\n        while (p) {\n            auto a=size(p->left);\n\
    \            if (k==a) return p->gap;\n            if (k<a) p=p->left.get();\n\
    \            else { k-=a+1; p=p->right.get(); }\n        }\n        return std::nullopt;\n\
    \    }\n    std::optional<Gap> minimum() const { return kth(0); }\n    // Both\
    \ extrema use the same lexicographic (length,from,to) order.\n    std::optional<Gap>\
    \ maximum() const { return size()?kth(size()-1):std::nullopt; }\n    std::size_t\
    \ count_shorter(Index len) const {\n        std::size_t total=0;\n        const\
    \ auto* p=root_.get();\n        while (p) {\n            if (p->gap.length>=len)\
    \ p=p->left.get();\n            else { total+=size(p->left)+1; p=p->right.get();\
    \ }\n        }\n        return total;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/CyclicGapIndex.hpp
  requiredBy:
  - tests/daily_ranked_coverage_and_gaps.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/CyclicGapIndex.hpp
layout: document
title: "\u5186\u74B0\u4E0A\u306E\u96A3\u63A5\u70B9\u9593\u8DDD\u96E2\u306E\u9806\u4F4D"
---

長さ $P$ の円環上で点を追加・削除する。
現在の点を座標昇順に巡ったとき、隣接点間の弧の長さと端点を求める。

## API

- `CyclicGapIndex(period,seed)`：正の周期 $P$ を持つ空の円環。周期・座標は `uint64_t`。周期 $0$ は `std::invalid_argument`。
  点は $0\le x<P$。座標は自動で剰余化せず、範囲外なら `std::out_of_range`。
- `insert(x)`、`erase(x)`、`contains(x)`：点の追加・削除・存在判定。
  すでに存在する点の追加、存在しない点の削除は偽で、重複を持たない集合です。
- `size()`：点の個数。
- `kth(k)`：$(\mathrm{length},\mathrm{from},\mathrm{to})$ の辞書順で $0$ 始まりの $k$ 番目の弧。範囲外は `nullopt`。
- `minimum()`、`maximum()`：同じ順序の最初、最後の弧。
- `count_shorter(len)`：長さが `len` 未満の弧の個数。

座標の最後から最初へ戻る弧も数える。一点だけなら端点が同じ長さ $P$ の弧が一つ。
点がなければ `kth`・`minimum`・`maximum` は `nullopt`、`count_shorter` は $0$。最大弧が同じ長さなら、始点・終点の辞書順で最後のものを返します。
最長弧を切って残り全点を含む最短の円弧を求める場合、
最長弧が $(d,a,b)$ なら残りの弧は $b$ から $a$ まで、長さは $P-d$。
座標を事前登録する必要はない。

## 計算量

$M$ 点に対して領域 $O(M)$。`size` は $O(1)$、`contains` は最悪 $O(\log M)$。
追加・削除と弧の照会は期待 $O(\log M)$。$M\le1$ での操作は定数時間。
距離順の乱数木が偏った場合は最悪 $O(M)$。
