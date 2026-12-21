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
    path: tests/daily_axis_aligned_square_coverage.cpp
    title: tests/daily_axis_aligned_square_coverage.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/AxisAlignedSquareCoverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/AxisAlignedSquareCoverage.hpp
  bundledCode: "#line 2 \"daily/geometry/AxisAlignedSquareCoverage.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/AxisAlignedSquareCoverage.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 4 \"daily/geometry/AxisAlignedSquareCoverage.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/geometry/AxisAlignedSquareCoverage.hpp\"\
    \n#include <cstdint>\n#line 9 \"daily/geometry/AxisAlignedSquareCoverage.hpp\"\
    \n#include <span>\n#line 12 \"daily/geometry/AxisAlignedSquareCoverage.hpp\"\n\
    \nnamespace eez::daily {\n\nclass AxisAlignedSquareCoverage {\npublic:\n    using\
    \ I=std::int64_t;\n    using U=std::uint64_t;\n    struct Point { I x,y; };\n\
    \    struct Square { I x,y; U side; std::size_t count; };\n\nprivate:\n    struct\
    \ Entry { I x; std::size_t y; };\n    std::vector<Entry> by_x_;\n    std::vector<I>\
    \ ys_;\n\n    static U gap(I hi,I lo) { return U(hi)-U(lo); } // hi >= lo\n  \
    \  Square scan(U side,std::size_t cutoff) const {\n        if (by_x_.empty())\
    \ return {0,0,side,0};\n        std::vector<std::size_t> low(ys_.size());\n  \
    \      for (std::size_t i=0,l=0;i<ys_.size();++i) {\n            while (gap(ys_[i],ys_[l])>side)\
    \ ++l;\n            low[i]=l;\n        }\n        struct Candidate { I count;\
    \ std::size_t id; };\n        std::vector<Candidate> initial(ys_.size());\n  \
    \      for (std::size_t i=0;i<ys_.size();++i) initial[i]={0,i};\n        auto\
    \ op=[](Candidate a,Candidate b) {\n            if (a.count!=b.count) return a.count>b.count?a:b;\n\
    \            return a.id<b.id?a:b;\n        };\n        auto add=[](I delta,Candidate\
    \ a) { return Candidate{a.count+delta,a.id}; };\n        auto compose=[](I a,I\
    \ b) { return a+b; };\n        const Candidate identity{std::numeric_limits<I>::min(),ys_.size()};\n\
    \        auto tree=make_lazy_segment_tree<I>(std::move(initial),identity,op,add,compose);\n\
    \n        Square best{by_x_.front().x,ys_.front(),side,0};\n        auto update=[&](std::size_t\
    \ index,I weight) {\n            const auto y=by_x_[index].y;\n            tree.apply(low[y],y+1,weight);\n\
    \        };\n        for (std::size_t l=0,r=0;r<by_x_.size();++r) {\n        \
    \    while (gap(by_x_[r].x,by_x_[l].x)>side) update(l++,-1);\n            update(r,1);\n\
    \            auto [cnt,j]=tree.all_fold();\n            if (std::size_t(cnt)>best.count)\
    \ {\n                best={by_x_[l].x,ys_[j],side,std::size_t(cnt)};\n       \
    \         if (best.count>=cutoff) return best; // Feasibility only unless counting\
    \ all.\n            }\n        }\n        return best;\n    }\n\npublic:\n   \
    \ explicit AxisAlignedSquareCoverage(std::span<const Point> points) {\n      \
    \  if (points.size()>U(std::numeric_limits<I>::max()))\n            throw std::length_error(\"\
    too many points for square coverage\");\n        ys_.reserve(points.size());\n\
    \        by_x_.reserve(points.size());\n        for (auto p:points) ys_.push_back(p.y);\n\
    \        std::sort(ys_.begin(),ys_.end());\n        ys_.erase(std::unique(ys_.begin(),ys_.end()),ys_.end());\n\
    \        for (auto p:points) {\n            auto j=std::lower_bound(ys_.begin(),ys_.end(),p.y)-ys_.begin();\n\
    \            by_x_.push_back({p.x,std::size_t(j)});\n        }\n        std::sort(by_x_.begin(),by_x_.end(),[](Entry\
    \ a,Entry b) { return a.x<b.x; });\n    }\n    Square max_covered(U side) const\
    \ {\n        return scan(side,std::numeric_limits<std::size_t>::max());\n    }\n\
    \    std::optional<Square> minimum_cover(std::size_t k) const {\n        if (k>by_x_.size())\
    \ return std::nullopt;\n        if (k<=1) return max_covered(0);\n        U lo=0,hi=std::max(gap(by_x_.back().x,by_x_.front().x),gap(ys_.back(),ys_.front()));\n\
    \        while (lo<hi) {\n            const U mid=lo+(hi-lo)/2;\n            if\
    \ (scan(mid,k).count>=k) hi=mid;\n            else lo=mid+1;\n        }\n    \
    \    return max_covered(lo);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/AxisAlignedSquareCoverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/AxisAlignedSquareCoverage.hpp.html\n\
    #include \"../data-structure/LazySegmentTree.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    class AxisAlignedSquareCoverage {\npublic:\n    using I=std::int64_t;\n    using\
    \ U=std::uint64_t;\n    struct Point { I x,y; };\n    struct Square { I x,y; U\
    \ side; std::size_t count; };\n\nprivate:\n    struct Entry { I x; std::size_t\
    \ y; };\n    std::vector<Entry> by_x_;\n    std::vector<I> ys_;\n\n    static\
    \ U gap(I hi,I lo) { return U(hi)-U(lo); } // hi >= lo\n    Square scan(U side,std::size_t\
    \ cutoff) const {\n        if (by_x_.empty()) return {0,0,side,0};\n        std::vector<std::size_t>\
    \ low(ys_.size());\n        for (std::size_t i=0,l=0;i<ys_.size();++i) {\n   \
    \         while (gap(ys_[i],ys_[l])>side) ++l;\n            low[i]=l;\n      \
    \  }\n        struct Candidate { I count; std::size_t id; };\n        std::vector<Candidate>\
    \ initial(ys_.size());\n        for (std::size_t i=0;i<ys_.size();++i) initial[i]={0,i};\n\
    \        auto op=[](Candidate a,Candidate b) {\n            if (a.count!=b.count)\
    \ return a.count>b.count?a:b;\n            return a.id<b.id?a:b;\n        };\n\
    \        auto add=[](I delta,Candidate a) { return Candidate{a.count+delta,a.id};\
    \ };\n        auto compose=[](I a,I b) { return a+b; };\n        const Candidate\
    \ identity{std::numeric_limits<I>::min(),ys_.size()};\n        auto tree=make_lazy_segment_tree<I>(std::move(initial),identity,op,add,compose);\n\
    \n        Square best{by_x_.front().x,ys_.front(),side,0};\n        auto update=[&](std::size_t\
    \ index,I weight) {\n            const auto y=by_x_[index].y;\n            tree.apply(low[y],y+1,weight);\n\
    \        };\n        for (std::size_t l=0,r=0;r<by_x_.size();++r) {\n        \
    \    while (gap(by_x_[r].x,by_x_[l].x)>side) update(l++,-1);\n            update(r,1);\n\
    \            auto [cnt,j]=tree.all_fold();\n            if (std::size_t(cnt)>best.count)\
    \ {\n                best={by_x_[l].x,ys_[j],side,std::size_t(cnt)};\n       \
    \         if (best.count>=cutoff) return best; // Feasibility only unless counting\
    \ all.\n            }\n        }\n        return best;\n    }\n\npublic:\n   \
    \ explicit AxisAlignedSquareCoverage(std::span<const Point> points) {\n      \
    \  if (points.size()>U(std::numeric_limits<I>::max()))\n            throw std::length_error(\"\
    too many points for square coverage\");\n        ys_.reserve(points.size());\n\
    \        by_x_.reserve(points.size());\n        for (auto p:points) ys_.push_back(p.y);\n\
    \        std::sort(ys_.begin(),ys_.end());\n        ys_.erase(std::unique(ys_.begin(),ys_.end()),ys_.end());\n\
    \        for (auto p:points) {\n            auto j=std::lower_bound(ys_.begin(),ys_.end(),p.y)-ys_.begin();\n\
    \            by_x_.push_back({p.x,std::size_t(j)});\n        }\n        std::sort(by_x_.begin(),by_x_.end(),[](Entry\
    \ a,Entry b) { return a.x<b.x; });\n    }\n    Square max_covered(U side) const\
    \ {\n        return scan(side,std::numeric_limits<std::size_t>::max());\n    }\n\
    \    std::optional<Square> minimum_cover(std::size_t k) const {\n        if (k>by_x_.size())\
    \ return std::nullopt;\n        if (k<=1) return max_covered(0);\n        U lo=0,hi=std::max(gap(by_x_.back().x,by_x_.front().x),gap(ys_.back(),ys_.front()));\n\
    \        while (lo<hi) {\n            const U mid=lo+(hi-lo)/2;\n            if\
    \ (scan(mid,k).count>=k) hi=mid;\n            else lo=mid+1;\n        }\n    \
    \    return max_covered(lo);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/geometry/AxisAlignedSquareCoverage.hpp
  requiredBy:
  - tests/daily_axis_aligned_square_coverage.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/AxisAlignedSquareCoverage.hpp
layout: document
title: "\u70B9\u3092\u6700\u3082\u591A\u304F\u542B\u3080\u6B63\u65B9\u5F62\u3068\u6700\
  \u5C0F\u306E\u8FBA\u9577"
---

## 問題

平面上の整数点に対して、指定した辺長の軸平行閉正方形に含められる点の最大個数を求める。または、少なくとも $K$ 点を含む軸平行閉正方形の最小の辺長を求める。

## API

- `AxisAlignedSquareCoverage(points)`：`Point{x,y}` の列。各座標は符号付き64ビット。同座標の点も個別に数える。
- `max_covered(side)`：辺長 `side` で最大個数を達成する正方形の一例を返す。空集合では `{0,0,side,0}`。同点時に辞書順最小の左下座標を保証しない。
- `minimum_cover(k)`：最小辺長の正方形を返す。 $K>N$ なら `std::nullopt`。`K<=1` かつ実現可能なら辺長0で最多点を含む正方形を返す。一般に `count` は要求値 $K$ と一致するとは限らない。
- `Square{x,y,side,count}` の `x,y` は左下座標、`side` は符号なし64ビットの辺長、`count` はその正方形に含む実際の点数。境界上の点も数える。右上の座標は符号付き64ビットに収まるとは限らないので、必要なら十分な幅の整数型（例: 符号付き128ビット）で足す。

~~~cpp
#include "daily/geometry/AxisAlignedSquareCoverage.hpp"
#include <cassert>
int main() {
    using S = eez::daily::AxisAlignedSquareCoverage;
    const S::Point points[] = { {0,0}, {2,1}, {4,1} };
    const S index(points);
    const auto r = index.minimum_cover(2);
    assert(r && r->side==2 && r->count==2);
}
~~~

## 計算量

点数 $N\ge2$ に対して構築と固定辺長の照会は各 $O(N\log N)$、領域 $O(N)$。$N\le1$ は定数時間。
座標の最大幅のビット数を $B$ とすると、最小辺長の照会は $O((B+1)N\log N)$（二分探索は最大64回）。

候補となる左下の $y$ 座標ごとの点数を、$x$ 方向の幅が辺長以内となる窓を動かしながら区間加算で更新する。
