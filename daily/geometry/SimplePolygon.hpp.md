---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/triangulated_polygon_path.cpp
    title: benchmarks/triangulated_polygon_path.cpp
  - icon: ':warning:'
    path: daily/geometry/LatticePolygon.hpp
    title: "\u683C\u5B50\u591A\u89D2\u5F62\u306E\u5185\u90E8\u70B9\u30FB\u5883\u754C\
      \u70B9\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/geometry/MinimumCostPolygonTriangulation.hpp
    title: "\u5BFE\u89D2\u7DDA\u306E\u8CBB\u7528\u3068\u7981\u6B62\u6761\u4EF6\u304C\
      \u3042\u308B\u6700\u9069\u4E09\u89D2\u5F62\u5206\u5272"
  - icon: ':warning:'
    path: daily/geometry/MonotonePolygonIndex.hpp
    title: "x\u5358\u8ABF\u306A\u51F9\u591A\u89D2\u5F62\u306E\u70B9\u5305\u542B\u3092\
      \u4E8C\u5206\u63A2\u7D22"
  - icon: ':warning:'
    path: daily/geometry/PolygonClosestPair.hpp
    title: "2\u3064\u306E\u591A\u89D2\u5F62\u306E\u6700\u77ED\u8DDD\u96E2\u3068\u6700\
      \u8FD1\u70B9\u5BFE"
  - icon: ':warning:'
    path: daily/geometry/PolygonTriangulation.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u4E09\u89D2\u5F62\u5206\u5272"
  - icon: ':warning:'
    path: daily/geometry/PolygonVisibilityPath.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u5185\u90E8\u3092\u901A\u308B2\u70B9\
      \u9593\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/geometry/SimplePolygonVisibility.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u5185\u90E8\u304B\u3089\u898B\u3048\
      \u308B\u9818\u57DF\u306E\u5883\u754C"
  - icon: ':warning:'
    path: fast/geometry/TriangulatedPolygonPath.hpp
    title: "\u4E09\u89D2\u5F62\u5206\u5272\u3092\u4F7F\u3046\u5358\u7D14\u591A\u89D2\
      \u5F62\u5185\u306E\u6700\u77ED\u7D4C\u8DEF"
  - icon: ':warning:'
    path: tests/daily_geometry_basics.cpp
    title: tests/daily_geometry_basics.cpp
  - icon: ':warning:'
    path: tests/daily_grid_and_lattice.cpp
    title: tests/daily_grid_and_lattice.cpp
  - icon: ':warning:'
    path: tests/daily_minimum_cost_polygon_triangulation.cpp
    title: tests/daily_minimum_cost_polygon_triangulation.cpp
  - icon: ':warning:'
    path: tests/daily_orthogonal_polygon_nesting.cpp
    title: tests/daily_orthogonal_polygon_nesting.cpp
  - icon: ':warning:'
    path: tests/daily_polygon_algorithms.cpp
    title: tests/daily_polygon_algorithms.cpp
  - icon: ':warning:'
    path: tests/daily_polygon_lattice_rows.cpp
    title: tests/daily_polygon_lattice_rows.cpp
  - icon: ':warning:'
    path: tests/daily_regions_and_alignment.cpp
    title: tests/daily_regions_and_alignment.cpp
  - icon: ':warning:'
    path: tests/daily_simple_polygon_visibility.cpp
    title: tests/daily_simple_polygon_visibility.cpp
  - icon: ':warning:'
    path: tests/daily_solid_and_visibility.cpp
    title: tests/daily_solid_and_visibility.cpp
  - icon: ':warning:'
    path: tests/triangulated_polygon_path.cpp
    title: tests/triangulated_polygon_path.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SimplePolygon.hpp
  bundledCode: "#line 2 \"daily/geometry/SimplePolygon.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html\n\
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
    #line 4 \"daily/geometry/SimplePolygon.hpp\"\n#include <cstddef>\n#line 6 \"daily/geometry/SimplePolygon.hpp\"\
    \n#include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\n\ninline std::int64_t signed_area_twice(std::span<const\
    \ IntPoint> p) {\n    std::int64_t sum = 0;\n    for (std::size_t i = 0, j = p.empty()\
    \ ? 0 : p.size() - 1; i < p.size(); j = i++) {\n        const auto a = p[j], b\
    \ = p[i];\n        const auto v = a.x * b.y - a.y * b.x;\n        if ((v > 0 &&\
    \ sum > std::numeric_limits<std::int64_t>::max() - v) ||\n            (v < 0 &&\
    \ sum < std::numeric_limits<std::int64_t>::min() - v))\n            throw std::overflow_error(\"\
    polygon signed area prefix overflows\");\n        sum += v;\n    }\n    return\
    \ sum;\n}\n\nenum class PolygonLocation { outside, boundary, inside };\ninline\
    \ PolygonLocation polygon_location(std::span<const IntPoint> p, IntPoint q) {\n\
    \    bool inside = false;\n    for (std::size_t i = 0, j = p.empty() ? 0 : p.size()\
    \ - 1; i < p.size(); j = i++) {\n        auto a = p[j], b = p[i];\n        if\
    \ (on_segment(a, b, q)) return PolygonLocation::boundary;\n        if (a.y > b.y)\
    \ std::swap(a, b);\n        if (a.y <= q.y && q.y < b.y && cross(a, b, q) > 0)\
    \ inside = !inside;\n    }\n    return inside ? PolygonLocation::inside : PolygonLocation::outside;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SimplePolygon.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace\
    \ eez::daily {\n\ninline std::int64_t signed_area_twice(std::span<const IntPoint>\
    \ p) {\n    std::int64_t sum = 0;\n    for (std::size_t i = 0, j = p.empty() ?\
    \ 0 : p.size() - 1; i < p.size(); j = i++) {\n        const auto a = p[j], b =\
    \ p[i];\n        const auto v = a.x * b.y - a.y * b.x;\n        if ((v > 0 &&\
    \ sum > std::numeric_limits<std::int64_t>::max() - v) ||\n            (v < 0 &&\
    \ sum < std::numeric_limits<std::int64_t>::min() - v))\n            throw std::overflow_error(\"\
    polygon signed area prefix overflows\");\n        sum += v;\n    }\n    return\
    \ sum;\n}\n\nenum class PolygonLocation { outside, boundary, inside };\ninline\
    \ PolygonLocation polygon_location(std::span<const IntPoint> p, IntPoint q) {\n\
    \    bool inside = false;\n    for (std::size_t i = 0, j = p.empty() ? 0 : p.size()\
    \ - 1; i < p.size(); j = i++) {\n        auto a = p[j], b = p[i];\n        if\
    \ (on_segment(a, b, q)) return PolygonLocation::boundary;\n        if (a.y > b.y)\
    \ std::swap(a, b);\n        if (a.y <= q.y && q.y < b.y && cross(a, b, q) > 0)\
    \ inside = !inside;\n    }\n    return inside ? PolygonLocation::inside : PolygonLocation::outside;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/SimplePolygon.hpp
  requiredBy:
  - fast/geometry/TriangulatedPolygonPath.hpp
  - benchmarks/triangulated_polygon_path.cpp
  - daily/geometry/LatticePolygon.hpp
  - daily/geometry/MonotonePolygonIndex.hpp
  - daily/geometry/PolygonVisibilityPath.hpp
  - daily/geometry/PolygonClosestPair.hpp
  - daily/geometry/MinimumCostPolygonTriangulation.hpp
  - daily/geometry/SimplePolygonVisibility.hpp
  - daily/geometry/PolygonTriangulation.hpp
  - tests/daily_minimum_cost_polygon_triangulation.cpp
  - tests/daily_geometry_basics.cpp
  - tests/daily_simple_polygon_visibility.cpp
  - tests/daily_solid_and_visibility.cpp
  - tests/daily_orthogonal_polygon_nesting.cpp
  - tests/daily_regions_and_alignment.cpp
  - tests/daily_polygon_algorithms.cpp
  - tests/triangulated_polygon_path.cpp
  - tests/daily_polygon_lattice_rows.cpp
  - tests/daily_grid_and_lattice.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/SimplePolygon.hpp
layout: document
title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u3068\u5185\u5916\u5224\u5B9A"
---

単純多角形の輪郭に対して、向きを含む面積の2倍と、指定した整数点が内部・境界・外部のどこにあるかを求める。

## API

- `eez::daily::signed_area_twice(points)`：向き付き面積を2倍した `int64_t`。反時計回りなら正、時計回りなら負。靴紐公式の途中の和が範囲外に出ると、最終値が収まる場合でも `overflow_error`。
- `eez::daily::polygon_location(points,q)`：`PolygonLocation` の `outside`、`boundary`、`inside`。頂点上・辺上は `boundary`。時計回り・反時計回りのどちらでもよく、非凸な単純多角形も扱う。

頂点と照会点は `IntPoint`。各座標は $[-10^9,10^9]$。最後の頂点から先頭までを自動で結ぶため、終端に始点を書かない。単純性や座標範囲は検査しない。

頂点数が0、1、2の場合、面積は0。0点なら全て外部、1点ならその点のみ境界、2点ならその閉線分のみ境界で、内部はない。
各操作は頂点数 $N>0$ で $O(N)$ 時間・$O(1)$ 追加領域。空列は定数時間。

## 使用例

~~~cpp
#include "daily/geometry/SimplePolygon.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint vertices[]{ {0, 0}, {0, 2}, {2, 2}, {2, 0}};
    assert(signed_area_twice(vertices) == -8);
    assert(polygon_location(vertices, {1, 1}) == PolygonLocation::inside);
    assert(polygon_location(vertices, {0, 1}) == PolygonLocation::boundary);
}
~~~
