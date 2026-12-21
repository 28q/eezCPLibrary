---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTreeBeats.hpp
    title: "\u533A\u9593 min\u30FBmax\u30FB\u52A0\u7B97\u66F4\u65B0\u3068\u533A\u9593\
      \u96C6\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum
    links:
    - https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-daily-segment-tree-beats.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum\"\
    \n#line 2 \"daily/data-structure/SegmentTreeBeats.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTreeBeats.hpp.html\n\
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
    } // namespace eez::daily\n#line 3 \"verify/verify-yosupo-ds/yosupo-daily-segment-tree-beats.test.cpp\"\
    \n#include <iostream>\n#line 5 \"verify/verify-yosupo-ds/yosupo-daily-segment-tree-beats.test.cpp\"\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n, q;\n    if (!(std::cin >> n >> q)) return 0;\n    std::vector<long\
    \ long> a(n);\n    for (auto& x : a) std::cin >> x;\n    eez::daily::SegmentTreeBeats\
    \ tree(a);\n    while (q--) {\n        int type;\n        std::size_t l, r;\n\
    \        std::cin >> type >> l >> r;\n        if (type == 3) { std::cout << tree.fold(l,\
    \ r).sum << '\\n'; continue; }\n        long long x;\n        std::cin >> x;\n\
    \        if (type == 0) tree.chmin(l, r, x);\n        if (type == 1) tree.chmax(l,\
    \ r, x);\n        if (type == 2) tree.add(l, r, x);\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum\"\
    \n#include \"../../daily/data-structure/SegmentTreeBeats.hpp\"\n#include <iostream>\n\
    #include <vector>\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n, q;\n    if (!(std::cin >> n >> q)) return 0;\n    std::vector<long\
    \ long> a(n);\n    for (auto& x : a) std::cin >> x;\n    eez::daily::SegmentTreeBeats\
    \ tree(a);\n    while (q--) {\n        int type;\n        std::size_t l, r;\n\
    \        std::cin >> type >> l >> r;\n        if (type == 3) { std::cout << tree.fold(l,\
    \ r).sum << '\\n'; continue; }\n        long long x;\n        std::cin >> x;\n\
    \        if (type == 0) tree.chmin(l, r, x);\n        if (type == 1) tree.chmax(l,\
    \ r, x);\n        if (type == 2) tree.add(l, r, x);\n    }\n}\n"
  dependsOn:
  - daily/data-structure/SegmentTreeBeats.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-daily-segment-tree-beats.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-daily-segment-tree-beats.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-daily-segment-tree-beats.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-daily-segment-tree-beats.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-daily-segment-tree-beats.test.cpp
---
