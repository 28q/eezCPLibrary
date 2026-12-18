---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/geometry/CircleTangents.hpp
    title: "\u5186\u3078\u306E\u63A5\u70B9\u3068\u4E8C\u5186\u306E\u5171\u901A\u63A5\
      \u7DDA"
  - icon: ':warning:'
    path: daily/geometry/ConvexPolygonClip.hpp
    title: "\u51F8\u591A\u89D2\u5F62\u306E\u534A\u5E73\u9762\u5207\u65AD\u3068\u5171\
      \u901A\u9818\u57DF"
  - icon: ':warning:'
    path: tests/daily_spatial_tools.cpp
    title: tests/daily_spatial_tools.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/PlanarProjection.hpp\"\n#include <algorithm>\n\
    #include <complex>\n#include <stdexcept>\n\nnamespace eez::daily::planar {\n\n\
    using Point = std::complex<long double>;\ninline long double dot(Point a, Point\
    \ b) {\n    return a.real() * b.real() + a.imag() * b.imag();\n}\ninline long\
    \ double cross(Point a, Point b) {\n    return a.real() * b.imag() - a.imag()\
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
    }\n\n} // namespace eez::daily::planar\n"
  code: "#pragma once\n#include <algorithm>\n#include <complex>\n#include <stdexcept>\n\
    \nnamespace eez::daily::planar {\n\nusing Point = std::complex<long double>;\n\
    inline long double dot(Point a, Point b) {\n    return a.real() * b.real() + a.imag()\
    \ * b.imag();\n}\ninline long double cross(Point a, Point b) {\n    return a.real()\
    \ * b.imag() - a.imag() * b.real();\n}\ninline Point unit_vector(Point a) {\n\
    \    auto len = std::abs(a);\n    if (len == 0) throw std::invalid_argument(\"\
    zero planar direction\");\n    return a / len;\n}\ninline Point project_line(Point\
    \ p, Point a, Point b) {\n    const auto u = unit_vector(b - a);\n    return a\
    \ + dot(p - a, u) * u;\n}\ninline Point project_segment(Point p, Point a, Point\
    \ b) {\n    const auto d = b - a;\n    const auto len = std::abs(d);\n    if (len\
    \ == 0) return a;\n    const auto u = d / len;\n    const auto t = dot(p - a,\
    \ u);\n    return t <= 0 ? a : t >= len ? b : a + t * u;\n}\ninline Point reflect_line(Point\
    \ p, Point a, Point b) {\n    auto foot = project_line(p, a, b);\n    return foot\
    \ + (foot - p);\n}\ninline long double distance_line(Point p, Point a, Point b)\
    \ {\n    return std::abs(cross(unit_vector(b - a), p - a));\n}\ninline long double\
    \ distance_segment(Point p, Point a, Point b) {\n    return std::abs(p - project_segment(p,\
    \ a, b));\n}\n\n} // namespace eez::daily::planar\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/PlanarProjection.hpp
  requiredBy:
  - daily/geometry/CircleTangents.hpp
  - daily/geometry/ConvexPolygonClip.hpp
  - tests/daily_spatial_tools.cpp
  timestamp: '2026-12-19 00:34:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PlanarProjection.hpp
layout: document
title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
---

点と直線、または点と閉線分に対して、最近点・距離・鏡映点を求める。

## API

名前空間は `eez::daily::planar`。 `Point` は `std::complex<long double>` の別名。

- `project_line(p,a,b)`, `distance_line(p,a,b)`：点 $p$ と $a,b$ を通る無限直線の最近点・距離。
- `reflect_line(p,a,b)`：同じ直線に関する $p$ の鏡映点。
- `project_segment(p,a,b)`, `distance_segment(p,a,b)`：閉線分 $[a,b]$ を対象とした最近点・距離。$a=b$ は点として扱う。
- `dot(a,b)`, `cross(a,b)`, `unit_vector(a)`：内積・外積・単位方向。

各操作 $O(1)$。直線や単位方向に長さ $0$ のベクトルを渡すと `std::invalid_argument`。
有限で、通常の `long double` 演算範囲内の点を対象とする。
