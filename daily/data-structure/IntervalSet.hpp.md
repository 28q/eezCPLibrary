---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/data-structure/MexSet.hpp
    title: "\u591A\u91CD\u96C6\u5408\u306E mex"
  - icon: ':warning:'
    path: tests/daily_range_queries_and_sets.cpp
    title: tests/daily_range_queries_and_sets.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalSet.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IntervalSet.hpp
  bundledCode: "#line 2 \"daily/data-structure/IntervalSet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalSet.hpp.html\n\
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
    \       }\n        }\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IntervalSet.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalSet.hpp.html\n\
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
    \       }\n        }\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/IntervalSet.hpp
  requiredBy:
  - daily/data-structure/MexSet.hpp
  - tests/daily_range_queries_and_sets.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/IntervalSet.hpp
layout: document
title: "\u533A\u9593\u96C6\u5408\uFF08\u8FFD\u52A0\u30FB\u524A\u9664\u30FB\u9023\u7D50\
  \u6210\u5206\uFF09"
---

整数の半開区間を追加・削除する操作列に対し、指定点が現在の集合に属するかと、その点を含む最大の連続区間を求める。
追加は和集合、削除は差集合です。

## API

- `IntervalSet<Int> s`：空集合。座標の型 `Int` は整数型。
- `add(l,r)` / `erase(l,r)`：半開区間を追加／削除。隣り合う区間も一つにまとめる。
- `contains(x)`：点が集合にあるか。`component(x)`：あればその最大区間の両端、なければ `nullopt`。
- `covers(l,r)`：区間全体が含まれるか。空区間は真。
- `intervals()`：最大区間を左端順に格納したマップの定数参照。更新前のスナップショットではありません。

各区間は $l\le r$ を満たすこと。逆順は `assert` の対象で、例外から回復できる入力ではありません。空区間の更新には効果がありません。
右端は含まないため、座標型の最大値を要素に含めるなら、より広い型を使います。

## 計算量

区間数を $M$、更新で触れる区間数を $K$ とすると、照会 $O(\log M)$、更新 $O(\log M+K)$、領域 $O(M)$。$M\le1$ の操作は定数時間。
