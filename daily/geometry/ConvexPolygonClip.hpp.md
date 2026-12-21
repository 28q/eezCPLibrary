---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_spatial_tools.cpp
    title: tests/daily_spatial_tools.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ConvexPolygonClip.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexPolygonClip.hpp
  bundledCode: "#line 2 \"daily/geometry/ConvexPolygonClip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexPolygonClip.hpp.html\n\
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
    }\n\n} // namespace eez::daily::planar\n#line 4 \"daily/geometry/ConvexPolygonClip.hpp\"\
    \n#include <cmath>\n#include <cstddef>\n#include <span>\n#line 8 \"daily/geometry/ConvexPolygonClip.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily::planar {\n\n// Keep the left closed\
    \ half-plane of a->b, expanded outward by 'expand'.\ninline std::vector<Point>\
    \ clip_left(std::span<const Point> polygon, Point a, Point b,\n              \
    \                      long double expand = 0) {\n    const auto u = unit_vector(b\
    \ - a);\n    if (!std::isfinite(expand) || expand < 0) throw std::invalid_argument(\"\
    invalid half-plane expansion\");\n    if (polygon.empty()) return {};\n    std::vector<Point>\
    \ result;\n    auto add = [&](Point v) { if (result.empty() || result.back() !=\
    \ v) result.push_back(v); };\n    auto signed_distance = [&](Point v) { return\
    \ cross(u, v - a) + expand; };\n    Point p = polygon.back();\n    auto s = signed_distance(p);\n\
    \    for (Point q : polygon) {\n        const auto t = signed_distance(q);\n \
    \       if ((s < 0 && t > 0) || (s > 0 && t < 0)) {\n            const auto ps\
    \ = std::abs(s), qs = std::abs(t), sum = ps + qs;\n            // Symmetric on\
    \ reversed edges, including a two-vertex polygon.\n            add((qs / sum)\
    \ * p + (ps / sum) * q);\n        }\n        if (t >= 0) add(q);\n        p =\
    \ q;\n        s = t;\n    }\n    if (result.size() > 1 && result.front() == result.back())\
    \ result.pop_back();\n    return result;\n}\n\n// clipper must be a nondegenerate\
    \ CCW convex polygon, with no zero-length edges.\ninline std::vector<Point> intersect_convex_polygons(std::span<const\
    \ Point> subject,\n                                                    std::span<const\
    \ Point> clipper) {\n    if (clipper.size() < 3) throw std::invalid_argument(\"\
    clipper needs three vertices\");\n    std::vector<Point> result(subject.begin(),\
    \ subject.end());\n    for (std::size_t i = 0; i < clipper.size() && !result.empty();\
    \ ++i)\n        result = clip_left(result, clipper[i], clipper[(i + 1) % clipper.size()]);\n\
    \    return result;\n}\n\n} // namespace eez::daily::planar\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexPolygonClip.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ConvexPolygonClip.hpp.html\n\
    #include \"PlanarProjection.hpp\"\n#include <cmath>\n#include <cstddef>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::planar\
    \ {\n\n// Keep the left closed half-plane of a->b, expanded outward by 'expand'.\n\
    inline std::vector<Point> clip_left(std::span<const Point> polygon, Point a, Point\
    \ b,\n                                    long double expand = 0) {\n    const\
    \ auto u = unit_vector(b - a);\n    if (!std::isfinite(expand) || expand < 0)\
    \ throw std::invalid_argument(\"invalid half-plane expansion\");\n    if (polygon.empty())\
    \ return {};\n    std::vector<Point> result;\n    auto add = [&](Point v) { if\
    \ (result.empty() || result.back() != v) result.push_back(v); };\n    auto signed_distance\
    \ = [&](Point v) { return cross(u, v - a) + expand; };\n    Point p = polygon.back();\n\
    \    auto s = signed_distance(p);\n    for (Point q : polygon) {\n        const\
    \ auto t = signed_distance(q);\n        if ((s < 0 && t > 0) || (s > 0 && t <\
    \ 0)) {\n            const auto ps = std::abs(s), qs = std::abs(t), sum = ps +\
    \ qs;\n            // Symmetric on reversed edges, including a two-vertex polygon.\n\
    \            add((qs / sum) * p + (ps / sum) * q);\n        }\n        if (t >=\
    \ 0) add(q);\n        p = q;\n        s = t;\n    }\n    if (result.size() > 1\
    \ && result.front() == result.back()) result.pop_back();\n    return result;\n\
    }\n\n// clipper must be a nondegenerate CCW convex polygon, with no zero-length\
    \ edges.\ninline std::vector<Point> intersect_convex_polygons(std::span<const\
    \ Point> subject,\n                                                    std::span<const\
    \ Point> clipper) {\n    if (clipper.size() < 3) throw std::invalid_argument(\"\
    clipper needs three vertices\");\n    std::vector<Point> result(subject.begin(),\
    \ subject.end());\n    for (std::size_t i = 0; i < clipper.size() && !result.empty();\
    \ ++i)\n        result = clip_left(result, clipper[i], clipper[(i + 1) % clipper.size()]);\n\
    \    return result;\n}\n\n} // namespace eez::daily::planar\n"
  dependsOn:
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: daily/geometry/ConvexPolygonClip.hpp
  requiredBy:
  - tests/daily_spatial_tools.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/ConvexPolygonClip.hpp
layout: document
title: "\u51F8\u591A\u89D2\u5F62\u306E\u534A\u5E73\u9762\u5207\u65AD\u3068\u5171\u901A\
  \u9818\u57DF"
---

凸多角形と有向直線、または2個の凸多角形に対して、残る頂点列を求める。

## API

名前空間は `eez::daily::planar`。頂点型は `PlanarProjection.hpp` の `Point`。

- `clip_left(poly,a,b,expand=0)`：有向直線 $a\to b$ の左側と境界を残す。 `expand` は境界を外側へずらす距離（有限非負）。
- `intersect_convex_polygons(poly,clipper)`：両方の閉領域の共通部分。 `clipper` は面積が正の反時計回り頂点列で、長さ $0$ の辺がないもの。 `poly` は輪郭順。
- 空・点・線分に退化した結果も頂点列で返す。丸め誤差を含み、ほぼ接する場合に厳密な退化判定を保証しない。

切断は $O(N)$。$N$ 頂点と $M$ 頂点の共通領域は、順次切断により最悪 $O(M(N+M))$ 時間・$O(N+M)$ 空間。
