---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_plane_and_rook.cpp
    title: tests/daily_plane_and_rook.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PolylineSimplification.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolylineSimplification.hpp
  bundledCode: "#line 2 \"daily/geometry/PolylineSimplification.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolylineSimplification.hpp.html\n\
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
    }\n\n} // namespace eez::daily::planar\n#line 4 \"daily/geometry/PolylineSimplification.hpp\"\
    \n#include <cmath>\n#include <cstddef>\n#include <span>\n#line 8 \"daily/geometry/PolylineSimplification.hpp\"\
    \n#include <utility>\n#include <vector>\n\nnamespace eez::daily::planar {\n\n\
    struct SimplifiedPolyline {\n    std::vector<std::size_t> indices;\n    long double\
    \ deviation_bound=0;\n};\n\n// Iterative Ramer\u2013Douglas\u2013Peucker with\
    \ farthest-vertex splitting.\ninline SimplifiedPolyline simplify_polyline(std::span<const\
    \ Point> p,long double tolerance) {\n    if(!std::isfinite(tolerance)||tolerance<0)\
    \ throw std::invalid_argument(\"invalid polyline tolerance\");\n    if(p.empty())return\
    \ {};\n    SimplifiedPolyline out{{0},0};\n    if(p.size()==1)return out;\n  \
    \  std::vector<std::pair<std::size_t,std::size_t>> todo{{0,p.size()-1}};\n   \
    \ while(!todo.empty()){\n        auto [l,r]=todo.back();todo.pop_back();\n   \
    \     auto pick=l;\n        long double m=0;\n        for(auto i=l+1;i<r;++i){\n\
    \            auto d=distance_segment(p[i],p[l],p[r]);\n            if(d>m){m=d;pick=i;}\n\
    \        }\n        if(m>tolerance){todo.emplace_back(pick,r);todo.emplace_back(l,pick);}\n\
    \        else{\n            out.indices.push_back(r);\n            if(m>out.deviation_bound)out.deviation_bound=m;\n\
    \        }\n    }\n    return out;\n}\n\n} // namespace eez::daily::planar\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolylineSimplification.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PolylineSimplification.hpp.html\n\
    #include \"PlanarProjection.hpp\"\n#include <cmath>\n#include <cstddef>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily::planar {\n\nstruct SimplifiedPolyline {\n    std::vector<std::size_t>\
    \ indices;\n    long double deviation_bound=0;\n};\n\n// Iterative Ramer\u2013\
    Douglas\u2013Peucker with farthest-vertex splitting.\ninline SimplifiedPolyline\
    \ simplify_polyline(std::span<const Point> p,long double tolerance) {\n    if(!std::isfinite(tolerance)||tolerance<0)\
    \ throw std::invalid_argument(\"invalid polyline tolerance\");\n    if(p.empty())return\
    \ {};\n    SimplifiedPolyline out{{0},0};\n    if(p.size()==1)return out;\n  \
    \  std::vector<std::pair<std::size_t,std::size_t>> todo{{0,p.size()-1}};\n   \
    \ while(!todo.empty()){\n        auto [l,r]=todo.back();todo.pop_back();\n   \
    \     auto pick=l;\n        long double m=0;\n        for(auto i=l+1;i<r;++i){\n\
    \            auto d=distance_segment(p[i],p[l],p[r]);\n            if(d>m){m=d;pick=i;}\n\
    \        }\n        if(m>tolerance){todo.emplace_back(pick,r);todo.emplace_back(l,pick);}\n\
    \        else{\n            out.indices.push_back(r);\n            if(m>out.deviation_bound)out.deviation_bound=m;\n\
    \        }\n    }\n    return out;\n}\n\n} // namespace eez::daily::planar\n"
  dependsOn:
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: daily/geometry/PolylineSimplification.hpp
  requiredBy:
  - tests/daily_plane_and_rook.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PolylineSimplification.hpp
layout: document
title: "\u6298\u308C\u7DDA\u306E\u8A31\u5BB9\u8DDD\u96E2\u3064\u304D\u8FD1\u4F3C"
---

折れ線と許容距離に対して、一部の頂点を残して近似した折れ線を求める。

## API

- `eez::daily::planar::simplify_polyline(points,tolerance)`：`std::span<const Point>` を受け取り、昇順の0始まり頂点番号 `indices` と距離の上限推定 `deviation_bound` を返す。空列では空の番号列・距離0。1頂点ならその点を、2頂点以上なら両端を残す。
- 各短縮区間の元頂点から対応する閉線分までの最大距離を、全区間について最大化したものが `deviation_bound` で、計算上の値は許容距離以下。距離の凸性により元の辺の途中にも、丸めを無視すれば同じ上界が成り立つ。逆方向の距離、頂点数の最小性、自己交差の保存は保証しない。

座標は有限で、射影・距離計算の中間値も `long double` で表せること（頂点は検査しない）。許容距離が有限非負でなければ `std::invalid_argument`。長さ0の線分も可。
Ramer–Douglas–Peucker 法で、最も遠い頂点を基準に反復的に分割する。最悪時間 $O(N^2)$、領域 $O(N)$。

## 適用例

「移動軌跡の点を間引き、元の軌跡から近似折れ線へのずれを指定距離以下に抑える」。
