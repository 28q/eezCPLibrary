---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/rectangle_intersection_components.cpp
    title: benchmarks/rectangle_intersection_components.cpp
  - icon: ':warning:'
    path: fast/geometry/RectangleIntersectionComponents.hpp
    title: "\u9577\u65B9\u5F62\u306E\u4EA4\u5DEE\u30B0\u30E9\u30D5\u306E\u9023\u7D50\
      \u6210\u5206\u3068\u5168\u57DF\u68EE"
  - icon: ':warning:'
    path: tests/daily_rectangle_intersection_pairs.cpp
    title: tests/daily_rectangle_intersection_pairs.cpp
  - icon: ':warning:'
    path: tests/rectangle_intersection_components.cpp
    title: tests/rectangle_intersection_components.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/RectangleIntersectionPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectangleIntersectionPairs.hpp
  bundledCode: "#line 2 \"daily/geometry/RectangleIntersectionPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/RectangleIntersectionPairs.hpp.html\n\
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
    } // namespace eez::daily\n#line 4 \"daily/geometry/RectangleIntersectionPairs.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/geometry/RectangleIntersectionPairs.hpp\"\
    \n#include <cstdint>\n#include <functional>\n#include <queue>\n#include <span>\n\
    #line 11 \"daily/geometry/RectangleIntersectionPairs.hpp\"\n#include <type_traits>\n\
    #line 14 \"daily/geometry/RectangleIntersectionPairs.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct IntersectionRectangle { std::int64_t xl,xr,yl,yr; };\nenum class\
    \ RectangleIntersectionMode { closed, positive_area };\n\n// emit(i,j) with i<j.\
    \ Stop with a false return from emit; void always continues.\ntemplate<class Emit>\n\
    bool enumerate_rectangle_intersections(std::span<const IntersectionRectangle>\
    \ boxes,Emit&& emit,\n        RectangleIntersectionMode mode=RectangleIntersectionMode::closed)\
    \ {\n    using Z=std::size_t;\n    using I=std::int64_t;\n    const bool strict=mode==RectangleIntersectionMode::positive_area;\n\
    \    std::vector<Z> by_x,by_y,pos(boxes.size());\n    by_x.reserve(boxes.size());\n\
    \    for (Z i=0;i<boxes.size();++i) {\n        auto b=boxes[i];\n        if (b.xl>b.xr\
    \ || b.yl>b.yr) throw std::invalid_argument(\"inverted rectangle\");\n       \
    \ if (!strict || (b.xl!=b.xr && b.yl!=b.yr)) by_x.push_back(i);\n    }\n    by_y=by_x;\n\
    \    std::sort(by_x.begin(),by_x.end(),[&](Z a,Z b) { return boxes[a].xl<boxes[b].xl;\
    \ });\n    std::sort(by_y.begin(),by_y.end(),[&](Z a,Z b) { return boxes[a].yl<boxes[b].yl;\
    \ });\n    for (Z i=0;i<by_y.size();++i) pos[by_y[i]]=i;\n\n    struct End { bool\
    \ active=false; I value=0; };\n    auto max=[](End a,End b) {\n        return\
    \ !a.active || (b.active && b.value>a.value)?b:a;\n    };\n    SegmentTree<End,decltype(max)>\
    \ active(by_y.size(),End{},max);\n    using Event=std::pair<I,Z>; // x-right,\
    \ y-rank\n    std::priority_queue<Event,std::vector<Event>,std::greater<>> expires;\n\
    \    auto beyond=[strict](I lo,I hi) { return strict?lo>=hi:lo>hi; };\n    for\
    \ (auto i:by_x) {\n        const auto b=boxes[i];\n        while (!expires.empty()\
    \ && beyond(b.xl,expires.top().first)) {\n            active.set(expires.top().second,End{});\n\
    \            expires.pop();\n        }\n        auto below=[&](End end) { return\
    \ !end.active || beyond(b.yl,end.value); };\n        for (Z y=0;;++y) {\n    \
    \        y=active.max_right(y,below);\n            if (y==by_y.size()) break;\n\
    \            const Z j=by_y[y];\n            if (beyond(boxes[j].yl,b.yr)) break;\n\
    \            const auto a=std::min(i,j), c=std::max(i,j);\n            if constexpr\
    \ (std::is_void_v<std::invoke_result_t<Emit&,Z,Z>>) std::invoke(emit,a,c);\n \
    \           else if (!std::invoke(emit,a,c)) return false;\n        }\n      \
    \  active.set(pos[i],End{true,b.yr});\n        expires.emplace(b.xr,pos[i]);\n\
    \    }\n    return true;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectangleIntersectionPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/RectangleIntersectionPairs.hpp.html\n\
    #include \"../data-structure/SegmentTree.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <functional>\n#include <queue>\n#include\
    \ <span>\n#include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct IntersectionRectangle { std::int64_t\
    \ xl,xr,yl,yr; };\nenum class RectangleIntersectionMode { closed, positive_area\
    \ };\n\n// emit(i,j) with i<j. Stop with a false return from emit; void always\
    \ continues.\ntemplate<class Emit>\nbool enumerate_rectangle_intersections(std::span<const\
    \ IntersectionRectangle> boxes,Emit&& emit,\n        RectangleIntersectionMode\
    \ mode=RectangleIntersectionMode::closed) {\n    using Z=std::size_t;\n    using\
    \ I=std::int64_t;\n    const bool strict=mode==RectangleIntersectionMode::positive_area;\n\
    \    std::vector<Z> by_x,by_y,pos(boxes.size());\n    by_x.reserve(boxes.size());\n\
    \    for (Z i=0;i<boxes.size();++i) {\n        auto b=boxes[i];\n        if (b.xl>b.xr\
    \ || b.yl>b.yr) throw std::invalid_argument(\"inverted rectangle\");\n       \
    \ if (!strict || (b.xl!=b.xr && b.yl!=b.yr)) by_x.push_back(i);\n    }\n    by_y=by_x;\n\
    \    std::sort(by_x.begin(),by_x.end(),[&](Z a,Z b) { return boxes[a].xl<boxes[b].xl;\
    \ });\n    std::sort(by_y.begin(),by_y.end(),[&](Z a,Z b) { return boxes[a].yl<boxes[b].yl;\
    \ });\n    for (Z i=0;i<by_y.size();++i) pos[by_y[i]]=i;\n\n    struct End { bool\
    \ active=false; I value=0; };\n    auto max=[](End a,End b) {\n        return\
    \ !a.active || (b.active && b.value>a.value)?b:a;\n    };\n    SegmentTree<End,decltype(max)>\
    \ active(by_y.size(),End{},max);\n    using Event=std::pair<I,Z>; // x-right,\
    \ y-rank\n    std::priority_queue<Event,std::vector<Event>,std::greater<>> expires;\n\
    \    auto beyond=[strict](I lo,I hi) { return strict?lo>=hi:lo>hi; };\n    for\
    \ (auto i:by_x) {\n        const auto b=boxes[i];\n        while (!expires.empty()\
    \ && beyond(b.xl,expires.top().first)) {\n            active.set(expires.top().second,End{});\n\
    \            expires.pop();\n        }\n        auto below=[&](End end) { return\
    \ !end.active || beyond(b.yl,end.value); };\n        for (Z y=0;;++y) {\n    \
    \        y=active.max_right(y,below);\n            if (y==by_y.size()) break;\n\
    \            const Z j=by_y[y];\n            if (beyond(boxes[j].yl,b.yr)) break;\n\
    \            const auto a=std::min(i,j), c=std::max(i,j);\n            if constexpr\
    \ (std::is_void_v<std::invoke_result_t<Emit&,Z,Z>>) std::invoke(emit,a,c);\n \
    \           else if (!std::invoke(emit,a,c)) return false;\n        }\n      \
    \  active.set(pos[i],End{true,b.yr});\n        expires.emplace(b.xr,pos[i]);\n\
    \    }\n    return true;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/geometry/RectangleIntersectionPairs.hpp
  requiredBy:
  - fast/geometry/RectangleIntersectionComponents.hpp
  - benchmarks/rectangle_intersection_components.cpp
  - tests/rectangle_intersection_components.cpp
  - tests/daily_rectangle_intersection_pairs.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/RectangleIntersectionPairs.hpp
layout: document
title: "\u4EA4\u308F\u308B\u9577\u65B9\u5F62\u306E\u7D44\u306E\u5217\u6319"
---

## 問題

軸平行長方形が複数与えられる。共通部分を持つ長方形の組を列挙する。または、正の面積で重なる組だけを列挙する。

## API

- `enumerate_rectangle_intersections(boxes, emit, mode)`：`IntersectionRectangle{xl,xr,yl,yr}` の列を渡す。見つかった組ごとに `emit(i,j)` を1回呼ぶ。元の入力の0始まり添字で $i<j$、全体の列挙順は未規定。同じ座標の別長方形も区別する。座標は符号付き64ビットの全範囲。
- 既定の `RectangleIntersectionMode::closed` は辺や頂点だけの接触、線分・点への退化も含む。`positive_area` では除外する。逆転した座標区間はどのモードでも `std::invalid_argument`。検査はコールバックを呼ぶ前に行う。
- `emit` が `void` なら最後まで列挙する。真偽値を返す場合、偽で中断する。関数は、偽を返したコールバックで中断した場合に `false`、中断しなければ（報告が0件でも） `true`。同じ二つの長方形を複数回報告しない。

~~~cpp
#include "daily/geometry/RectangleIntersectionPairs.hpp"
#include <cassert>
int main() {
    const eez::daily::IntersectionRectangle r[] = { {0,2,0,2}, {2,3,1,4}, {4,5,4,5} };
    int pairs=0;
    eez::daily::enumerate_rectangle_intersections(r,[&](auto i,auto j) {
        assert(i==0 && j==1);
        ++pairs;
    });
    assert(pairs==1);
}
~~~

## 計算量

長方形の個数を $N$、実際に報告した組の数を $K$ とする。
コールバックの処理を除いて、$N\ge2$ で時間 $O((N+K)\log N)$、追加領域 $O(N)$。組全体をメモリに保持しない。

$x$ 方向に走査し、$y$ 区間の下端で並べたセグメント木に、現在有効な上端の最大値を持つ。上端が交差条件を満たす候補へ境界探索で飛ぶ。
