---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/Geometry3D.hpp
    title: "3\u6B21\u5143\u306E\u5916\u7A4D\u30FB\u4F53\u7A4D\u3068\u5E73\u9762\u306E\
      \u4EA4\u5DEE"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_solid_and_visibility.cpp
    title: tests/daily_solid_and_visibility.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/SphereIntersections.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SphereIntersections.hpp
  bundledCode: "#line 2 \"daily/geometry/SphereIntersections.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SphereIntersections.hpp.html\n\
    #line 2 \"daily/geometry/Geometry3D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/Geometry3D.hpp.html\n\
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
    \ {Hit::unique,{a.point+cross(d,n)*(off/len),d}};\n}\n\n} // namespace eez::daily::geo3d\n\
    #line 4 \"daily/geometry/SphereIntersections.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#line 8 \"daily/geometry/SphereIntersections.hpp\"\n\nnamespace eez::daily::geo3d\
    \ {\n\nstruct Sphere {Vec center; long double radius;};\nenum class SphereIntersectionKind\
    \ {none,point,two_points,circle,coincident};\nstruct SphereLineIntersection {\n\
    \    SphereIntersectionKind kind;\n    std::array<Vec,2> points{};\n};\nstruct\
    \ SphereCircleIntersection {\n    SphereIntersectionKind kind;\n    Vec center{},\
    \ normal{};\n    long double radius=0;\n};\n\nnamespace sphere_intersections_detail\
    \ {\ninline void check(Sphere s,long double eps){\n    if(!std::isfinite(s.radius)||s.radius<0||!std::isfinite(eps)||eps<0)\n\
    \        throw std::invalid_argument(\"invalid sphere or tolerance\");\n}\ninline\
    \ long double half_chord(long double r,long double d){\n    return std::sqrt(std::max(0.L,(r-d)*(r+d)));\n\
    }\n} // namespace sphere_intersections_detail\n\ninline SphereLineIntersection\
    \ intersect_sphere_line(Sphere s,Line l,long double eps=0){\n    using K=SphereIntersectionKind;\n\
    \    sphere_intersections_detail::check(s,eps);\n    auto u=detail::unit(l.direction),v=s.center-l.point;\n\
    \    auto along=dot(u,v);\n    auto d=norm(v-u*along);\n    auto p=l.point+u*along;\n\
    \    if(d-s.radius>eps)return {K::none};\n    if(std::abs(d-s.radius)<=eps)return\
    \ {K::point,{p,p}};\n    auto step=u*sphere_intersections_detail::half_chord(s.radius,d);\n\
    \    return {K::two_points,{p-step,p+step}};\n}\n\ninline SphereCircleIntersection\
    \ intersect_sphere_plane(Sphere s,Plane p,long double eps=0){\n    using K=SphereIntersectionKind;\n\
    \    sphere_intersections_detail::check(s,eps);\n    auto n=detail::unit(p.normal);\n\
    \    auto offset=dot(n,s.center-p.point), distance=std::abs(offset);\n    if(distance-s.radius>eps)return\
    \ {K::none};\n    auto foot=s.center-n*offset;\n    if(std::abs(distance-s.radius)<=eps)return\
    \ {K::point,foot};\n    return {K::circle,foot,n,sphere_intersections_detail::half_chord(s.radius,distance)};\n\
    }\n\ninline SphereCircleIntersection intersect_spheres(Sphere a,Sphere b,long\
    \ double eps=0){\n    using K=SphereIntersectionKind;\n    sphere_intersections_detail::check(a,eps);sphere_intersections_detail::check(b,eps);\n\
    \    auto v=b.center-a.center;\n    auto d=norm(v),r=a.radius,s=b.radius;\n  \
    \  if(d==0){\n        if(r!=s)return {K::none};\n        if(r==0)return {K::point,a.center};\n\
    \        return {K::coincident};\n    }\n    auto outer=r+s-d,inner=d-std::abs(r-s);\n\
    \    if(outer<-eps||inner<-eps)return {K::none};\n    auto n=v/d;\n    if(outer<=eps||inner<=eps){\n\
    \        auto t=(inner<outer&&s>r)?-r:r;\n        return {K::point,a.center+n*t};\n\
    \    }\n    auto x=((r-s)/d*(r+s)+d)/2;\n    auto diff=std::abs(r-s);\n    auto\
    \ radius=std::sqrt(outer*(r+s+d)*(inner/d)*((d+diff)/d))/2;\n    return {K::circle,a.center+n*x,n,radius};\n\
    }\n\n} // namespace eez::daily::geo3d\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SphereIntersections.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/SphereIntersections.hpp.html\n\
    #include \"Geometry3D.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cmath>\n#include <stdexcept>\n\nnamespace eez::daily::geo3d {\n\nstruct Sphere\
    \ {Vec center; long double radius;};\nenum class SphereIntersectionKind {none,point,two_points,circle,coincident};\n\
    struct SphereLineIntersection {\n    SphereIntersectionKind kind;\n    std::array<Vec,2>\
    \ points{};\n};\nstruct SphereCircleIntersection {\n    SphereIntersectionKind\
    \ kind;\n    Vec center{}, normal{};\n    long double radius=0;\n};\n\nnamespace\
    \ sphere_intersections_detail {\ninline void check(Sphere s,long double eps){\n\
    \    if(!std::isfinite(s.radius)||s.radius<0||!std::isfinite(eps)||eps<0)\n  \
    \      throw std::invalid_argument(\"invalid sphere or tolerance\");\n}\ninline\
    \ long double half_chord(long double r,long double d){\n    return std::sqrt(std::max(0.L,(r-d)*(r+d)));\n\
    }\n} // namespace sphere_intersections_detail\n\ninline SphereLineIntersection\
    \ intersect_sphere_line(Sphere s,Line l,long double eps=0){\n    using K=SphereIntersectionKind;\n\
    \    sphere_intersections_detail::check(s,eps);\n    auto u=detail::unit(l.direction),v=s.center-l.point;\n\
    \    auto along=dot(u,v);\n    auto d=norm(v-u*along);\n    auto p=l.point+u*along;\n\
    \    if(d-s.radius>eps)return {K::none};\n    if(std::abs(d-s.radius)<=eps)return\
    \ {K::point,{p,p}};\n    auto step=u*sphere_intersections_detail::half_chord(s.radius,d);\n\
    \    return {K::two_points,{p-step,p+step}};\n}\n\ninline SphereCircleIntersection\
    \ intersect_sphere_plane(Sphere s,Plane p,long double eps=0){\n    using K=SphereIntersectionKind;\n\
    \    sphere_intersections_detail::check(s,eps);\n    auto n=detail::unit(p.normal);\n\
    \    auto offset=dot(n,s.center-p.point), distance=std::abs(offset);\n    if(distance-s.radius>eps)return\
    \ {K::none};\n    auto foot=s.center-n*offset;\n    if(std::abs(distance-s.radius)<=eps)return\
    \ {K::point,foot};\n    return {K::circle,foot,n,sphere_intersections_detail::half_chord(s.radius,distance)};\n\
    }\n\ninline SphereCircleIntersection intersect_spheres(Sphere a,Sphere b,long\
    \ double eps=0){\n    using K=SphereIntersectionKind;\n    sphere_intersections_detail::check(a,eps);sphere_intersections_detail::check(b,eps);\n\
    \    auto v=b.center-a.center;\n    auto d=norm(v),r=a.radius,s=b.radius;\n  \
    \  if(d==0){\n        if(r!=s)return {K::none};\n        if(r==0)return {K::point,a.center};\n\
    \        return {K::coincident};\n    }\n    auto outer=r+s-d,inner=d-std::abs(r-s);\n\
    \    if(outer<-eps||inner<-eps)return {K::none};\n    auto n=v/d;\n    if(outer<=eps||inner<=eps){\n\
    \        auto t=(inner<outer&&s>r)?-r:r;\n        return {K::point,a.center+n*t};\n\
    \    }\n    auto x=((r-s)/d*(r+s)+d)/2;\n    auto diff=std::abs(r-s);\n    auto\
    \ radius=std::sqrt(outer*(r+s+d)*(inner/d)*((d+diff)/d))/2;\n    return {K::circle,a.center+n*x,n,radius};\n\
    }\n\n} // namespace eez::daily::geo3d\n"
  dependsOn:
  - daily/geometry/Geometry3D.hpp
  isVerificationFile: false
  path: daily/geometry/SphereIntersections.hpp
  requiredBy:
  - tests/daily_solid_and_visibility.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/SphereIntersections.hpp
layout: document
title: "\u7403\u9762\u3068\u76F4\u7DDA\u30FB\u5E73\u9762\u30FB\u5225\u306E\u7403\u9762\
  \u306E\u4EA4\u5DEE"
---

3次元の球面と無限直線・平面・別の球面に対して、共通部分を点・円などに分類し、その幾何情報を求める。

## API

名前空間は `eez::daily::geo3d`。球面は `Sphere{center,radius}`。球の内部は含めない。半径0は中心1点。

- `intersect_sphere_line(s,line,eps)`：交差なし、1点、2点。無限直線との交差を調べる。`kind=point` は `points[0]`、`kind=two_points` は配列の両要素を使う。2点は直線の指定方向順。
- `intersect_sphere_plane(s,plane,eps)`：交差なし、1点、円。点や円の中心は `center`、円なら `normal,radius` も返す。
- `intersect_spheres(a,b,eps)`：交差なし、1点、円、同じ正半径の球面。円の法線は `a` から `b` への単位方向。同じ位置の半径0同士は1点。同心で半径が異なれば交差なし。
- `kind` は `SphereIntersectionKind`。点の座標または円の情報は、結果が該当する型のときだけ使う。`none` と `coincident` では幾何情報のフィールドを使用しない。

各操作は時間・領域 $O(1)$。座標は有限で、途中値も `long double` の範囲に収まること。非有限・負の半径や許容値、長さ0または非有限の方向・法線には `invalid_argument`。
`eps` は長さ単位で既定0。特にほぼ接する場合は近似判定で、接点の代表は誤差を含む。許容値によって接すると分類したとき、その代表点が元の球面上に厳密に乗るとは限らない。

## 適用例

「球状の物体を平面で切った断面円や、2球面が交わる円の半径を求める」。

## 使用例

~~~cpp
#include "daily/geometry/SphereIntersections.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::geo3d;
    const Sphere s{ {0, 0, 0}, 5};
    const auto cut = intersect_sphere_plane(s, { {0, 0, 3}, {0, 0, 2}});
    assert(cut.kind == SphereIntersectionKind::circle && cut.radius == 4);
    assert(cut.center.z == 3 && cut.normal.z == 1);
}
~~~
