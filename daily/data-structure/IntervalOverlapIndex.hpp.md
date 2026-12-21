---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_version_bits_and_intervals.cpp
    title: tests/daily_version_bits_and_intervals.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalOverlapIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IntervalOverlapIndex.hpp
  bundledCode: "#line 2 \"daily/data-structure/IntervalOverlapIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalOverlapIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <memory>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass IntervalOverlapIndex\
    \ {\npublic:\n    using Coord=std::int64_t;\n    using Id=std::size_t;\n    struct\
    \ Interval{Coord begin,end;Id id;};\n\nprivate:\n    using Key=std::pair<Coord,Id>;\n\
    \    struct Node;\n    using Ptr=std::unique_ptr<Node>;\n    struct Node {\n \
    \       Interval data;\n        Coord far;\n        std::uint64_t priority;\n\
    \        Ptr left,right;\n        Node(Interval d,std::uint64_t p):data(d),far(d.end),priority(p){}\n\
    \        Key key() const{return {data.begin,data.id};}\n    };\n    Ptr root_;\n\
    \    std::map<Id,Coord> starts_;\n    std::uint64_t seed_;\n    Id next_=0;\n\n\
    \    std::uint64_t priority(){\n        auto x=(seed_+=0x9e3779b97f4a7c15ULL);\n\
    \        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    static void pull(Node& p) {\n        p.far=p.data.end;\n\
    \        if(p.left)p.far=std::max(p.far,p.left->far);\n        if(p.right)p.far=std::max(p.far,p.right->far);\n\
    \    }\n    template<bool L> static void rotate(Ptr& p){\n        auto& edge=L?p->left:p->right;\n\
    \        auto q=std::move(edge);\n        auto& other=L?q->right:q->left;\n  \
    \      edge=std::move(other);pull(*p);other=std::move(p);pull(*q);p=std::move(q);\n\
    \    }\n    static void insert(Ptr& p,Ptr a){\n        if(!p){p=std::move(a);return;}\n\
    \        if(a->key()<p->key()){\n            insert(p->left,std::move(a));if(p->left->priority<p->priority)rotate<true>(p);\n\
    \        }else {\n            insert(p->right,std::move(a));if(p->right->priority<p->priority)rotate<false>(p);\n\
    \        }\n        pull(*p);\n    }\n    static Ptr merge(Ptr a,Ptr b){\n   \
    \     if(!a)return b;\n        if(!b)return a;\n        if(a->priority<b->priority){a->right=merge(std::move(a->right),std::move(b));pull(*a);return\
    \ a;}\n        b->left=merge(std::move(a),std::move(b->left));pull(*b);return\
    \ b;\n    }\n    static void erase(Ptr& p,Key key){\n        if(key==p->key()){p=merge(std::move(p->left),std::move(p->right));return;}\n\
    \        if(key<p->key())erase(p->left,key);else erase(p->right,key);\n      \
    \  pull(*p);\n    }\n    static void report(const Ptr& p,Coord l,Coord r,std::size_t\
    \ limit,std::vector<Interval>& out){\n        if(!p||p->far<=l||out.size()==limit)return;\n\
    \        report(p->left,l,r,limit,out);\n        if(p->data.begin>=r||out.size()==limit)return;\n\
    \        if(p->data.end>l)out.push_back(p->data);\n        report(p->right,l,r,limit,out);\n\
    \    }\n\npublic:\n    explicit IntervalOverlapIndex(std::uint64_t seed=0x81cbb6bd556980b1ULL):seed_(seed){}\n\
    \    Id insert(Coord l,Coord r) {\n        if(l>=r)throw std::invalid_argument(\"\
    IntervalOverlapIndex empty interval\");\n        if(next_==std::numeric_limits<Id>::max())throw\
    \ std::length_error(\"IntervalOverlapIndex IDs\");\n        auto p=std::make_unique<Node>(Interval{l,r,next_},priority());\n\
    \        starts_.emplace(next_,l);insert(root_,std::move(p));return next_++;\n\
    \    }\n    bool erase(Id id){\n        auto p=starts_.find(id);if(p==starts_.end())return\
    \ false;\n        erase(root_,{p->second,id});starts_.erase(p);return true;\n\
    \    }\n    std::size_t size() const{return starts_.size();}\n    std::vector<Interval>\
    \ overlaps(Coord l,Coord r,std::size_t limit=std::numeric_limits<std::size_t>::max())\
    \ const{\n        if(l>r)throw std::invalid_argument(\"IntervalOverlapIndex reversed\
    \ query\");\n        std::vector<Interval> out;\n        if(l<r)report(root_,l,r,limit,out);\n\
    \        return out;\n    }\n    std::optional<Interval> first_overlap(Coord l,Coord\
    \ r) const{\n        auto a=overlaps(l,r,1);return a.empty()?std::nullopt:std::optional<Interval>(a.front());\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IntervalOverlapIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalOverlapIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <memory>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass IntervalOverlapIndex\
    \ {\npublic:\n    using Coord=std::int64_t;\n    using Id=std::size_t;\n    struct\
    \ Interval{Coord begin,end;Id id;};\n\nprivate:\n    using Key=std::pair<Coord,Id>;\n\
    \    struct Node;\n    using Ptr=std::unique_ptr<Node>;\n    struct Node {\n \
    \       Interval data;\n        Coord far;\n        std::uint64_t priority;\n\
    \        Ptr left,right;\n        Node(Interval d,std::uint64_t p):data(d),far(d.end),priority(p){}\n\
    \        Key key() const{return {data.begin,data.id};}\n    };\n    Ptr root_;\n\
    \    std::map<Id,Coord> starts_;\n    std::uint64_t seed_;\n    Id next_=0;\n\n\
    \    std::uint64_t priority(){\n        auto x=(seed_+=0x9e3779b97f4a7c15ULL);\n\
    \        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    static void pull(Node& p) {\n        p.far=p.data.end;\n\
    \        if(p.left)p.far=std::max(p.far,p.left->far);\n        if(p.right)p.far=std::max(p.far,p.right->far);\n\
    \    }\n    template<bool L> static void rotate(Ptr& p){\n        auto& edge=L?p->left:p->right;\n\
    \        auto q=std::move(edge);\n        auto& other=L?q->right:q->left;\n  \
    \      edge=std::move(other);pull(*p);other=std::move(p);pull(*q);p=std::move(q);\n\
    \    }\n    static void insert(Ptr& p,Ptr a){\n        if(!p){p=std::move(a);return;}\n\
    \        if(a->key()<p->key()){\n            insert(p->left,std::move(a));if(p->left->priority<p->priority)rotate<true>(p);\n\
    \        }else {\n            insert(p->right,std::move(a));if(p->right->priority<p->priority)rotate<false>(p);\n\
    \        }\n        pull(*p);\n    }\n    static Ptr merge(Ptr a,Ptr b){\n   \
    \     if(!a)return b;\n        if(!b)return a;\n        if(a->priority<b->priority){a->right=merge(std::move(a->right),std::move(b));pull(*a);return\
    \ a;}\n        b->left=merge(std::move(a),std::move(b->left));pull(*b);return\
    \ b;\n    }\n    static void erase(Ptr& p,Key key){\n        if(key==p->key()){p=merge(std::move(p->left),std::move(p->right));return;}\n\
    \        if(key<p->key())erase(p->left,key);else erase(p->right,key);\n      \
    \  pull(*p);\n    }\n    static void report(const Ptr& p,Coord l,Coord r,std::size_t\
    \ limit,std::vector<Interval>& out){\n        if(!p||p->far<=l||out.size()==limit)return;\n\
    \        report(p->left,l,r,limit,out);\n        if(p->data.begin>=r||out.size()==limit)return;\n\
    \        if(p->data.end>l)out.push_back(p->data);\n        report(p->right,l,r,limit,out);\n\
    \    }\n\npublic:\n    explicit IntervalOverlapIndex(std::uint64_t seed=0x81cbb6bd556980b1ULL):seed_(seed){}\n\
    \    Id insert(Coord l,Coord r) {\n        if(l>=r)throw std::invalid_argument(\"\
    IntervalOverlapIndex empty interval\");\n        if(next_==std::numeric_limits<Id>::max())throw\
    \ std::length_error(\"IntervalOverlapIndex IDs\");\n        auto p=std::make_unique<Node>(Interval{l,r,next_},priority());\n\
    \        starts_.emplace(next_,l);insert(root_,std::move(p));return next_++;\n\
    \    }\n    bool erase(Id id){\n        auto p=starts_.find(id);if(p==starts_.end())return\
    \ false;\n        erase(root_,{p->second,id});starts_.erase(p);return true;\n\
    \    }\n    std::size_t size() const{return starts_.size();}\n    std::vector<Interval>\
    \ overlaps(Coord l,Coord r,std::size_t limit=std::numeric_limits<std::size_t>::max())\
    \ const{\n        if(l>r)throw std::invalid_argument(\"IntervalOverlapIndex reversed\
    \ query\");\n        std::vector<Interval> out;\n        if(l<r)report(root_,l,r,limit,out);\n\
    \        return out;\n    }\n    std::optional<Interval> first_overlap(Coord l,Coord\
    \ r) const{\n        auto a=overlaps(l,r,1);return a.empty()?std::nullopt:std::optional<Interval>(a.front());\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/IntervalOverlapIndex.hpp
  requiredBy:
  - tests/daily_version_bits_and_intervals.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/IntervalOverlapIndex.hpp
layout: document
title: "\u5897\u6E1B\u3059\u308B\u533A\u9593\u306E\u4EA4\u5DEE\u3092ID\u4ED8\u304D\
  \u3067\u5217\u6319"
---

座標を事前に知らない半開区間が追加・削除される。指定区間と正の長さで交わる区間を、ID付きで求める。

## API

- `IntervalOverlapIndex(seed)`：空状態から開始する。seed は省略可。
- `insert(l,r)`：非空の半開区間を追加し、入力発行順の $0$ 始まりの ID を返します。削除した ID は再利用しない。新規 ID を発行できなくなった場合は `std::length_error`。
  `erase(id)` は存在する ID を削除したときのみ真。`size()` は現在の区間数。
- `first_overlap(l,r)`：$[l,r)$ と正の長さで交わる左端・ID の辞書順で最初の区間。なければ `nullopt`。
- `overlaps(l,r,limit)`：交差する区間を最大 `limit` 件まで、左端・ID 順で返す。省略時は全件。
- 区間の情報は `{begin,end,id}`。同一座標の別区間も区別できる。照会境界の事前登録は不要。

端で触れるだけの区間は含めない。空の照会や `limit=0` は空列。ただし逆転した照会境界は `limit=0` でも例外。
  挿入は $l<r$、照会は $l\le r$ が必要で、違反時は `std::invalid_argument`。座標は `int64_t`。

## 計算量

有効区間数 $N$ で追加・削除は期待 $O(\log(N+2))$、実際に $K$ 件を返す照会は期待 $O((K+1)\log(N+2))$。空の照会区間や出力要求 0 は定数時間。
領域は $O(N)$（出力を除く）。乱数木が偏ると更新・照会とも最悪 $O(N)$。固定 seed を狙った操作列に対して均衡は保証しません。
