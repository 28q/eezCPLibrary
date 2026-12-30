---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_subarray_multiplicity_totals.cpp
    title: tests/daily_dynamic_subarray_multiplicity_totals.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <initializer_list>\n#include <iterator>\n#include <limits>\n#include\
    \ <map>\n#include <set>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass DynamicSubarrayMultiplicityTotals {\npublic:\n\
    \    using Key = std::int64_t;\n    using Count = std::uint64_t;\n\nprivate:\n\
    \    using Positions = std::set<std::size_t>;\n    struct Group {\n        Positions\
    \ positions;\n        std::vector<Count> totals;\n        explicit Group(std::size_t\
    \ k) : totals(k) {}\n    };\n    std::vector<Key> values_;\n    std::size_t k_;\n\
    \    std::map<Key,Group> groups_;\n    std::vector<Count> totals_,before_,after_;\n\
    \n    static std::size_t check_size(std::size_t n,std::size_t k) {\n        if\
    \ (!k) throw std::invalid_argument(\"subarray multiplicity limit\");\n       \
    \ constexpr auto max = std::numeric_limits<Count>::max();\n        if (n > max-2\
    \ || n == std::numeric_limits<std::size_t>::max())\n            throw std::length_error(\"\
    subarray multiplicity size\");\n        std::array<Count,3> factors{Count(n),Count(n)+1,Count(n)+2};\n\
    \        for (Count d : {Count{2},Count{3}}) {\n            for (auto& x : factors)\
    \ if (x%d == 0) { x /= d; break; }\n        }\n        Count size = 1;\n     \
    \   for (auto x : factors) {\n            if (x && size > max/x) throw std::length_error(\"\
    subarray multiplicity total\");\n            size *= x;\n        }\n        return\
    \ k;\n    }\n    void validate(std::size_t t,bool exact) const {\n        if (t\
    \ == 0 || t > k_ || (exact && t == k_))\n            throw std::out_of_range(\"\
    subarray multiplicity threshold\");\n    }\n    void anchor(const Positions& a,Positions::const_iterator\
    \ i,std::vector<Count>& sums) const {\n        const auto previous = i == a.begin()\
    \ ? 0 : *std::prev(i);\n        const Count left_choices = *i-previous;\n    \
    \    for (std::size_t t = 0; t < k_ && i != a.end(); ++t,++i)\n            sums[t]\
    \ += left_choices*(size()+1-*i);\n    }\n    void neighborhood(const Positions&\
    \ a,std::size_t p,std::vector<Count>& out) const {\n        std::fill(out.begin(),out.end(),0);\n\
    \        auto begin = a.lower_bound(p), end = a.upper_bound(p);\n        // The\
    \ first successor is affected because its preceding occurrence may change.\n \
    \       if (end != a.end()) ++end;\n        for (std::size_t t = 1; t < k_ &&\
    \ begin != a.begin(); ++t) --begin;\n        for (auto i = begin; i != end; ++i)\
    \ anchor(a,i,out);\n    }\n    void apply(Group& g) {\n        for (std::size_t\
    \ t = 0; t < k_; ++t) {\n            // Modulo arithmetic also permits the transient\
    \ state while moving an occurrence.\n            const auto d = after_[t]-before_[t];\n\
    \            g.totals[t] += d;\n            totals_[t] += d;\n        }\n    }\n\
    \    void insert(Key x,std::size_t p) {\n        auto [it,created] = groups_.try_emplace(x,k_);\n\
    \        auto& g = it->second;\n        neighborhood(g.positions,p,before_);\n\
    \        try { g.positions.insert(p); }\n        catch (...) { if (created) groups_.erase(it);\
    \ throw; }\n        neighborhood(g.positions,p,after_);\n        apply(g);\n \
    \   }\n    void remove(Key x,std::size_t p) {\n        const auto it = groups_.find(x);\n\
    \        auto& g = it->second;\n        neighborhood(g.positions,p,before_);\n\
    \        g.positions.erase(p);\n        neighborhood(g.positions,p,after_);\n\
    \        apply(g);\n        if (g.positions.empty()) groups_.erase(it);\n    }\n\
    \npublic:\n    explicit DynamicSubarrayMultiplicityTotals(std::vector<Key> values,std::size_t\
    \ max_threshold = 2)\n        : values_(std::move(values)),k_(check_size(values_.size(),max_threshold)),\n\
    \          totals_(k_),before_(k_),after_(k_) {\n        for (std::size_t i =\
    \ 0; i < size(); ++i)\n            groups_.try_emplace(values_[i],k_).first->second.positions.insert(i+1);\n\
    \        for (auto& [_,g] : groups_) {\n            for (auto i = g.positions.begin();\
    \ i != g.positions.end(); ++i) anchor(g.positions,i,g.totals);\n            for\
    \ (std::size_t t = 0; t < k_; ++t) totals_[t] += g.totals[t];\n        }\n   \
    \ }\n    std::size_t size() const { return values_.size(); }\n    std::size_t\
    \ max_threshold() const { return k_; }\n    Key get(std::size_t i) const { return\
    \ values_.at(i); }\n\n    void set(std::size_t i,Key key) {\n        auto& old\
    \ = values_.at(i);\n        if (old == key) return;\n        insert(key,i+1);\n\
    \        remove(old,i+1);\n        old = key;\n    }\n    Count at_least(std::size_t\
    \ t) const {\n        validate(t,false);\n        return totals_[t-1];\n    }\n\
    \    Count at_least(Key key,std::size_t t) const {\n        validate(t,false);\n\
    \        const auto it = groups_.find(key);\n        return it == groups_.end()\
    \ ? 0 : it->second.totals[t-1];\n    }\n    Count exactly(std::size_t t) const\
    \ {\n        validate(t,true);\n        return totals_[t-1]-totals_[t];\n    }\n\
    \    Count exactly(Key key,std::size_t t) const {\n        validate(t,true);\n\
    \        const auto it = groups_.find(key);\n        return it == groups_.end()\
    \ ? 0 : it->second.totals[t-1]-it->second.totals[t];\n    }\n};\n\n}  // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <initializer_list>\n#include <iterator>\n#include <limits>\n#include\
    \ <map>\n#include <set>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass DynamicSubarrayMultiplicityTotals {\npublic:\n\
    \    using Key = std::int64_t;\n    using Count = std::uint64_t;\n\nprivate:\n\
    \    using Positions = std::set<std::size_t>;\n    struct Group {\n        Positions\
    \ positions;\n        std::vector<Count> totals;\n        explicit Group(std::size_t\
    \ k) : totals(k) {}\n    };\n    std::vector<Key> values_;\n    std::size_t k_;\n\
    \    std::map<Key,Group> groups_;\n    std::vector<Count> totals_,before_,after_;\n\
    \n    static std::size_t check_size(std::size_t n,std::size_t k) {\n        if\
    \ (!k) throw std::invalid_argument(\"subarray multiplicity limit\");\n       \
    \ constexpr auto max = std::numeric_limits<Count>::max();\n        if (n > max-2\
    \ || n == std::numeric_limits<std::size_t>::max())\n            throw std::length_error(\"\
    subarray multiplicity size\");\n        std::array<Count,3> factors{Count(n),Count(n)+1,Count(n)+2};\n\
    \        for (Count d : {Count{2},Count{3}}) {\n            for (auto& x : factors)\
    \ if (x%d == 0) { x /= d; break; }\n        }\n        Count size = 1;\n     \
    \   for (auto x : factors) {\n            if (x && size > max/x) throw std::length_error(\"\
    subarray multiplicity total\");\n            size *= x;\n        }\n        return\
    \ k;\n    }\n    void validate(std::size_t t,bool exact) const {\n        if (t\
    \ == 0 || t > k_ || (exact && t == k_))\n            throw std::out_of_range(\"\
    subarray multiplicity threshold\");\n    }\n    void anchor(const Positions& a,Positions::const_iterator\
    \ i,std::vector<Count>& sums) const {\n        const auto previous = i == a.begin()\
    \ ? 0 : *std::prev(i);\n        const Count left_choices = *i-previous;\n    \
    \    for (std::size_t t = 0; t < k_ && i != a.end(); ++t,++i)\n            sums[t]\
    \ += left_choices*(size()+1-*i);\n    }\n    void neighborhood(const Positions&\
    \ a,std::size_t p,std::vector<Count>& out) const {\n        std::fill(out.begin(),out.end(),0);\n\
    \        auto begin = a.lower_bound(p), end = a.upper_bound(p);\n        // The\
    \ first successor is affected because its preceding occurrence may change.\n \
    \       if (end != a.end()) ++end;\n        for (std::size_t t = 1; t < k_ &&\
    \ begin != a.begin(); ++t) --begin;\n        for (auto i = begin; i != end; ++i)\
    \ anchor(a,i,out);\n    }\n    void apply(Group& g) {\n        for (std::size_t\
    \ t = 0; t < k_; ++t) {\n            // Modulo arithmetic also permits the transient\
    \ state while moving an occurrence.\n            const auto d = after_[t]-before_[t];\n\
    \            g.totals[t] += d;\n            totals_[t] += d;\n        }\n    }\n\
    \    void insert(Key x,std::size_t p) {\n        auto [it,created] = groups_.try_emplace(x,k_);\n\
    \        auto& g = it->second;\n        neighborhood(g.positions,p,before_);\n\
    \        try { g.positions.insert(p); }\n        catch (...) { if (created) groups_.erase(it);\
    \ throw; }\n        neighborhood(g.positions,p,after_);\n        apply(g);\n \
    \   }\n    void remove(Key x,std::size_t p) {\n        const auto it = groups_.find(x);\n\
    \        auto& g = it->second;\n        neighborhood(g.positions,p,before_);\n\
    \        g.positions.erase(p);\n        neighborhood(g.positions,p,after_);\n\
    \        apply(g);\n        if (g.positions.empty()) groups_.erase(it);\n    }\n\
    \npublic:\n    explicit DynamicSubarrayMultiplicityTotals(std::vector<Key> values,std::size_t\
    \ max_threshold = 2)\n        : values_(std::move(values)),k_(check_size(values_.size(),max_threshold)),\n\
    \          totals_(k_),before_(k_),after_(k_) {\n        for (std::size_t i =\
    \ 0; i < size(); ++i)\n            groups_.try_emplace(values_[i],k_).first->second.positions.insert(i+1);\n\
    \        for (auto& [_,g] : groups_) {\n            for (auto i = g.positions.begin();\
    \ i != g.positions.end(); ++i) anchor(g.positions,i,g.totals);\n            for\
    \ (std::size_t t = 0; t < k_; ++t) totals_[t] += g.totals[t];\n        }\n   \
    \ }\n    std::size_t size() const { return values_.size(); }\n    std::size_t\
    \ max_threshold() const { return k_; }\n    Key get(std::size_t i) const { return\
    \ values_.at(i); }\n\n    void set(std::size_t i,Key key) {\n        auto& old\
    \ = values_.at(i);\n        if (old == key) return;\n        insert(key,i+1);\n\
    \        remove(old,i+1);\n        old = key;\n    }\n    Count at_least(std::size_t\
    \ t) const {\n        validate(t,false);\n        return totals_[t-1];\n    }\n\
    \    Count at_least(Key key,std::size_t t) const {\n        validate(t,false);\n\
    \        const auto it = groups_.find(key);\n        return it == groups_.end()\
    \ ? 0 : it->second.totals[t-1];\n    }\n    Count exactly(std::size_t t) const\
    \ {\n        validate(t,true);\n        return totals_[t-1]-totals_[t];\n    }\n\
    \    Count exactly(Key key,std::size_t t) const {\n        validate(t,true);\n\
    \        const auto it = groups_.find(key);\n        return it == groups_.end()\
    \ ? 0 : it->second.totals[t-1]-it->second.totals[t];\n    }\n};\n\n}  // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp
  requiredBy:
  - tests/daily_dynamic_subarray_multiplicity_totals.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp
layout: document
title: "\u70B9\u66F4\u65B0\u4ED8\u304D\u30FB\u5168\u9023\u7D9A\u533A\u9593\u306E\u51FA\
  \u73FE\u983B\u5EA6\u5225\u7A2E\u985E\u6570\u306E\u7DCF\u548C"
---

整数列と、一点の値の置換が与えられる。
各置換後、すべての非空連続区間について、出現回数が $t$ 以上の値の種類数を合計する。

出現回数がちょうど $t$ の場合も扱う。値を一つ指定すれば、その出現回数の条件を満たす区間の個数を求められる。
区間を一つ指定する照会ではなく、対象は常に列の全区間。

## API

- `DynamicSubarrayMultiplicityTotals(values,max_threshold)`：初期列と保持する出現回数の上限 $K$ を指定する。既定は $K=2$。
- `set(i,x)`：位置 $i$ を $x$ に置換する。新しい値を事前登録する必要はない。
- `at_least(t)`：各区間の「出現回数が $t$ 以上の値の種類数」の総和。 $1\le t\le K$。
- `at_least(x,t)`：値 $x$ が $t$ 回以上出現する区間の個数。
- `exactly(t)`、`exactly(x,t)`：出現回数がちょうど $t$ の場合。 $1\le t<K$。
- `size()`、`max_threshold()`、`get(i)`：列長、出現回数の上限、現在の値。

`at_least(1)` は各区間の異なる値の個数の総和。
`exactly(1)` は各区間で一度だけ現れる値の種類数の総和。
`at_least(2)` は各区間で二度以上現れる値の種類数の総和。

値は符号付き64ビット、総和は `uint64_t`。
全値が相異なる最悪ケースの総和 $N(N+1)(N+2)/6$ が `uint64_t` に収まる長さに限る。長さの超過は `std::length_error`、$K=0$ は `std::invalid_argument`。
範囲外の添字・しきい値は `std::out_of_range`（存在しない値を照会する場合でもしきい値は先に検査する）。有効範囲なら、列長より大きい回数や存在しない値の答えは $0$。

## 計算量

列長 $N$、現在の種類数 $D$、しきい値の上限 $K\ge1$ に対して、構築 $$O(N(K+\log N))$$、
領域 $$O(N+(D+1)K)$$、一点置換 $$O(K^2+\log N)$$。空列の構築は $$O(K)$$。
同じ値への置換は $O(1)$。全種類の集計の取得は $O(1)$、値を指定する照会は順序付き辞書の検索だけなので $O(\log(D+2))$。

各値について、区間内での最初の出現を固定する。
左端の選び方は直前の同値との間隔で決まり、出現回数が $t$ 回以上となる右端の選び方は、
その位置から数えて $t$ 回目の出現位置で決まる。置換では、近くの同値出現だけを集計し直す。

[ABC371 E](https://atcoder.jp/contests/abc371/tasks/abc371_e) は、点置換をせずに `at_least(1)` を取得する場合に対応する。
この静的な場合だけなら、各位置における直前の同値を記録するだけで解ける。
