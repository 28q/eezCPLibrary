---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/geometry/LatticePolygon.hpp
    title: "\u683C\u5B50\u591A\u89D2\u5F62\u306E\u5185\u90E8\u70B9\u30FB\u5883\u754C\
      \u70B9\u306E\u500B\u6570"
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
    path: tests/daily_geometry_basics.cpp
    title: tests/daily_geometry_basics.cpp
  - icon: ':warning:'
    path: tests/daily_grid_and_lattice.cpp
    title: tests/daily_grid_and_lattice.cpp
  - icon: ':warning:'
    path: tests/daily_polygon_algorithms.cpp
    title: tests/daily_polygon_algorithms.cpp
  - icon: ':warning:'
    path: tests/daily_regions_and_alignment.cpp
    title: tests/daily_regions_and_alignment.cpp
  - icon: ':warning:'
    path: tests/daily_solid_and_visibility.cpp
    title: tests/daily_solid_and_visibility.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/IntegerGeometry.hpp\"\n#include <algorithm>\n\
    #include <compare>\n#include <cstdint>\n\nnamespace eez::daily {\n\n// Each coordinate\
    \ must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t x, y;\n    friend\
    \ auto operator<=>(const IntPoint&, const IntPoint&) = default;\n};\n\nconstexpr\
    \ std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n    return (b.x -\
    \ a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr int orientation(IntPoint\
    \ a, IntPoint b, IntPoint c) {\n    auto v = cross(a, b, c);\n    return (v >\
    \ 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint a, IntPoint b, IntPoint\
    \ p) {\n    return cross(a, b, p) == 0 && std::min(a, b) <= p && p <= std::max(a,\
    \ b);\n}\nconstexpr std::int64_t squared_distance(IntPoint a, IntPoint b) {\n\
    \    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x + y * y;\n}\n\nenum\
    \ class SegmentRelation { disjoint, touch, proper_cross, overlap };\nconstexpr\
    \ SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint c, IntPoint\
    \ d) {\n    using R = SegmentRelation;\n    int x = orientation(a, b, c), y =\
    \ orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
    #line 3 \"daily/geometry/SimplePolygon.hpp\"\n#include <cstddef>\n#line 5 \"daily/geometry/SimplePolygon.hpp\"\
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
  code: "#pragma once\n#include \"IntegerGeometry.hpp\"\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n\nnamespace eez::daily {\n\ninline std::int64_t signed_area_twice(std::span<const\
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
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/SimplePolygon.hpp
  requiredBy:
  - tests/daily_geometry_basics.cpp
  - tests/daily_regions_and_alignment.cpp
  - tests/daily_grid_and_lattice.cpp
  - tests/daily_solid_and_visibility.cpp
  - tests/daily_polygon_algorithms.cpp
  - daily/geometry/PolygonClosestPair.hpp
  - daily/geometry/LatticePolygon.hpp
  - daily/geometry/PolygonVisibilityPath.hpp
  - daily/geometry/MonotonePolygonIndex.hpp
  - daily/geometry/PolygonTriangulation.hpp
  timestamp: '2026-12-19 00:27:38+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/SimplePolygon.hpp
layout: document
title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u3068\u5185\u5916\u5224\u5B9A"
---

単純多角形の頂点列に対して、符号付き面積と整数点の内外を求める。

## API

- `signed_area_twice(points)`：符号付き面積を2倍した整数。反時計回りが正。靴紐公式の途中の総和が符号付き64ビット範囲外なら `std::overflow_error`。
- `polygon_location(points,q)`：`outside`（外部）、`boundary`（境界）、`inside`（内部）。凸でない多角形も扱う。

各座標は $[-10^9,10^9]$。頂点は輪郭順。各操作は頂点数 $N$ に対し $O(N)$ 時間・$O(1)$ 追加空間。
