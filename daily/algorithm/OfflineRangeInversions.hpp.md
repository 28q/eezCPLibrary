---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/MoOrder.hpp
    title: "Mo \u306E\u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF08\u5DE6\u53F3\u306E\u8FFD\
      \u52A0\u30FB\u524A\u9664\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_partition_and_order.cpp
    title: tests/daily_partition_and_order.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-static-range-inversions-daily.test.cpp
    title: verify/verify-yosupo-ds/yosupo-static-range-inversions-daily.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeInversions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeInversions.hpp
  bundledCode: "#line 2 \"daily/algorithm/OfflineRangeInversions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeInversions.hpp.html\n\
    #line 2 \"daily/algorithm/MoOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MoOrder.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <cstddef>\n\
    #include <numeric>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\ninline std::vector<std::size_t> mo_order(int n, std::span<const\
    \ std::pair<int,int>> ranges) {\n    assert(n >= 0);\n    std::vector<std::size_t>\
    \ order(ranges.size());\n    if (order.empty()) return order;\n    for (auto [l,\
    \ r] : ranges) {\n        assert(0 <= l && l <= r && r <= n);\n        (void)l;\
    \ (void)r;\n    }\n    std::iota(order.begin(), order.end(), std::size_t{0});\n\
    \    const int width = std::max(1, int(n / std::sqrt(static_cast<long double>(ranges.size()))));\n\
    \    std::sort(order.begin(), order.end(), [&](auto a, auto b) {\n        const\
    \ auto [l, r] = ranges[a];\n        const auto [x, y] = ranges[b];\n        const\
    \ int block = l / width;\n        if (block != x / width) return block < x / width;\n\
    \        return block % 2 ? r > y : r < y;\n    });\n    return order;\n}\n\n\
    template<class State>\nvoid run_mo(int n, std::span<const std::pair<int,int>>\
    \ ranges, State& state) {\n    int l = 0, r = 0;\n    for (auto i : mo_order(n,\
    \ ranges)) {\n        const auto [ql, qr] = ranges[i];\n        while (l > ql)\
    \ state.add_left(--l);\n        while (r < qr) state.add_right(r++);\n       \
    \ while (l < ql) state.remove_left(l++);\n        while (r > qr) state.remove_right(--r);\n\
    \        state.answer(i);\n    }\n    while (l < r) state.remove_left(l++);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/FenwickTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#line 5 \"daily/data-structure/FenwickTree.hpp\"\n#include <stdexcept>\n\
    #line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace eez::daily {\n\n\
    template<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n    static\
    \ std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n); }\n\npublic:\n\
    \    using size_type = std::size_t;\n    explicit FenwickTree(size_type n) : tree_(n,\
    \ T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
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
    \ 7 \"daily/algorithm/OfflineRangeInversions.hpp\"\n#include <climits>\n#include\
    \ <functional>\n#line 13 \"daily/algorithm/OfflineRangeInversions.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T, class Compare = std::less<>>\nstd::vector<long\
    \ long> offline_range_inversions(\n    std::span<const T> a, std::span<const std::pair<int,\
    \ int>> queries, Compare less = {}) {\n    if (a.size() > INT_MAX || queries.size()\
    \ > INT_MAX) throw std::length_error(\"offline inversions\");\n    const int n\
    \ = static_cast<int>(a.size());\n    for (auto [l, r] : queries)\n        if (l\
    \ < 0 || l > r || r > n) throw std::out_of_range(\"offline inversions query\"\
    );\n    if (queries.empty()) return {};\n    std::vector<T> keys(a.begin(), a.end());\n\
    \    std::sort(keys.begin(), keys.end(), less);\n    keys.erase(std::unique(keys.begin(),\
    \ keys.end(), [&](const T& x, const T& y) {\n        return !less(x, y) && !less(y,\
    \ x);\n    }), keys.end());\n    std::vector<std::size_t> ranks;\n    for (const\
    \ auto& x : a) ranks.push_back(static_cast<std::size_t>(\n        std::lower_bound(keys.begin(),\
    \ keys.end(), x, less) - keys.begin()));\n    struct State {\n        const std::vector<std::size_t>&\
    \ rank;\n        FenwickTree<int> freq;\n        std::vector<long long> ans;\n\
    \        long long inversions = 0;\n        int width = 0;\n        void add_left(int\
    \ i) { inversions += freq.prefix_sum(rank[i]); freq.add(rank[i], 1); ++width;\
    \ }\n        void add_right(int i) { inversions += width - freq.prefix_sum(rank[i]\
    \ + 1); freq.add(rank[i], 1); ++width; }\n        void remove_left(int i) { inversions\
    \ -= freq.prefix_sum(rank[i]); freq.add(rank[i], -1); --width; }\n        void\
    \ remove_right(int i) { inversions -= width - freq.prefix_sum(rank[i] + 1); freq.add(rank[i],\
    \ -1); --width; }\n        void answer(std::size_t i) { ans[i] = inversions; }\n\
    \    } state{ranks, FenwickTree<int>(keys.size()), std::vector<long long>(queries.size())};\n\
    \    run_mo(n, queries, state);\n    return std::move(state.ans);\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeInversions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeInversions.hpp.html\n\
    #include \"MoOrder.hpp\"\n#include \"../data-structure/FenwickTree.hpp\"\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <climits>\n#include <functional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T, class Compare = std::less<>>\nstd::vector<long\
    \ long> offline_range_inversions(\n    std::span<const T> a, std::span<const std::pair<int,\
    \ int>> queries, Compare less = {}) {\n    if (a.size() > INT_MAX || queries.size()\
    \ > INT_MAX) throw std::length_error(\"offline inversions\");\n    const int n\
    \ = static_cast<int>(a.size());\n    for (auto [l, r] : queries)\n        if (l\
    \ < 0 || l > r || r > n) throw std::out_of_range(\"offline inversions query\"\
    );\n    if (queries.empty()) return {};\n    std::vector<T> keys(a.begin(), a.end());\n\
    \    std::sort(keys.begin(), keys.end(), less);\n    keys.erase(std::unique(keys.begin(),\
    \ keys.end(), [&](const T& x, const T& y) {\n        return !less(x, y) && !less(y,\
    \ x);\n    }), keys.end());\n    std::vector<std::size_t> ranks;\n    for (const\
    \ auto& x : a) ranks.push_back(static_cast<std::size_t>(\n        std::lower_bound(keys.begin(),\
    \ keys.end(), x, less) - keys.begin()));\n    struct State {\n        const std::vector<std::size_t>&\
    \ rank;\n        FenwickTree<int> freq;\n        std::vector<long long> ans;\n\
    \        long long inversions = 0;\n        int width = 0;\n        void add_left(int\
    \ i) { inversions += freq.prefix_sum(rank[i]); freq.add(rank[i], 1); ++width;\
    \ }\n        void add_right(int i) { inversions += width - freq.prefix_sum(rank[i]\
    \ + 1); freq.add(rank[i], 1); ++width; }\n        void remove_left(int i) { inversions\
    \ -= freq.prefix_sum(rank[i]); freq.add(rank[i], -1); --width; }\n        void\
    \ remove_right(int i) { inversions -= width - freq.prefix_sum(rank[i] + 1); freq.add(rank[i],\
    \ -1); --width; }\n        void answer(std::size_t i) { ans[i] = inversions; }\n\
    \    } state{ranks, FenwickTree<int>(keys.size()), std::vector<long long>(queries.size())};\n\
    \    run_mo(n, queries, state);\n    return std::move(state.ans);\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/MoOrder.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OfflineRangeInversions.hpp
  requiredBy:
  - tests/daily_partition_and_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-static-range-inversions-daily.test.cpp
documentation_of: daily/algorithm/OfflineRangeInversions.hpp
layout: document
title: "\u533A\u9593\u8EE2\u5012\u6570\u30FB\u533A\u9593\u53CD\u8EE2\u6570\u306E\u4E00\
  \u62EC\u8A08\u7B97"
---

列と半開区間列に対して、各区間内で $i<j$ かつ $a_i>a_j$ となる対の個数を求める。

## API

- `offline_range_inversions<T>(a, queries[, less])`：
  `span<const T>` で列、`span<const pair<int,int>>` で半開区間を渡します。
  反転数は `vector<long long>` で、照会の入力順に返ります。
  `a` を `vector<T>` のまま渡す場合はテンプレート引数 `T` を明示します。
- `less` は狭義弱順序です。反転の条件は `less(a[j],a[i])`。比較で同値な要素同士は数えません。
  更新のない列への一括照会に限ります。

## 制約（適用条件）

列長を $N$、照会数を $Q$ とすると、$$N,Q\leq\mathrm{INT\_MAX}$$、$0\leq L\leq R\leq N$。空区間の反転数は $0$。列長・照会数が上限を超えると `std::length_error`、逆順・範囲外の端点は `std::out_of_range`。

## 計算量

列の座標圧縮と照会の整列の後、Mo 法で窓を動かし、Fenwick 木で反転数の増減を求めます。
$N,Q>1$ なら時間 $O(N\sqrt Q\log N+Q\log Q)$、空間 $O(N+Q)$。
$Q=0$ は定数時間、$Q=1$ は $O(N\log N)$（$N\le1$ なら定数時間）、
$N\le1$ かつ $Q>1$ は $O(Q\log Q)$ です。比較・コピーは定数時間とします。

二次元前計算を持つ高速版 `InversionTable` と異なり、線形空間で処理します。
