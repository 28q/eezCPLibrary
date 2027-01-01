---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/SingletonBearingWindowCounts.hpp
    title: "\u4E00\u5EA6\u3060\u3051\u73FE\u308C\u308B\u5024\u3092\u6301\u3064\u533A\
      \u9593\u3092\u53F3\u7AEF\u5225\u306B\u6570\u3048\u308B"
  - icon: ':warning:'
    path: tests/daily_coverage_and_multisets.cpp
    title: tests/daily_coverage_and_multisets.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_54.cpp
    title: tests/sequence_transforms/range2_54.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalCoverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IntervalCoverage.hpp
  bundledCode: "#line 2 \"daily/data-structure/IntervalCoverage.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalCoverage.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<std::integral\
    \ Int>\nrequires (!std::is_same_v<Int, bool> && std::is_same_v<Int, std::remove_cv_t<Int>>\
    \ && sizeof(Int) <= sizeof(std::uint64_t))\nclass IntervalCoverage {\n    using\
    \ Count = std::uint64_t;\n    struct Node { Count cover = 0, peak = 0, length\
    \ = 0; };\n    std::vector<Int> xs_;\n    std::vector<Node> tree_;\n    std::map<std::pair<std::size_t,std::size_t>,Count>\
    \ intervals_;\n    Count size_ = 0;\n\n    std::size_t segments() const { return\
    \ xs_.empty() ? 0 : xs_.size()-1; }\n    std::size_t id(Int x) const {\n     \
    \   auto it = std::lower_bound(xs_.begin(),xs_.end(),x);\n        if (it == xs_.end()\
    \ || *it != x) throw std::out_of_range(\"unregistered interval endpoint\");\n\
    \        return it-xs_.begin();\n    }\n\n    void update(std::size_t i,std::size_t\
    \ l,std::size_t r,std::size_t ql,std::size_t qr,bool add) {\n        auto& here\
    \ = tree_[i];\n        if (ql <= l && r <= qr) {\n            if (add) ++here.cover;\
    \ else --here.cover;\n        } else {\n            auto m = l+(r-l)/2;\n    \
    \        if (ql < m) update(2*i,l,m,ql,qr,add);\n            if (m < qr) update(2*i+1,m,r,ql,qr,add);\n\
    \        }\n        here.peak = here.cover;\n        if (r-l > 1) here.peak +=\
    \ std::max(tree_[2*i].peak,tree_[2*i+1].peak);\n        here.length = here.cover\
    \ ? Count(xs_[r])-Count(xs_[l]) : 0;\n        if (!here.cover && r-l > 1) here.length\
    \ = tree_[2*i].length+tree_[2*i+1].length;\n    }\n\npublic:\n    explicit IntervalCoverage(std::vector<Int>\
    \ endpoints) : xs_(std::move(endpoints)) {\n        std::sort(xs_.begin(),xs_.end());\n\
    \        xs_.erase(std::unique(xs_.begin(),xs_.end()),xs_.end());\n        if\
    \ (segments() > tree_.max_size()/4) throw std::length_error(\"too many intervals\"\
    );\n        tree_.resize(segments() ? 4*segments() : 2);\n    }\n\n    Count size()\
    \ const { return size_; }\n    Count union_length() const { return tree_[1].length;\
    \ }\n    Count max_overlap() const { return tree_[1].peak; }\n\n    void insert(Int\
    \ l,Int r) {\n        if (r < l) throw std::invalid_argument(\"reversed interval\"\
    );\n        if (l == r) return;\n        if (size_ == std::numeric_limits<Count>::max())\
    \ throw std::overflow_error(\"too many intervals\");\n        auto a=id(l), b=id(r);\n\
    \        ++intervals_[{a,b}]; ++size_;\n        update(1,0,segments(),a,b,true);\n\
    \    }\n\n    bool erase_one(Int l,Int r) {\n        if (r < l) throw std::invalid_argument(\"\
    reversed interval\");\n        if (l == r) return false;\n        auto a=id(l),\
    \ b=id(r);\n        auto it=intervals_.find({a,b});\n        if (it==intervals_.end())\
    \ return false;\n        if (--it->second==0) intervals_.erase(it);\n        --size_;\n\
    \        update(1,0,segments(),a,b,false);\n        return true;\n    }\n\n  \
    \  Count coverage(Int x) const {\n        if (xs_.empty() || x<xs_.front() ||\
    \ x>=xs_.back()) return 0;\n        const auto p=std::size_t(std::upper_bound(xs_.begin(),xs_.end(),x)-xs_.begin()-1);\n\
    \        std::size_t i=1,l=0,r=segments();\n        Count count=0;\n        for\
    \ (;;) {\n            count+=tree_[i].cover;\n            if (r-l==1) return count;\n\
    \            const auto m=l+(r-l)/2;\n            if (p<m) { i*=2; r=m; }\n  \
    \          else { i=2*i+1; l=m; }\n        }\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IntervalCoverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalCoverage.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <stdexcept>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<std::integral\
    \ Int>\nrequires (!std::is_same_v<Int, bool> && std::is_same_v<Int, std::remove_cv_t<Int>>\
    \ && sizeof(Int) <= sizeof(std::uint64_t))\nclass IntervalCoverage {\n    using\
    \ Count = std::uint64_t;\n    struct Node { Count cover = 0, peak = 0, length\
    \ = 0; };\n    std::vector<Int> xs_;\n    std::vector<Node> tree_;\n    std::map<std::pair<std::size_t,std::size_t>,Count>\
    \ intervals_;\n    Count size_ = 0;\n\n    std::size_t segments() const { return\
    \ xs_.empty() ? 0 : xs_.size()-1; }\n    std::size_t id(Int x) const {\n     \
    \   auto it = std::lower_bound(xs_.begin(),xs_.end(),x);\n        if (it == xs_.end()\
    \ || *it != x) throw std::out_of_range(\"unregistered interval endpoint\");\n\
    \        return it-xs_.begin();\n    }\n\n    void update(std::size_t i,std::size_t\
    \ l,std::size_t r,std::size_t ql,std::size_t qr,bool add) {\n        auto& here\
    \ = tree_[i];\n        if (ql <= l && r <= qr) {\n            if (add) ++here.cover;\
    \ else --here.cover;\n        } else {\n            auto m = l+(r-l)/2;\n    \
    \        if (ql < m) update(2*i,l,m,ql,qr,add);\n            if (m < qr) update(2*i+1,m,r,ql,qr,add);\n\
    \        }\n        here.peak = here.cover;\n        if (r-l > 1) here.peak +=\
    \ std::max(tree_[2*i].peak,tree_[2*i+1].peak);\n        here.length = here.cover\
    \ ? Count(xs_[r])-Count(xs_[l]) : 0;\n        if (!here.cover && r-l > 1) here.length\
    \ = tree_[2*i].length+tree_[2*i+1].length;\n    }\n\npublic:\n    explicit IntervalCoverage(std::vector<Int>\
    \ endpoints) : xs_(std::move(endpoints)) {\n        std::sort(xs_.begin(),xs_.end());\n\
    \        xs_.erase(std::unique(xs_.begin(),xs_.end()),xs_.end());\n        if\
    \ (segments() > tree_.max_size()/4) throw std::length_error(\"too many intervals\"\
    );\n        tree_.resize(segments() ? 4*segments() : 2);\n    }\n\n    Count size()\
    \ const { return size_; }\n    Count union_length() const { return tree_[1].length;\
    \ }\n    Count max_overlap() const { return tree_[1].peak; }\n\n    void insert(Int\
    \ l,Int r) {\n        if (r < l) throw std::invalid_argument(\"reversed interval\"\
    );\n        if (l == r) return;\n        if (size_ == std::numeric_limits<Count>::max())\
    \ throw std::overflow_error(\"too many intervals\");\n        auto a=id(l), b=id(r);\n\
    \        ++intervals_[{a,b}]; ++size_;\n        update(1,0,segments(),a,b,true);\n\
    \    }\n\n    bool erase_one(Int l,Int r) {\n        if (r < l) throw std::invalid_argument(\"\
    reversed interval\");\n        if (l == r) return false;\n        auto a=id(l),\
    \ b=id(r);\n        auto it=intervals_.find({a,b});\n        if (it==intervals_.end())\
    \ return false;\n        if (--it->second==0) intervals_.erase(it);\n        --size_;\n\
    \        update(1,0,segments(),a,b,false);\n        return true;\n    }\n\n  \
    \  Count coverage(Int x) const {\n        if (xs_.empty() || x<xs_.front() ||\
    \ x>=xs_.back()) return 0;\n        const auto p=std::size_t(std::upper_bound(xs_.begin(),xs_.end(),x)-xs_.begin()-1);\n\
    \        std::size_t i=1,l=0,r=segments();\n        Count count=0;\n        for\
    \ (;;) {\n            count+=tree_[i].cover;\n            if (r-l==1) return count;\n\
    \            const auto m=l+(r-l)/2;\n            if (p<m) { i*=2; r=m; }\n  \
    \          else { i=2*i+1; l=m; }\n        }\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/IntervalCoverage.hpp
  requiredBy:
  - tests/sequence_transforms/range2_54.cpp
  - tests/daily_coverage_and_multisets.cpp
  - daily/algorithm/SingletonBearingWindowCounts.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/IntervalCoverage.hpp
layout: document
title: "\u52D5\u7684\u533A\u9593\u88AB\u8986\uFF08\u9577\u3055\u30FB\u6700\u5927\u91CD\
  \u306A\u308A\u30FB\u70B9\u88AB\u8986\uFF09"
---

整数座標上で、半開区間 $[l,r)$ の追加・削除が与えられる。
各操作後に、少なくとも一つの区間に含まれる範囲の長さ、最大重なり数、または指定点を覆う区間の個数を求める。

## API

- `IntervalCoverage(endpoints)`：更新で使う境界の候補を登録する。入力順は任意で、重複は一つにまとめる。座標型は cv 修飾のない 64 ビット以下の整数型（`bool` を除く）。
- `insert(l,r)` / `erase_one(l,r)`：区間を一つ追加・削除。削除には追加と同じ端点の組が必要です。
  重複して追加すると重なり数が増え、削除では一件だけ減ります。非空の削除区間の両端が登録済みでも、その組をまだ追加していなければ `false`。
- `union_length()`：和集合の長さ。`max_overlap()`：最大重なり数。`size()`：重複込みの区間数。
- `coverage(x)`：点を覆う区間数。照会点の登録は不要。被覆は半開区間なので右端は含まない。登録した最小境界未満・最大境界以上は $0$。
  空区間の追加は無視し、削除は `false`。この場合、端点は未登録でもよい。

長さと個数は `uint64_t`。符号付き64ビット座標の両極端の差も表せます。
$l>r$ は `std::invalid_argument`、非空区間の未登録端点は `std::out_of_range`。
非空区間の追加で総件数が `UINT64_MAX` を超える場合は `std::overflow_error`。

## 計算量

入力境界数 $P$（重複込み）、異なる登録境界数 $C$、異なる現在の区間数 $I$ とする。構築 $O(P\log P)$、非空更新 $O(\log(C+I+2))$、点照会 $O(\log(C+2))$、全体照会 $O(1)$、領域 $O(P+I)$。$P\le1$ の前計算は定数時間。
