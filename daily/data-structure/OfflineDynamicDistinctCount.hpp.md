---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredFenwick2D.hpp
    title: "\u5EA7\u6A19\u3092\u4E8B\u524D\u767B\u9332\u3059\u308B\u758E\u306A2\u6B21\
      \u5143 Fenwick \u6728 (RegisteredFenwick2D)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_distinct_modulo_snapshots.cpp
    title: tests/daily_distinct_modulo_snapshots.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDynamicDistinctCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineDynamicDistinctCount.hpp
  bundledCode: "#line 2 \"daily/data-structure/OfflineDynamicDistinctCount.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDynamicDistinctCount.hpp.html\n\
    #line 2 \"daily/data-structure/RegisteredFenwick2D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredFenwick2D.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// T is an additive abelian group\
    \ with identity T{}.\ntemplate<class T>\nclass RegisteredFenwick2D {\npublic:\n\
    \    using Coord = long long;\n    using Point = std::pair<Coord,Coord>;\n\nprivate:\n\
    \    struct Node {\n        std::vector<Coord> ys;\n        std::vector<T> tree;\n\
    \    };\n    std::vector<Point> points;\n    std::vector<Coord> xs;\n    std::vector<Node>\
    \ nodes;\n\n    static std::size_t lowbit(std::size_t i) { return i & (0-i); }\n\
    \npublic:\n    explicit RegisteredFenwick2D(std::span<const Point> registered)\
    \ {\n        points.assign(registered.begin(),registered.end());\n        std::sort(points.begin(),points.end());\n\
    \        points.erase(std::unique(points.begin(),points.end()),points.end());\n\
    \        // Release input-duplicate capacity before keeping this table.\n    \
    \    std::vector<Point>(points).swap(points);\n        for (auto [x,y] : points)\n\
    \            if (xs.empty() || xs.back()!=x) xs.push_back(x);\n        nodes.resize(xs.size()+1);\n\
    \        auto by_y = points;\n        std::sort(by_y.begin(),by_y.end(),[](Point\
    \ a,Point b) {\n            return a.second<b.second;\n        });\n        for\
    \ (auto [x,y] : by_y) {\n            auto i = std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \            for (; i<nodes.size(); i+=lowbit(i)) {\n                auto& ys=nodes[i].ys;\n\
    \                if (ys.empty() || ys.back()!=y) ys.push_back(y);\n          \
    \  }\n        }\n        for (auto& node : nodes) node.tree.resize(node.ys.size()+1);\n\
    \    }\n\n    // Returns false without changing anything if this exact pair is\
    \ absent.\n    bool add(Coord x,Coord y,const T& delta) {\n        if (!std::binary_search(points.begin(),points.end(),Point{x,y}))\
    \ return false;\n        auto i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \        for (; i<nodes.size(); i+=lowbit(i)) {\n            auto& [ys,bit]=nodes[i];\n\
    \            auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin())+1;\n\
    \            for (; j<bit.size(); j+=lowbit(j)) bit[j]=bit[j]+delta;\n       \
    \ }\n        return true;\n    }\n\n    // Coordinates strictly below x and strictly\
    \ below y.\n    T prefix(Coord x,Coord y) const {\n        T sum{};\n        auto\
    \ i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin());\n       \
    \ for (; i; i-=lowbit(i)) {\n            const auto& [ys,bit]=nodes[i];\n    \
    \        auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());\n\
    \            for (; j; j-=lowbit(j)) sum=sum+bit[j];\n        }\n        return\
    \ sum;\n    }\n\n    T rectangle(Coord l,Coord r,Coord d,Coord u) const {\n  \
    \      if (l>=r || d>=u) return T{};\n        return (prefix(r,u)-prefix(l,u))-(prefix(r,d)-prefix(l,d));\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/data-structure/OfflineDynamicDistinctCount.hpp\"\
    \n#include <iterator>\n#include <map>\n#include <set>\n#include <stdexcept>\n\
    #line 10 \"daily/data-structure/OfflineDynamicDistinctCount.hpp\"\n#include <variant>\n\
    #line 12 \"daily/data-structure/OfflineDynamicDistinctCount.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Replace array cells and count different values in half-open\
    \ ranges.\ntemplate<class T>\nclass OfflineDynamicDistinctCount {\n    using Index=long\
    \ long;\n    struct Set { Index i; T value; };\n    struct Query { Index l,r;\
    \ };\n    struct Change { Index i,prev; int delta; };\n    using Point=std::pair<Index,Index>;\n\
    \    std::vector<T> initial_;\n    std::vector<std::variant<Set,Query>> events_;\n\
    \    Index n_;\n    std::size_t queries_=0;\n    void check(Index l,Index r) const\
    \ {\n        if (l<0 || l>r || r>n_) throw std::out_of_range(\"OfflineDynamicDistinctCount\
    \ range\");\n    }\npublic:\n    explicit OfflineDynamicDistinctCount(std::vector<T>\
    \ values):initial_(std::move(values)),n_(0) {\n        if (!std::in_range<Index>(initial_.size()))\
    \ throw std::length_error(\"array length\");\n        n_=static_cast<Index>(initial_.size());\n\
    \    }\n    void set(Index i,const T& value) {\n        if (i<0 || i>=n_) throw\
    \ std::out_of_range(\"OfflineDynamicDistinctCount index\");\n        events_.emplace_back(Set{i,value});\n\
    \    }\n    std::size_t query(Index l,Index r) {\n        check(l,r);\n      \
    \  events_.emplace_back(Query{l,r});\n        return queries_++;\n    }\n    std::vector<Index>\
    \ solve() const {\n        if (!queries_) return {};\n        std::vector<Point>\
    \ points;\n        std::vector<std::variant<Change,Query>> timeline;\n       \
    \ auto change=[&](Index i,Index prev,int d) {\n            if (d>0) points.emplace_back(i,prev);\n\
    \            timeline.emplace_back(Change{i,prev,d});\n        };\n        {\n\
    \            std::map<T,std::set<Index>> positions;\n            std::vector<typename\
    \ decltype(positions)::iterator> group;\n            group.reserve(initial_.size());\n\
    \            for (Index i=0;i<n_;++i) {\n                auto g=positions.try_emplace(initial_[i]).first;\n\
    \                auto& p=g->second;\n                change(i,p.empty()?-1:*p.rbegin(),1);\n\
    \                p.emplace_hint(p.end(),i);\n                group.push_back(g);\n\
    \            }\n            for (const auto& e:events_) {\n                if\
    \ (const auto* q=std::get_if<Query>(&e)) { timeline.emplace_back(*q); continue;\
    \ }\n                const auto& [i,value]=std::get<Set>(e);\n               \
    \ auto from=group[i];\n                auto to=positions.try_emplace(value).first;\n\
    \                if (from==to) continue;\n                auto& old=from->second;\n\
    \                auto it=old.find(i),next=std::next(it);\n                Index\
    \ prev=it==old.begin()?-1:*std::prev(it);\n                change(i,prev,-1);\n\
    \                if (next!=old.end()) { change(*next,i,-1); change(*next,prev,1);\
    \ }\n                old.erase(it);\n                if (old.empty()) positions.erase(from);\n\
    \                auto& dst=to->second;\n                next=dst.lower_bound(i);\n\
    \                prev=next==dst.begin()?-1:*std::prev(next);\n               \
    \ if (next!=dst.end()) { change(*next,prev,-1); change(*next,i,1); }\n       \
    \         change(i,prev,1);\n                dst.emplace_hint(next,i);\n     \
    \           group[i]=to;\n            }\n        }\n        RegisteredFenwick2D<Index>\
    \ bit(points);\n        std::vector<Point>().swap(points);\n        std::vector<Index>\
    \ ans;\n        ans.reserve(queries_);\n        for (const auto& e:timeline)\n\
    \            if (const auto* p=std::get_if<Change>(&e)) bit.add(p->i,p->prev,p->delta);\n\
    \            else {\n                const auto [l,r]=std::get<Query>(e);\n  \
    \              ans.push_back(bit.rectangle(l,r,-1,l));\n            }\n      \
    \  return ans;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineDynamicDistinctCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDynamicDistinctCount.hpp.html\n\
    #include \"RegisteredFenwick2D.hpp\"\n#include <cstddef>\n#include <iterator>\n\
    #include <map>\n#include <set>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <variant>\n#include <vector>\n\nnamespace eez::daily {\n\n// Replace array cells\
    \ and count different values in half-open ranges.\ntemplate<class T>\nclass OfflineDynamicDistinctCount\
    \ {\n    using Index=long long;\n    struct Set { Index i; T value; };\n    struct\
    \ Query { Index l,r; };\n    struct Change { Index i,prev; int delta; };\n   \
    \ using Point=std::pair<Index,Index>;\n    std::vector<T> initial_;\n    std::vector<std::variant<Set,Query>>\
    \ events_;\n    Index n_;\n    std::size_t queries_=0;\n    void check(Index l,Index\
    \ r) const {\n        if (l<0 || l>r || r>n_) throw std::out_of_range(\"OfflineDynamicDistinctCount\
    \ range\");\n    }\npublic:\n    explicit OfflineDynamicDistinctCount(std::vector<T>\
    \ values):initial_(std::move(values)),n_(0) {\n        if (!std::in_range<Index>(initial_.size()))\
    \ throw std::length_error(\"array length\");\n        n_=static_cast<Index>(initial_.size());\n\
    \    }\n    void set(Index i,const T& value) {\n        if (i<0 || i>=n_) throw\
    \ std::out_of_range(\"OfflineDynamicDistinctCount index\");\n        events_.emplace_back(Set{i,value});\n\
    \    }\n    std::size_t query(Index l,Index r) {\n        check(l,r);\n      \
    \  events_.emplace_back(Query{l,r});\n        return queries_++;\n    }\n    std::vector<Index>\
    \ solve() const {\n        if (!queries_) return {};\n        std::vector<Point>\
    \ points;\n        std::vector<std::variant<Change,Query>> timeline;\n       \
    \ auto change=[&](Index i,Index prev,int d) {\n            if (d>0) points.emplace_back(i,prev);\n\
    \            timeline.emplace_back(Change{i,prev,d});\n        };\n        {\n\
    \            std::map<T,std::set<Index>> positions;\n            std::vector<typename\
    \ decltype(positions)::iterator> group;\n            group.reserve(initial_.size());\n\
    \            for (Index i=0;i<n_;++i) {\n                auto g=positions.try_emplace(initial_[i]).first;\n\
    \                auto& p=g->second;\n                change(i,p.empty()?-1:*p.rbegin(),1);\n\
    \                p.emplace_hint(p.end(),i);\n                group.push_back(g);\n\
    \            }\n            for (const auto& e:events_) {\n                if\
    \ (const auto* q=std::get_if<Query>(&e)) { timeline.emplace_back(*q); continue;\
    \ }\n                const auto& [i,value]=std::get<Set>(e);\n               \
    \ auto from=group[i];\n                auto to=positions.try_emplace(value).first;\n\
    \                if (from==to) continue;\n                auto& old=from->second;\n\
    \                auto it=old.find(i),next=std::next(it);\n                Index\
    \ prev=it==old.begin()?-1:*std::prev(it);\n                change(i,prev,-1);\n\
    \                if (next!=old.end()) { change(*next,i,-1); change(*next,prev,1);\
    \ }\n                old.erase(it);\n                if (old.empty()) positions.erase(from);\n\
    \                auto& dst=to->second;\n                next=dst.lower_bound(i);\n\
    \                prev=next==dst.begin()?-1:*std::prev(next);\n               \
    \ if (next!=dst.end()) { change(*next,prev,-1); change(*next,i,1); }\n       \
    \         change(i,prev,1);\n                dst.emplace_hint(next,i);\n     \
    \           group[i]=to;\n            }\n        }\n        RegisteredFenwick2D<Index>\
    \ bit(points);\n        std::vector<Point>().swap(points);\n        std::vector<Index>\
    \ ans;\n        ans.reserve(queries_);\n        for (const auto& e:timeline)\n\
    \            if (const auto* p=std::get_if<Change>(&e)) bit.add(p->i,p->prev,p->delta);\n\
    \            else {\n                const auto [l,r]=std::get<Query>(e);\n  \
    \              ans.push_back(bit.rectangle(l,r,-1,l));\n            }\n      \
    \  return ans;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/RegisteredFenwick2D.hpp
  isVerificationFile: false
  path: daily/data-structure/OfflineDynamicDistinctCount.hpp
  requiredBy:
  - tests/daily_distinct_modulo_snapshots.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/OfflineDynamicDistinctCount.hpp
layout: document
title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u533A\u9593\u5185\u7570\u306A\u308B\u5024\
  \u306E\u500B\u6570"
---

初期の値の列と点代入・区間照会の列が与えられる。
各照会時点で、指定区間 $[l,r)$ に現れる異なる値の個数を求める。

## API

- `OfflineDynamicDistinctCount<T>(a)`：初期列を渡します。`T` はコピーでき、`<` が狭義弱順序であること。
  比較関数を個別に渡す API はありません。
- `set(i,x)`：点代入を登録する。
- `query(l,r)`：区間照会を登録し、後で答えを取り出すための $0$ 始まりの番号を返します。この時点では答えを計算しません。
- `solve()`：登録済みの操作を初期列から処理し、照会の答えを登録順の `vector<long long>` で返します。
  操作を消費しないので再実行もできますが、そのたびに初期状態から計算し直します。

オフライン処理。比較上同値の値は同じ種類と数える。空区間の答えは $0$。逆順・範囲外の位置や区間を登録すると `std::out_of_range`。
各値が区間に最初に現れる位置だけを数える。
具体的には、位置 $i\in[l,r)$ の直前の同値出現位置が $l$ 未満であることを
二次元 Fenwick 木の矩形和で判定する。
更新がない問題では `OfflineDistinctCount` の方が軽い。

## 計算量

初期値の個数を $N$、全操作数を $Q$ とする。
全体で $O((N+Q)\log^2(N+Q+2))$ 時間、
$O((N+Q)\log(N+Q+2))$ 領域（値の比較・コピーが定数時間の場合）。
