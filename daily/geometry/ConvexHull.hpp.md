---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/geometry/ConvexTranslationContact.hpp
    title: "\u51F8\u56F3\u5F62\u304C\u63A5\u89E6\u3059\u308B\u6700\u77ED\u306E\u5E73\
      \u884C\u79FB\u52D5"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/PointSetDiameter.hpp
    title: "\u70B9\u96C6\u5408\u306E\u76F4\u5F84\u30FB\u6700\u9060\u70B9\u5BFE"
  - icon: ':warning:'
    path: tests/daily_convex_and_boundary.cpp
    title: tests/daily_convex_and_boundary.cpp
  - icon: ':warning:'
    path: tests/daily_convex_area_chord.cpp
    title: tests/daily_convex_area_chord.cpp
  - icon: ':warning:'
    path: tests/daily_convex_translation_contact.cpp
    title: tests/daily_convex_translation_contact.cpp
  - icon: ':warning:'
    path: tests/daily_disk_polygon_moments.cpp
    title: tests/daily_disk_polygon_moments.cpp
  - icon: ':warning:'
    path: tests/daily_geometry_basics.cpp
    title: tests/daily_geometry_basics.cpp
  - icon: ':warning:'
    path: tests/daily_geometry_checks.cpp
    title: tests/daily_geometry_checks.cpp
  - icon: ':warning:'
    path: tests/daily_geometry_metrics.cpp
    title: tests/daily_geometry_metrics.cpp
  - icon: ':warning:'
    path: tests/daily_maximum_area_quadrilateral.cpp
    title: tests/daily_maximum_area_quadrilateral.cpp
  - icon: ':warning:'
    path: tests/daily_minimum_cost_polygon_triangulation.cpp
    title: tests/daily_minimum_cost_polygon_triangulation.cpp
  - icon: ':warning:'
    path: tests/daily_polygon_algorithms.cpp
    title: tests/daily_polygon_algorithms.cpp
  - icon: ':warning:'
    path: tests/daily_polygon_cycle_isometries.cpp
    title: tests/daily_polygon_cycle_isometries.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-furthest-pair-daily.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-furthest-pair-daily.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-static-convex-hull-daily.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-static-convex-hull-daily.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexHull.hpp
  bundledCode: "#line 2 \"daily/geometry/ConvexHull.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html\n\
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
    #line 5 \"daily/geometry/ConvexHull.hpp\"\n#include <cstddef>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Counterclockwise from the lexicographic minimum,\
    \ without a repeated endpoint.\ninline std::vector<IntPoint> convex_hull(std::vector<IntPoint>\
    \ p, bool keep_collinear = false) {\n    std::sort(p.begin(), p.end());\n    p.erase(std::unique(p.begin(),\
    \ p.end()), p.end());\n    if (p.size() < 3) return p;\n    if (keep_collinear\
    \ &&\n        std::all_of(p.begin(), p.end(), [&](IntPoint x) { return cross(p.front(),\
    \ p.back(), x) == 0; }))\n        return p;\n    std::vector<IntPoint> h;\n  \
    \  auto add = [&](IntPoint x, std::size_t start) {\n        while (h.size() >=\
    \ start + 2) {\n            auto z = cross(h[h.size() - 2], h.back(), x);\n  \
    \          if (z > 0 || (keep_collinear && z == 0)) break;\n            h.pop_back();\n\
    \        }\n        h.push_back(x);\n    };\n    for (auto x : p) add(x, 0);\n\
    \    const auto start = h.size() - 1;\n    for (std::size_t i = p.size() - 1;\
    \ i > 0; --i) add(p[i - 1], start);\n    h.pop_back();\n    return h;\n}\n\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexHull.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html\n#include\
    \ \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\n// Counterclockwise from the lexicographic\
    \ minimum, without a repeated endpoint.\ninline std::vector<IntPoint> convex_hull(std::vector<IntPoint>\
    \ p, bool keep_collinear = false) {\n    std::sort(p.begin(), p.end());\n    p.erase(std::unique(p.begin(),\
    \ p.end()), p.end());\n    if (p.size() < 3) return p;\n    if (keep_collinear\
    \ &&\n        std::all_of(p.begin(), p.end(), [&](IntPoint x) { return cross(p.front(),\
    \ p.back(), x) == 0; }))\n        return p;\n    std::vector<IntPoint> h;\n  \
    \  auto add = [&](IntPoint x, std::size_t start) {\n        while (h.size() >=\
    \ start + 2) {\n            auto z = cross(h[h.size() - 2], h.back(), x);\n  \
    \          if (z > 0 || (keep_collinear && z == 0)) break;\n            h.pop_back();\n\
    \        }\n        h.push_back(x);\n    };\n    for (auto x : p) add(x, 0);\n\
    \    const auto start = h.size() - 1;\n    for (std::size_t i = p.size() - 1;\
    \ i > 0; --i) add(p[i - 1], start);\n    h.pop_back();\n    return h;\n}\n\n}\
    \ // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/ConvexHull.hpp
  requiredBy:
  - tests/daily_polygon_cycle_isometries.cpp
  - tests/daily_convex_area_chord.cpp
  - tests/daily_convex_and_boundary.cpp
  - tests/daily_geometry_basics.cpp
  - tests/daily_geometry_checks.cpp
  - tests/daily_minimum_cost_polygon_triangulation.cpp
  - tests/daily_geometry_metrics.cpp
  - tests/daily_maximum_area_quadrilateral.cpp
  - tests/daily_polygon_algorithms.cpp
  - tests/daily_convex_translation_contact.cpp
  - tests/daily_disk_polygon_moments.cpp
  - daily/geometry/PointSetDiameter.hpp
  - daily/geometry/ConvexTranslationContact.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-geometry/yosupo-furthest-pair-daily.test.cpp
  - verify/verify-yosupo-geometry/yosupo-static-convex-hull-daily.test.cpp
documentation_of: daily/geometry/ConvexHull.hpp
layout: document
title: "\u70B9\u96C6\u5408\u306E\u51F8\u5305"
---

整数座標の点集合に対して、すべての点を含む最小の凸集合の境界を、頂点列として求める。

## API

- `eez::daily::convex_hull(points, keep_collinear=false)`：`std::vector<IntPoint>` を受け取り、凸包の境界を反時計回りに返す。始点は座標 $(x,y)$ の辞書順で最小の点。重複点と、末尾の始点の繰り返しは含めない。
- `keep_collinear=true` は辺上の入力点も含める。全点が一直線なら、`true` で重複を除いた全点、既定では両端を辞書順で返す。相異なる点が0個・1個なら、そのまま0点・1点を返す。

座標の絶対値は $10^9$ 以下とする。範囲は検査しない。

## 計算量

点数 $N\ge2$ に対して $O(N\log N)$ 時間・$O(N)$ 空間。$N\le1$ は定数時間・空間。

## 使用例

~~~cpp
#include "daily/geometry/ConvexHull.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<IntPoint> points{ {2, 0}, {1, 0}, {0, 0}, {1, 0}};
    assert(convex_hull(points).size() == 2);
    assert(convex_hull(points, true).size() == 3);
}
~~~
