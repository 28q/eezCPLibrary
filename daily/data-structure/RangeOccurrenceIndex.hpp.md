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
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RangeOccurrenceIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeOccurrenceIndex.hpp
  bundledCode: "#line 2 \"daily/data-structure/RangeOccurrenceIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeOccurrenceIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// One flat posting list per comparator-equivalence\
    \ class.\ntemplate<class T,class Compare=std::less<T>>\nclass RangeOccurrenceIndex\
    \ {\npublic:\n    using Index=std::size_t;\nprivate:\n    struct Entry { T key;\
    \ Index start; };\n    [[no_unique_address]] Compare compare_;\n    std::vector<Entry>\
    \ classes_;\n    std::vector<Index> positions_;\n    bool same(const T& a,const\
    \ T& b) const { return !compare_(a,b) && !compare_(b,a); }\n    std::span<const\
    \ Index> list(const T& key) const {\n        auto it=std::lower_bound(classes_.begin(),classes_.end(),key,\n\
    \                                 [&](const auto& e,const T& x){ return compare_(e.key,x);\
    \ });\n        if (it==classes_.end() || compare_(key,it->key)) return {};\n \
    \       auto next=it+1;\n        auto end=next==classes_.end()?positions_.size():next->start;\n\
    \        return std::span<const Index>(positions_).subspan(it->start,end-it->start);\n\
    \    }\npublic:\n    explicit RangeOccurrenceIndex(std::span<const T> a,Compare\
    \ cmp=Compare{}):compare_(std::move(cmp)) {\n        if (!std::in_range<std::ptrdiff_t>(a.size()))\
    \ throw std::length_error(\"occurrence array length\");\n        positions_.resize(a.size());\n\
    \        std::iota(positions_.begin(),positions_.end(),Index{0});\n        std::sort(positions_.begin(),positions_.end(),[&](Index\
    \ i,Index j) {\n            if (compare_(a[i],a[j])) return true;\n          \
    \  if (compare_(a[j],a[i])) return false;\n            return i<j;\n        });\n\
    \        for (Index i=0;i<positions_.size();++i) {\n            const auto& x=a[positions_[i]];\n\
    \            if (classes_.empty() || !same(classes_.back().key,x)) classes_.push_back({x,i});\n\
    \        }\n    }\n    Index size() const { return positions_.size(); }\n    Index\
    \ distinct() const { return classes_.size(); }\n    // View references this object\
    \ and remains valid until it is destroyed or moved.\n    std::span<const Index>\
    \ positions(Index l,Index r,const T& key) const & {\n        if (l>r || r>size())\
    \ throw std::out_of_range(\"occurrence interval\");\n        auto p=list(key);\n\
    \        if (p.empty()) return {};\n        auto a=std::lower_bound(p.begin(),p.end(),l);\n\
    \        auto b=std::lower_bound(a,p.end(),r);\n        return {a,b};\n    }\n\
    \    std::span<const Index> positions(Index,Index,const T&) const &&=delete;\n\
    \    Index count(Index l,Index r,const T& key) const { return positions(l,r,key).size();\
    \ }\n    std::optional<Index> kth(Index l,Index r,const T& key,Index k) const\
    \ {\n        auto p=positions(l,r,key);\n        return k<p.size()?std::optional<Index>(p[k]):std::nullopt;\n\
    \    }\n    std::optional<Index> next(Index l,const T& key) const { return kth(l,size(),key,0);\
    \ }\n    std::optional<Index> previous(Index r,const T& key) const {\n       \
    \ auto p=positions(0,r,key);\n        return p.empty()?std::nullopt:std::optional<Index>(p.back());\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeOccurrenceIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RangeOccurrenceIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// One flat posting list per comparator-equivalence\
    \ class.\ntemplate<class T,class Compare=std::less<T>>\nclass RangeOccurrenceIndex\
    \ {\npublic:\n    using Index=std::size_t;\nprivate:\n    struct Entry { T key;\
    \ Index start; };\n    [[no_unique_address]] Compare compare_;\n    std::vector<Entry>\
    \ classes_;\n    std::vector<Index> positions_;\n    bool same(const T& a,const\
    \ T& b) const { return !compare_(a,b) && !compare_(b,a); }\n    std::span<const\
    \ Index> list(const T& key) const {\n        auto it=std::lower_bound(classes_.begin(),classes_.end(),key,\n\
    \                                 [&](const auto& e,const T& x){ return compare_(e.key,x);\
    \ });\n        if (it==classes_.end() || compare_(key,it->key)) return {};\n \
    \       auto next=it+1;\n        auto end=next==classes_.end()?positions_.size():next->start;\n\
    \        return std::span<const Index>(positions_).subspan(it->start,end-it->start);\n\
    \    }\npublic:\n    explicit RangeOccurrenceIndex(std::span<const T> a,Compare\
    \ cmp=Compare{}):compare_(std::move(cmp)) {\n        if (!std::in_range<std::ptrdiff_t>(a.size()))\
    \ throw std::length_error(\"occurrence array length\");\n        positions_.resize(a.size());\n\
    \        std::iota(positions_.begin(),positions_.end(),Index{0});\n        std::sort(positions_.begin(),positions_.end(),[&](Index\
    \ i,Index j) {\n            if (compare_(a[i],a[j])) return true;\n          \
    \  if (compare_(a[j],a[i])) return false;\n            return i<j;\n        });\n\
    \        for (Index i=0;i<positions_.size();++i) {\n            const auto& x=a[positions_[i]];\n\
    \            if (classes_.empty() || !same(classes_.back().key,x)) classes_.push_back({x,i});\n\
    \        }\n    }\n    Index size() const { return positions_.size(); }\n    Index\
    \ distinct() const { return classes_.size(); }\n    // View references this object\
    \ and remains valid until it is destroyed or moved.\n    std::span<const Index>\
    \ positions(Index l,Index r,const T& key) const & {\n        if (l>r || r>size())\
    \ throw std::out_of_range(\"occurrence interval\");\n        auto p=list(key);\n\
    \        if (p.empty()) return {};\n        auto a=std::lower_bound(p.begin(),p.end(),l);\n\
    \        auto b=std::lower_bound(a,p.end(),r);\n        return {a,b};\n    }\n\
    \    std::span<const Index> positions(Index,Index,const T&) const &&=delete;\n\
    \    Index count(Index l,Index r,const T& key) const { return positions(l,r,key).size();\
    \ }\n    std::optional<Index> kth(Index l,Index r,const T& key,Index k) const\
    \ {\n        auto p=positions(l,r,key);\n        return k<p.size()?std::optional<Index>(p[k]):std::nullopt;\n\
    \    }\n    std::optional<Index> next(Index l,const T& key) const { return kth(l,size(),key,0);\
    \ }\n    std::optional<Index> previous(Index r,const T& key) const {\n       \
    \ auto p=positions(0,r,key);\n        return p.empty()?std::nullopt:std::optional<Index>(p.back());\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/RangeOccurrenceIndex.hpp
  requiredBy:
  - tests/daily_ranked_coverage_and_gaps.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RangeOccurrenceIndex.hpp
layout: document
title: "\u6307\u5B9A\u5024\u304C\u73FE\u308C\u308B\u4F4D\u7F6E\u306E\u533A\u9593\u7167\
  \u4F1A"
---

固定された値の列と、区間 $[l,r)$ および照会する値 $x$ が与えられる。
その区間に $x$ が現れる位置の個数や、指定順番の位置を求める。

## API

- `RangeOccurrenceIndex<T,Compare>(a,cmp)`：`span<const T>` の値を、狭義弱順序の比較で同値類に分けます。
- `positions(l,r,x)`：区間の出現位置を昇順の `span` で返す。値がない場合は空。
- `count(l,r,x)` / `kth(l,r,x,k)`：出現数 / $0$ 始まりの $k$ 番目の出現位置。
  `kth`、`next`、`previous` は該当位置がなければ `nullopt`。
- `next(l,x)` / `previous(r,x)`：列全体の位置 $l$ 以上の最初 / 位置 $r$ 未満の最後。
  それぞれ `next(size(),x)`、`previous(0,x)` も有効で、結果はなしです。
- `size()`、`distinct()`：列の長さ、同値類の数。

照会は値の大小範囲ではなく、指定した値と同値のものだけが対象。
返されたビューは位置をコピーしません。インデックス本体の破棄・移動・代入後には使用できず、一時オブジェクトからも取得できません。
添字区間は $0\le l\le r\le N$。逆転や範囲外は `std::out_of_range`。順位 $k$ が出現数以上でも例外にはならない。
更新なし。固定列を使った次の出現位置探索や、色ごとの位置列の取得に使える。

## 計算量

$N$ 要素、$D$ 個の異なる値、照会値の全体出現数 $F$ に対して
構築 $O(N\log N)$、領域 $O(N)$、各照会 $O(1+\log(D+1)+\log(F+1))$。$N\le1$ の構築は定数時間。空区間でも値の検索は行う。
ビューを作った後の添字アクセスは $O(1)$、$K$ 要素の列挙は $O(K)$。
値の比較・コピーは定数時間とする。
