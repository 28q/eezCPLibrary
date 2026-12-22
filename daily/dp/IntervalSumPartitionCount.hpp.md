---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/SignedPrefixSum.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u7D2F\u7A4D\u548C\u306E\u5185\u90E8\u88DC\u52A9"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_signed_sequence_dp.cpp
    title: tests/daily_signed_sequence_dp.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/IntervalSumPartitionCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/IntervalSumPartitionCount.hpp
  bundledCode: "#line 2 \"daily/dp/IntervalSumPartitionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/IntervalSumPartitionCount.hpp.html\n\
    #line 2 \"daily/algorithm/detail/SignedPrefixSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/SignedPrefixSum.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily::signed_prefix_detail {\nusing I = std::int64_t;\n\
    constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();\n\
    \ninline I checked_add(I x, I y) {\n    if ((y > 0 && x > hi - y) || (y < 0 &&\
    \ x < lo - y))\n        throw std::overflow_error(\"signed prefix sum\");\n  \
    \  return x + y;\n}\n\n// Compares x-y to k without forming a potentially overflowing\
    \ difference.\ninline bool difference_less(I x, I y, I k) {\n    if (y > 0 &&\
    \ x < lo + y) return true;\n    if (y < 0 && x > hi + y) return false;\n    return\
    \ x - y < k;\n}\ninline bool difference_greater(I x, I y, I k) {\n    if (y >\
    \ 0 && x < lo + y) return false;\n    if (y < 0 && x > hi + y) return true;\n\
    \    return x - y > k;\n}\ninline I checked_difference(I x, I y) {\n    if ((y\
    \ > 0 && x < lo + y) || (y < 0 && x > hi + y))\n        throw std::overflow_error(\"\
    signed subarray sum\");\n    return x - y;\n}\ninline std::vector<I> prefix(std::span<const\
    \ I> a) {\n    std::vector<I> p{0};\n    for (auto x : a) p.push_back(checked_add(p.back(),\
    \ x));\n    return p;\n}\n} // namespace eez::daily::signed_prefix_detail\n#line\
    \ 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#line 6 \"daily/data-structure/FenwickTree.hpp\"\
    \n#include <utility>\n#line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n\
    \    static std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n);\
    \ }\n\npublic:\n    using size_type = std::size_t;\n    explicit FenwickTree(size_type\
    \ n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
    \ {\n        for (size_type i = 1; i <= size(); ++i) {\n            const auto\
    \ step = lowbit(i);\n            if (step <= size() - i) tree_[i + step - 1] +=\
    \ tree_[i - 1];\n        }\n    }\n    size_type size() const noexcept { return\
    \ tree_.size(); }\n    void add(size_type i, const T& value) {\n        if (i\
    \ >= size()) throw std::out_of_range(\"Fenwick index\");\n        for (++i;;)\
    \ {\n            tree_[i - 1] += value;\n            const auto step = lowbit(i);\n\
    \            if (step > size() - i) break;\n            i += step;\n        }\n\
    \    }\n    T prefix_sum(size_type r) const {\n        if (r > size()) throw std::out_of_range(\"\
    Fenwick prefix\");\n        T result{};\n        for (; r; r -= lowbit(r)) result\
    \ += tree_[r - 1];\n        return result;\n    }\n    T sum(size_type l, size_type\
    \ r) const {\n        if (l > r) throw std::out_of_range(\"Fenwick range\");\n\
    \        return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i)\
    \ const {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        return sum(i, i + 1);\n    }\n    void set(size_type i, const T& value)\
    \ { add(i, value - get(i)); }\n\n    // First i with prefix_sum(i+1) >= target;\
    \ size() if none.\n    // Point values must all be nonnegative and prefix sums\
    \ must not overflow.\n    size_type lower_bound(const T& target) const {\n   \
    \     if (!(T{} < target)) return 0;\n        size_type i = 0;\n        T sum{};\n\
    \        for (auto step = std::bit_floor(size()); step; step >>= 1) {\n      \
    \      if (step > size() - i) continue;\n            T next = sum + tree_[i +\
    \ step - 1];\n            if (next < target) {\n                i += step;\n \
    \               sum = std::move(next);\n            }\n        }\n        return\
    \ i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree {\n    static std::vector<T>\
    \ differences(const std::vector<T>& a, bool weighted) {\n        std::vector<T>\
    \ d = a;\n        for (std::size_t i = a.size(); i > 1; --i) d[i - 1] = a[i -\
    \ 1] - a[i - 2];\n        if (weighted)\n            for (std::size_t i = 0; i\
    \ < d.size(); ++i) d[i] = d[i] * T(i);\n        return d;\n    }\n    FenwickTree<T>\
    \ diff_, weighted_;\n    void endpoint(std::size_t i, const T& value) {\n    \
    \    if (i == size()) return;\n        diff_.add(i, value);\n        weighted_.add(i,\
    \ value * T(i));\n    }\n\npublic:\n    using size_type = std::size_t;\n    explicit\
    \ RangeFenwickTree(size_type n) : diff_(n), weighted_(n) {}\n    explicit RangeFenwickTree(const\
    \ std::vector<T>& a)\n        : diff_(differences(a, false)), weighted_(differences(a,\
    \ true)) {}\n    size_type size() const noexcept { return diff_.size(); }\n  \
    \  void add(size_type l, size_type r, const T& value) {\n        if (l > r ||\
    \ r > size()) throw std::out_of_range(\"RangeFenwick range\");\n        if (l\
    \ == r) return;\n        endpoint(l, value);\n        if (r != size()) endpoint(r,\
    \ T{} - value);\n    }\n    T prefix_sum(size_type r) const { return diff_.prefix_sum(r)\
    \ * T(r) - weighted_.prefix_sum(r); }\n    T sum(size_type l, size_type r) const\
    \ {\n        if (l > r) throw std::out_of_range(\"RangeFenwick range\");\n   \
    \     return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i) const\
    \ {\n        if (i >= size()) throw std::out_of_range(\"RangeFenwick index\");\n\
    \        return sum(i, i + 1);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 5 \"daily/dp/IntervalSumPartitionCount.hpp\"\n#include <algorithm>\n#line 10\
    \ \"daily/dp/IntervalSumPartitionCount.hpp\"\n\nnamespace eez::daily {\n\n// Number\
    \ of partitions into exactly groups nonempty ranges with sums in [low, high].\n\
    template<class Count>\nCount interval_sum_partition_count(std::span<const std::int64_t>\
    \ a, std::size_t groups,\n                                   std::int64_t low,\
    \ std::int64_t high, Count one) {\n    using I = std::int64_t;\n    if (!groups)\
    \ return a.empty() ? one : Count{};\n    const auto n = a.size();\n    if (groups\
    \ > n || high < low) return Count{};\n    const auto prefix = signed_prefix_detail::prefix(a);\n\
    \    auto sorted = prefix;\n    std::sort(sorted.begin(), sorted.end());\n   \
    \ sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());\n   \
    \ std::vector<std::size_t> ranks, left, right;\n    for (I s : prefix) {\n   \
    \     ranks.push_back(std::lower_bound(sorted.begin(), sorted.end(), s) - sorted.begin());\n\
    \        left.push_back(std::partition_point(sorted.begin(), sorted.end(), [&](I\
    \ p) {\n            return signed_prefix_detail::difference_greater(s, p, high);\n\
    \        }) - sorted.begin());\n        right.push_back(std::partition_point(sorted.begin(),\
    \ sorted.end(), [&](I p) {\n            return !signed_prefix_detail::difference_less(s,\
    \ p, low);\n        }) - sorted.begin());\n    }\n    std::vector<Count> old(n+1),\
    \ next(n+1);\n    old[0] = one;\n    for (std::size_t g = 0; g < groups; ++g)\
    \ {\n        FenwickTree<Count> fw(sorted.size());\n        for (std::size_t i\
    \ = 1; i <= n; ++i) {\n            fw.add(ranks[i-1], old[i-1]);\n           \
    \ next[i] = fw.sum(left[i], right[i]);\n        }\n        old.swap(next);\n \
    \       next[0] = Count{};\n    }\n    return old[n];\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/IntervalSumPartitionCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/IntervalSumPartitionCount.hpp.html\n\
    #include \"../algorithm/detail/SignedPrefixSum.hpp\"\n#include \"../data-structure/FenwickTree.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Number of partitions into exactly\
    \ groups nonempty ranges with sums in [low, high].\ntemplate<class Count>\nCount\
    \ interval_sum_partition_count(std::span<const std::int64_t> a, std::size_t groups,\n\
    \                                   std::int64_t low, std::int64_t high, Count\
    \ one) {\n    using I = std::int64_t;\n    if (!groups) return a.empty() ? one\
    \ : Count{};\n    const auto n = a.size();\n    if (groups > n || high < low)\
    \ return Count{};\n    const auto prefix = signed_prefix_detail::prefix(a);\n\
    \    auto sorted = prefix;\n    std::sort(sorted.begin(), sorted.end());\n   \
    \ sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());\n   \
    \ std::vector<std::size_t> ranks, left, right;\n    for (I s : prefix) {\n   \
    \     ranks.push_back(std::lower_bound(sorted.begin(), sorted.end(), s) - sorted.begin());\n\
    \        left.push_back(std::partition_point(sorted.begin(), sorted.end(), [&](I\
    \ p) {\n            return signed_prefix_detail::difference_greater(s, p, high);\n\
    \        }) - sorted.begin());\n        right.push_back(std::partition_point(sorted.begin(),\
    \ sorted.end(), [&](I p) {\n            return !signed_prefix_detail::difference_less(s,\
    \ p, low);\n        }) - sorted.begin());\n    }\n    std::vector<Count> old(n+1),\
    \ next(n+1);\n    old[0] = one;\n    for (std::size_t g = 0; g < groups; ++g)\
    \ {\n        FenwickTree<Count> fw(sorted.size());\n        for (std::size_t i\
    \ = 1; i <= n; ++i) {\n            fw.add(ranks[i-1], old[i-1]);\n           \
    \ next[i] = fw.sum(left[i], right[i]);\n        }\n        old.swap(next);\n \
    \       next[0] = Count{};\n    }\n    return old[n];\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/SignedPrefixSum.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/dp/IntervalSumPartitionCount.hpp
  requiredBy:
  - tests/daily_signed_sequence_dp.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/IntervalSumPartitionCount.hpp
layout: document
title: "\u5404\u533A\u9593\u306E\u548C\u306B\u7BC4\u56F2\u6761\u4EF6\u304C\u3042\u308B\
  \u5206\u5272\u306E\u6570"
---

符号付き整数列と上下限 $L,R$ が与えられる。列を $K$ 個の非空区間に分け、各区間の和が $[L,R]$ に入る分割を数える。

## API

- `interval_sum_partition_count(a, k, low, high, one)`：区切り位置が異なる分割を別に数える。`one` で個数の型と $1$ を指定する。
- 空列を $0$ 区間に網羅分割する方法は一通り。それ以外で分割不能なら $0$。
  $K>N$、または $K>0$ かつ $L>R$ なら $0$ を返す。

## 制約（適用条件）

- 接頭辞和の計算を行う場合、符号付き64ビットを超える接頭辞和があれば `std::overflow_error`。
  各接頭辞和が範囲内なら、その差が64ビットを超えても誤って対象区間に数えることはない。
- 個数型の既定値は $0$、加減算は必要範囲を扱えること（例：剰余型）。
- $N$ を列長として時間 $O(KN\log N)$（$N\ge2, K\ge1$）、追加領域 $O(N)$。$N\le1$ の処理は定数時間。
