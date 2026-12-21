---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_disk_range_add_points.cpp
    title: tests/daily_disk_range_add_points.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/DiskRangeAddPoints.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/DiskRangeAddPoints.hpp
  bundledCode: "#line 2 \"daily/geometry/DiskRangeAddPoints.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/DiskRangeAddPoints.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#include <cstdint>\n\nnamespace eez::daily\
    \ {\n\n// Each coordinate must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t\
    \ x, y;\n    friend auto operator<=>(const IntPoint&, const IntPoint&) = default;\n\
    };\n\nconstexpr std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n   \
    \ return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr\
    \ int orientation(IntPoint a, IntPoint b, IntPoint c) {\n    auto v = cross(a,\
    \ b, c);\n    return (v > 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint\
    \ a, IntPoint b, IntPoint p) {\n    return cross(a, b, p) == 0 && std::min(a,\
    \ b) <= p && p <= std::max(a, b);\n}\nconstexpr std::int64_t squared_distance(IntPoint\
    \ a, IntPoint b) {\n    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x +\
    \ y * y;\n}\n\nenum class SegmentRelation { disjoint, touch, proper_cross, overlap\
    \ };\nconstexpr SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint\
    \ c, IntPoint d) {\n    using R = SegmentRelation;\n    int x = orientation(a,\
    \ b, c), y = orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
    #line 5 \"daily/geometry/DiskRangeAddPoints.hpp\"\n#include <cstddef>\n#line 7\
    \ \"daily/geometry/DiskRangeAddPoints.hpp\"\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// T with Op\
    \ and identity is a commutative monoid.\ntemplate<class T, class Op>\nclass DiskRangeAddPoints\
    \ {\n    using I = std::int64_t;\n    struct Box {\n        IntPoint lo, hi;\n\
    \        I near2(IntPoint p) const {\n            return squared_distance(p,{std::clamp(p.x,lo.x,hi.x),std::clamp(p.y,lo.y,hi.y)});\n\
    \        }\n        I far2(IntPoint p) const {\n            const I x = std::max(hi.x-p.x,p.x-lo.x),\
    \ y = std::max(hi.y-p.y,p.y-lo.y);\n            return x*x + y*y;\n        }\n\
    \        Box merge(Box b) const {\n            return { {std::min(lo.x,b.lo.x),std::min(lo.y,b.lo.y)},\n\
    \                     {std::max(hi.x,b.hi.x),std::max(hi.y,b.hi.y)} };\n     \
    \   }\n    };\n    struct Node { Box box; T lazy; };\n    struct Entry { IntPoint\
    \ p; std::size_t id; };\n    T identity_;\n    Op op_;\n    std::vector<Node>\
    \ nodes_;\n    std::vector<std::size_t> perm_, inverse_;\n\n    static void validate(IntPoint\
    \ p) {\n        constexpr I bound = 1000000000;\n        if (p.x < -bound || p.x\
    \ > bound || p.y < -bound || p.y > bound)\n            throw std::out_of_range(\"\
    disk coverage coordinate out of range\");\n    }\n    void build(std::vector<Entry>&\
    \ a,std::size_t l,std::size_t r,bool axis) {\n        const auto v=nodes_.size();\n\
    \        nodes_.push_back({ {a[l].p,a[l].p},identity_ });\n        if (r-l==1)\
    \ { perm_[l]=a[l].id; inverse_[a[l].id]=l; return; }\n        const auto m=l+(r-l)/2;\n\
    \        std::nth_element(a.begin()+l,a.begin()+m,a.begin()+r,[axis](Entry x,Entry\
    \ y) {\n            auto u=axis?x.p.y:x.p.x, w=axis?y.p.y:y.p.x;\n           \
    \ return u!=w?u<w:x.id<y.id;\n        });\n        build(a,l,m,!axis);\n     \
    \   build(a,m,r,!axis);\n        nodes_[v].box=nodes_[v+1].box.merge(nodes_[v+2*(m-l)].box);\n\
    \    }\n    void update(std::size_t v,std::size_t l,std::size_t r,IntPoint p,I\
    \ radius2,const T& weight) {\n        auto& node=nodes_[v];\n        if (node.box.near2(p)>radius2)\
    \ return;\n        if (node.box.far2(p)<=radius2) { node.lazy=op_(node.lazy,weight);\
    \ return; }\n        // Singleton boxes have equal near2 and far2, so split only\
    \ nonleaves.\n        const auto m=l+(r-l)/2;\n        update(v+1,l,m,p,radius2,weight);\n\
    \        update(v+2*(m-l),m,r,p,radius2,weight);\n    }\n    void collect(std::size_t\
    \ v,std::size_t l,std::size_t r,const T& up,std::vector<T>& out) const {\n   \
    \     const T acc=op_(up,nodes_[v].lazy);\n        if (r-l==1) { out[perm_[l]]=acc;\
    \ return; }\n        const auto m=l+(r-l)/2;\n        collect(v+1,l,m,acc,out);\n\
    \        collect(v+2*(m-l),m,r,acc,out);\n    }\npublic:\n    DiskRangeAddPoints(std::span<const\
    \ IntPoint> points,T identity,Op op)\n        : identity_(std::move(identity)),op_(std::move(op))\
    \ {\n        const auto n=points.size();\n        if (n>nodes_.max_size()/2) throw\
    \ std::length_error(\"too many disk coverage points\");\n        std::vector<Entry>\
    \ a;\n        a.reserve(n);\n        for (std::size_t i=0;i<n;++i) {\n       \
    \     validate(points[i]);\n            a.push_back({points[i],i});\n        }\n\
    \        perm_.resize(n);\n        inverse_.resize(n);\n        if (n) {\n   \
    \         nodes_.reserve(2*n-1);\n            build(a,0,n,false);\n        }\n\
    \    }\n    std::size_t size() const { return perm_.size(); }\n    // radius_squared\
    \ is already squared; valid range is [0, INT64_MAX].\n    void add_disk(IntPoint\
    \ center,I radius_squared,const T& weight) {\n        validate(center);\n    \
    \    if (radius_squared<0) throw std::invalid_argument(\"negative squared radius\"\
    );\n        if (size()) update(0,0,size(),center,radius_squared,weight);\n   \
    \ }\n    T value(std::size_t id) const {\n        auto i=inverse_.at(id);\n  \
    \      std::size_t l=0,r=size(),v=0;\n        T acc=identity_;\n        for (;;)\
    \ {\n            acc=op_(acc,nodes_[v].lazy);\n            if (r-l==1) return\
    \ acc;\n            const auto m=l+(r-l)/2;\n            if (i<m) { ++v; r=m;\
    \ }\n            else { v+=2*(m-l); l=m; }\n        }\n    }\n    std::vector<T>\
    \ values() const {\n        std::vector<T> out(size(),identity_);\n        if\
    \ (size()) collect(0,0,size(),identity_,out);\n        return out;\n    }\n};\n\
    \n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/DiskRangeAddPoints.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/DiskRangeAddPoints.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\n// T with Op and identity is a commutative\
    \ monoid.\ntemplate<class T, class Op>\nclass DiskRangeAddPoints {\n    using\
    \ I = std::int64_t;\n    struct Box {\n        IntPoint lo, hi;\n        I near2(IntPoint\
    \ p) const {\n            return squared_distance(p,{std::clamp(p.x,lo.x,hi.x),std::clamp(p.y,lo.y,hi.y)});\n\
    \        }\n        I far2(IntPoint p) const {\n            const I x = std::max(hi.x-p.x,p.x-lo.x),\
    \ y = std::max(hi.y-p.y,p.y-lo.y);\n            return x*x + y*y;\n        }\n\
    \        Box merge(Box b) const {\n            return { {std::min(lo.x,b.lo.x),std::min(lo.y,b.lo.y)},\n\
    \                     {std::max(hi.x,b.hi.x),std::max(hi.y,b.hi.y)} };\n     \
    \   }\n    };\n    struct Node { Box box; T lazy; };\n    struct Entry { IntPoint\
    \ p; std::size_t id; };\n    T identity_;\n    Op op_;\n    std::vector<Node>\
    \ nodes_;\n    std::vector<std::size_t> perm_, inverse_;\n\n    static void validate(IntPoint\
    \ p) {\n        constexpr I bound = 1000000000;\n        if (p.x < -bound || p.x\
    \ > bound || p.y < -bound || p.y > bound)\n            throw std::out_of_range(\"\
    disk coverage coordinate out of range\");\n    }\n    void build(std::vector<Entry>&\
    \ a,std::size_t l,std::size_t r,bool axis) {\n        const auto v=nodes_.size();\n\
    \        nodes_.push_back({ {a[l].p,a[l].p},identity_ });\n        if (r-l==1)\
    \ { perm_[l]=a[l].id; inverse_[a[l].id]=l; return; }\n        const auto m=l+(r-l)/2;\n\
    \        std::nth_element(a.begin()+l,a.begin()+m,a.begin()+r,[axis](Entry x,Entry\
    \ y) {\n            auto u=axis?x.p.y:x.p.x, w=axis?y.p.y:y.p.x;\n           \
    \ return u!=w?u<w:x.id<y.id;\n        });\n        build(a,l,m,!axis);\n     \
    \   build(a,m,r,!axis);\n        nodes_[v].box=nodes_[v+1].box.merge(nodes_[v+2*(m-l)].box);\n\
    \    }\n    void update(std::size_t v,std::size_t l,std::size_t r,IntPoint p,I\
    \ radius2,const T& weight) {\n        auto& node=nodes_[v];\n        if (node.box.near2(p)>radius2)\
    \ return;\n        if (node.box.far2(p)<=radius2) { node.lazy=op_(node.lazy,weight);\
    \ return; }\n        // Singleton boxes have equal near2 and far2, so split only\
    \ nonleaves.\n        const auto m=l+(r-l)/2;\n        update(v+1,l,m,p,radius2,weight);\n\
    \        update(v+2*(m-l),m,r,p,radius2,weight);\n    }\n    void collect(std::size_t\
    \ v,std::size_t l,std::size_t r,const T& up,std::vector<T>& out) const {\n   \
    \     const T acc=op_(up,nodes_[v].lazy);\n        if (r-l==1) { out[perm_[l]]=acc;\
    \ return; }\n        const auto m=l+(r-l)/2;\n        collect(v+1,l,m,acc,out);\n\
    \        collect(v+2*(m-l),m,r,acc,out);\n    }\npublic:\n    DiskRangeAddPoints(std::span<const\
    \ IntPoint> points,T identity,Op op)\n        : identity_(std::move(identity)),op_(std::move(op))\
    \ {\n        const auto n=points.size();\n        if (n>nodes_.max_size()/2) throw\
    \ std::length_error(\"too many disk coverage points\");\n        std::vector<Entry>\
    \ a;\n        a.reserve(n);\n        for (std::size_t i=0;i<n;++i) {\n       \
    \     validate(points[i]);\n            a.push_back({points[i],i});\n        }\n\
    \        perm_.resize(n);\n        inverse_.resize(n);\n        if (n) {\n   \
    \         nodes_.reserve(2*n-1);\n            build(a,0,n,false);\n        }\n\
    \    }\n    std::size_t size() const { return perm_.size(); }\n    // radius_squared\
    \ is already squared; valid range is [0, INT64_MAX].\n    void add_disk(IntPoint\
    \ center,I radius_squared,const T& weight) {\n        validate(center);\n    \
    \    if (radius_squared<0) throw std::invalid_argument(\"negative squared radius\"\
    );\n        if (size()) update(0,0,size(),center,radius_squared,weight);\n   \
    \ }\n    T value(std::size_t id) const {\n        auto i=inverse_.at(id);\n  \
    \      std::size_t l=0,r=size(),v=0;\n        T acc=identity_;\n        for (;;)\
    \ {\n            acc=op_(acc,nodes_[v].lazy);\n            if (r-l==1) return\
    \ acc;\n            const auto m=l+(r-l)/2;\n            if (i<m) { ++v; r=m;\
    \ }\n            else { v+=2*(m-l); l=m; }\n        }\n    }\n    std::vector<T>\
    \ values() const {\n        std::vector<T> out(size(),identity_);\n        if\
    \ (size()) collect(0,0,size(),identity_,out);\n        return out;\n    }\n};\n\
    \n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/DiskRangeAddPoints.hpp
  requiredBy:
  - tests/daily_disk_range_add_points.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/DiskRangeAddPoints.hpp
layout: document
title: "\u56FA\u5B9A\u70B9\u96C6\u5408\u3078\u306E\u5186\u677F\u4E00\u62EC\u52A0\u7B97"
---

## 問題

固定された整数点の列に対し、閉円板に含まれる全点に重みを加える操作と、指定した点または全点の累積値を求める操作を処理する。

## API

- `DiskRangeAddPoints(points, identity, op)`：`IntPoint` の列と可換モノイドを渡す。点の ID は 0-indexed の入力順。
  `op` は const で呼べる結合的・可換な演算、`identity` はその単位元。時間順に依存する更新には使えない。同座標の点も別 ID。
- `add_disk(center, radius_squared, weight)`：中心と**半径の二乗** $R^2$ を渡す。距離の二乗が $R^2$ 以下の点すべてに重みを加える。 $R^2$ は非負の符号付き64ビット整数。
- `value(id)`：1点の累積値。範囲外のIDは `std::out_of_range`。`values()`：全点の累積値を入力順に返す。初期値は全点で `identity`、点がなければ空。
- 点・中心の各座標は絶対値 $10^9$ 以下。座標判定は整数のみ。座標範囲外は `std::out_of_range`、負の半径二乗は `std::invalid_argument`。点集合が空でも更新引数を検査する。重みの演算・桁あふれの条件は `op` に従う。

~~~cpp
#include "daily/geometry/DiskRangeAddPoints.hpp"
#include <cassert>
#include <functional>
int main() {
    const eez::daily::IntPoint points[] = { {0,0}, {1,1}, {2,0} };
    eez::daily::DiskRangeAddPoints index(points, 0LL, std::plus<>{});
    index.add_disk({0,0}, 2, 5);
    index.add_disk({1,1}, 0, -2);
    assert(index.value(0) == 5 && index.value(1) == 3 && index.value(2) == 0);
}
~~~

## 計算量

演算 `op` を定数時間とする。点数 $N$ に対して構築は平均 $O(N\log N)$、領域 $O(N)$、1点の照会は $O(\log N)$、全点の照会は $O(N)$。

更新は k-d 木の外接箱を完全に含む部分木にまとめて適用し、交わらない部分木を省く。訪問節点数に比例し、1回の更新は最悪 $O(N)$。根の外接箱全体を含む場合や互いに交わらない場合は $O(1)$。
