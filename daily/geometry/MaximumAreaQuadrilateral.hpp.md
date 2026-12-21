---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_maximum_area_quadrilateral.cpp
    title: tests/daily_maximum_area_quadrilateral.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/MaximumAreaQuadrilateral.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MaximumAreaQuadrilateral.hpp
  bundledCode: "#line 2 \"daily/geometry/MaximumAreaQuadrilateral.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/MaximumAreaQuadrilateral.hpp.html\n\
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
    #line 5 \"daily/geometry/MaximumAreaQuadrilateral.hpp\"\n#include <array>\n#include\
    \ <cstddef>\n#line 8 \"daily/geometry/MaximumAreaQuadrilateral.hpp\"\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\n\
    \nstruct AreaQuadrilateral {\n    std::array<std::size_t,4> indices;\n    std::int64_t\
    \ area_twice;\n};\n\nnamespace quadrilateral_detail {\ninline void validate(std::span<const\
    \ IntPoint> p) {\n    constexpr auto b = 1000000000LL;\n    for (const auto v\
    \ : p)\n        if (v.x < -b || v.x > b || v.y < -b || v.y > b)\n            throw\
    \ std::invalid_argument(\"maximum area quadrilateral coordinate outside [-1e9,1e9]\"\
    );\n}\n} // namespace quadrilateral_detail\n\ninline std::optional<AreaQuadrilateral>\n\
    maximum_area_quadrilateral(std::span<const IntPoint> p) {\n    quadrilateral_detail::validate(p);\n\
    \    const auto n = p.size();\n    std::optional<AreaQuadrilateral> best;\n  \
    \  for (std::size_t i=0; i<n; ++i) {\n        for (std::size_t j=i+1; j<n; ++j)\
    \ {\n            std::int64_t mn = 0, mx = 0;\n            std::size_t lo = 0,\
    \ hi = 0;\n            for (std::size_t k=0; k<n; ++k) {\n                const\
    \ auto a = cross(p[i],p[j],p[k]);\n                if (a < mn) { mn = a; lo =\
    \ k; }\n                if (a > mx) { mx = a; hi = k; }\n            }\n     \
    \       if (mn && mx && (!best || mx-mn > best->area_twice))\n               \
    \ best = AreaQuadrilateral{ {i,lo,j,hi}, mx-mn };\n        }\n    }\n    return\
    \ best;\n}\n\n// Requires the vertices of a strictly convex polygon in consecutive\
    \ cyclic order.\ninline std::optional<AreaQuadrilateral>\nmaximum_area_convex_quadrilateral(std::span<const\
    \ IntPoint> p) {\n    quadrilateral_detail::validate(p);\n    const auto n = p.size();\n\
    \    if (n < 4) return std::nullopt;\n    const bool reverse = cross(p[0],p[1],p[2])\
    \ < 0;\n    const auto index = [&](std::size_t i) {\n        if (i >= n) i -=\
    \ n;\n        return reverse ? n - 1 - i : i;\n    };\n    const auto at = [&](std::size_t\
    \ i) { return p[index(i)]; };\n    AreaQuadrilateral best{{0,0,0,0},0};\n    for\
    \ (std::size_t i=0; i<n; ++i) {\n        std::size_t a = i+1, b = i+3;\n     \
    \   for (std::size_t j=i+2; j+1<i+n; ++j) {\n            b = std::max(b,j+1);\n\
    \            auto lo = cross(at(i),at(a),at(j));\n            while (a+1 < j)\
    \ {\n                const auto v = cross(at(i),at(a+1),at(j));\n            \
    \    if (v < lo) break;\n                lo = v;\n                ++a;\n     \
    \       }\n            auto hi = cross(at(i),at(j),at(b));\n            while\
    \ (b+1 < i+n) {\n                const auto v = cross(at(i),at(j),at(b+1));\n\
    \                if (v < hi) break;\n                hi = v;\n               \
    \ ++b;\n            }\n            if (lo+hi > best.area_twice)\n            \
    \    best = AreaQuadrilateral{ {index(i),index(a),index(j),index(b)}, lo+hi };\n\
    \        }\n    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MaximumAreaQuadrilateral.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/MaximumAreaQuadrilateral.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily {\n\nstruct AreaQuadrilateral {\n    std::array<std::size_t,4>\
    \ indices;\n    std::int64_t area_twice;\n};\n\nnamespace quadrilateral_detail\
    \ {\ninline void validate(std::span<const IntPoint> p) {\n    constexpr auto b\
    \ = 1000000000LL;\n    for (const auto v : p)\n        if (v.x < -b || v.x > b\
    \ || v.y < -b || v.y > b)\n            throw std::invalid_argument(\"maximum area\
    \ quadrilateral coordinate outside [-1e9,1e9]\");\n}\n} // namespace quadrilateral_detail\n\
    \ninline std::optional<AreaQuadrilateral>\nmaximum_area_quadrilateral(std::span<const\
    \ IntPoint> p) {\n    quadrilateral_detail::validate(p);\n    const auto n = p.size();\n\
    \    std::optional<AreaQuadrilateral> best;\n    for (std::size_t i=0; i<n; ++i)\
    \ {\n        for (std::size_t j=i+1; j<n; ++j) {\n            std::int64_t mn\
    \ = 0, mx = 0;\n            std::size_t lo = 0, hi = 0;\n            for (std::size_t\
    \ k=0; k<n; ++k) {\n                const auto a = cross(p[i],p[j],p[k]);\n  \
    \              if (a < mn) { mn = a; lo = k; }\n                if (a > mx) {\
    \ mx = a; hi = k; }\n            }\n            if (mn && mx && (!best || mx-mn\
    \ > best->area_twice))\n                best = AreaQuadrilateral{ {i,lo,j,hi},\
    \ mx-mn };\n        }\n    }\n    return best;\n}\n\n// Requires the vertices\
    \ of a strictly convex polygon in consecutive cyclic order.\ninline std::optional<AreaQuadrilateral>\n\
    maximum_area_convex_quadrilateral(std::span<const IntPoint> p) {\n    quadrilateral_detail::validate(p);\n\
    \    const auto n = p.size();\n    if (n < 4) return std::nullopt;\n    const\
    \ bool reverse = cross(p[0],p[1],p[2]) < 0;\n    const auto index = [&](std::size_t\
    \ i) {\n        if (i >= n) i -= n;\n        return reverse ? n - 1 - i : i;\n\
    \    };\n    const auto at = [&](std::size_t i) { return p[index(i)]; };\n   \
    \ AreaQuadrilateral best{{0,0,0,0},0};\n    for (std::size_t i=0; i<n; ++i) {\n\
    \        std::size_t a = i+1, b = i+3;\n        for (std::size_t j=i+2; j+1<i+n;\
    \ ++j) {\n            b = std::max(b,j+1);\n            auto lo = cross(at(i),at(a),at(j));\n\
    \            while (a+1 < j) {\n                const auto v = cross(at(i),at(a+1),at(j));\n\
    \                if (v < lo) break;\n                lo = v;\n               \
    \ ++a;\n            }\n            auto hi = cross(at(i),at(j),at(b));\n     \
    \       while (b+1 < i+n) {\n                const auto v = cross(at(i),at(j),at(b+1));\n\
    \                if (v < hi) break;\n                hi = v;\n               \
    \ ++b;\n            }\n            if (lo+hi > best.area_twice)\n            \
    \    best = AreaQuadrilateral{ {index(i),index(a),index(j),index(b)}, lo+hi };\n\
    \        }\n    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/MaximumAreaQuadrilateral.hpp
  requiredBy:
  - tests/daily_maximum_area_quadrilateral.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/MaximumAreaQuadrilateral.hpp
layout: document
title: "\u70B9\u96C6\u5408\u304B\u3089\u4F5C\u308B\u6700\u5927\u9762\u7A4D\u306E\u56DB\
  \u89D2\u5F62"
---

## 問題

整数座標の点列に対して、4つの点を頂点に持つ自己交差のない四角形の最大面積と、四角形の一例を求める。
凹四角形や隣り合う辺が一直線になる四角形も許し、面積0は除く。

## API

- `eez::daily::maximum_area_quadrilateral(points)`：順不同の `IntPoint` 列を渡す。重複座標があってもよい。4頂点には相異なる座標を選ぶ。正の面積の解がなければ `nullopt`（異なる座標が3つ以下、全点が共線など）。
- `maximum_area_convex_quadrilateral(polygon)`：厳密凸多角形の頂点を周回順に渡す。時計回り・反時計回りとも可。厳密凸・周回順は呼び出し側の前提で、検査しない。4頂点未満なら `nullopt`。
- 返値の `indices` は元の入力の0始まりの番号で、反時計回りの順。先頭位置と最適解の選び方は未規定。`area_twice` は最大面積を2倍した正確な `int64_t` 値（奇数なら面積は半整数）。
- 各座標は $[-10^9,10^9]$。範囲外なら `invalid_argument`。

~~~cpp
#include "daily/geometry/MaximumAreaQuadrilateral.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {0,0}, {0,4}, {4,0}, {4,4}, {2,3} };
    const auto result = maximum_area_quadrilateral(p);
    assert(result && result->area_twice == 32);
}
~~~

## 計算量

四角形を内側の対角線で2つの三角形に分ける。対角線を固定すると、両側の面積を独立に最大化できる。
厳密凸の場合は一端を固定して対角線を順に回すと、各側の最大面積を与える頂点も同じ向きに進められる。

点数 $N$ に対して一般版の時間は $O(N^3)$。厳密凸版は頂点数 $H$ で $O(H^2)$。
いずれも追加空間 $O(1)$。

## 検証問題

- [Codeforces 340B: Maximal Area Quadrilateral](https://codeforces.com/problemset/problem/340/B)（一般版）
