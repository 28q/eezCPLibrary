---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/geometry/SimplePolygon.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u3068\u5185\u5916\u5224\
      \u5B9A"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_polygon_algorithms.cpp
    title: tests/daily_polygon_algorithms.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PolygonClosestPair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonClosestPair.hpp
  bundledCode: "#line 2 \"daily/geometry/PolygonClosestPair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonClosestPair.hpp.html\n\
    #line 2 \"daily/geometry/PlanarProjection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarProjection.hpp.html\n\
    #include <algorithm>\n#include <complex>\n#include <stdexcept>\n\nnamespace eez::daily::planar\
    \ {\n\nusing Point = std::complex<long double>;\ninline long double dot(Point\
    \ a, Point b) {\n    return a.real() * b.real() + a.imag() * b.imag();\n}\ninline\
    \ long double cross(Point a, Point b) {\n    return a.real() * b.imag() - a.imag()\
    \ * b.real();\n}\ninline Point unit_vector(Point a) {\n    auto len = std::abs(a);\n\
    \    if (len == 0) throw std::invalid_argument(\"zero planar direction\");\n \
    \   return a / len;\n}\ninline Point project_line(Point p, Point a, Point b) {\n\
    \    const auto u = unit_vector(b - a);\n    return a + dot(p - a, u) * u;\n}\n\
    inline Point project_segment(Point p, Point a, Point b) {\n    const auto d =\
    \ b - a;\n    const auto len = std::abs(d);\n    if (len == 0) return a;\n   \
    \ const auto u = d / len;\n    const auto t = dot(p - a, u);\n    return t <=\
    \ 0 ? a : t >= len ? b : a + t * u;\n}\ninline Point reflect_line(Point p, Point\
    \ a, Point b) {\n    auto foot = project_line(p, a, b);\n    return foot + (foot\
    \ - p);\n}\ninline long double distance_line(Point p, Point a, Point b) {\n  \
    \  return std::abs(cross(unit_vector(b - a), p - a));\n}\ninline long double distance_segment(Point\
    \ p, Point a, Point b) {\n    return std::abs(p - project_segment(p, a, b));\n\
    }\n\n} // namespace eez::daily::planar\n#line 2 \"daily/geometry/SimplePolygon.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #line 4 \"daily/geometry/IntegerGeometry.hpp\"\n#include <compare>\n#include <cstdint>\n\
    \nnamespace eez::daily {\n\n// Each coordinate must lie in [-10^9, 10^9].\nstruct\
    \ IntPoint {\n    std::int64_t x, y;\n    friend auto operator<=>(const IntPoint&,\
    \ const IntPoint&) = default;\n};\n\nconstexpr std::int64_t cross(IntPoint a,\
    \ IntPoint b, IntPoint c) {\n    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y)\
    \ * (c.x - a.x);\n}\nconstexpr int orientation(IntPoint a, IntPoint b, IntPoint\
    \ c) {\n    auto v = cross(a, b, c);\n    return (v > 0) - (v < 0);\n}\nconstexpr\
    \ bool on_segment(IntPoint a, IntPoint b, IntPoint p) {\n    return cross(a, b,\
    \ p) == 0 && std::min(a, b) <= p && p <= std::max(a, b);\n}\nconstexpr std::int64_t\
    \ squared_distance(IntPoint a, IntPoint b) {\n    auto x = a.x - b.x, y = a.y\
    \ - b.y;\n    return x * x + y * y;\n}\n\nenum class SegmentRelation { disjoint,\
    \ touch, proper_cross, overlap };\nconstexpr SegmentRelation segment_relation(IntPoint\
    \ a, IntPoint b, IntPoint c, IntPoint d) {\n    using R = SegmentRelation;\n \
    \   int x = orientation(a, b, c), y = orientation(a, b, d);\n    int u = orientation(c,\
    \ d, a), v = orientation(c, d, b);\n    if (!(x || y || u || v)) {\n        auto\
    \ lo = std::max(std::min(a, b), std::min(c, d));\n        auto hi = std::min(std::max(a,\
    \ b), std::max(c, d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch\
    \ : R::overlap;\n    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n\
    \    if (on_segment(a, b, c) || on_segment(a, b, d) ||\n        on_segment(c,\
    \ d, a) || on_segment(c, d, b)) return R::touch;\n    return R::disjoint;\n}\n\
    \n} // namespace eez::daily\n#line 4 \"daily/geometry/SimplePolygon.hpp\"\n#include\
    \ <cstddef>\n#line 6 \"daily/geometry/SimplePolygon.hpp\"\n#include <limits>\n\
    #include <span>\n#line 9 \"daily/geometry/SimplePolygon.hpp\"\n#include <utility>\n\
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
    }\n\n} // namespace eez::daily\n#line 5 \"daily/geometry/PolygonClosestPair.hpp\"\
    \n#include <cmath>\n#line 8 \"daily/geometry/PolygonClosestPair.hpp\"\n#include\
    \ <optional>\n#line 10 \"daily/geometry/PolygonClosestPair.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct PolygonClosestResult {\n    bool intersects;\n    planar::Point\
    \ first, second;\n    long double distance_squared;\n};\n\n// Each filled set\
    \ is a point, segment, or simple polygon in either cyclic orientation.\ninline\
    \ std::optional<PolygonClosestResult> polygon_closest_pair(\n    std::span<const\
    \ IntPoint> a, std::span<const IntPoint> b) {\n    using planar::Point;\n    if\
    \ (a.empty() || b.empty()) return std::nullopt;\n    const auto to_point=[](IntPoint\
    \ p) { return Point(p.x,p.y); };\n    const auto contact=[](Point p) { return\
    \ PolygonClosestResult{true,p,p,0}; };\n    PolygonClosestResult best{false,{},{},std::numeric_limits<long\
    \ double>::infinity()};\n    const auto consider=[&](Point p,Point q) {\n    \
    \    const auto d=std::norm(p-q);\n        if (d<best.distance_squared) best={false,p,q,d};\n\
    \    };\n    for (std::size_t i=0;i<a.size();++i) {\n        auto u=a[i], v=a[(i+1)%a.size()];\n\
    \        auto up=to_point(u), vp=to_point(v);\n        for (std::size_t j=0;j<b.size();++j)\
    \ {\n            auto x=b[j], y=b[(j+1)%b.size()];\n            auto xp=to_point(x),\
    \ yp=to_point(y);\n            const auto f=segment_relation(u,v,x,y);\n     \
    \       if (f==SegmentRelation::proper_cross) {\n                auto c0=static_cast<long\
    \ double>(cross(x,y,u));\n                auto c1=static_cast<long double>(cross(x,y,v));\n\
    \                return contact(up+(vp-up)*(c0/(c0-c1)));\n            }\n   \
    \         if (f!=SegmentRelation::disjoint) {\n                if (on_segment(x,y,u))\
    \ return contact(up);\n                if (on_segment(x,y,v)) return contact(vp);\n\
    \                if (on_segment(u,v,x)) return contact(xp);\n                return\
    \ contact(yp);\n            }\n            consider(up,planar::project_segment(up,xp,yp));\n\
    \            consider(vp,planar::project_segment(vp,xp,yp));\n            consider(planar::project_segment(xp,up,vp),xp);\n\
    \            consider(planar::project_segment(yp,up,vp),yp);\n        }\n    }\n\
    \    if (b.size()>=3 && polygon_location(b,a.front())!=PolygonLocation::outside)\n\
    \        return contact(to_point(a.front()));\n    if (a.size()>=3 && polygon_location(a,b.front())!=PolygonLocation::outside)\n\
    \        return contact(to_point(b.front()));\n    return best;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonClosestPair.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PolygonClosestPair.hpp.html\n\
    #include \"PlanarProjection.hpp\"\n#include \"SimplePolygon.hpp\"\n#include <cmath>\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\n\
    namespace eez::daily {\n\nstruct PolygonClosestResult {\n    bool intersects;\n\
    \    planar::Point first, second;\n    long double distance_squared;\n};\n\n//\
    \ Each filled set is a point, segment, or simple polygon in either cyclic orientation.\n\
    inline std::optional<PolygonClosestResult> polygon_closest_pair(\n    std::span<const\
    \ IntPoint> a, std::span<const IntPoint> b) {\n    using planar::Point;\n    if\
    \ (a.empty() || b.empty()) return std::nullopt;\n    const auto to_point=[](IntPoint\
    \ p) { return Point(p.x,p.y); };\n    const auto contact=[](Point p) { return\
    \ PolygonClosestResult{true,p,p,0}; };\n    PolygonClosestResult best{false,{},{},std::numeric_limits<long\
    \ double>::infinity()};\n    const auto consider=[&](Point p,Point q) {\n    \
    \    const auto d=std::norm(p-q);\n        if (d<best.distance_squared) best={false,p,q,d};\n\
    \    };\n    for (std::size_t i=0;i<a.size();++i) {\n        auto u=a[i], v=a[(i+1)%a.size()];\n\
    \        auto up=to_point(u), vp=to_point(v);\n        for (std::size_t j=0;j<b.size();++j)\
    \ {\n            auto x=b[j], y=b[(j+1)%b.size()];\n            auto xp=to_point(x),\
    \ yp=to_point(y);\n            const auto f=segment_relation(u,v,x,y);\n     \
    \       if (f==SegmentRelation::proper_cross) {\n                auto c0=static_cast<long\
    \ double>(cross(x,y,u));\n                auto c1=static_cast<long double>(cross(x,y,v));\n\
    \                return contact(up+(vp-up)*(c0/(c0-c1)));\n            }\n   \
    \         if (f!=SegmentRelation::disjoint) {\n                if (on_segment(x,y,u))\
    \ return contact(up);\n                if (on_segment(x,y,v)) return contact(vp);\n\
    \                if (on_segment(u,v,x)) return contact(xp);\n                return\
    \ contact(yp);\n            }\n            consider(up,planar::project_segment(up,xp,yp));\n\
    \            consider(vp,planar::project_segment(vp,xp,yp));\n            consider(planar::project_segment(xp,up,vp),xp);\n\
    \            consider(planar::project_segment(yp,up,vp),yp);\n        }\n    }\n\
    \    if (b.size()>=3 && polygon_location(b,a.front())!=PolygonLocation::outside)\n\
    \        return contact(to_point(a.front()));\n    if (a.size()>=3 && polygon_location(a,b.front())!=PolygonLocation::outside)\n\
    \        return contact(to_point(b.front()));\n    return best;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/geometry/PlanarProjection.hpp
  - daily/geometry/SimplePolygon.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/PolygonClosestPair.hpp
  requiredBy:
  - tests/daily_polygon_algorithms.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PolygonClosestPair.hpp
layout: document
title: "2\u3064\u306E\u591A\u89D2\u5F62\u306E\u6700\u77ED\u8DDD\u96E2\u3068\u6700\u8FD1\
  \u70B9\u5BFE"
---

内部と境界を含む2つの多角形に対して、最短距離と、その距離を達成する点の組を求める。点や線分への退化にも対応する。

## API

- `polygon_closest_pair(a,b)`：`intersects` は共通部分の有無、`first, second` は各集合の最近点、`distance_squared` は平方距離。
- 交わる場合は共通点を一つ返す。空集合を含む場合は `nullopt`。

入力は `IntPoint` の列。座標は $[-10^9,10^9]$。3頂点以上では穴のない単純多角形を周回順（向きは任意）で指定する。
交差判定・包含判定は整数で厳密に行い、座標の復元と平方距離は `long double` の近似値を返す。
接触判定には誤差のある平方距離ではなく `intersects` を使う。

全辺の組の交差・射影と包含判定により、時間 $O(NM)$、追加領域 $O(1)$。
