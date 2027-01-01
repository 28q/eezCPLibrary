---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingDepthSubtreeCredits.hpp
    title: "\u6DF1\u3055\u306E\u5076\u5947\u3067\u7B26\u53F7\u304C\u53CD\u8EE2\u3059\
      \u308B\u90E8\u5206\u6728\u52A0\u7B97"
  - icon: ':warning:'
    path: daily/algorithm/DownstreamFillUpstreamDrain.hpp
    title: "\u90E8\u5206\u6728\u306E\u4E00\u62EC\u8A2D\u5B9A\u3068\u6839\u3078\u306E\
      \u30D1\u30B9\u306E\u4E00\u62EC\u89E3\u9664"
  - icon: ':warning:'
    path: daily/algorithm/UniformSingleOverwriteExpectation.hpp
    title: "\u533A\u9593\u306E\u4E00\u8981\u7D20\u3092\u4E00\u69D8\u306B\u9078\u3076\
      \u4E0A\u66F8\u304D\u5F8C\u306E\u671F\u5F85\u5024"
  - icon: ':warning:'
    path: tests/daily_standard_structures.cpp
    title: tests/daily_standard_structures.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_30.cpp
    title: tests/sequence_transforms/range2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_28.cpp
    title: tests/sequence_transport/batch2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_28.cpp
    title: tests/sequence_transport/official2_28.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-range-affine-point-get.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-range-affine-point-get.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DualSegmentTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DualSegmentTree.hpp
  bundledCode: "#line 2 \"daily/data-structure/DualSegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DualSegmentTree.hpp.html\n\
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
    } // namespace eez::daily\n#line 4 \"daily/data-structure/DualSegmentTree.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\n\n// Range actions without an\
    \ aggregate; compose(newer, older) means newer after older.\ntemplate<class S,\
    \ class F, class Mapping, class Compose>\nclass DualSegmentTree {\n    using I\
    \ = std::size_t;\n    I base_;\n    std::vector<S> values_;\n    [[no_unique_address]]\
    \ Mapping map_;\n    [[no_unique_address]] Compose compose_;\n    std::vector<std::optional<F>>\
    \ tags_;\n\n    void cover(I k, const F& f) {\n        if (tags_[k]) tags_[k]\
    \ = compose_(f, *tags_[k]);\n        else tags_[k] = f;\n    }\n    void push(I\
    \ k) {\n        if (!tags_[k]) return;\n        cover(2 * k, *tags_[k]);\n   \
    \     cover(2 * k + 1, *tags_[k]);\n        tags_[k].reset();\n    }\n    void\
    \ edit(I k, I a, I b, I l, I r, const F& f) {\n        if (r <= a || b <= l) return;\n\
    \        if (l <= a && b <= r) { cover(k, f); return; }\n        push(k);\n  \
    \      const I m = a + (b - a) / 2;\n        edit(2 * k, a, m, l, r, f);\n   \
    \     edit(2 * k + 1, m, b, l, r, f);\n    }\n\npublic:\n    DualSegmentTree(std::vector<S>\
    \ a, Mapping mapping, Compose compose)\n        : base_(segment_tree_detail::leaves(a.size())),\
    \ values_(std::move(a)),\n          map_(std::move(mapping)), compose_(std::move(compose)),\
    \ tags_(2 * base_) {}\n\n    I size() const noexcept { return values_.size();\
    \ }\n    void apply(I l, I r, const F& f) {\n        if (l > r || r > size())\
    \ throw std::out_of_range(\"dual segment tree range\");\n        if (l != r) edit(1,\
    \ 0, base_, l, r, f);\n    }\n    S get(I i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"dual segment tree index\");\n        S value = values_[i];\n\
    \        for (I k = base_ + i; k; k >>= 1)\n            if (tags_[k]) value =\
    \ map_(*tags_[k], value);\n        return value;\n    }\n    void set(I i, S value)\
    \ {\n        if (i >= size()) throw std::out_of_range(\"dual segment tree index\"\
    );\n        const I k = base_ + i;\n        for (auto depth = std::bit_width(base_)\
    \ - 1; depth; --depth) push(k >> depth);\n        tags_[k].reset();\n        values_[i]\
    \ = std::move(value);\n    }\n};\n\n\ntemplate<class F, class S, class Mapping,\
    \ class Compose>\nauto make_dual_segment_tree(std::vector<S> a, Mapping mapping,\
    \ Compose compose) {\n    return DualSegmentTree<S, F, Mapping, Compose>(std::move(a),\
    \ std::move(mapping), std::move(compose));\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DualSegmentTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DualSegmentTree.hpp.html\n\
    #include \"SegmentTree.hpp\"\n#include <optional>\n\nnamespace eez::daily {\n\n\
    // Range actions without an aggregate; compose(newer, older) means newer after\
    \ older.\ntemplate<class S, class F, class Mapping, class Compose>\nclass DualSegmentTree\
    \ {\n    using I = std::size_t;\n    I base_;\n    std::vector<S> values_;\n \
    \   [[no_unique_address]] Mapping map_;\n    [[no_unique_address]] Compose compose_;\n\
    \    std::vector<std::optional<F>> tags_;\n\n    void cover(I k, const F& f) {\n\
    \        if (tags_[k]) tags_[k] = compose_(f, *tags_[k]);\n        else tags_[k]\
    \ = f;\n    }\n    void push(I k) {\n        if (!tags_[k]) return;\n        cover(2\
    \ * k, *tags_[k]);\n        cover(2 * k + 1, *tags_[k]);\n        tags_[k].reset();\n\
    \    }\n    void edit(I k, I a, I b, I l, I r, const F& f) {\n        if (r <=\
    \ a || b <= l) return;\n        if (l <= a && b <= r) { cover(k, f); return; }\n\
    \        push(k);\n        const I m = a + (b - a) / 2;\n        edit(2 * k, a,\
    \ m, l, r, f);\n        edit(2 * k + 1, m, b, l, r, f);\n    }\n\npublic:\n  \
    \  DualSegmentTree(std::vector<S> a, Mapping mapping, Compose compose)\n     \
    \   : base_(segment_tree_detail::leaves(a.size())), values_(std::move(a)),\n \
    \         map_(std::move(mapping)), compose_(std::move(compose)), tags_(2 * base_)\
    \ {}\n\n    I size() const noexcept { return values_.size(); }\n    void apply(I\
    \ l, I r, const F& f) {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    dual segment tree range\");\n        if (l != r) edit(1, 0, base_, l, r, f);\n\
    \    }\n    S get(I i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    dual segment tree index\");\n        S value = values_[i];\n        for (I k =\
    \ base_ + i; k; k >>= 1)\n            if (tags_[k]) value = map_(*tags_[k], value);\n\
    \        return value;\n    }\n    void set(I i, S value) {\n        if (i >=\
    \ size()) throw std::out_of_range(\"dual segment tree index\");\n        const\
    \ I k = base_ + i;\n        for (auto depth = std::bit_width(base_) - 1; depth;\
    \ --depth) push(k >> depth);\n        tags_[k].reset();\n        values_[i] =\
    \ std::move(value);\n    }\n};\n\n\ntemplate<class F, class S, class Mapping,\
    \ class Compose>\nauto make_dual_segment_tree(std::vector<S> a, Mapping mapping,\
    \ Compose compose) {\n    return DualSegmentTree<S, F, Mapping, Compose>(std::move(a),\
    \ std::move(mapping), std::move(compose));\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/data-structure/DualSegmentTree.hpp
  requiredBy:
  - tests/daily_standard_structures.cpp
  - tests/sequence_transforms/range2_30.cpp
  - tests/sequence_transport/batch2_28.cpp
  - tests/sequence_transport/official2_28.cpp
  - daily/algorithm/DownstreamFillUpstreamDrain.hpp
  - daily/algorithm/UniformSingleOverwriteExpectation.hpp
  - daily/algorithm/AlternatingDepthSubtreeCredits.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-daily-range-affine-point-get.test.cpp
documentation_of: daily/data-structure/DualSegmentTree.hpp
layout: document
title: "\u53CC\u5BFE\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u9806\u5E8F\u4ED8\u304D\
  \u533A\u9593\u4F5C\u7528\u3068\u4E00\u70B9\u53D6\u5F97\uFF09"
---

## 与えられるもの

初期値の列と、区間 $[l,r)$ への作用、点の値の照会が与えられます。

## 求めるもの

更新を古い順に適用した結果を、指定位置で求めます。区間全体の集約は作りません。

## 制約（適用条件）

`compose(newer,older)` は古い写像の後に新しい写像を適用します。
作用は可換でなくてもよく、集約用のモノイドや恒等作用の値は不要です。ただし合成した写像の結果は、二つの写像を古い順に適用した結果と一致する必要があります。
`get` が `const` なので、`mapping` は `const` で呼び出せる必要があります。

## API

- `make_dual_segment_tree<F>(a,mapping,compose)`：作用型 `F` を指定。
- `apply(l,r,f)`：半開区間に作用。空区間への作用は何もしません。
  `get(i)`：現在の値。`size()` は列の長さ。逆順・範囲外の添字は `std::out_of_range`。
- `set(i,x)`：その点の古い作用を取り除いて上書きします。他の位置に対する作用は保たれます。

```cpp
#include "daily/data-structure/DualSegmentTree.hpp"
#include <cassert>
struct F { int a,b; };
int main() {
    auto map=[](F f,int x){ return f.a*x+f.b; };
    auto compose=[](F f,F g){ return F{f.a*g.a,f.a*g.b+f.b}; };
    auto seg=eez::daily::make_dual_segment_tree<F>(std::vector<int>{2,5},map,compose);
    seg.apply(0,2,{2,3});
    seg.apply(0,1,{1,4});
    assert(seg.get(0)==11 && seg.get(1)==13);
}
```

## 計算量

- 構築と領域：$O(N)$。
- 区間作用・点取得・点代入：$O(\log N)$ 回の写像演算。$N\le1$ なら有効な操作での演算回数は定数です。
