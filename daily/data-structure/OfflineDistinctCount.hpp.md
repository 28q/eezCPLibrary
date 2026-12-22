---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/offline_distinct_substring_ranges.cpp
    title: benchmarks/offline_distinct_substring_ranges.cpp
  - icon: ':warning:'
    path: fast/string/OfflineDistinctSubstringRanges.hpp
    title: "\u5404\u4F4D\u7F6E\u533A\u9593\u306B\u73FE\u308C\u308B\u7570\u306A\u308B\
      \u90E8\u5206\u6587\u5B57\u5217\u306E\u500B\u6570\u3068\u9577\u3055\u306E\u548C"
  - icon: ':warning:'
    path: tests/daily_range_queries_and_sets.cpp
    title: tests/daily_range_queries_and_sets.cpp
  - icon: ':warning:'
    path: tests/offline_distinct_substring_ranges.cpp
    title: tests/offline_distinct_substring_ranges.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-static-range-count-distinct.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-static-range-count-distinct.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDistinctCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineDistinctCount.hpp
  bundledCode: "#line 2 \"daily/data-structure/OfflineDistinctCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDistinctCount.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass FenwickTree\
    \ {\n    std::vector<T> tree_;\n    static std::size_t lowbit(std::size_t n) {\
    \ return n & (std::size_t(0) - n); }\n\npublic:\n    using size_type = std::size_t;\n\
    \    explicit FenwickTree(size_type n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T>\
    \ values) : tree_(std::move(values)) {\n        for (size_type i = 1; i <= size();\
    \ ++i) {\n            const auto step = lowbit(i);\n            if (step <= size()\
    \ - i) tree_[i + step - 1] += tree_[i - 1];\n        }\n    }\n    size_type size()\
    \ const noexcept { return tree_.size(); }\n    void add(size_type i, const T&\
    \ value) {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        for (++i;;) {\n            tree_[i - 1] += value;\n            const\
    \ auto step = lowbit(i);\n            if (step > size() - i) break;\n        \
    \    i += step;\n        }\n    }\n    T prefix_sum(size_type r) const {\n   \
    \     if (r > size()) throw std::out_of_range(\"Fenwick prefix\");\n        T\
    \ result{};\n        for (; r; r -= lowbit(r)) result += tree_[r - 1];\n     \
    \   return result;\n    }\n    T sum(size_type l, size_type r) const {\n     \
    \   if (l > r) throw std::out_of_range(\"Fenwick range\");\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n    T get(size_type i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"Fenwick index\");\n        return sum(i, i + 1);\n\
    \    }\n    void set(size_type i, const T& value) { add(i, value - get(i)); }\n\
    \n    // First i with prefix_sum(i+1) >= target; size() if none.\n    // Point\
    \ values must all be nonnegative and prefix sums must not overflow.\n    size_type\
    \ lower_bound(const T& target) const {\n        if (!(T{} < target)) return 0;\n\
    \        size_type i = 0;\n        T sum{};\n        for (auto step = std::bit_floor(size());\
    \ step; step >>= 1) {\n            if (step > size() - i) continue;\n        \
    \    T next = sum + tree_[i + step - 1];\n            if (next < target) {\n \
    \               i += step;\n                sum = std::move(next);\n         \
    \   }\n        }\n        return i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree\
    \ {\n    static std::vector<T> differences(const std::vector<T>& a, bool weighted)\
    \ {\n        std::vector<T> d = a;\n        for (std::size_t i = a.size(); i >\
    \ 1; --i) d[i - 1] = a[i - 1] - a[i - 2];\n        if (weighted)\n           \
    \ for (std::size_t i = 0; i < d.size(); ++i) d[i] = d[i] * T(i);\n        return\
    \ d;\n    }\n    FenwickTree<T> diff_, weighted_;\n    void endpoint(std::size_t\
    \ i, const T& value) {\n        if (i == size()) return;\n        diff_.add(i,\
    \ value);\n        weighted_.add(i, value * T(i));\n    }\n\npublic:\n    using\
    \ size_type = std::size_t;\n    explicit RangeFenwickTree(size_type n) : diff_(n),\
    \ weighted_(n) {}\n    explicit RangeFenwickTree(const std::vector<T>& a)\n  \
    \      : diff_(differences(a, false)), weighted_(differences(a, true)) {}\n  \
    \  size_type size() const noexcept { return diff_.size(); }\n    void add(size_type\
    \ l, size_type r, const T& value) {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    RangeFenwick range\");\n        if (l == r) return;\n        endpoint(l, value);\n\
    \        if (r != size()) endpoint(r, T{} - value);\n    }\n    T prefix_sum(size_type\
    \ r) const { return diff_.prefix_sum(r) * T(r) - weighted_.prefix_sum(r); }\n\
    \    T sum(size_type l, size_type r) const {\n        if (l > r) throw std::out_of_range(\"\
    RangeFenwick range\");\n        return prefix_sum(r) - prefix_sum(l);\n    }\n\
    \    T get(size_type i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    RangeFenwick index\");\n        return sum(i, i + 1);\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 4 \"daily/data-structure/OfflineDistinctCount.hpp\"\n#include\
    \ <cassert>\n#line 6 \"daily/data-structure/OfflineDistinctCount.hpp\"\n#include\
    \ <functional>\n#include <map>\n#line 10 \"daily/data-structure/OfflineDistinctCount.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T, class Compare = std::less<T>>\n\
    std::vector<std::size_t> offline_distinct_count(\n    const std::vector<T>& a,\n\
    \    const std::vector<std::pair<std::size_t, std::size_t>>& queries,\n    Compare\
    \ compare = Compare{}) {\n    const auto n = a.size();\n    const auto end = queries.size();\n\
    \    std::vector<std::size_t> head(n + 1, end), next(end);\n    for (std::size_t\
    \ i = 0; i < queries.size(); ++i) {\n        const auto [l, r] = queries[i];\n\
    \        assert(l <= r && r <= n);\n        next[i] = head[r];\n        head[r]\
    \ = i;\n    }\n\n    FenwickTree<std::size_t> latest(n);\n    std::map<T, std::size_t,\
    \ Compare> pos(std::move(compare));\n    std::vector<std::size_t> answer(queries.size());\n\
    \    for (std::size_t i = 0; i < n; ++i) {\n        auto [it, fresh] = pos.try_emplace(a[i],\
    \ i);\n        if (!fresh) {\n            latest.set(it->second, 0);\n       \
    \     it->second = i;\n        }\n        latest.add(i, 1);\n        for (auto\
    \ id = head[i + 1]; id != end; id = next[id])\n            answer[id] = latest.sum(queries[id].first,\
    \ i + 1);\n    }\n    return answer; // Queries ending at zero are empty and initialized\
    \ to zero.\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineDistinctCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDistinctCount.hpp.html\n\
    #include \"FenwickTree.hpp\"\n#include <cassert>\n#include <cstddef>\n#include\
    \ <functional>\n#include <map>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T, class Compare = std::less<T>>\nstd::vector<std::size_t>\
    \ offline_distinct_count(\n    const std::vector<T>& a,\n    const std::vector<std::pair<std::size_t,\
    \ std::size_t>>& queries,\n    Compare compare = Compare{}) {\n    const auto\
    \ n = a.size();\n    const auto end = queries.size();\n    std::vector<std::size_t>\
    \ head(n + 1, end), next(end);\n    for (std::size_t i = 0; i < queries.size();\
    \ ++i) {\n        const auto [l, r] = queries[i];\n        assert(l <= r && r\
    \ <= n);\n        next[i] = head[r];\n        head[r] = i;\n    }\n\n    FenwickTree<std::size_t>\
    \ latest(n);\n    std::map<T, std::size_t, Compare> pos(std::move(compare));\n\
    \    std::vector<std::size_t> answer(queries.size());\n    for (std::size_t i\
    \ = 0; i < n; ++i) {\n        auto [it, fresh] = pos.try_emplace(a[i], i);\n \
    \       if (!fresh) {\n            latest.set(it->second, 0);\n            it->second\
    \ = i;\n        }\n        latest.add(i, 1);\n        for (auto id = head[i +\
    \ 1]; id != end; id = next[id])\n            answer[id] = latest.sum(queries[id].first,\
    \ i + 1);\n    }\n    return answer; // Queries ending at zero are empty and initialized\
    \ to zero.\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/data-structure/OfflineDistinctCount.hpp
  requiredBy:
  - tests/offline_distinct_substring_ranges.cpp
  - tests/daily_range_queries_and_sets.cpp
  - fast/string/OfflineDistinctSubstringRanges.hpp
  - benchmarks/offline_distinct_substring_ranges.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-daily-static-range-count-distinct.test.cpp
documentation_of: daily/data-structure/OfflineDistinctCount.hpp
layout: document
title: "\u9759\u7684\u533A\u9593\u306E\u7570\u306A\u308B\u5024\u306E\u500B\u6570"
---

数列 $a$ と半開区間 $[l_i,r_i)$ がまとめて与えられる。
各区間に現れる異なる値の個数を、照会の入力順に求める。

## API

- `offline_distinct_count(a, queries)`：`vector<T>` と `vector<pair<size_t,size_t>>` から、回答の `vector<size_t>` を返す。
- 第 3 引数に狭義弱順序の比較関数を指定できる。順序上で区別できない値は同一扱い。比較関数は `const` から呼び出せること。

各区間は $0\le l_i\le r_i\le |a|$。範囲の条件は呼び出し側で保証します。`assert` の対象で、例外による入力検査ではありません。
空区間の答えは $0$。数列への更新はできず、照会の区間をすべて事前に渡す必要があります。
後の照会が前の答えに依存する場合は `PersistentDistinctRange` を使います。
右端を左から進め、各値について最も右の出現位置だけを Fenwick 木に残します。

## 計算量

長さ $N$、照会数 $Q$ に対し、時間 $O((N+Q)\log(N+2))$、領域 $O(N+Q)$（列・照会がともに空なら定数）。照会がなくても列全体を走査します。
