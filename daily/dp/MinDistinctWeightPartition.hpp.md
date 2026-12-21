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
    path: tests/daily_cyclic_and_interval_dp.cpp
    title: tests/daily_cyclic_and_interval_dp.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/MinDistinctWeightPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MinDistinctWeightPartition.hpp
  bundledCode: "#line 2 \"daily/dp/MinDistinctWeightPartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/MinDistinctWeightPartition.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 4 \"daily/dp/MinDistinctWeightPartition.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/dp/MinDistinctWeightPartition.hpp\"\n\
    #include <cstdint>\n#line 9 \"daily/dp/MinDistinctWeightPartition.hpp\"\n#include\
    \ <span>\n#line 13 \"daily/dp/MinDistinctWeightPartition.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct DistinctWeightPartitionResult {\n    std::int64_t cost;\n    std::vector<std::size_t>\
    \ cuts;\n};\n\ninline std::optional<DistinctWeightPartitionResult> min_distinct_weight_partition(\n\
    \    std::span<const std::size_t> category,std::span<const std::int64_t> weight,\n\
    \    std::size_t groups,std::size_t min_length=1,\n    std::size_t max_length=std::numeric_limits<std::size_t>::max())\
    \ {\n    using I=std::int64_t;\n    const auto n=category.size();\n    if (!min_length\
    \ || min_length>max_length) throw std::invalid_argument(\"distinct partition length\"\
    );\n    if (n>std::size_t(std::numeric_limits<std::int32_t>::max()))\n       \
    \ throw std::length_error(\"distinct partition length\");\n    for (auto c:category)\
    \ if(c>=weight.size()) throw std::out_of_range(\"partition category\");\n    for\
    \ (auto w:weight) if(w<-1'000'000'000 || w>1'000'000'000)\n        throw std::out_of_range(\"\
    partition category weight\");\n    if(!groups)return n?std::nullopt:std::optional<DistinctWeightPartitionResult>{{0,{0}}};\n\
    \    if(groups>n/min_length || groups<n/max_length+std::size_t(n%max_length!=0))\n\
    \        return std::nullopt;\n    std::vector<std::size_t> previous(n),last(weight.size(),0);\n\
    \    for(std::size_t i=0;i<n;++i){\n        auto c=category[i];previous[i]=last[c];last[c]=i+1;\n\
    \    }\n\n    using Best=std::optional<std::pair<I,std::size_t>>;\n    const auto\
    \ min=[](const Best& a,const Best& b)->Best{\n        return a&&b?Best{std::min(*a,*b)}:a?a:b;\n\
    \    };\n    const auto apply=[](I add,Best a){if(a)a->first+=add;return a;};\n\
    \    const auto combine=[](I a,I b){return a+b;};\n    std::vector<std::optional<I>>\
    \ old(n+1),next(n+1);\n    std::vector<std::vector<std::size_t>> pred(groups,std::vector<std::size_t>(n+1));\n\
    \    old[0]=0;\n    for(std::size_t t=0;t<groups;++t){\n        LazySegmentTree<Best,I,decltype(min),decltype(apply),decltype(combine)>\n\
    \            tree(n,std::nullopt,min,apply,combine);\n        for(std::size_t\
    \ i=0;i<n;++i){\n            const auto w=weight[category[i]];\n            tree.apply(previous[i],i,w);\n\
    \            if(old[i])tree.set(i,std::pair{*old[i]+w,i});\n            next[i+1]=std::nullopt;\n\
    \            const auto r=i+1;\n            if(r<min_length)continue;\n      \
    \      const auto candidate=tree.fold(r>max_length?r-max_length:0,r-min_length+1);\n\
    \            if(candidate){next[r]=candidate->first;pred[t][r]=candidate->second;}\n\
    \        }\n        old.swap(next);next[0]=std::nullopt;\n    }\n    if(!old.back())return\
    \ std::nullopt;\n    DistinctWeightPartitionResult ans{*old.back(),{n}};\n   \
    \ for(auto r=n,t=groups;t--;){\n        r=pred[t][r];ans.cuts.push_back(r);\n\
    \    }\n    std::reverse(ans.cuts.begin(),ans.cuts.end());\n    return ans;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MinDistinctWeightPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/MinDistinctWeightPartition.hpp.html\n\
    #include \"../data-structure/LazySegmentTree.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct DistinctWeightPartitionResult {\n    std::int64_t cost;\n\
    \    std::vector<std::size_t> cuts;\n};\n\ninline std::optional<DistinctWeightPartitionResult>\
    \ min_distinct_weight_partition(\n    std::span<const std::size_t> category,std::span<const\
    \ std::int64_t> weight,\n    std::size_t groups,std::size_t min_length=1,\n  \
    \  std::size_t max_length=std::numeric_limits<std::size_t>::max()) {\n    using\
    \ I=std::int64_t;\n    const auto n=category.size();\n    if (!min_length || min_length>max_length)\
    \ throw std::invalid_argument(\"distinct partition length\");\n    if (n>std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"distinct partition length\");\n    for (auto\
    \ c:category) if(c>=weight.size()) throw std::out_of_range(\"partition category\"\
    );\n    for (auto w:weight) if(w<-1'000'000'000 || w>1'000'000'000)\n        throw\
    \ std::out_of_range(\"partition category weight\");\n    if(!groups)return n?std::nullopt:std::optional<DistinctWeightPartitionResult>{{0,{0}}};\n\
    \    if(groups>n/min_length || groups<n/max_length+std::size_t(n%max_length!=0))\n\
    \        return std::nullopt;\n    std::vector<std::size_t> previous(n),last(weight.size(),0);\n\
    \    for(std::size_t i=0;i<n;++i){\n        auto c=category[i];previous[i]=last[c];last[c]=i+1;\n\
    \    }\n\n    using Best=std::optional<std::pair<I,std::size_t>>;\n    const auto\
    \ min=[](const Best& a,const Best& b)->Best{\n        return a&&b?Best{std::min(*a,*b)}:a?a:b;\n\
    \    };\n    const auto apply=[](I add,Best a){if(a)a->first+=add;return a;};\n\
    \    const auto combine=[](I a,I b){return a+b;};\n    std::vector<std::optional<I>>\
    \ old(n+1),next(n+1);\n    std::vector<std::vector<std::size_t>> pred(groups,std::vector<std::size_t>(n+1));\n\
    \    old[0]=0;\n    for(std::size_t t=0;t<groups;++t){\n        LazySegmentTree<Best,I,decltype(min),decltype(apply),decltype(combine)>\n\
    \            tree(n,std::nullopt,min,apply,combine);\n        for(std::size_t\
    \ i=0;i<n;++i){\n            const auto w=weight[category[i]];\n            tree.apply(previous[i],i,w);\n\
    \            if(old[i])tree.set(i,std::pair{*old[i]+w,i});\n            next[i+1]=std::nullopt;\n\
    \            const auto r=i+1;\n            if(r<min_length)continue;\n      \
    \      const auto candidate=tree.fold(r>max_length?r-max_length:0,r-min_length+1);\n\
    \            if(candidate){next[r]=candidate->first;pred[t][r]=candidate->second;}\n\
    \        }\n        old.swap(next);next[0]=std::nullopt;\n    }\n    if(!old.back())return\
    \ std::nullopt;\n    DistinctWeightPartitionResult ans{*old.back(),{n}};\n   \
    \ for(auto r=n,t=groups;t--;){\n        r=pred[t][r];ans.cuts.push_back(r);\n\
    \    }\n    std::reverse(ans.cuts.begin(),ans.cuts.end());\n    return ans;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/dp/MinDistinctWeightPartition.hpp
  requiredBy:
  - tests/daily_cyclic_and_interval_dp.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/MinDistinctWeightPartition.hpp
layout: document
title: "\u7570\u306A\u308B\u7A2E\u985E\u306E\u91CD\u307F\u548C\u3092\u6700\u5C0F\u306B\
  \u3059\u308B\u533A\u9593\u5206\u5272"
---

種類番号を持つ列と種類ごとの重みに対して、各区間に現れる種類の重みを一度ずつ数え、その総和が最小となる連続区間分割を求める。

## API

- `min_distinct_weight_partition(category,weight,groups,min_length=1,max_length=SIZE_MAX)`：種類列は `std::span<const std::size_t>`、重み列は `std::span<const std::int64_t>`。種類は0始まりの `weight` の添字。使われない種類の重みも検査する。
- `cost` は最小値、`cuts` は列の両端を含む区切り位置。非空区間をちょうど `groups` 個使う。分割不能なら `std::nullopt`。区間をまたいで同じ種類が出た場合は区間ごとに加算する。重みが負でもよく、同じ最小費用の分割は一例だけ返す。
- 空列を0区間に分ける場合は `cost=0,cuts={0}`。

## 制約（適用条件）

- 列長は $2^{31}-1$ 以下。重みの絶対値は $10^9$ 以下。種類番号・重み範囲は `std::out_of_range`、列長超過は `std::length_error`。最小長は正、最大長は最小長以上（違反は `std::invalid_argument`）。
- 直前に同じ種類が現れた位置より右から始まる候補だけに重みを加える。列長 $N$、種類数 $C$、区間数 $K$ で、入力検査は $O(N+C)$。実現可能な $N\ge2$・$K\ge1$ で、時間 $O(C+KN\log N)$、復元用の表を含む領域 $O(C+KN)$。

検索例：区間ごとの異種数を最小化、種類の重みを区間内で重複計上しない、weighted distinct-count partition.
