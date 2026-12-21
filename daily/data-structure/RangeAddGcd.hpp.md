---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_persistent_statistics.cpp
    title: tests/daily_sparse_persistent_statistics.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RangeAddGcd.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeAddGcd.hpp
  bundledCode: "#line 2 \"daily/data-structure/RangeAddGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeAddGcd.hpp.html\n\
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
    \ eez::daily\n#line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #line 5 \"daily/data-structure/SegmentTree.hpp\"\n#include <limits>\n#line 9 \"\
    daily/data-structure/SegmentTree.hpp\"\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 6 \"daily/data-structure/RangeAddGcd.hpp\"\n\
    #include <cstdint>\n#line 8 \"daily/data-structure/RangeAddGcd.hpp\"\n#include\
    \ <numeric>\n#line 11 \"daily/data-structure/RangeAddGcd.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Updated array elements (not their differences) must stay in signed 64-bit\
    \ range.\nclass RangeAddGcd {\n    using S = std::size_t;\n    using V = std::int64_t;\n\
    \    using U = std::uint64_t;\n    struct Gcd { U operator()(U x, U y) const {\
    \ return std::gcd(x, y); } };\n    FenwickTree<U> delta_;\n    SegmentTree<U,\
    \ Gcd> magnitudes_;\n    static constexpr U half = U(1) << 63;\n    static U key(V\
    \ x) { return U(x) ^ half; }\n    static U magnitude(V x) { return x < 0 ? U(0)\
    \ - U(x) : U(x); }\n    static U gap(U a, U b) { return a < b ? b - a : a - b;\
    \ }\n    static std::vector<U> deltas(const std::vector<V>& a, bool abs) {\n \
    \       std::vector<U> v(a.size());\n        for (S i = 0; i < a.size(); ++i)\
    \ {\n            U x = key(a[i]), y = i ? key(a[i - 1]) : 0;\n            v[i]\
    \ = abs ? (i ? gap(x, y) : 0) : x - y;\n        }\n        return v;\n    }\n\
    \    void endpoint(S i, U x) {\n        if (i == size()) return;\n        delta_.add(i,\
    \ x);\n    }\n\npublic:\n    explicit RangeAddGcd(const std::vector<V>& a)\n \
    \       : delta_(deltas(a, false)), magnitudes_(deltas(a, true), U(0), Gcd{})\
    \ {}\n    S size() const { return delta_.size(); }\n    V get(S i) const {\n \
    \       if (i >= size()) throw std::out_of_range(\"RangeAddGcd point\");\n   \
    \     U x = delta_.prefix_sum(i + 1);\n        if (x >= half) return static_cast<V>(x\
    \ - half);\n        return std::numeric_limits<V>::min() + static_cast<V>(x);\n\
    \    }\n    void add(S l, S r, V value) {\n        if (l > r || r > size()) throw\
    \ std::out_of_range(\"RangeAddGcd range\");\n        if (l == r) return;\n   \
    \     endpoint(l, U(value));\n        endpoint(r, U(0) - U(value));\n        if\
    \ (l) magnitudes_.set(l, gap(delta_.prefix_sum(l), delta_.prefix_sum(l + 1)));\n\
    \        if (r < size()) magnitudes_.set(r, gap(delta_.prefix_sum(r), delta_.prefix_sum(r\
    \ + 1)));\n    }\n    U gcd(S l, S r) const {\n        if (l > r || r > size())\
    \ throw std::out_of_range(\"RangeAddGcd range\");\n        return l == r ? U(0)\
    \ : std::gcd(magnitude(get(l)), magnitudes_.fold(l + 1, r));\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeAddGcd.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RangeAddGcd.hpp.html\n\
    #include \"FenwickTree.hpp\"\n#include \"SegmentTree.hpp\"\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Updated array elements (not\
    \ their differences) must stay in signed 64-bit range.\nclass RangeAddGcd {\n\
    \    using S = std::size_t;\n    using V = std::int64_t;\n    using U = std::uint64_t;\n\
    \    struct Gcd { U operator()(U x, U y) const { return std::gcd(x, y); } };\n\
    \    FenwickTree<U> delta_;\n    SegmentTree<U, Gcd> magnitudes_;\n    static\
    \ constexpr U half = U(1) << 63;\n    static U key(V x) { return U(x) ^ half;\
    \ }\n    static U magnitude(V x) { return x < 0 ? U(0) - U(x) : U(x); }\n    static\
    \ U gap(U a, U b) { return a < b ? b - a : a - b; }\n    static std::vector<U>\
    \ deltas(const std::vector<V>& a, bool abs) {\n        std::vector<U> v(a.size());\n\
    \        for (S i = 0; i < a.size(); ++i) {\n            U x = key(a[i]), y =\
    \ i ? key(a[i - 1]) : 0;\n            v[i] = abs ? (i ? gap(x, y) : 0) : x - y;\n\
    \        }\n        return v;\n    }\n    void endpoint(S i, U x) {\n        if\
    \ (i == size()) return;\n        delta_.add(i, x);\n    }\n\npublic:\n    explicit\
    \ RangeAddGcd(const std::vector<V>& a)\n        : delta_(deltas(a, false)), magnitudes_(deltas(a,\
    \ true), U(0), Gcd{}) {}\n    S size() const { return delta_.size(); }\n    V\
    \ get(S i) const {\n        if (i >= size()) throw std::out_of_range(\"RangeAddGcd\
    \ point\");\n        U x = delta_.prefix_sum(i + 1);\n        if (x >= half) return\
    \ static_cast<V>(x - half);\n        return std::numeric_limits<V>::min() + static_cast<V>(x);\n\
    \    }\n    void add(S l, S r, V value) {\n        if (l > r || r > size()) throw\
    \ std::out_of_range(\"RangeAddGcd range\");\n        if (l == r) return;\n   \
    \     endpoint(l, U(value));\n        endpoint(r, U(0) - U(value));\n        if\
    \ (l) magnitudes_.set(l, gap(delta_.prefix_sum(l), delta_.prefix_sum(l + 1)));\n\
    \        if (r < size()) magnitudes_.set(r, gap(delta_.prefix_sum(r), delta_.prefix_sum(r\
    \ + 1)));\n    }\n    U gcd(S l, S r) const {\n        if (l > r || r > size())\
    \ throw std::out_of_range(\"RangeAddGcd range\");\n        return l == r ? U(0)\
    \ : std::gcd(magnitude(get(l)), magnitudes_.fold(l + 1, r));\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/data-structure/RangeAddGcd.hpp
  requiredBy:
  - tests/daily_sparse_persistent_statistics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RangeAddGcd.hpp
layout: document
title: "\u533A\u9593\u52A0\u7B97\u3068\u533A\u9593\u6700\u5927\u516C\u7D04\u6570"
---

符号付き64ビット整数列に対し、区間に固定値を加える操作と、指定区間に含まれる全ての値の最大公約数を求める操作が与えられる。

## API

- `RangeAddGcd(a)`：`vector<int64_t>` から構築。`size()` は要素数。
- `add(l,r,x)`：$[l,r)$ の全要素に $x$ を加算。`get(i)`：現在の点の値。
- `gcd(l,r)`：$[l,r)$ の非負の最大公約数を `uint64_t` で返す。空区間は $0$。すべての値が $0$ の区間も $0$。

有効な区間は $0\le l\le r\le N$、点は $0\le i<N$。範囲外は `std::out_of_range`。
各加算後の数学的な要素値が符号付き 64 ビットに収まること。
実装は符号なし整数で差分を管理し、範囲を超えた更新を例外で検出しません。隣接差の絶対値は $2^{64}-1$ まで、
GCD は $2^{63}$ まで扱える。負の値も絶対値に基づいて集約します。特に `INT64_MIN` が一つだけなら GCD は $2^{63}$。

## 計算量

構築と領域は $O(N)$。更新・点取得・照会は $O(\log N)$（$N\ge 2$、64 ビット整数演算を定数とする）。空区間の更新・照会は $O(1)$。
