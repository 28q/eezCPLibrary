---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_18.cpp
    title: tests/sequence_transforms/range2_18.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FibonacciArgumentRangeShifts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FibonacciArgumentRangeShifts.hpp
  bundledCode: "#line 2 \"daily/algorithm/FibonacciArgumentRangeShifts.hpp\"\n   \
    \          // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FibonacciArgumentRangeShifts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FibonacciArgumentRangeShifts.hpp.html\n\
    #line 2 \"daily/data-structure/LazySegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html\n\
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
    } // namespace eez::daily\n#line 4 \"daily/data-structure/LazySegmentTree.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\n\n// compose(newer, older) applies\
    \ older first, then newer.\ntemplate<class S, class F, class Op, class Mapping,\
    \ class Compose>\nclass LazySegmentTree {\n    using I = std::size_t;\n    I n_,\
    \ base_;\n    S identity_;\n    [[no_unique_address]] Op op_;\n    [[no_unique_address]]\
    \ Mapping map_;\n    [[no_unique_address]] Compose compose_;\n    std::vector<S>\
    \ tree_;\n    std::vector<std::optional<F>> lazy_;\n\n    void pull(I k) { tree_[k]\
    \ = op_(tree_[2 * k], tree_[2 * k + 1]); }\n    void cover(I k, const F& f) {\n\
    \        tree_[k] = map_(f, tree_[k]);\n        if (k < base_) {\n           \
    \ if (lazy_[k]) lazy_[k] = compose_(f, *lazy_[k]);\n            else lazy_[k]\
    \ = f;\n        }\n    }\n    void push(I k) {\n        if (!lazy_[k]) return;\n\
    \        cover(2 * k, *lazy_[k]);\n        cover(2 * k + 1, *lazy_[k]);\n    \
    \    lazy_[k].reset();\n    }\n    void check(I l, I r) const {\n        if (l\
    \ > r || r > n_) throw std::out_of_range(\"lazy segment tree range\");\n    }\n\
    \    void edit(I k, I a, I b, I l, I r, const F& f) {\n        if (r <= a || b\
    \ <= l) return;\n        if (l <= a && b <= r) { cover(k, f); return; }\n    \
    \    push(k);\n        const I m = a + (b - a) / 2;\n        edit(2 * k, a, m,\
    \ l, r, f);\n        edit(2 * k + 1, m, b, l, r, f);\n        pull(k);\n    }\n\
    \    S query(I k, I a, I b, I l, I r) {\n        if (r <= a || b <= l) return\
    \ identity_;\n        if (l <= a && b <= r) return tree_[k];\n        push(k);\n\
    \        const I m = a + (b - a) / 2;\n        S left = query(2 * k, a, m, l,\
    \ r);\n        return op_(left, query(2 * k + 1, m, b, l, r));\n    }\n    I leaf(I\
    \ i) {\n        for (I k = 1, a = 0, b = base_; k < base_;) {\n            push(k);\n\
    \            const I m = a + (b - a) / 2;\n            if (i < m) { k *= 2; b\
    \ = m; }\n            else { k = 2 * k + 1; a = m; }\n        }\n        return\
    \ base_ + i;\n    }\n    template<bool Forward, class Pred>\n    std::optional<I>\
    \ search(I k, I a, I b, I cut, S& acc, const Pred& ok) {\n        if constexpr\
    \ (Forward) { if (b <= cut || a >= n_) return std::nullopt; }\n        else {\
    \ if (a >= cut) return std::nullopt; }\n        if ((Forward && cut <= a && b\
    \ <= n_) || (!Forward && b <= cut)) {\n            S next = Forward ? op_(acc,\
    \ tree_[k]) : op_(tree_[k], acc);\n            if (ok(next)) { acc = std::move(next);\
    \ return std::nullopt; }\n            if (b - a == 1) return Forward ? a : b;\n\
    \        }\n        push(k);\n        const I m = a + (b - a) / 2;\n        if\
    \ constexpr (Forward) {\n            if (auto z = search<true>(2 * k, a, m, cut,\
    \ acc, ok)) return z;\n            return search<true>(2 * k + 1, m, b, cut, acc,\
    \ ok);\n        } else {\n            if (auto z = search<false>(2 * k + 1, m,\
    \ b, cut, acc, ok)) return z;\n            return search<false>(2 * k, a, m, cut,\
    \ acc, ok);\n        }\n    }\n\npublic:\n    LazySegmentTree(I n, S identity,\
    \ Op op, Mapping mapping, Compose compose)\n        : n_(n), base_(segment_tree_detail::leaves(n)),\
    \ identity_(std::move(identity)),\n          op_(std::move(op)), map_(std::move(mapping)),\
    \ compose_(std::move(compose)),\n          tree_(2 * base_, identity_), lazy_(base_)\
    \ {}\n    LazySegmentTree(std::vector<S> a, S identity, Op op, Mapping mapping,\
    \ Compose compose)\n        : LazySegmentTree(a.size(), std::move(identity), std::move(op),\n\
    \                          std::move(mapping), std::move(compose)) {\n       \
    \ for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n        for\
    \ (I k = base_; --k;) pull(k);\n    }\n    I size() const noexcept { return n_;\
    \ }\n    S get(I i) {\n        if (i >= n_) throw std::out_of_range(\"lazy segment\
    \ tree index\");\n        return tree_[leaf(i)];\n    }\n    void set(I i, S value)\
    \ {\n        if (i >= n_) throw std::out_of_range(\"lazy segment tree index\"\
    );\n        I k = leaf(i);\n        tree_[k] = std::move(value);\n        while\
    \ (k >>= 1) pull(k);\n    }\n    void apply(I l, I r, const F& f) { check(l, r);\
    \ if (l != r) edit(1, 0, base_, l, r, f); }\n    void apply(I i, const F& f) {\n\
    \        if (i >= n_) throw std::out_of_range(\"lazy segment tree index\");\n\
    \        apply(i, i + 1, f);\n    }\n    S fold(I l, I r) { check(l, r); return\
    \ l == r ? identity_ : query(1, 0, base_, l, r); }\n    S all_fold() const { return\
    \ tree_[1]; }\n    template<class Pred>\n    I max_right(I l, Pred ok) {\n   \
    \     check(l, n_);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    lazy segment tree predicate\");\n        S acc = identity_;\n        return search<true>(1,\
    \ 0, base_, l, acc, ok).value_or(n_);\n    }\n    template<class Pred>\n    I\
    \ min_left(I r, Pred ok) {\n        check(0, r);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"lazy segment tree predicate\");\n        S acc\
    \ = identity_;\n        return search<false>(1, 0, base_, r, acc, ok).value_or(0);\n\
    \    }\n};\n\n\ntemplate<class F, class S, class Op, class Mapping, class Compose>\n\
    auto make_lazy_segment_tree(std::vector<S> a, S identity, Op op, Mapping mapping,\
    \ Compose compose) {\n    return LazySegmentTree<S, F, Op, Mapping, Compose>(std::move(a),\
    \ std::move(identity),\n        std::move(op), std::move(mapping), std::move(compose));\n\
    }\n\n} // namespace eez::daily\n#line 5 \"daily/algorithm/FibonacciArgumentRangeShifts.hpp\"\
    \n#include <algorithm>\n#include <array>\n#line 8 \"daily/algorithm/FibonacciArgumentRangeShifts.hpp\"\
    \n#include <cstdint>\n#line 13 \"daily/algorithm/FibonacciArgumentRangeShifts.hpp\"\
    \n\nnamespace eez::daily {\nclass FibonacciArgumentRangeShifts {\n  using U =\
    \ std::uint64_t;\n  using L = std::int64_t;\n  using B = std::array<int, 2>;\n\
    \  using M = std::array<B, 2>;\n  static int dot(B x, B y, int m) { return (int)((L(x[0])\
    \ * y[0] + L(x[1]) * y[1]) % m); }\n  struct Merge {\n    int m;\n    B operator()(B\
    \ x, B y) const {\n      return {(int)((L(x[0]) + y[0]) % m), (int)((L(x[1]) +\
    \ y[1]) % m)};\n    }\n  };\n  struct Apply {\n    int m;\n    B operator()(const\
    \ M &f, B x) const { return {dot(f[0], x, m), dot(f[1], x, m)}; }\n  };\n  struct\
    \ Compose {\n    int m;\n    M operator()(const M &a, const M &b) const {\n  \
    \    M ans{};\n      for (int i = 0; i < 2; ++i) {\n        for (int j = 0; j\
    \ < 2; ++j) {\n          ans[i][j] = dot(a[i], {b[0][j], b[1][j]}, m);\n     \
    \   }\n      }\n      return ans;\n    }\n  };\n  using Tree = LazySegmentTree<B,\
    \ M, Merge, Apply, Compose>;\n  int mod_;\n  Tree tree_;\n  static M power(U d,\
    \ int mod) {\n    M ret = {B{1 % mod, 0}, B{0, 1 % mod}}, f = {B{0, 1 % mod},\
    \ B{1 % mod, 1 % mod}};\n    Compose mul{mod};\n    while (d) {\n      if (d &\
    \ 1) {\n        ret = mul(ret, f);\n      }\n      d >>= 1;\n      if (d) {\n\
    \        f = mul(f, f);\n      }\n    }\n    return ret;\n  }\n  static Tree build(const\
    \ std::vector<U> &a, int m) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (m <= 0) {\n      throw std::invalid_argument(\"nonpositive modulus\");\n  \
    \  }\n    std::vector<B> leaves;\n    leaves.reserve(a.size());\n    for (U e\
    \ : a) {\n      auto f = power(e, m);\n      leaves.push_back({f[0][1], f[1][1]});\n\
    \    }\n    return Tree(std::move(leaves), B{0, 0}, Merge{m}, Apply{m}, Compose{m});\n\
    \  }\n\npublic:\n  FibonacciArgumentRangeShifts(const std::vector<U> &a, int m)\
    \ : mod_(m), tree_(build(a, m)) {}\n  void shift(std::size_t l, std::size_t r,\
    \ U d) { tree_.apply(l, r, power(d, mod_)); }\n  int sum(std::size_t l, std::size_t\
    \ r) { return tree_.fold(l, r)[0]; }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FibonacciArgumentRangeShifts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FibonacciArgumentRangeShifts.hpp.html\n\
    #include \"../data-structure/LazySegmentTree.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    class FibonacciArgumentRangeShifts {\n  using U = std::uint64_t;\n  using L =\
    \ std::int64_t;\n  using B = std::array<int, 2>;\n  using M = std::array<B, 2>;\n\
    \  static int dot(B x, B y, int m) { return (int)((L(x[0]) * y[0] + L(x[1]) *\
    \ y[1]) % m); }\n  struct Merge {\n    int m;\n    B operator()(B x, B y) const\
    \ {\n      return {(int)((L(x[0]) + y[0]) % m), (int)((L(x[1]) + y[1]) % m)};\n\
    \    }\n  };\n  struct Apply {\n    int m;\n    B operator()(const M &f, B x)\
    \ const { return {dot(f[0], x, m), dot(f[1], x, m)}; }\n  };\n  struct Compose\
    \ {\n    int m;\n    M operator()(const M &a, const M &b) const {\n      M ans{};\n\
    \      for (int i = 0; i < 2; ++i) {\n        for (int j = 0; j < 2; ++j) {\n\
    \          ans[i][j] = dot(a[i], {b[0][j], b[1][j]}, m);\n        }\n      }\n\
    \      return ans;\n    }\n  };\n  using Tree = LazySegmentTree<B, M, Merge, Apply,\
    \ Compose>;\n  int mod_;\n  Tree tree_;\n  static M power(U d, int mod) {\n  \
    \  M ret = {B{1 % mod, 0}, B{0, 1 % mod}}, f = {B{0, 1 % mod}, B{1 % mod, 1 %\
    \ mod}};\n    Compose mul{mod};\n    while (d) {\n      if (d & 1) {\n       \
    \ ret = mul(ret, f);\n      }\n      d >>= 1;\n      if (d) {\n        f = mul(f,\
    \ f);\n      }\n    }\n    return ret;\n  }\n  static Tree build(const std::vector<U>\
    \ &a, int m) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (m <= 0) {\n      throw std::invalid_argument(\"nonpositive modulus\");\n  \
    \  }\n    std::vector<B> leaves;\n    leaves.reserve(a.size());\n    for (U e\
    \ : a) {\n      auto f = power(e, m);\n      leaves.push_back({f[0][1], f[1][1]});\n\
    \    }\n    return Tree(std::move(leaves), B{0, 0}, Merge{m}, Apply{m}, Compose{m});\n\
    \  }\n\npublic:\n  FibonacciArgumentRangeShifts(const std::vector<U> &a, int m)\
    \ : mod_(m), tree_(build(a, m)) {}\n  void shift(std::size_t l, std::size_t r,\
    \ U d) { tree_.apply(l, r, power(d, mod_)); }\n  int sum(std::size_t l, std::size_t\
    \ r) { return tree_.fold(l, r)[0]; }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FibonacciArgumentRangeShifts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_18.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FibonacciArgumentRangeShifts.hpp
layout: document
title: "\u6DFB\u5B57\u5217\u3078\u533A\u9593\u52A0\u7B97\u3057\u3066\u30D5\u30A3\u30DC\
  \u30CA\u30C3\u30C1\u5024\u306E\u533A\u9593\u548C\u3092\u7B54\u3048\u308B"
---

列の自由な区間の添字を同じ非負整数だけ増やす。現在の $F_{a_i}$ の指定区間にわたる和を法 $M$ で求める。

## API

`eez::daily::FibonacciArgumentRangeShifts(indices,mod); shift(l,r,delta); sum(l,r)`

区間加算と半開区間和。添字を展開せず、累積シフトが64ビットを超えても判定できる。 $F_0=0,F_1=1$。初期添字と一回の増分は uint64_t、法は正の int で素数不要。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 初期化 $O(64N)$、更新 $O(64+\log N)$、和 $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/FibonacciArgumentRangeShifts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    FibonacciArgumentRangeShifts f({0,1,2},10); f.shift(0,3,2); assert(f.sum(0,3)==6);
}
~~~

## 成立する理由

各区間に $F_t,F_{t+1}$ の和ベクトルを保存する。添字の加算は同じ二次行列の冪を全てのベクトルに掛ける線形写像であり、和にもそのまま作用する。作用を行列として合成すれば、実際の巨大な添字は不要。

**関連問題：** [CF718C](https://codeforces.com/contest/718/problem/C)
