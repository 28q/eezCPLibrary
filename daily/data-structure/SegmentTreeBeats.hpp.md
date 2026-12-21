---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_range_collections.cpp
    title: tests/daily_range_collections.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-segment-tree-beats.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-segment-tree-beats.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTreeBeats.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SegmentTreeBeats.hpp
  bundledCode: "#line 2 \"daily/data-structure/SegmentTreeBeats.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTreeBeats.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// All signed\
    \ arithmetic intermediates, including lazy propagation, must fit long long.\n\
    class SegmentTreeBeats {\n    using V = long long;\n    using S = std::size_t;\n\
    \    struct Node {\n        V sum = 0, lo = 0, hi = 0, lazy = 0;\n        std::optional<V>\
    \ lo2, hi2;\n        S nlo = 0, nhi = 0;\n    };\n    S n_;\n    std::vector<Node>\
    \ t_;\n    static std::optional<V> next_min(std::optional<V> a, std::optional<V>\
    \ b) {\n        return !a ? b : !b ? a : std::optional<V>(std::min(*a, *b));\n\
    \    }\n    static std::optional<V> next_max(std::optional<V> a, std::optional<V>\
    \ b) {\n        return !a ? b : !b ? a : std::optional<V>(std::max(*a, *b));\n\
    \    }\n    void pull(S p) {\n        const auto& a = t_[p * 2];\n        const\
    \ auto& b = t_[p * 2 + 1];\n        auto& c = t_[p];\n        c.sum = a.sum +\
    \ b.sum;\n        c.lo = std::min(a.lo, b.lo);\n        c.hi = std::max(a.hi,\
    \ b.hi);\n        c.nlo = (a.lo == c.lo ? a.nlo : 0) + (b.lo == c.lo ? b.nlo :\
    \ 0);\n        c.nhi = (a.hi == c.hi ? a.nhi : 0) + (b.hi == c.hi ? b.nhi : 0);\n\
    \        c.lo2 = next_min(a.lo == c.lo ? a.lo2 : std::optional<V>(a.lo),\n   \
    \                      b.lo == c.lo ? b.lo2 : std::optional<V>(b.lo));\n     \
    \   c.hi2 = next_max(a.hi == c.hi ? a.hi2 : std::optional<V>(a.hi),\n        \
    \                 b.hi == c.hi ? b.hi2 : std::optional<V>(b.hi));\n    }\n   \
    \ void build(S p, S l, S r, const std::vector<V>& a) {\n        if (r - l == 1)\
    \ {\n            auto& b = t_[p];\n            b.sum = b.lo = b.hi = a[l];\n \
    \           b.nlo = b.nhi = 1;\n        } else {\n            S m = l + (r - l)\
    \ / 2;\n            build(p * 2, l, m, a);\n            build(p * 2 + 1, m, r,\
    \ a);\n            pull(p);\n        }\n    }\n    void add_node(S p, S n, V x)\
    \ {\n        auto& b = t_[p];\n        b.sum += static_cast<V>(n) * x;\n     \
    \   b.lo += x; b.hi += x;\n        if (b.lo2) *b.lo2 += x;\n        if (b.hi2)\
    \ *b.hi2 += x;\n        if (n > 1) b.lazy += x;\n    }\n    void cap_node(S p,\
    \ V x) {\n        auto& b = t_[p];\n        if (b.hi <= x) return;\n        b.sum\
    \ += (x - b.hi) * static_cast<V>(b.nhi);\n        if (b.lo == b.hi) b.lo = x;\n\
    \        else if (b.lo2 && *b.lo2 == b.hi) b.lo2 = x;\n        b.hi = x;\n   \
    \ }\n    void floor_node(S p, V x) {\n        auto& b = t_[p];\n        if (x\
    \ <= b.lo) return;\n        b.sum += (x - b.lo) * static_cast<V>(b.nlo);\n   \
    \     if (b.hi == b.lo) b.hi = x;\n        else if (b.hi2 && *b.hi2 == b.lo) b.hi2\
    \ = x;\n        b.lo = x;\n    }\n    void push(S p, S l, S m, S r) {\n      \
    \  auto& b = t_[p];\n        if (b.lazy) {\n            add_node(p * 2, m - l,\
    \ b.lazy);\n            add_node(p * 2 + 1, r - m, b.lazy);\n            b.lazy\
    \ = 0;\n        }\n        cap_node(p * 2, b.hi); cap_node(p * 2 + 1, b.hi);\n\
    \        floor_node(p * 2, b.lo); floor_node(p * 2 + 1, b.lo);\n    }\n    enum\
    \ class Op { add, chmin, chmax };\n    void update(S p, S l, S r, S a, S b, V\
    \ x, Op op) {\n        if (r <= a || b <= l) return;\n        const auto& u =\
    \ t_[p];\n        if (op == Op::chmin && u.hi <= x) return;\n        if (op ==\
    \ Op::chmax && x <= u.lo) return;\n        if (a <= l && r <= b) {\n         \
    \   if (op == Op::add) return add_node(p, r - l, x);\n            if (op == Op::chmin\
    \ && (!u.hi2 || *u.hi2 < x)) return cap_node(p, x);\n            if (op == Op::chmax\
    \ && (!u.lo2 || x < *u.lo2)) return floor_node(p, x);\n        }\n        S m\
    \ = l + (r - l) / 2;\n        push(p, l, m, r);\n        update(p * 2, l, m, a,\
    \ b, x, op);\n        update(p * 2 + 1, m, r, a, b, x, op);\n        pull(p);\n\
    \    }\n\npublic:\n    struct Summary { V sum = 0; std::optional<V> min, max;\
    \ };\n\nprivate:\n    Summary query(S p, S l, S r, S a, S b) {\n        if (r\
    \ <= a || b <= l) return {};\n        if (a <= l && r <= b) return {t_[p].sum,\
    \ t_[p].lo, t_[p].hi};\n        S m = l + (r - l) / 2;\n        push(p, l, m,\
    \ r);\n        auto x = query(p * 2, l, m, a, b), y = query(p * 2 + 1, m, r, a,\
    \ b);\n        return {x.sum + y.sum, next_min(x.min, y.min), next_max(x.max,\
    \ y.max)};\n    }\n    void check(S l, S r) const { if (l > r || r > n_) throw\
    \ std::out_of_range(\"SegmentTreeBeats range\"); }\n    void apply(S l, S r, V\
    \ x, Op op) {\n        check(l, r);\n        if (l < r) update(1, 0, n_, l, r,\
    \ x, op);\n    }\n\npublic:\n    explicit SegmentTreeBeats(const std::vector<V>&\
    \ a) : n_(a.size()) {\n        if (n_ > t_.max_size() / 4 || n_ > static_cast<S>(std::numeric_limits<V>::max()))\n\
    \            throw std::length_error(\"SegmentTreeBeats size\");\n        t_.resize(4\
    \ * n_);\n        if (n_) build(1, 0, n_, a);\n    }\n    S size() const { return\
    \ n_; }\n    void add(S l, S r, V x) { apply(l, r, x, Op::add); }\n    void chmin(S\
    \ l, S r, V x) { apply(l, r, x, Op::chmin); }\n    void chmax(S l, S r, V x) {\
    \ apply(l, r, x, Op::chmax); }\n    Summary fold(S l, S r) {\n        check(l,\
    \ r);\n        return l < r ? query(1, 0, n_, l, r) : Summary{};\n    }\n};\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SegmentTreeBeats.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTreeBeats.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// All signed\
    \ arithmetic intermediates, including lazy propagation, must fit long long.\n\
    class SegmentTreeBeats {\n    using V = long long;\n    using S = std::size_t;\n\
    \    struct Node {\n        V sum = 0, lo = 0, hi = 0, lazy = 0;\n        std::optional<V>\
    \ lo2, hi2;\n        S nlo = 0, nhi = 0;\n    };\n    S n_;\n    std::vector<Node>\
    \ t_;\n    static std::optional<V> next_min(std::optional<V> a, std::optional<V>\
    \ b) {\n        return !a ? b : !b ? a : std::optional<V>(std::min(*a, *b));\n\
    \    }\n    static std::optional<V> next_max(std::optional<V> a, std::optional<V>\
    \ b) {\n        return !a ? b : !b ? a : std::optional<V>(std::max(*a, *b));\n\
    \    }\n    void pull(S p) {\n        const auto& a = t_[p * 2];\n        const\
    \ auto& b = t_[p * 2 + 1];\n        auto& c = t_[p];\n        c.sum = a.sum +\
    \ b.sum;\n        c.lo = std::min(a.lo, b.lo);\n        c.hi = std::max(a.hi,\
    \ b.hi);\n        c.nlo = (a.lo == c.lo ? a.nlo : 0) + (b.lo == c.lo ? b.nlo :\
    \ 0);\n        c.nhi = (a.hi == c.hi ? a.nhi : 0) + (b.hi == c.hi ? b.nhi : 0);\n\
    \        c.lo2 = next_min(a.lo == c.lo ? a.lo2 : std::optional<V>(a.lo),\n   \
    \                      b.lo == c.lo ? b.lo2 : std::optional<V>(b.lo));\n     \
    \   c.hi2 = next_max(a.hi == c.hi ? a.hi2 : std::optional<V>(a.hi),\n        \
    \                 b.hi == c.hi ? b.hi2 : std::optional<V>(b.hi));\n    }\n   \
    \ void build(S p, S l, S r, const std::vector<V>& a) {\n        if (r - l == 1)\
    \ {\n            auto& b = t_[p];\n            b.sum = b.lo = b.hi = a[l];\n \
    \           b.nlo = b.nhi = 1;\n        } else {\n            S m = l + (r - l)\
    \ / 2;\n            build(p * 2, l, m, a);\n            build(p * 2 + 1, m, r,\
    \ a);\n            pull(p);\n        }\n    }\n    void add_node(S p, S n, V x)\
    \ {\n        auto& b = t_[p];\n        b.sum += static_cast<V>(n) * x;\n     \
    \   b.lo += x; b.hi += x;\n        if (b.lo2) *b.lo2 += x;\n        if (b.hi2)\
    \ *b.hi2 += x;\n        if (n > 1) b.lazy += x;\n    }\n    void cap_node(S p,\
    \ V x) {\n        auto& b = t_[p];\n        if (b.hi <= x) return;\n        b.sum\
    \ += (x - b.hi) * static_cast<V>(b.nhi);\n        if (b.lo == b.hi) b.lo = x;\n\
    \        else if (b.lo2 && *b.lo2 == b.hi) b.lo2 = x;\n        b.hi = x;\n   \
    \ }\n    void floor_node(S p, V x) {\n        auto& b = t_[p];\n        if (x\
    \ <= b.lo) return;\n        b.sum += (x - b.lo) * static_cast<V>(b.nlo);\n   \
    \     if (b.hi == b.lo) b.hi = x;\n        else if (b.hi2 && *b.hi2 == b.lo) b.hi2\
    \ = x;\n        b.lo = x;\n    }\n    void push(S p, S l, S m, S r) {\n      \
    \  auto& b = t_[p];\n        if (b.lazy) {\n            add_node(p * 2, m - l,\
    \ b.lazy);\n            add_node(p * 2 + 1, r - m, b.lazy);\n            b.lazy\
    \ = 0;\n        }\n        cap_node(p * 2, b.hi); cap_node(p * 2 + 1, b.hi);\n\
    \        floor_node(p * 2, b.lo); floor_node(p * 2 + 1, b.lo);\n    }\n    enum\
    \ class Op { add, chmin, chmax };\n    void update(S p, S l, S r, S a, S b, V\
    \ x, Op op) {\n        if (r <= a || b <= l) return;\n        const auto& u =\
    \ t_[p];\n        if (op == Op::chmin && u.hi <= x) return;\n        if (op ==\
    \ Op::chmax && x <= u.lo) return;\n        if (a <= l && r <= b) {\n         \
    \   if (op == Op::add) return add_node(p, r - l, x);\n            if (op == Op::chmin\
    \ && (!u.hi2 || *u.hi2 < x)) return cap_node(p, x);\n            if (op == Op::chmax\
    \ && (!u.lo2 || x < *u.lo2)) return floor_node(p, x);\n        }\n        S m\
    \ = l + (r - l) / 2;\n        push(p, l, m, r);\n        update(p * 2, l, m, a,\
    \ b, x, op);\n        update(p * 2 + 1, m, r, a, b, x, op);\n        pull(p);\n\
    \    }\n\npublic:\n    struct Summary { V sum = 0; std::optional<V> min, max;\
    \ };\n\nprivate:\n    Summary query(S p, S l, S r, S a, S b) {\n        if (r\
    \ <= a || b <= l) return {};\n        if (a <= l && r <= b) return {t_[p].sum,\
    \ t_[p].lo, t_[p].hi};\n        S m = l + (r - l) / 2;\n        push(p, l, m,\
    \ r);\n        auto x = query(p * 2, l, m, a, b), y = query(p * 2 + 1, m, r, a,\
    \ b);\n        return {x.sum + y.sum, next_min(x.min, y.min), next_max(x.max,\
    \ y.max)};\n    }\n    void check(S l, S r) const { if (l > r || r > n_) throw\
    \ std::out_of_range(\"SegmentTreeBeats range\"); }\n    void apply(S l, S r, V\
    \ x, Op op) {\n        check(l, r);\n        if (l < r) update(1, 0, n_, l, r,\
    \ x, op);\n    }\n\npublic:\n    explicit SegmentTreeBeats(const std::vector<V>&\
    \ a) : n_(a.size()) {\n        if (n_ > t_.max_size() / 4 || n_ > static_cast<S>(std::numeric_limits<V>::max()))\n\
    \            throw std::length_error(\"SegmentTreeBeats size\");\n        t_.resize(4\
    \ * n_);\n        if (n_) build(1, 0, n_, a);\n    }\n    S size() const { return\
    \ n_; }\n    void add(S l, S r, V x) { apply(l, r, x, Op::add); }\n    void chmin(S\
    \ l, S r, V x) { apply(l, r, x, Op::chmin); }\n    void chmax(S l, S r, V x) {\
    \ apply(l, r, x, Op::chmax); }\n    Summary fold(S l, S r) {\n        check(l,\
    \ r);\n        return l < r ? query(1, 0, n_, l, r) : Summary{};\n    }\n};\n\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/SegmentTreeBeats.hpp
  requiredBy:
  - tests/daily_range_collections.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-daily-segment-tree-beats.test.cpp
documentation_of: daily/data-structure/SegmentTreeBeats.hpp
layout: document
title: "\u533A\u9593 min\u30FBmax\u30FB\u52A0\u7B97\u66F4\u65B0\u3068\u533A\u9593\u96C6\
  \u7D04"
---

符号付き整数列 $A$ に対して、半開区間の全要素を指定値で上限または下限に制限する操作や、定数を足す操作が与えられる。区間の和・最小値・最大値を求める。

## API

- `SegmentTreeBeats(a)`：`vector<long long>` から構築。`size()` は列長。
- `chmin(l,r,x)` / `chmax(l,r,x)`：各値を $\min(a_i,x)$ / $\max(a_i,x)$ に置換。
- `add(l,r,x)`：各値に $x$ を加算。
- `fold(l,r)`：`{sum,min,max}`。空区間は和 $0$、極値は `std::nullopt`。

全区間は $0$ 始まりの半開区間。空区間の更新は何もしません。逆順または範囲外の端点は、空区間でも `std::out_of_range`。
照会も遅延評価を進めるため非 `const` で、値の変更は行いません。
符号付き `long long` の中間値（加算タグ、極値の差、差と個数の積、部分和など）をオーバーフローさせないこと。範囲外の中間値を実行時に検査する構造ではありません。
例えば、初期値と制限値の絶対値が $10^9$ 以下、加算値の絶対値の総和が $10^9$ 以下、$N\le 10^6$ なら十分。

## 計算量

構築・領域 $O(N)$。照会単独は $O(\log N)$。$Q$ 個の混合操作の総計は $O((N+Q)\log^2 N)$（$N\ge 2$）。
加算だけの更新は単発最悪 $O(\log N)$。上限・下限の更新は単発最悪 $O(\log N)$ を保証しない。
