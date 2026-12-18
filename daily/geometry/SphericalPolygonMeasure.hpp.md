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
    links: []
  bundledCode: "#line 2 \"daily/geometry/Geometry3D.hpp\"\n#include <cmath>\n#include\
    \ <limits>\n#include <stdexcept>\n\nnamespace eez::daily::geo3d {\n\nstruct Vec\
    \ {\n    long double x,y,z;\n    friend Vec operator+(Vec a, Vec b) { return {a.x+b.x,a.y+b.y,a.z+b.z};\
    \ }\n    friend Vec operator-(Vec a, Vec b) { return {a.x-b.x,a.y-b.y,a.z-b.z};\
    \ }\n    friend Vec operator*(Vec a, long double k) { return {a.x*k,a.y*k,a.z*k};\
    \ }\n    friend Vec operator/(Vec a, long double k) { return {a.x/k,a.y/k,a.z/k};\
    \ }\n};\ninline long double dot(Vec a, Vec b) { return a.x*b.x+a.y*b.y+a.z*b.z;\
    \ }\ninline Vec cross(Vec a, Vec b) { return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};\
    \ }\ninline long double norm(Vec a) { return std::hypot(a.x,a.y,a.z); }\ninline\
    \ long double volume_six(Vec a, Vec b, Vec c, Vec d) { return dot(cross(b-a,c-a),d-a);\
    \ }\n\nstruct Plane { Vec point, normal; };\nstruct Line { Vec point, direction;\
    \ };\nenum class Hit { none, unique, contained };\nstruct LinePlaneHit { Hit kind;\
    \ Vec point; long double parameter; };\nstruct PlanePlaneHit { Hit kind; Line\
    \ line; };\ninline constexpr long double axis_eps = 64 * std::numeric_limits<long\
    \ double>::epsilon();\n\nnamespace detail {\ninline Vec unit(Vec v) {\n    const\
    \ auto d = norm(v);\n    if (d == 0 || !std::isfinite(d)) throw std::invalid_argument(\"\
    invalid 3D direction\");\n    return v / d;\n}\ninline void tolerances(long double\
    \ linear, long double angular) {\n    if (!std::isfinite(linear) || linear < 0\
    \ || !std::isfinite(angular) || angular < 0 || angular >= 1)\n        throw std::invalid_argument(\"\
    invalid geometry tolerance\");\n}\n} // namespace detail\n\ninline LinePlaneHit\
    \ intersect_line_plane(Line l, Plane p, long double distance_eps = 0,\n      \
    \                                   long double angular_eps = axis_eps) {\n  \
    \  detail::tolerances(distance_eps, angular_eps);\n    auto n = detail::unit(p.normal),\
    \ d = detail::unit(l.direction);\n    const auto offset = dot(n,p.point-l.point),\
    \ speed = dot(n,d);\n    if (std::abs(speed) <= angular_eps)\n        return {std::abs(offset)\
    \ <= distance_eps ? Hit::contained : Hit::none,{},0};\n    const auto len = offset\
    \ / speed;\n    return {Hit::unique,l.point+d*len,len/norm(l.direction)};\n}\n\
    \ninline LinePlaneHit intersect_segment_plane(Vec a, Vec b, Plane p, long double\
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
    #line 4 \"daily/geometry/SphericalPolygonMeasure.hpp\"\n#include <span>\n#line\
    \ 6 \"daily/geometry/SphericalPolygonMeasure.hpp\"\n#include <vector>\n\nnamespace\
    \ eez::daily::spherical {\nusing geo3d::Vec;\n\nstruct SphericalPolygonMeasure\
    \ {long double signed_area_steradians, angular_perimeter;};\n\n// Simple minor-arc\
    \ polygon lying in the open hemisphere with given center direction.\ninline SphericalPolygonMeasure\
    \ spherical_polygon_measure(std::span<const Vec> polygon,Vec hemisphere){\n  \
    \  const auto axis=geo3d::detail::unit(hemisphere);\n    std::vector<Vec> p;\n\
    \    p.reserve(polygon.size());\n    for(auto x:polygon){\n        x=geo3d::detail::unit(x);\n\
    \        if(dot(x,axis)<=0)throw std::invalid_argument(\"vertex outside open hemisphere\"\
    );\n        p.push_back(x);\n    }\n    SphericalPolygonMeasure out{0,0};\n  \
    \  if(p.empty())return out;\n    const auto anchor=p.front();\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        auto a=p[i],b=p[(i+1)%p.size()];\n        auto\
    \ n=cross(a,b);\n        out.angular_perimeter+=std::atan2(norm(n),dot(a,b));\n\
    \        if(i>0&&i+1<p.size())\n            out.signed_area_steradians+=2*std::atan2(dot(anchor,n),\n\
    \                1+dot(anchor,a)+dot(a,b)+dot(b,anchor));\n    }\n    return out;\n\
    }\n\n} // namespace eez::daily::spherical\n"
  code: "#pragma once\n#include \"Geometry3D.hpp\"\n#include <cmath>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::spherical {\n\
    using geo3d::Vec;\n\nstruct SphericalPolygonMeasure {long double signed_area_steradians,\
    \ angular_perimeter;};\n\n// Simple minor-arc polygon lying in the open hemisphere\
    \ with given center direction.\ninline SphericalPolygonMeasure spherical_polygon_measure(std::span<const\
    \ Vec> polygon,Vec hemisphere){\n    const auto axis=geo3d::detail::unit(hemisphere);\n\
    \    std::vector<Vec> p;\n    p.reserve(polygon.size());\n    for(auto x:polygon){\n\
    \        x=geo3d::detail::unit(x);\n        if(dot(x,axis)<=0)throw std::invalid_argument(\"\
    vertex outside open hemisphere\");\n        p.push_back(x);\n    }\n    SphericalPolygonMeasure\
    \ out{0,0};\n    if(p.empty())return out;\n    const auto anchor=p.front();\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        auto a=p[i],b=p[(i+1)%p.size()];\n\
    \        auto n=cross(a,b);\n        out.angular_perimeter+=std::atan2(norm(n),dot(a,b));\n\
    \        if(i>0&&i+1<p.size())\n            out.signed_area_steradians+=2*std::atan2(dot(anchor,n),\n\
    \                1+dot(anchor,a)+dot(a,b)+dot(b,anchor));\n    }\n    return out;\n\
    }\n\n} // namespace eez::daily::spherical\n"
  dependsOn:
  - daily/geometry/Geometry3D.hpp
  isVerificationFile: false
  path: daily/geometry/SphericalPolygonMeasure.hpp
  requiredBy:
  - tests/daily_solid_and_visibility.cpp
  timestamp: '2026-12-19 02:28:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/SphericalPolygonMeasure.hpp
layout: document
title: "\u7403\u9762\u591A\u89D2\u5F62\u306E\u7B26\u53F7\u4ED8\u304D\u9762\u7A4D\u3068\
  \u5468\u9577"
---

一つの開半球内に収まる単純球面多角形に対して、囲まれた領域の符号付き面積と周長を求める。

## API

- `eez::daily::spherical::spherical_polygon_measure(polygon,hemisphere)`：`signed_area_steradians, angular_perimeter`。
- 頂点は `geo3d::Vec` の有限非零ベクトルで、周回順。辺は隣り合う点を結ぶ短い大円弧。`hemisphere` は全頂点との内積が正となる向き。
- 単位球で測るので、半径 $R$ の球の面積・長さに直すにはそれぞれ $R^2,R$ を掛ける。

凹形にも対応し、向きを反転すると面積だけが負号に変わる。自己交差や穴は扱わない。
符号付き球面三角形へ分けて集計する。頂点数 $N$ に対して時間・領域 $O(N)$。値は丸め誤差を含む。

## 適用例

「地球上の緯度・経度で与えられた領域の面積と、大円航路に沿った境界の長さを求める」。
