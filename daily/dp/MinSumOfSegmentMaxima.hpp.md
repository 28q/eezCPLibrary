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
    path: tests/daily_profiles_and_bounded_partitions.cpp
    title: tests/daily_profiles_and_bounded_partitions.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/MinSumOfSegmentMaxima.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MinSumOfSegmentMaxima.hpp
  bundledCode: "#line 2 \"daily/dp/MinSumOfSegmentMaxima.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/MinSumOfSegmentMaxima.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 4 \"daily/dp/MinSumOfSegmentMaxima.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/dp/MinSumOfSegmentMaxima.hpp\"\n#include\
    \ <cstdint>\n#line 9 \"daily/dp/MinSumOfSegmentMaxima.hpp\"\n#include <span>\n\
    #line 13 \"daily/dp/MinSumOfSegmentMaxima.hpp\"\n\nnamespace eez::daily {\n\n\
    struct SegmentMaximaPartition {\n    std::int64_t cost;\n    std::vector<std::size_t>\
    \ cuts;\n};\n\ninline std::optional<SegmentMaximaPartition> min_sum_of_segment_maxima(\n\
    \    std::span<const std::int64_t> a,std::size_t groups,\n    std::size_t min_length=1,std::size_t\
    \ max_length=std::numeric_limits<std::size_t>::max()) {\n    using I=std::int64_t;\n\
    \    const auto n=a.size();\n    if (!min_length || min_length>max_length) throw\
    \ std::invalid_argument(\"segment maxima length bounds\");\n    if (n>std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"segment maxima length\");\n    for (auto x:a)\
    \ if (x<-1'000'000'000 || x>1'000'000'000)\n        throw std::out_of_range(\"\
    segment maxima value\");\n    if (!groups) return n?std::nullopt:std::optional<SegmentMaximaPartition>{{0,{0}}};\n\
    \    if (groups>n/min_length || groups<n/max_length+std::size_t(n%max_length!=0))\n\
    \        return std::nullopt;\n\n    using Best=std::optional<std::pair<I,std::size_t>>;\n\
    \    const auto op=[](const Best& x,const Best& y) -> Best {\n        if (!x)\
    \ return y;\n        if (!y) return x;\n        return std::min(*x,*y);\n    };\n\
    \    const auto map=[](I x,Best y) {\n        if (y) y->first+=x;\n        return\
    \ y;\n    };\n    const auto compose=[](I x,I y){return x+y;};\n    std::vector<std::optional<I>>\
    \ old(n+1),next(n+1);\n    std::vector<std::vector<std::size_t>> prev(groups,std::vector<std::size_t>(n+1,n));\n\
    \    old[0]=0;\n    for (std::size_t t=0;t<groups;++t) {\n        LazySegmentTree<Best,I,decltype(op),decltype(map),decltype(compose)>\
    \ tree(\n            n, std::nullopt,op,map,compose);\n        std::vector<std::pair<I,std::size_t>>\
    \ stack;\n        for (std::size_t i=0;i<n;++i) {\n            const auto x=a[i];\n\
    \            auto l=i;\n            while (!stack.empty() && stack.back().first<=x)\
    \ {\n                const auto [y,j]=stack.back();\n                stack.pop_back();\n\
    \                tree.apply(j,l,x-y);\n                l=j;\n            }\n \
    \           stack.emplace_back(x,l);\n            if (old[i]) tree.set(i,std::pair{*old[i]+x,i});\n\
    \            next[i+1]=std::nullopt;\n            const auto r=i+1;\n        \
    \    if (r<min_length) continue;\n            auto best=tree.fold(r>max_length?r-max_length:0,r-min_length+1);\n\
    \            if (best) {next[r]=best->first;prev[t][r]=best->second;}\n      \
    \  }\n        old.swap(next);\n        next[0]=std::nullopt;\n    }\n    if (!old[n])\
    \ return std::nullopt;\n    SegmentMaximaPartition result{*old[n],{n}};\n    for\
    \ (auto t=groups,r=n;t--;) {\n        r=prev[t][r];\n        result.cuts.push_back(r);\n\
    \    }\n    std::reverse(result.cuts.begin(),result.cuts.end());\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MinSumOfSegmentMaxima.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/MinSumOfSegmentMaxima.hpp.html\n\
    #include \"../data-structure/LazySegmentTree.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct SegmentMaximaPartition {\n    std::int64_t cost;\n  \
    \  std::vector<std::size_t> cuts;\n};\n\ninline std::optional<SegmentMaximaPartition>\
    \ min_sum_of_segment_maxima(\n    std::span<const std::int64_t> a,std::size_t\
    \ groups,\n    std::size_t min_length=1,std::size_t max_length=std::numeric_limits<std::size_t>::max())\
    \ {\n    using I=std::int64_t;\n    const auto n=a.size();\n    if (!min_length\
    \ || min_length>max_length) throw std::invalid_argument(\"segment maxima length\
    \ bounds\");\n    if (n>std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"segment maxima length\");\n    for (auto x:a)\
    \ if (x<-1'000'000'000 || x>1'000'000'000)\n        throw std::out_of_range(\"\
    segment maxima value\");\n    if (!groups) return n?std::nullopt:std::optional<SegmentMaximaPartition>{{0,{0}}};\n\
    \    if (groups>n/min_length || groups<n/max_length+std::size_t(n%max_length!=0))\n\
    \        return std::nullopt;\n\n    using Best=std::optional<std::pair<I,std::size_t>>;\n\
    \    const auto op=[](const Best& x,const Best& y) -> Best {\n        if (!x)\
    \ return y;\n        if (!y) return x;\n        return std::min(*x,*y);\n    };\n\
    \    const auto map=[](I x,Best y) {\n        if (y) y->first+=x;\n        return\
    \ y;\n    };\n    const auto compose=[](I x,I y){return x+y;};\n    std::vector<std::optional<I>>\
    \ old(n+1),next(n+1);\n    std::vector<std::vector<std::size_t>> prev(groups,std::vector<std::size_t>(n+1,n));\n\
    \    old[0]=0;\n    for (std::size_t t=0;t<groups;++t) {\n        LazySegmentTree<Best,I,decltype(op),decltype(map),decltype(compose)>\
    \ tree(\n            n, std::nullopt,op,map,compose);\n        std::vector<std::pair<I,std::size_t>>\
    \ stack;\n        for (std::size_t i=0;i<n;++i) {\n            const auto x=a[i];\n\
    \            auto l=i;\n            while (!stack.empty() && stack.back().first<=x)\
    \ {\n                const auto [y,j]=stack.back();\n                stack.pop_back();\n\
    \                tree.apply(j,l,x-y);\n                l=j;\n            }\n \
    \           stack.emplace_back(x,l);\n            if (old[i]) tree.set(i,std::pair{*old[i]+x,i});\n\
    \            next[i+1]=std::nullopt;\n            const auto r=i+1;\n        \
    \    if (r<min_length) continue;\n            auto best=tree.fold(r>max_length?r-max_length:0,r-min_length+1);\n\
    \            if (best) {next[r]=best->first;prev[t][r]=best->second;}\n      \
    \  }\n        old.swap(next);\n        next[0]=std::nullopt;\n    }\n    if (!old[n])\
    \ return std::nullopt;\n    SegmentMaximaPartition result{*old[n],{n}};\n    for\
    \ (auto t=groups,r=n;t--;) {\n        r=prev[t][r];\n        result.cuts.push_back(r);\n\
    \    }\n    std::reverse(result.cuts.begin(),result.cuts.end());\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/dp/MinSumOfSegmentMaxima.hpp
  requiredBy:
  - tests/daily_profiles_and_bounded_partitions.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/MinSumOfSegmentMaxima.hpp
layout: document
title: "\u5404\u30D6\u30ED\u30C3\u30AF\u306E\u6700\u5927\u5024\u306E\u548C\u304C\u6700\
  \u5C0F\u3068\u306A\u308B\u533A\u9593\u5206\u5272"
---

整数列と分割数・区間長の上下限に対して、各区間の最大値の総和が最小となる連続区間分割を求める。

## API

- `min_sum_of_segment_maxima(a, groups, min_length=1, max_length=SIZE_MAX)`：結果の `cost` に最小値、`cuts` に $0,N$ を含む昇順の区切り位置を返す。隣接する区切りは左閉右開区間で、各区間長は指定の閉範囲内。
- 非空区間をちょうど指定数だけ使う。分割できなければ `std::nullopt`。空列を0区間に分けると `cost=0,cuts={0}` を返す。負の要素を使えるので結果の費用が負でもよい。

## 制約（適用条件）

- 各要素の絶対値は $10^9$ 以下、列長は $2^{31}-1$ 以下。入力は `std::span<const std::int64_t>`。上限違反は要素が `std::out_of_range`、長さが `std::length_error`。最小長は正、最大長は最小長以上（違反は `std::invalid_argument`）。
- DP の新区間の最大値が変わる候補を単調スタックで束ね、遅延セグメント木で費用を加算する。有効な入力で実行可能な $N\ge2$・$K\ge1$ の場合、時間 $O(KN\log N)$、復元用の表を含む空間 $O(KN)$。実現不能でも入力は検査する。

検索例：K区間に分けて各区間の最大値の総和を最小化、bounded segment maxima partition DP.
