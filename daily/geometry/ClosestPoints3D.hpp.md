---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/Geometry3D.hpp
    title: "3\u6B21\u5143\u306E\u5916\u7A4D\u30FB\u4F53\u7A4D\u3068\u5E73\u9762\u306E\
      \u4EA4\u5DEE"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_closest_points_3d.cpp
    title: tests/daily_closest_points_3d.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ClosestPoints3D.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ClosestPoints3D.hpp
  bundledCode: "#line 2 \"daily/geometry/ClosestPoints3D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ClosestPoints3D.hpp.html\n\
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
    #line 4 \"daily/geometry/ClosestPoints3D.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#line 9 \"daily/geometry/ClosestPoints3D.hpp\"\n\nnamespace eez::daily::geo3d\
    \ {\n\nstruct SegmentClosestPair3D { Vec first,second; long double t,u,distance;\
    \ };\nstruct TriangleClosestPoint3D { Vec point; std::array<long double,3> barycentric;\
    \ long double distance; };\n\nnamespace closest_detail {\ninline void check(Vec\
    \ p) {\n    if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z))\n\
    \        throw std::invalid_argument(\"closest point requires finite coordinates\"\
    );\n}\ninline long double parameter(Vec p,Vec a,Vec d,long double len) {\n   \
    \ if (len==0) return 0;\n    return std::clamp(dot(p-a,d/len)/len,0.0L,1.0L);\n\
    }\n} // namespace closest_detail\n\ninline SegmentClosestPair3D closest_segment_pair(Vec\
    \ a,Vec b,Vec c,Vec d,\n                                                long double\
    \ angular_eps=axis_eps) {\n    detail::tolerances(0,angular_eps);\n    for (auto\
    \ p:{a,b,c,d}) closest_detail::check(p);\n    auto x=b-a,y=d-c;\n    const auto\
    \ lx=norm(x),ly=norm(y);\n    SegmentClosestPair3D best{a,c,0,0,norm(a-c)};\n\
    \    auto try_pair=[&](long double t,long double u) {\n        const auto p=a+x*t,q=c+y*u;\n\
    \        const auto delta=norm(p-q);\n        if (delta<best.distance) best={p,q,t,u,delta};\n\
    \    };\n    try_pair(0,closest_detail::parameter(a,c,y,ly));\n    try_pair(1,closest_detail::parameter(b,c,y,ly));\n\
    \    try_pair(closest_detail::parameter(c,a,x,lx),0);\n    try_pair(closest_detail::parameter(d,a,x,lx),1);\n\
    \    if (lx>0 && ly>0) {\n        const auto e=x/lx,f=y/ly,n=cross(e,f),w=c-a;\n\
    \        const auto sine=norm(n);\n        if (sine>angular_eps) {\n         \
    \   const auto normal=n/sine;\n            const auto t=(dot(cross(w,f),normal)/sine)/lx;\n\
    \            const auto u=(dot(cross(w,e),normal)/sine)/ly;\n            if (0<=t\
    \ && t<=1 && 0<=u && u<=1) try_pair(t,u);\n        }\n    }\n    return best;\n\
    }\n\ninline TriangleClosestPoint3D closest_point_on_triangle(Vec p,Vec a,Vec b,Vec\
    \ c,\n                                                       long double angular_eps=axis_eps)\
    \ {\n    detail::tolerances(0,angular_eps);\n    for (auto v:{p,a,b,c}) closest_detail::check(v);\n\
    \    auto x=b-a,y=c-a,z=c-b;\n    const auto lx=norm(x),ly=norm(y),lz=norm(z);\n\
    \    TriangleClosestPoint3D best{a,{1,0,0},norm(p-a)};\n    auto try_point=[&](Vec\
    \ q,std::array<long double,3> weights) {\n        const auto delta=norm(p-q);\n\
    \        if (delta<best.distance) best={q,weights,delta};\n    };\n    const auto\
    \ u=closest_detail::parameter(p,a,x,lx);\n    const auto v=closest_detail::parameter(p,a,y,ly);\n\
    \    const auto w=closest_detail::parameter(p,b,z,lz);\n    try_point(a+x*u,{1-u,u,0});\n\
    \    try_point(a+y*v,{1-v,0,v});\n    try_point(b+z*w,{0,1-w,w});\n    if (lx>0\
    \ && ly>0) {\n        const auto e=x/lx,f=y/ly,n=cross(e,f),off=p-a;\n       \
    \ const auto sine=norm(n);\n        if (sine>angular_eps) {\n            const\
    \ auto normal=n/sine;\n            const auto s=(dot(cross(off,f),normal)/sine)/lx;\n\
    \            const auto t=(dot(cross(e,off),normal)/sine)/ly;\n            if\
    \ (s>=0 && t>=0 && s+t<=1) try_point(a+x*s+y*t,{1-s-t,s,t});\n        }\n    }\n\
    \    return best;\n}\n\n} // namespace eez::daily::geo3d\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ClosestPoints3D.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ClosestPoints3D.hpp.html\n\
    #include \"Geometry3D.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cmath>\n#include <limits>\n#include <stdexcept>\n\nnamespace eez::daily::geo3d\
    \ {\n\nstruct SegmentClosestPair3D { Vec first,second; long double t,u,distance;\
    \ };\nstruct TriangleClosestPoint3D { Vec point; std::array<long double,3> barycentric;\
    \ long double distance; };\n\nnamespace closest_detail {\ninline void check(Vec\
    \ p) {\n    if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z))\n\
    \        throw std::invalid_argument(\"closest point requires finite coordinates\"\
    );\n}\ninline long double parameter(Vec p,Vec a,Vec d,long double len) {\n   \
    \ if (len==0) return 0;\n    return std::clamp(dot(p-a,d/len)/len,0.0L,1.0L);\n\
    }\n} // namespace closest_detail\n\ninline SegmentClosestPair3D closest_segment_pair(Vec\
    \ a,Vec b,Vec c,Vec d,\n                                                long double\
    \ angular_eps=axis_eps) {\n    detail::tolerances(0,angular_eps);\n    for (auto\
    \ p:{a,b,c,d}) closest_detail::check(p);\n    auto x=b-a,y=d-c;\n    const auto\
    \ lx=norm(x),ly=norm(y);\n    SegmentClosestPair3D best{a,c,0,0,norm(a-c)};\n\
    \    auto try_pair=[&](long double t,long double u) {\n        const auto p=a+x*t,q=c+y*u;\n\
    \        const auto delta=norm(p-q);\n        if (delta<best.distance) best={p,q,t,u,delta};\n\
    \    };\n    try_pair(0,closest_detail::parameter(a,c,y,ly));\n    try_pair(1,closest_detail::parameter(b,c,y,ly));\n\
    \    try_pair(closest_detail::parameter(c,a,x,lx),0);\n    try_pair(closest_detail::parameter(d,a,x,lx),1);\n\
    \    if (lx>0 && ly>0) {\n        const auto e=x/lx,f=y/ly,n=cross(e,f),w=c-a;\n\
    \        const auto sine=norm(n);\n        if (sine>angular_eps) {\n         \
    \   const auto normal=n/sine;\n            const auto t=(dot(cross(w,f),normal)/sine)/lx;\n\
    \            const auto u=(dot(cross(w,e),normal)/sine)/ly;\n            if (0<=t\
    \ && t<=1 && 0<=u && u<=1) try_pair(t,u);\n        }\n    }\n    return best;\n\
    }\n\ninline TriangleClosestPoint3D closest_point_on_triangle(Vec p,Vec a,Vec b,Vec\
    \ c,\n                                                       long double angular_eps=axis_eps)\
    \ {\n    detail::tolerances(0,angular_eps);\n    for (auto v:{p,a,b,c}) closest_detail::check(v);\n\
    \    auto x=b-a,y=c-a,z=c-b;\n    const auto lx=norm(x),ly=norm(y),lz=norm(z);\n\
    \    TriangleClosestPoint3D best{a,{1,0,0},norm(p-a)};\n    auto try_point=[&](Vec\
    \ q,std::array<long double,3> weights) {\n        const auto delta=norm(p-q);\n\
    \        if (delta<best.distance) best={q,weights,delta};\n    };\n    const auto\
    \ u=closest_detail::parameter(p,a,x,lx);\n    const auto v=closest_detail::parameter(p,a,y,ly);\n\
    \    const auto w=closest_detail::parameter(p,b,z,lz);\n    try_point(a+x*u,{1-u,u,0});\n\
    \    try_point(a+y*v,{1-v,0,v});\n    try_point(b+z*w,{0,1-w,w});\n    if (lx>0\
    \ && ly>0) {\n        const auto e=x/lx,f=y/ly,n=cross(e,f),off=p-a;\n       \
    \ const auto sine=norm(n);\n        if (sine>angular_eps) {\n            const\
    \ auto normal=n/sine;\n            const auto s=(dot(cross(off,f),normal)/sine)/lx;\n\
    \            const auto t=(dot(cross(e,off),normal)/sine)/ly;\n            if\
    \ (s>=0 && t>=0 && s+t<=1) try_point(a+x*s+y*t,{1-s-t,s,t});\n        }\n    }\n\
    \    return best;\n}\n\n} // namespace eez::daily::geo3d\n"
  dependsOn:
  - daily/geometry/Geometry3D.hpp
  isVerificationFile: false
  path: daily/geometry/ClosestPoints3D.hpp
  requiredBy:
  - tests/daily_closest_points_3d.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/ClosestPoints3D.hpp
layout: document
title: "3\u6B21\u5143\u306E\u7DDA\u5206\u540C\u58EB\u30FB\u70B9\u3068\u4E09\u89D2\u5F62\
  \u306E\u6700\u8FD1\u70B9"
---

## 問題

3次元空間の2本の閉線分、または点と閉三角形に対して、最短距離と、その距離を達成する点を数値近似で求める。

## API

- `eez::daily::geo3d::closest_segment_pair(a,b,c,d,angular_eps)`：線分 $[a,b]$ と $[c,d]$ の最近点 `first,second`、パラメータ `t,u`、最短距離 `distance` を返す。最近点は $a+t(b-a),c+u(d-c)$。$t,u\in[0,1]$。
- `eez::daily::geo3d::closest_point_on_triangle(p,a,b,c,angular_eps)`：三角形の面上の最近点 `point`、入力頂点 $a,b,c$ 順の重心座標 `barycentric`、最短距離 `distance` を返す。
- 点への退化や共線三角形に対応。複数の最近点があれば1つを返す。座標は有限値で、差・内積などの途中計算が `long double` に収まること。
- 近い平行・共線を判定する `angular_eps` は $[0,1)$。2方向の角度の正弦がこの値以下なら境界候補のみを使う。既定は `axis_eps`。しきい値で内点を省いた場合、実際には交差していても正の距離を返したり、真の最近点を返さなかったりする。厳密な交差判定には使わない。座標が非有限、または `angular_eps` が範囲外・非有限なら `std::invalid_argument`。

~~~cpp
#include "daily/geometry/ClosestPoints3D.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::geo3d;
    const auto a = closest_segment_pair({0,0,0},{2,0,0},{1,-1,3},{1,1,3});
    assert(a.t==0.5L && a.u==0.5L && a.distance==3);
    const auto p = closest_point_on_triangle({1,1,2},{0,0,0},{4,0,0},{0,4,0});
    assert(p.distance==2);
}
~~~

## 計算量

時間・領域ともに $O(1)$。境界への射影と、両方が内部にある場合の停留点を比較する。
