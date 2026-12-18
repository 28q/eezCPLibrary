---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/geometry/DiskUnionMeasure.hpp
    title: "\u5186\u677F\u306E\u548C\u96C6\u5408\u306E\u9762\u7A4D\u3068\u5168\u5883\
      \u754C\u9577"
  - icon: ':warning:'
    path: daily/geometry/FixedRadiusDisk.hpp
    title: "\u56FA\u5B9A\u534A\u5F84\u306E\u5186\u677F\u306B\u5165\u308B\u70B9\u306E\
      \u6700\u5927\u500B\u6570"
  - icon: ':warning:'
    path: tests/daily_geometric_search.cpp
    title: tests/daily_geometric_search.cpp
  - icon: ':warning:'
    path: tests/daily_geometry_basics.cpp
    title: tests/daily_geometry_basics.cpp
  - icon: ':warning:'
    path: tests/daily_solid_and_visibility.cpp
    title: tests/daily_solid_and_visibility.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/CircleIntersection.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cmath>\n#include <limits>\n#include <stdexcept>\n\n\
    namespace eez::daily {\n\nstruct RealPoint { long double x, y; };\nstruct Circle\
    \ { RealPoint center; long double radius; };\nenum class IntersectionCount { none,\
    \ one, two, coincident };\nstruct CircleIntersection {\n    IntersectionCount\
    \ count;\n    std::array<RealPoint, 2> points{};\n};\n\nnamespace circle_intersection_detail\
    \ {\ninline CircleIntersection chord(RealPoint p, RealPoint normal, long double\
    \ half, bool tangent) {\n    if (tangent) return {IntersectionCount::one, {p,\
    \ p}};\n    return {IntersectionCount::two, {{{p.x - half * normal.x, p.y - half\
    \ * normal.y},\n                                      {p.x + half * normal.x,\
    \ p.y + half * normal.y}}}};\n}\ninline void validate(Circle c, long double eps)\
    \ {\n    if (!std::isfinite(c.radius) || c.radius < 0 || !std::isfinite(eps) ||\
    \ eps < 0)\n        throw std::invalid_argument(\"invalid radius or epsilon\"\
    );\n}\n}\n\ninline constexpr long double circle_intersection_epsilon =\n    64\
    \ * std::numeric_limits<long double>::epsilon();\n\n// Intersection with the infinite\
    \ line through distinct points a and b.\ninline CircleIntersection intersect_circle_line(Circle\
    \ c, RealPoint a, RealPoint b,\n                                             \
    \   long double eps = circle_intersection_epsilon) {\n    using namespace circle_intersection_detail;\n\
    \    validate(c, eps);\n    auto dx = b.x - a.x, dy = b.y - a.y, len = std::hypot(dx,\
    \ dy);\n    if (len == 0) throw std::invalid_argument(\"line needs distinct points\"\
    );\n    RealPoint d{dx / len, dy / len};\n    const auto v = (c.center.x - a.x)\
    \ * d.y - (c.center.y - a.y) * d.x;\n    auto h = std::abs(v), r = c.radius, tol\
    \ = eps * std::max(h, r);\n    if (h - r > tol) return {IntersectionCount::none};\n\
    \    RealPoint foot{c.center.x - v * d.y, c.center.y + v * d.x};\n    const bool\
    \ tangent = std::abs(h - r) <= tol;\n    return chord(foot, d, tangent ? 0 : std::sqrt((r\
    \ - h) * (r + h)), tangent);\n}\n\ninline CircleIntersection intersect_circles(Circle\
    \ a, Circle b,\n                                           long double eps = circle_intersection_epsilon)\
    \ {\n    using namespace circle_intersection_detail;\n    validate(a, eps); validate(b,\
    \ eps);\n    auto dx = b.center.x - a.center.x, dy = b.center.y - a.center.y;\n\
    \    auto d = std::hypot(dx, dy), r = a.radius, s = b.radius;\n    if (d == 0)\
    \ {\n        if (r != s) return {IntersectionCount::none};\n        if (r == 0)\
    \ return {IntersectionCount::one, {a.center, a.center}};\n        return {IntersectionCount::coincident};\n\
    \    }\n    const auto sum = r + s, diff = std::abs(r - s);\n    const auto outer_tol\
    \ = eps * std::max(d, sum), inner_tol = eps * std::max(d, diff);\n    const auto\
    \ outer = sum - d, inner = d - diff;\n    if (outer < -outer_tol || inner < -inner_tol)\
    \ return {IntersectionCount::none};\n    const auto x = ((r - s) / d * (r + s)\
    \ + d) / 2;\n    RealPoint v{dx / d, dy / d}, mid{a.center.x + x * v.x, a.center.y\
    \ + x * v.y};\n    const bool tangent = outer <= outer_tol || inner <= inner_tol;\n\
    \    // Factorization avoids subtracting nearly equal squares close to tangency.\n\
    \    auto half = tangent ? 0 : std::sqrt((outer * (sum + d)) * ((inner / d) *\
    \ ((d + diff) / d))) / 2;\n    return chord(mid, {-v.y, v.x}, half, tangent);\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <algorithm>\n#include <array>\n#include <cmath>\n\
    #include <limits>\n#include <stdexcept>\n\nnamespace eez::daily {\n\nstruct RealPoint\
    \ { long double x, y; };\nstruct Circle { RealPoint center; long double radius;\
    \ };\nenum class IntersectionCount { none, one, two, coincident };\nstruct CircleIntersection\
    \ {\n    IntersectionCount count;\n    std::array<RealPoint, 2> points{};\n};\n\
    \nnamespace circle_intersection_detail {\ninline CircleIntersection chord(RealPoint\
    \ p, RealPoint normal, long double half, bool tangent) {\n    if (tangent) return\
    \ {IntersectionCount::one, {p, p}};\n    return {IntersectionCount::two, {{{p.x\
    \ - half * normal.x, p.y - half * normal.y},\n                               \
    \       {p.x + half * normal.x, p.y + half * normal.y}}}};\n}\ninline void validate(Circle\
    \ c, long double eps) {\n    if (!std::isfinite(c.radius) || c.radius < 0 || !std::isfinite(eps)\
    \ || eps < 0)\n        throw std::invalid_argument(\"invalid radius or epsilon\"\
    );\n}\n}\n\ninline constexpr long double circle_intersection_epsilon =\n    64\
    \ * std::numeric_limits<long double>::epsilon();\n\n// Intersection with the infinite\
    \ line through distinct points a and b.\ninline CircleIntersection intersect_circle_line(Circle\
    \ c, RealPoint a, RealPoint b,\n                                             \
    \   long double eps = circle_intersection_epsilon) {\n    using namespace circle_intersection_detail;\n\
    \    validate(c, eps);\n    auto dx = b.x - a.x, dy = b.y - a.y, len = std::hypot(dx,\
    \ dy);\n    if (len == 0) throw std::invalid_argument(\"line needs distinct points\"\
    );\n    RealPoint d{dx / len, dy / len};\n    const auto v = (c.center.x - a.x)\
    \ * d.y - (c.center.y - a.y) * d.x;\n    auto h = std::abs(v), r = c.radius, tol\
    \ = eps * std::max(h, r);\n    if (h - r > tol) return {IntersectionCount::none};\n\
    \    RealPoint foot{c.center.x - v * d.y, c.center.y + v * d.x};\n    const bool\
    \ tangent = std::abs(h - r) <= tol;\n    return chord(foot, d, tangent ? 0 : std::sqrt((r\
    \ - h) * (r + h)), tangent);\n}\n\ninline CircleIntersection intersect_circles(Circle\
    \ a, Circle b,\n                                           long double eps = circle_intersection_epsilon)\
    \ {\n    using namespace circle_intersection_detail;\n    validate(a, eps); validate(b,\
    \ eps);\n    auto dx = b.center.x - a.center.x, dy = b.center.y - a.center.y;\n\
    \    auto d = std::hypot(dx, dy), r = a.radius, s = b.radius;\n    if (d == 0)\
    \ {\n        if (r != s) return {IntersectionCount::none};\n        if (r == 0)\
    \ return {IntersectionCount::one, {a.center, a.center}};\n        return {IntersectionCount::coincident};\n\
    \    }\n    const auto sum = r + s, diff = std::abs(r - s);\n    const auto outer_tol\
    \ = eps * std::max(d, sum), inner_tol = eps * std::max(d, diff);\n    const auto\
    \ outer = sum - d, inner = d - diff;\n    if (outer < -outer_tol || inner < -inner_tol)\
    \ return {IntersectionCount::none};\n    const auto x = ((r - s) / d * (r + s)\
    \ + d) / 2;\n    RealPoint v{dx / d, dy / d}, mid{a.center.x + x * v.x, a.center.y\
    \ + x * v.y};\n    const bool tangent = outer <= outer_tol || inner <= inner_tol;\n\
    \    // Factorization avoids subtracting nearly equal squares close to tangency.\n\
    \    auto half = tangent ? 0 : std::sqrt((outer * (sum + d)) * ((inner / d) *\
    \ ((d + diff) / d))) / 2;\n    return chord(mid, {-v.y, v.x}, half, tangent);\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/CircleIntersection.hpp
  requiredBy:
  - daily/geometry/DiskUnionMeasure.hpp
  - daily/geometry/FixedRadiusDisk.hpp
  - tests/daily_geometric_search.cpp
  - tests/daily_geometry_basics.cpp
  - tests/daily_solid_and_visibility.cpp
  timestamp: '2026-12-19 00:27:38+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/CircleIntersection.hpp
layout: document
title: "\u5186\u30FB\u76F4\u7DDA\u304A\u3088\u3073\u4E8C\u5186\u306E\u4EA4\u70B9"
---

円と直線、または2つの円に対して、交点の個数と座標を求める。

## API

- `RealPoint{x,y}` と `Circle{center,radius}` は `long double`。
- `intersect_circle_line(c,a,b,eps)`：異なる2点 $a,b$ を通る無限直線と円の交点。線分ではない。
- `intersect_circles(a,b,eps)`：2円の交点。半径 $0$ は点として扱う。
- 結果は `count`（`none`、`one`、`two`、`coincident`）と `points`。1点なら先頭、2点なら両方が有効。同一の正半径円だけが `coincident`。

各操作は $O(1)$ 時間・空間。有限な座標と非負の有限半径に限る（座標・半径の絶対値は $10^{12}$ 以下を想定）。
接するかの判定は距離・半径に対する相対許容値 `eps`（既定 $64$ 機械イプシロン）を用いる。丸め誤差の範囲では厳密な分類を保証しない。
