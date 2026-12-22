---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/geometry/ClosestPoints3D.hpp
    title: "3\u6B21\u5143\u306E\u7DDA\u5206\u540C\u58EB\u30FB\u70B9\u3068\u4E09\u89D2\
      \u5F62\u306E\u6700\u8FD1\u70B9"
  - icon: ':warning:'
    path: daily/geometry/SphereIntersections.hpp
    title: "\u7403\u9762\u3068\u76F4\u7DDA\u30FB\u5E73\u9762\u30FB\u5225\u306E\u7403\
      \u9762\u306E\u4EA4\u5DEE"
  - icon: ':warning:'
    path: daily/geometry/SphericalArcs.hpp
    title: "\u7403\u9762\u8DDD\u96E2\u30FB\u77ED\u3044\u5927\u5186\u5F27\u306E\u88DC\
      \u9593\u3068\u4EA4\u5DEE"
  - icon: ':warning:'
    path: daily/geometry/SphericalPolygonMeasure.hpp
    title: "\u7403\u9762\u591A\u89D2\u5F62\u306E\u7B26\u53F7\u4ED8\u304D\u9762\u7A4D\
      \u3068\u5468\u9577"
  - icon: ':warning:'
    path: tests/daily_closest_points_3d.cpp
    title: tests/daily_closest_points_3d.cpp
  - icon: ':warning:'
    path: tests/daily_convex_and_boundary.cpp
    title: tests/daily_convex_and_boundary.cpp
  - icon: ':warning:'
    path: tests/daily_geometry_metrics.cpp
    title: tests/daily_geometry_metrics.cpp
  - icon: ':warning:'
    path: tests/daily_solid_and_visibility.cpp
    title: tests/daily_solid_and_visibility.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/Geometry3D.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/Geometry3D.hpp
  bundledCode: "#line 2 \"daily/geometry/Geometry3D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/Geometry3D.hpp.html\n\
    #include <cmath>\n#include <limits>\n#include <stdexcept>\n\nnamespace eez::daily::geo3d\
    \ {\n\nstruct Vec {\n    long double x,y,z;\n    friend Vec operator+(Vec a, Vec\
    \ b) { return {a.x+b.x,a.y+b.y,a.z+b.z}; }\n    friend Vec operator-(Vec a, Vec\
    \ b) { return {a.x-b.x,a.y-b.y,a.z-b.z}; }\n    friend Vec operator*(Vec a, long\
    \ double k) { return {a.x*k,a.y*k,a.z*k}; }\n    friend Vec operator/(Vec a, long\
    \ double k) { return {a.x/k,a.y/k,a.z/k}; }\n};\ninline long double dot(Vec a,\
    \ Vec b) { return a.x*b.x+a.y*b.y+a.z*b.z; }\ninline Vec cross(Vec a, Vec b) {\
    \ return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x}; }\ninline long double\
    \ norm(Vec a) { return std::hypot(a.x,a.y,a.z); }\ninline long double volume_six(Vec\
    \ a, Vec b, Vec c, Vec d) { return dot(cross(b-a,c-a),d-a); }\n\nstruct Plane\
    \ { Vec point, normal; };\nstruct Line { Vec point, direction; };\nenum class\
    \ Hit { none, unique, contained };\nstruct LinePlaneHit { Hit kind; Vec point;\
    \ long double parameter; };\nstruct PlanePlaneHit { Hit kind; Line line; };\n\
    inline constexpr long double axis_eps = 64 * std::numeric_limits<long double>::epsilon();\n\
    \nnamespace detail {\ninline Vec unit(Vec v) {\n    const auto d = norm(v);\n\
    \    if (d == 0 || !std::isfinite(d)) throw std::invalid_argument(\"invalid 3D\
    \ direction\");\n    return v / d;\n}\ninline void tolerances(long double linear,\
    \ long double angular) {\n    if (!std::isfinite(linear) || linear < 0 || !std::isfinite(angular)\
    \ || angular < 0 || angular >= 1)\n        throw std::invalid_argument(\"invalid\
    \ geometry tolerance\");\n}\n} // namespace detail\n\ninline LinePlaneHit intersect_line_plane(Line\
    \ l, Plane p, long double distance_eps = 0,\n                                \
    \         long double angular_eps = axis_eps) {\n    detail::tolerances(distance_eps,\
    \ angular_eps);\n    auto n = detail::unit(p.normal), d = detail::unit(l.direction);\n\
    \    const auto offset = dot(n,p.point-l.point), speed = dot(n,d);\n    if (std::abs(speed)\
    \ <= angular_eps)\n        return {std::abs(offset) <= distance_eps ? Hit::contained\
    \ : Hit::none,{},0};\n    const auto len = offset / speed;\n    return {Hit::unique,l.point+d*len,len/norm(l.direction)};\n\
    }\n\ninline LinePlaneHit intersect_segment_plane(Vec a, Vec b, Plane p, long double\
    \ distance_eps = 0) {\n    detail::tolerances(distance_eps,0);\n    auto n = detail::unit(p.normal);\n\
    \    const auto x = dot(n,a-p.point), y = dot(n,b-p.point);\n    const bool on_a\
    \ = std::abs(x) <= distance_eps, on_b = std::abs(y) <= distance_eps;\n    if (on_a\
    \ && on_b) {\n        if (norm(b-a) != 0) return {Hit::contained,{},0};\n    \
    \    return {Hit::unique,a,0};\n    }\n    if (on_a) return {Hit::unique,a,0};\n\
    \    if (on_b) return {Hit::unique,b,1};\n    if ((x < 0) == (y < 0)) return {Hit::none,{},0};\n\
    \    const auto t = x / (x - y);\n    return {Hit::unique,a+(b-a)*t,t};\n}\n\n\
    inline PlanePlaneHit intersect_planes(Plane a, Plane b, long double distance_eps\
    \ = 0,\n                                     long double angular_eps = axis_eps)\
    \ {\n    detail::tolerances(distance_eps,angular_eps);\n    auto n = detail::unit(a.normal),\
    \ m = detail::unit(b.normal), d = cross(n,m);\n    const auto len = norm(d), off\
    \ = dot(m,b.point-a.point);\n    if (len <= angular_eps)\n        return {std::abs(off)\
    \ <= distance_eps ? Hit::contained : Hit::none,{}};\n    d = d / len;\n    return\
    \ {Hit::unique,{a.point+cross(d,n)*(off/len),d}};\n}\n\n} // namespace eez::daily::geo3d\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/Geometry3D.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/Geometry3D.hpp.html\n#include\
    \ <cmath>\n#include <limits>\n#include <stdexcept>\n\nnamespace eez::daily::geo3d\
    \ {\n\nstruct Vec {\n    long double x,y,z;\n    friend Vec operator+(Vec a, Vec\
    \ b) { return {a.x+b.x,a.y+b.y,a.z+b.z}; }\n    friend Vec operator-(Vec a, Vec\
    \ b) { return {a.x-b.x,a.y-b.y,a.z-b.z}; }\n    friend Vec operator*(Vec a, long\
    \ double k) { return {a.x*k,a.y*k,a.z*k}; }\n    friend Vec operator/(Vec a, long\
    \ double k) { return {a.x/k,a.y/k,a.z/k}; }\n};\ninline long double dot(Vec a,\
    \ Vec b) { return a.x*b.x+a.y*b.y+a.z*b.z; }\ninline Vec cross(Vec a, Vec b) {\
    \ return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x}; }\ninline long double\
    \ norm(Vec a) { return std::hypot(a.x,a.y,a.z); }\ninline long double volume_six(Vec\
    \ a, Vec b, Vec c, Vec d) { return dot(cross(b-a,c-a),d-a); }\n\nstruct Plane\
    \ { Vec point, normal; };\nstruct Line { Vec point, direction; };\nenum class\
    \ Hit { none, unique, contained };\nstruct LinePlaneHit { Hit kind; Vec point;\
    \ long double parameter; };\nstruct PlanePlaneHit { Hit kind; Line line; };\n\
    inline constexpr long double axis_eps = 64 * std::numeric_limits<long double>::epsilon();\n\
    \nnamespace detail {\ninline Vec unit(Vec v) {\n    const auto d = norm(v);\n\
    \    if (d == 0 || !std::isfinite(d)) throw std::invalid_argument(\"invalid 3D\
    \ direction\");\n    return v / d;\n}\ninline void tolerances(long double linear,\
    \ long double angular) {\n    if (!std::isfinite(linear) || linear < 0 || !std::isfinite(angular)\
    \ || angular < 0 || angular >= 1)\n        throw std::invalid_argument(\"invalid\
    \ geometry tolerance\");\n}\n} // namespace detail\n\ninline LinePlaneHit intersect_line_plane(Line\
    \ l, Plane p, long double distance_eps = 0,\n                                \
    \         long double angular_eps = axis_eps) {\n    detail::tolerances(distance_eps,\
    \ angular_eps);\n    auto n = detail::unit(p.normal), d = detail::unit(l.direction);\n\
    \    const auto offset = dot(n,p.point-l.point), speed = dot(n,d);\n    if (std::abs(speed)\
    \ <= angular_eps)\n        return {std::abs(offset) <= distance_eps ? Hit::contained\
    \ : Hit::none,{},0};\n    const auto len = offset / speed;\n    return {Hit::unique,l.point+d*len,len/norm(l.direction)};\n\
    }\n\ninline LinePlaneHit intersect_segment_plane(Vec a, Vec b, Plane p, long double\
    \ distance_eps = 0) {\n    detail::tolerances(distance_eps,0);\n    auto n = detail::unit(p.normal);\n\
    \    const auto x = dot(n,a-p.point), y = dot(n,b-p.point);\n    const bool on_a\
    \ = std::abs(x) <= distance_eps, on_b = std::abs(y) <= distance_eps;\n    if (on_a\
    \ && on_b) {\n        if (norm(b-a) != 0) return {Hit::contained,{},0};\n    \
    \    return {Hit::unique,a,0};\n    }\n    if (on_a) return {Hit::unique,a,0};\n\
    \    if (on_b) return {Hit::unique,b,1};\n    if ((x < 0) == (y < 0)) return {Hit::none,{},0};\n\
    \    const auto t = x / (x - y);\n    return {Hit::unique,a+(b-a)*t,t};\n}\n\n\
    inline PlanePlaneHit intersect_planes(Plane a, Plane b, long double distance_eps\
    \ = 0,\n                                     long double angular_eps = axis_eps)\
    \ {\n    detail::tolerances(distance_eps,angular_eps);\n    auto n = detail::unit(a.normal),\
    \ m = detail::unit(b.normal), d = cross(n,m);\n    const auto len = norm(d), off\
    \ = dot(m,b.point-a.point);\n    if (len <= angular_eps)\n        return {std::abs(off)\
    \ <= distance_eps ? Hit::contained : Hit::none,{}};\n    d = d / len;\n    return\
    \ {Hit::unique,{a.point+cross(d,n)*(off/len),d}};\n}\n\n} // namespace eez::daily::geo3d\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/Geometry3D.hpp
  requiredBy:
  - daily/geometry/SphericalPolygonMeasure.hpp
  - daily/geometry/SphericalArcs.hpp
  - daily/geometry/ClosestPoints3D.hpp
  - daily/geometry/SphereIntersections.hpp
  - tests/daily_geometry_metrics.cpp
  - tests/daily_convex_and_boundary.cpp
  - tests/daily_solid_and_visibility.cpp
  - tests/daily_closest_points_3d.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/Geometry3D.hpp
layout: document
title: "3\u6B21\u5143\u306E\u5916\u7A4D\u30FB\u4F53\u7A4D\u3068\u5E73\u9762\u306E\u4EA4\
  \u5DEE"
---

3次元の点・ベクトルに対して外積と符号付き体積を求める。また、平面と直線・閉線分・別の平面との共通部分を求める。

## API

名前空間は `eez::daily::geo3d`、`Vec{x,y,z}` は `long double`。

- `dot`, `cross`, `norm`：内積、外積、長さ。 `volume_six(a,b,c,d)`：四面体の符号付き体積の6倍。すなわち $((b-a)\times(c-a))\cdot(d-a)$。
- `intersect_line_plane(Line{point,direction}, Plane{point,normal}, distance_eps, angular_eps)`：直線と平面の交差。交点が一つなら `point` と `parameter` を返す。後者は、与えた方向 $d$ を単位化する前の式 $p+td$ における $t$。
- `intersect_segment_plane(a,b,plane,distance_eps)`：閉線分の平面との交差。交点が一つなら $a+t(b-a)$ の座標と $0\le t\le1$。$a=b$ の場合は点として扱い、平面上なら `unique` で $t=0$。
- `intersect_planes(a,b,distance_eps,angular_eps)`：2平面の交線。`unique` の場合、結果の `line.direction` は単位ベクトル。
- 結果の `kind` は `none`（交差なし）、`unique`（1点または1本の直線）、`contained`（直線・線分が平面内、あるいは平面同士が一致と判定）。座標・パラメータ・交線を使用できるのは `unique` の場合だけ。

各操作は $O(1)$ 時間・空間。座標と途中の計算値が `long double` の有限範囲に収まる入力を使う。長さ0または非有限の法線・直線方向や不正な許容値には `invalid_argument`。

`distance_eps` は非負の有限値で、既定0の長さ許容値。`angular_eps` は $[0,1)$ で、既定は `axis_eps`（機械イプシロンの64倍）。単位方向と単位法線の内積の絶対値、または2つの単位法線の外積の長さに対する閾値であり、ラジアン単位の角度ではない。誤差域での厳密判定は保証しない。

## 使用例

~~~cpp
#include "daily/geometry/Geometry3D.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::geo3d;
    const auto hit = intersect_line_plane({ {0, 0, 0}, {0, 0, 2}}, { {0, 0, 3}, {0, 0, 5}});
    assert(hit.kind == Hit::unique && hit.point.z == 3 && hit.parameter == 1.5L);
}
~~~
