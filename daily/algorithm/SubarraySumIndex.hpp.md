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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySumIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/SubarraySumIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumIndex.hpp.html\n\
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
    \ 5 \"daily/algorithm/SubarraySumIndex.hpp\"\n#include <algorithm>\n#line 9 \"\
    daily/algorithm/SubarraySumIndex.hpp\"\n#include <numeric>\n#include <optional>\n\
    #line 14 \"daily/algorithm/SubarraySumIndex.hpp\"\n\nnamespace eez::daily {\n\n\
    class SubarraySumIndex {\n    using I = std::int64_t;\n    using U = std::uint64_t;\n\
    \    std::vector<I> prefix_, sorted_;\n    std::vector<std::size_t> ranks_;\n\
    \    I min_ = std::numeric_limits<I>::max(), max_ = std::numeric_limits<I>::min();\n\
    \npublic:\n    explicit SubarraySumIndex(std::span<const I> a) {\n        // This\
    \ bound ensures both all frequency counters and the result fit.\n        if (a.size()\
    \ > std::numeric_limits<std::int32_t>::max())\n            throw std::length_error(\"\
    subarray sum index\");\n        prefix_ = signed_prefix_detail::prefix(a);\n \
    \       I small = 0, large = 0;\n        for (std::size_t i = 1; i < prefix_.size();\
    \ ++i) {\n            I x = prefix_[i];\n            min_ = std::min(min_, signed_prefix_detail::checked_difference(x,\
    \ large));\n            max_ = std::max(max_, signed_prefix_detail::checked_difference(x,\
    \ small));\n            small = std::min(small, x);\n            large = std::max(large,\
    \ x);\n        }\n        sorted_ = prefix_;\n        std::sort(sorted_.begin(),\
    \ sorted_.end());\n        sorted_.erase(std::unique(sorted_.begin(), sorted_.end()),\
    \ sorted_.end());\n        for (I x : prefix_) ranks_.push_back(static_cast<std::size_t>(\n\
    \            std::lower_bound(sorted_.begin(), sorted_.end(), x) - sorted_.begin()));\n\
    \    }\n    U size() const noexcept {\n        const U n = prefix_.size() - 1;\n\
    \        return n*(n+1)/2;\n    }\n    U count_at_most(I k) const {\n        if\
    \ (k < min_) return 0;\n        if (k >= max_) return size();\n        FenwickTree<std::int32_t>\
    \ fw(sorted_.size());\n        U ans = 0;\n        for (std::size_t i = 0; i <\
    \ prefix_.size(); ++i) {\n            const auto pos = std::partition_point(sorted_.begin(),\
    \ sorted_.end(), [&](I p) {\n                return signed_prefix_detail::difference_greater(prefix_[i],\
    \ p, k);\n            }) - sorted_.begin();\n            ans += i - static_cast<std::size_t>(fw.prefix_sum(static_cast<std::size_t>(pos)));\n\
    \            // At most N entries are ever inserted (even when N=INT32_MAX).\n\
    \            if (i + 1 < prefix_.size()) fw.add(ranks_[i], 1);\n        }\n  \
    \      return ans;\n    }\n    U count_between(I low, I high) const {\n      \
    \  if (high < low) return 0;\n        return count_at_most(high) -\n         \
    \   (low == std::numeric_limits<I>::min() ? 0 : count_at_most(low-1));\n    }\n\
    \    // Zero-based, with multiplicity, over all nonempty subarrays.\n    std::optional<I>\
    \ kth(U k) const {\n        if (k >= size()) return std::nullopt;\n        auto\
    \ a = min_, b = max_;\n        while (a < b) {\n            auto m = std::midpoint(a,b);\n\
    \            if (count_at_most(m) > k) b = m;\n            else a = m + 1;\n \
    \       }\n        return a;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySumIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumIndex.hpp.html\n\
    #include \"detail/SignedPrefixSum.hpp\"\n#include \"../data-structure/FenwickTree.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass SubarraySumIndex {\n    using\
    \ I = std::int64_t;\n    using U = std::uint64_t;\n    std::vector<I> prefix_,\
    \ sorted_;\n    std::vector<std::size_t> ranks_;\n    I min_ = std::numeric_limits<I>::max(),\
    \ max_ = std::numeric_limits<I>::min();\n\npublic:\n    explicit SubarraySumIndex(std::span<const\
    \ I> a) {\n        // This bound ensures both all frequency counters and the result\
    \ fit.\n        if (a.size() > std::numeric_limits<std::int32_t>::max())\n   \
    \         throw std::length_error(\"subarray sum index\");\n        prefix_ =\
    \ signed_prefix_detail::prefix(a);\n        I small = 0, large = 0;\n        for\
    \ (std::size_t i = 1; i < prefix_.size(); ++i) {\n            I x = prefix_[i];\n\
    \            min_ = std::min(min_, signed_prefix_detail::checked_difference(x,\
    \ large));\n            max_ = std::max(max_, signed_prefix_detail::checked_difference(x,\
    \ small));\n            small = std::min(small, x);\n            large = std::max(large,\
    \ x);\n        }\n        sorted_ = prefix_;\n        std::sort(sorted_.begin(),\
    \ sorted_.end());\n        sorted_.erase(std::unique(sorted_.begin(), sorted_.end()),\
    \ sorted_.end());\n        for (I x : prefix_) ranks_.push_back(static_cast<std::size_t>(\n\
    \            std::lower_bound(sorted_.begin(), sorted_.end(), x) - sorted_.begin()));\n\
    \    }\n    U size() const noexcept {\n        const U n = prefix_.size() - 1;\n\
    \        return n*(n+1)/2;\n    }\n    U count_at_most(I k) const {\n        if\
    \ (k < min_) return 0;\n        if (k >= max_) return size();\n        FenwickTree<std::int32_t>\
    \ fw(sorted_.size());\n        U ans = 0;\n        for (std::size_t i = 0; i <\
    \ prefix_.size(); ++i) {\n            const auto pos = std::partition_point(sorted_.begin(),\
    \ sorted_.end(), [&](I p) {\n                return signed_prefix_detail::difference_greater(prefix_[i],\
    \ p, k);\n            }) - sorted_.begin();\n            ans += i - static_cast<std::size_t>(fw.prefix_sum(static_cast<std::size_t>(pos)));\n\
    \            // At most N entries are ever inserted (even when N=INT32_MAX).\n\
    \            if (i + 1 < prefix_.size()) fw.add(ranks_[i], 1);\n        }\n  \
    \      return ans;\n    }\n    U count_between(I low, I high) const {\n      \
    \  if (high < low) return 0;\n        return count_at_most(high) -\n         \
    \   (low == std::numeric_limits<I>::min() ? 0 : count_at_most(low-1));\n    }\n\
    \    // Zero-based, with multiplicity, over all nonempty subarrays.\n    std::optional<I>\
    \ kth(U k) const {\n        if (k >= size()) return std::nullopt;\n        auto\
    \ a = min_, b = max_;\n        while (a < b) {\n            auto m = std::midpoint(a,b);\n\
    \            if (count_at_most(m) > k) b = m;\n            else a = m + 1;\n \
    \       }\n        return a;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/SignedPrefixSum.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SubarraySumIndex.hpp
  requiredBy:
  - tests/daily_signed_sequence_dp.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarraySumIndex.hpp
layout: document
title: "\u90E8\u5206\u914D\u5217\u306E\u548C\u306E\u500B\u6570\u30FB\u9806\u5E8F\u7D71\
  \u8A08"
---

符号付き整数列に対して、全非空部分配列の和を重複込みで考える。指定範囲に入る個数や、小さい方から指定順位の和を求める。

## API

- `SubarraySumIndex(a)`：静的な `std::int64_t` の列を `span` で受け取ります。
  `size()` は非空部分配列の総数 $N(N+1)/2$。個数の型は `uint64_t` です。
- `count_at_most(x)` / `count_between(low,high)`：和が $x$ 以下 / 値の閉区間 $[low,high]$ に入る個数。
  これは元の添字の区間ではありません。$low>high$ なら $0$。
- `kth(k)`：小さい方から $0$ 始まりで $k$ 番目の和を返す。範囲外なら `nullopt`。

## 制約（適用条件）

- 列長は $2^{31}-1$ 以下。各非空部分配列の和が符号付き64ビットに収まらない場合は例外。
- 空列も構築でき、個数はすべて $0$、順位照会はすべて `nullopt` です。

## 計算量

前処理と各個数照会は時間 $O(N\log N)$、追加領域 $O(N)$（$N\le1$ は定数）。
各照会は必要に応じて Fenwick 木を作り、元の列の全接頭辞を走査します。順位照会は個数照会を最大 $64$ 回行います。
