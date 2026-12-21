---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_partition_and_order.cpp
    title: tests/daily_partition_and_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/MonotoneSubsequenceOpt.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MonotoneSubsequenceOpt.hpp
  bundledCode: "#line 2 \"daily/dp/MonotoneSubsequenceOpt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/MonotoneSubsequenceOpt.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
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
    } // namespace eez::daily\n#line 4 \"daily/dp/MonotoneSubsequenceOpt.hpp\"\n#include\
    \ <algorithm>\n#line 6 \"daily/dp/MonotoneSubsequenceOpt.hpp\"\n#include <functional>\n\
    #line 8 \"daily/dp/MonotoneSubsequenceOpt.hpp\"\n#include <optional>\n#include\
    \ <span>\n#line 12 \"daily/dp/MonotoneSubsequenceOpt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Count>\nstruct MonotoneSubsequenceResult {\n    long long\
    \ score;\n    Count count;\n    std::vector<std::size_t> indices;\n};\n\n// Nonempty\
    \ subsequences only; equal scores count all distinct index sets.\ntemplate<class\
    \ T, class Count, class Compare = std::less<>>\nstd::optional<MonotoneSubsequenceResult<Count>>\
    \ monotone_subsequence_opt(\n    std::span<const T> keys, std::span<const long\
    \ long> weights, Count one,\n    bool strict = true, Compare less = {}) {\n  \
    \  const std::size_t n = keys.size();\n    if (n != weights.size()) throw std::invalid_argument(\"\
    key and weight sizes differ\");\n    if (!n) return std::nullopt;\n    std::vector<T>\
    \ values(keys.begin(), keys.end());\n    std::sort(values.begin(), values.end(),\
    \ less);\n    values.erase(std::unique(values.begin(), values.end(), [&](const\
    \ T& a, const T& b) {\n        return !less(a, b) && !less(b, a);\n    }), values.end());\n\
    \n    struct Best { long long score; Count count; std::size_t last; };\n    using\
    \ S = std::optional<Best>;\n    const auto merge = [](const S& a, const S& b)\
    \ -> S {\n        if (!a) return b;\n        if (!b) return a;\n        if (a->score\
    \ != b->score) return a->score > b->score ? a : b;\n        return Best{a->score,\
    \ a->count + b->count, std::min(a->last, b->last)};\n    };\n    SegmentTree<S,\
    \ decltype(merge)> st(values.size(), std::nullopt, merge);\n    std::vector<std::size_t>\
    \ prev(n, n);\n    for (std::size_t i = 0; i < n; ++i) {\n        const auto p\
    \ = static_cast<std::size_t>(\n            std::lower_bound(values.begin(), values.end(),\
    \ keys[i], less) - values.begin());\n        const auto before = st.fold(0, p\
    \ + !strict);\n        S cur = Best{weights[i], one, i};\n        if (before &&\
    \ before->score >= 0) {\n            if (weights[i] > std::numeric_limits<long\
    \ long>::max() - before->score)\n                throw std::overflow_error(\"\
    monotone subsequence score\");\n            const auto combined = before->score\
    \ + weights[i];\n            if (combined > weights[i]) {\n                cur\
    \ = Best{combined, before->count, i};\n                prev[i] = before->last;\n\
    \            } else cur->count = cur->count + before->count;\n        }\n    \
    \    st.set(p, merge(st.get(p), cur));\n    }\n    const auto best = *st.all_fold();\n\
    \    MonotoneSubsequenceResult<Count> result{best.score, best.count, {}};\n  \
    \  for (auto i = best.last; i != n; i = prev[i]) result.indices.push_back(i);\n\
    \    std::reverse(result.indices.begin(), result.indices.end());\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MonotoneSubsequenceOpt.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/MonotoneSubsequenceOpt.hpp.html\n\
    #include \"../data-structure/SegmentTree.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <functional>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    template<class Count>\nstruct MonotoneSubsequenceResult {\n    long long score;\n\
    \    Count count;\n    std::vector<std::size_t> indices;\n};\n\n// Nonempty subsequences\
    \ only; equal scores count all distinct index sets.\ntemplate<class T, class Count,\
    \ class Compare = std::less<>>\nstd::optional<MonotoneSubsequenceResult<Count>>\
    \ monotone_subsequence_opt(\n    std::span<const T> keys, std::span<const long\
    \ long> weights, Count one,\n    bool strict = true, Compare less = {}) {\n  \
    \  const std::size_t n = keys.size();\n    if (n != weights.size()) throw std::invalid_argument(\"\
    key and weight sizes differ\");\n    if (!n) return std::nullopt;\n    std::vector<T>\
    \ values(keys.begin(), keys.end());\n    std::sort(values.begin(), values.end(),\
    \ less);\n    values.erase(std::unique(values.begin(), values.end(), [&](const\
    \ T& a, const T& b) {\n        return !less(a, b) && !less(b, a);\n    }), values.end());\n\
    \n    struct Best { long long score; Count count; std::size_t last; };\n    using\
    \ S = std::optional<Best>;\n    const auto merge = [](const S& a, const S& b)\
    \ -> S {\n        if (!a) return b;\n        if (!b) return a;\n        if (a->score\
    \ != b->score) return a->score > b->score ? a : b;\n        return Best{a->score,\
    \ a->count + b->count, std::min(a->last, b->last)};\n    };\n    SegmentTree<S,\
    \ decltype(merge)> st(values.size(), std::nullopt, merge);\n    std::vector<std::size_t>\
    \ prev(n, n);\n    for (std::size_t i = 0; i < n; ++i) {\n        const auto p\
    \ = static_cast<std::size_t>(\n            std::lower_bound(values.begin(), values.end(),\
    \ keys[i], less) - values.begin());\n        const auto before = st.fold(0, p\
    \ + !strict);\n        S cur = Best{weights[i], one, i};\n        if (before &&\
    \ before->score >= 0) {\n            if (weights[i] > std::numeric_limits<long\
    \ long>::max() - before->score)\n                throw std::overflow_error(\"\
    monotone subsequence score\");\n            const auto combined = before->score\
    \ + weights[i];\n            if (combined > weights[i]) {\n                cur\
    \ = Best{combined, before->count, i};\n                prev[i] = before->last;\n\
    \            } else cur->count = cur->count + before->count;\n        }\n    \
    \    st.set(p, merge(st.get(p), cur));\n    }\n    const auto best = *st.all_fold();\n\
    \    MonotoneSubsequenceResult<Count> result{best.score, best.count, {}};\n  \
    \  for (auto i = best.last; i != n; i = prev[i]) result.indices.push_back(i);\n\
    \    std::reverse(result.indices.begin(), result.indices.end());\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/dp/MonotoneSubsequenceOpt.hpp
  requiredBy:
  - tests/daily_partition_and_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/MonotoneSubsequenceOpt.hpp
layout: document
title: "\u6700\u5927\u91CD\u307F\u306E\u5358\u8ABF\u90E8\u5206\u5217"
---

各要素にキーと整数重みを持つ列に対して、キーが単調な空でない部分列の最大重み、最大値を達成する個数、実際の添字列を求める。

## API

- `monotone_subsequence_opt<T>(keys, weights, one, strict, less)`：既定ではキーが狭義増加。 `strict=false` で広義増加、`less=std::greater<>{}` で減少になる。`one` で個数の型と単位元 $1$ を指定する。
- 戻り値は `score`、`count`、0始まりの添字列 `indices` を含む。空でない列に限定するので、すべて負の重みなら最大値も負になり得る。`count` は同じキーの列でも、元の添字が異なれば別に数える。空入力は `nullopt`。

## 制約（適用条件）

- 比較器は狭義弱順序。キーは `span<const T>`、重みは同じ長さの `span<const long long>`。長さ不一致は `std::invalid_argument`。
  最大得点が `long long` で表せなければ `std::overflow_error`。個数型の加算は必要範囲を正しく扱えるものを渡す（例：剰余型）。
- $N$ を列長として、時間 $O(N\log N)$、空間 $O(N)$。 $N\le1$ の場合は定数時間。
