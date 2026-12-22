---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/IntervalSet.hpp
    title: "\u533A\u9593\u96C6\u5408\uFF08\u8FFD\u52A0\u30FB\u524A\u9664\u30FB\u9023\
      \u7D50\u6210\u5206\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_range_queries_and_sets.cpp
    title: tests/daily_range_queries_and_sets.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/MexSet.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MexSet.hpp
  bundledCode: "#line 2 \"daily/data-structure/MexSet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/MexSet.hpp.html\n\
    #line 2 \"daily/data-structure/IntervalSet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalSet.hpp.html\n\
    #include <cassert>\n#include <concepts>\n#include <iterator>\n#include <map>\n\
    #include <optional>\n#include <utility>\n\nnamespace eez::daily {\n\ntemplate<std::integral\
    \ Int>\nclass IntervalSet {\n    // Maximal nonempty, disjoint, non-adjacent half-open\
    \ components.\n    std::map<Int, Int> ranges_;\n\npublic:\n    const std::map<Int,\
    \ Int>& intervals() const noexcept { return ranges_; }\n\n    std::optional<std::pair<Int,\
    \ Int>> component(Int x) const {\n        auto it = ranges_.upper_bound(x);\n\
    \        if (it == ranges_.begin()) return std::nullopt;\n        --it;\n    \
    \    if (x >= it->second) return std::nullopt;\n        return std::pair{it->first,\
    \ it->second};\n    }\n\n    bool contains(Int x) const { return component(x).has_value();\
    \ }\n    bool covers(Int l, Int r) const {\n        assert(l <= r);\n        const\
    \ auto c = component(l);\n        return l == r || (c && r <= c->second);\n  \
    \  }\n\n    void add(Int l, Int r) {\n        assert(l <= r);\n        if (l ==\
    \ r) return;\n        auto it = ranges_.lower_bound(l);\n        if (it != ranges_.begin()\
    \ && std::prev(it)->second >= l) --it;\n        while (it != ranges_.end() &&\
    \ it->first <= r) {\n            if (it->first < l) l = it->first;\n         \
    \   if (r < it->second) r = it->second;\n            it = ranges_.erase(it);\n\
    \        }\n        ranges_.emplace_hint(it, l, r);\n    }\n\n    void erase(Int\
    \ l, Int r) {\n        assert(l <= r);\n        if (l == r) return;\n        auto\
    \ it = ranges_.lower_bound(l);\n        if (it != ranges_.begin() && std::prev(it)->second\
    \ > l) --it;\n        while (it != ranges_.end() && it->first < r) {\n       \
    \     const auto [a, b] = *it;\n            it = ranges_.erase(it);\n        \
    \    if (a < l) ranges_.emplace_hint(it, a, l);\n            if (r < b) {\n  \
    \              ranges_.emplace_hint(it, r, b);\n                break;\n     \
    \       }\n        }\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/data-structure/MexSet.hpp\"\
    \n#include <cstddef>\n#include <cstdint>\n#line 7 \"daily/data-structure/MexSet.hpp\"\
    \n\nnamespace eez::daily {\n\nclass MexSet {\n    std::map<std::int32_t, std::size_t>\
    \ freq_;\n    IntervalSet<std::int64_t> present_;\n\n    static std::int64_t end_after(std::int32_t\
    \ x) { return std::int64_t(x) + 1; }\n\npublic:\n    void insert(std::int32_t\
    \ x) {\n        if (++freq_[x] == 1 && x >= 0) present_.add(x, end_after(x));\n\
    \    }\n\n    bool erase_one(std::int32_t x) {\n        const auto it = freq_.find(x);\n\
    \        if (it == freq_.end()) return false;\n        if (--it->second == 0)\
    \ {\n            freq_.erase(it);\n            if (x >= 0) present_.erase(x, end_after(x));\n\
    \        }\n        return true;\n    }\n\n    std::size_t count(std::int32_t\
    \ x) const {\n        const auto it = freq_.find(x);\n        return it == freq_.end()\
    \ ? 0 : it->second;\n    }\n\n    std::int64_t mex() const {\n        const auto&\
    \ ranges = present_.intervals();\n        return !ranges.empty() && ranges.begin()->first\
    \ == 0 ? ranges.begin()->second : 0;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MexSet.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/MexSet.hpp.html\n#include\
    \ \"IntervalSet.hpp\"\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    \nnamespace eez::daily {\n\nclass MexSet {\n    std::map<std::int32_t, std::size_t>\
    \ freq_;\n    IntervalSet<std::int64_t> present_;\n\n    static std::int64_t end_after(std::int32_t\
    \ x) { return std::int64_t(x) + 1; }\n\npublic:\n    void insert(std::int32_t\
    \ x) {\n        if (++freq_[x] == 1 && x >= 0) present_.add(x, end_after(x));\n\
    \    }\n\n    bool erase_one(std::int32_t x) {\n        const auto it = freq_.find(x);\n\
    \        if (it == freq_.end()) return false;\n        if (--it->second == 0)\
    \ {\n            freq_.erase(it);\n            if (x >= 0) present_.erase(x, end_after(x));\n\
    \        }\n        return true;\n    }\n\n    std::size_t count(std::int32_t\
    \ x) const {\n        const auto it = freq_.find(x);\n        return it == freq_.end()\
    \ ? 0 : it->second;\n    }\n\n    std::int64_t mex() const {\n        const auto&\
    \ ranges = present_.intervals();\n        return !ranges.empty() && ranges.begin()->first\
    \ == 0 ? ranges.begin()->second : 0;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/IntervalSet.hpp
  isVerificationFile: false
  path: daily/data-structure/MexSet.hpp
  requiredBy:
  - tests/daily_range_queries_and_sets.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/MexSet.hpp
layout: document
title: "\u591A\u91CD\u96C6\u5408\u306E mex"
---

整数の多重集合への挿入・削除の列に対して、含まれない最小の非負整数を求める。
たとえば $$\{0,0,1,3\}$$ の mex は $2$ です。

## API

- `MexSet s`：空の多重集合。
- `insert(x)`：32 ビット符号付き整数を一つ挿入。
- `erase_one(x)`：一つ削除し、存在しなければ `false`。
- `count(x)`：その値の多重度を `size_t` で返します。`mex()`：最小の欠けた非負整数を `int64_t` で返します。

負の値は個数に含まれますが、mex には影響しません。同じ値をすべて取り除くまでは存在します。$0$ から $2^{31}-1$ がすべて存在する場合の mex は $2^{31}$ です。
各値の多重度が `size_t` の範囲内に収まることは呼び出し側で保証します。上限を超える挿入を検出したり飽和させたりはしません。

## 計算量

異なる値の数を $M$ として、挿入・削除・個数 $O(\log M)$、mex $O(1)$、領域 $O(M)$。$M\le1$ の操作は定数時間。
