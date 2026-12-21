---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/Geometry3D.hpp
    title: "3\u6B21\u5143\u306E\u5916\u7A4D\u30FB\u4F53\u7A4D\u3068\u5E73\u9762\u306E\
      \u4EA4\u5DEE"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_convex_and_boundary.cpp
    title: tests/daily_convex_and_boundary.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/SphericalArcs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SphericalArcs.hpp
  bundledCode: "#line 2 \"daily/geometry/SphericalArcs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SphericalArcs.hpp.html\n\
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
    #line 5 \"daily/geometry/SphericalArcs.hpp\"\n#include <numbers>\n#line 7 \"daily/geometry/SphericalArcs.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily::spherical {\nusing geo3d::Vec;\n\n\
    inline Vec from_latitude_longitude(long double lat,long double lon) {\n    auto\
    \ c=std::cos(lat);\n    return {c*std::cos(lon),c*std::sin(lon),std::sin(lat)};\n\
    }\ninline long double angular_distance(Vec a,Vec b) {\n    auto u=geo3d::detail::unit(a),\
    \ v=geo3d::detail::unit(b);\n    return std::atan2(norm(cross(u,v)),dot(u,v));\n\
    }\n\nnamespace detail {\nstruct Arc {Vec a,b,n; long double length;};\ninline\
    \ Arc minor(Vec a,Vec b,long double eps) {\n    a=geo3d::detail::unit(a);\n  \
    \  b=geo3d::detail::unit(b);\n    auto n=cross(a,b);\n    auto len=norm(n);\n\
    \    auto theta=std::atan2(len,dot(a,b));\n    if (theta>=std::numbers::pi_v<long\
    \ double>-eps)\n        throw std::invalid_argument(\"antipodal minor arc is not\
    \ unique\");\n    if (theta<=eps) return {a,a,{},0};\n    return {a,b,n/len,theta};\n\
    }\ninline void check_eps(long double eps) {\n    if (!std::isfinite(eps) || eps<geo3d::axis_eps\
    \ || eps>=0.01L)\n        throw std::invalid_argument(\"invalid spherical tolerance\"\
    );\n}\ninline bool contains(Arc a,Vec x,long double eps) {\n    if (a.length==0)\
    \ return dot(a.a,x)>0 && norm(cross(a.a,x))<=eps;\n    if (std::abs(dot(a.n,x))>eps)\
    \ return false;\n    auto s=std::atan2(dot(a.n,cross(a.a,x)),dot(a.a,x));\n  \
    \  return s>=-eps && s<=a.length+eps;\n}\n} // namespace detail\n\ninline Vec\
    \ interpolate_minor_arc(Vec a,Vec b,long double t,long double eps=geo3d::axis_eps)\
    \ {\n    detail::check_eps(eps);\n    if (!std::isfinite(t)||t<0||t>1) throw std::invalid_argument(\"\
    invalid arc fraction\");\n    auto p=detail::minor(a,b,eps);\n    if (t==0 ||\
    \ p.length==0) return p.a;\n    if (t==1) return p.b;\n    auto ang=p.length*t;\n\
    \    return geo3d::detail::unit(p.a*std::cos(ang)+cross(p.n,p.a)*std::sin(ang));\n\
    }\n\n// Empty, a unique crossing, or endpoints of a positive-length coincident\
    \ overlap.\ninline std::vector<Vec> intersect_minor_arcs(\n    Vec a,Vec b,Vec\
    \ c,Vec d,long double eps=geo3d::axis_eps) {\n    detail::check_eps(eps);\n  \
    \  auto u=detail::minor(a,b,eps), v=detail::minor(c,d,eps);\n    if (u.length==0)\
    \ return detail::contains(v,u.a,eps)?std::vector<Vec>{u.a}:std::vector<Vec>{};\n\
    \    if (v.length==0) return detail::contains(u,v.a,eps)?std::vector<Vec>{v.a}:std::vector<Vec>{};\n\
    \    auto x=cross(u.n,v.n);\n    auto len=norm(x);\n    std::vector<Vec> out;\n\
    \    if (len>eps) {\n        x=x/len;\n        // Exact minor arcs cannot both\
    \ contain antipodal candidates.\n        for (auto p:{x,x*(-1)})\n           \
    \ if (detail::contains(u,p,eps)&&detail::contains(v,p,eps)) return {p};\n    }\
    \ else {\n        for (auto p:{u.a,u.b,v.a,v.b}) {\n            if (!detail::contains(u,p,eps)||!detail::contains(v,p,eps))\
    \ continue;\n            bool repeat=false;\n            for (auto q:out) repeat|=dot(p,q)>0\
    \ && norm(cross(p,q))<=eps;\n            if (!repeat) out.push_back(p);\n    \
    \    }\n        if (out.size()>1) {\n            const auto signed_angle=[&](Vec\
    \ p) {\n                return std::atan2(dot(u.n,cross(u.a,p)),dot(u.a,p));\n\
    \            };\n            auto from=out.front(), to=from;\n            for\
    \ (auto p:out) {\n                if (signed_angle(p)<signed_angle(from)) from=p;\n\
    \                if (signed_angle(p)>signed_angle(to)) to=p;\n            }\n\
    \            return {from,to};\n        }\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily::spherical\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SphericalArcs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/SphericalArcs.hpp.html\n\
    #include \"Geometry3D.hpp\"\n#include <cmath>\n#include <numbers>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily::spherical {\nusing geo3d::Vec;\n\n\
    inline Vec from_latitude_longitude(long double lat,long double lon) {\n    auto\
    \ c=std::cos(lat);\n    return {c*std::cos(lon),c*std::sin(lon),std::sin(lat)};\n\
    }\ninline long double angular_distance(Vec a,Vec b) {\n    auto u=geo3d::detail::unit(a),\
    \ v=geo3d::detail::unit(b);\n    return std::atan2(norm(cross(u,v)),dot(u,v));\n\
    }\n\nnamespace detail {\nstruct Arc {Vec a,b,n; long double length;};\ninline\
    \ Arc minor(Vec a,Vec b,long double eps) {\n    a=geo3d::detail::unit(a);\n  \
    \  b=geo3d::detail::unit(b);\n    auto n=cross(a,b);\n    auto len=norm(n);\n\
    \    auto theta=std::atan2(len,dot(a,b));\n    if (theta>=std::numbers::pi_v<long\
    \ double>-eps)\n        throw std::invalid_argument(\"antipodal minor arc is not\
    \ unique\");\n    if (theta<=eps) return {a,a,{},0};\n    return {a,b,n/len,theta};\n\
    }\ninline void check_eps(long double eps) {\n    if (!std::isfinite(eps) || eps<geo3d::axis_eps\
    \ || eps>=0.01L)\n        throw std::invalid_argument(\"invalid spherical tolerance\"\
    );\n}\ninline bool contains(Arc a,Vec x,long double eps) {\n    if (a.length==0)\
    \ return dot(a.a,x)>0 && norm(cross(a.a,x))<=eps;\n    if (std::abs(dot(a.n,x))>eps)\
    \ return false;\n    auto s=std::atan2(dot(a.n,cross(a.a,x)),dot(a.a,x));\n  \
    \  return s>=-eps && s<=a.length+eps;\n}\n} // namespace detail\n\ninline Vec\
    \ interpolate_minor_arc(Vec a,Vec b,long double t,long double eps=geo3d::axis_eps)\
    \ {\n    detail::check_eps(eps);\n    if (!std::isfinite(t)||t<0||t>1) throw std::invalid_argument(\"\
    invalid arc fraction\");\n    auto p=detail::minor(a,b,eps);\n    if (t==0 ||\
    \ p.length==0) return p.a;\n    if (t==1) return p.b;\n    auto ang=p.length*t;\n\
    \    return geo3d::detail::unit(p.a*std::cos(ang)+cross(p.n,p.a)*std::sin(ang));\n\
    }\n\n// Empty, a unique crossing, or endpoints of a positive-length coincident\
    \ overlap.\ninline std::vector<Vec> intersect_minor_arcs(\n    Vec a,Vec b,Vec\
    \ c,Vec d,long double eps=geo3d::axis_eps) {\n    detail::check_eps(eps);\n  \
    \  auto u=detail::minor(a,b,eps), v=detail::minor(c,d,eps);\n    if (u.length==0)\
    \ return detail::contains(v,u.a,eps)?std::vector<Vec>{u.a}:std::vector<Vec>{};\n\
    \    if (v.length==0) return detail::contains(u,v.a,eps)?std::vector<Vec>{v.a}:std::vector<Vec>{};\n\
    \    auto x=cross(u.n,v.n);\n    auto len=norm(x);\n    std::vector<Vec> out;\n\
    \    if (len>eps) {\n        x=x/len;\n        // Exact minor arcs cannot both\
    \ contain antipodal candidates.\n        for (auto p:{x,x*(-1)})\n           \
    \ if (detail::contains(u,p,eps)&&detail::contains(v,p,eps)) return {p};\n    }\
    \ else {\n        for (auto p:{u.a,u.b,v.a,v.b}) {\n            if (!detail::contains(u,p,eps)||!detail::contains(v,p,eps))\
    \ continue;\n            bool repeat=false;\n            for (auto q:out) repeat|=dot(p,q)>0\
    \ && norm(cross(p,q))<=eps;\n            if (!repeat) out.push_back(p);\n    \
    \    }\n        if (out.size()>1) {\n            const auto signed_angle=[&](Vec\
    \ p) {\n                return std::atan2(dot(u.n,cross(u.a,p)),dot(u.a,p));\n\
    \            };\n            auto from=out.front(), to=from;\n            for\
    \ (auto p:out) {\n                if (signed_angle(p)<signed_angle(from)) from=p;\n\
    \                if (signed_angle(p)>signed_angle(to)) to=p;\n            }\n\
    \            return {from,to};\n        }\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily::spherical\n"
  dependsOn:
  - daily/geometry/Geometry3D.hpp
  isVerificationFile: false
  path: daily/geometry/SphericalArcs.hpp
  requiredBy:
  - tests/daily_convex_and_boundary.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/SphericalArcs.hpp
layout: document
title: "\u7403\u9762\u8DDD\u96E2\u30FB\u77ED\u3044\u5927\u5186\u5F27\u306E\u88DC\u9593\
  \u3068\u4EA4\u5DEE"
---

球の中心から見た2点の方向に対して中心角を求める。また、短い大円弧の補間位置と、2つの弧の共通部分を求める。

## API

名前空間は `eez::daily::spherical`、方向を表す入力点は `geo3d::Vec` の有限な非零ベクトル。長さは無視して正規化する。結果の点は単位球上。

- `from_latitude_longitude(lat,lon)`：ラジアンの緯度・経度から $(\cos\varphi\cos\lambda,\cos\varphi\sin\lambda,\sin\varphi)$ を求める。緯度・経度の範囲は検査しない。
- `angular_distance(a,b)`：中心角をラジアンで $[0,\pi]$ の範囲で返す。球の半径を掛ければ球面距離。対蹠点の角度は求められるが、短い方の弧の方向は一意でない。
- `interpolate_minor_arc(a,b,t,eps)`：短い大円弧の始点から弧長の比率 $0\le t\le1$ だけ進んだ点。弧をほぼ同一点と判定したときは始点を返す。
- `intersect_minor_arcs(a,b,c,d,eps)`：交わらなければ空、1点なら1点、同じ大円上で正の長さだけ重なるなら端点2つを第1弧に沿う順で返す。

各操作は時間・領域 $O(1)$。短い弧の操作では、中心角が $\pi-\mathrm{eps}$ 以上だと `invalid_argument`。不正な方向・許容値・補間比率も同じ例外。
`eps` でほぼ同点・同一大円・弧端の判定が変わる。既定値は `geo3d::axis_eps`、変更時は既定値以上かつ $0.01$ 未満。角度差の比較に加えて、正規化した法線や方向の内積・外積の比較にも同じ値を使う。厳密判定ではない。

## 使用例

~~~cpp
#include "daily/geometry/SphericalArcs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::spherical;
    const auto overlap = intersect_minor_arcs({1, 0, 0}, {0, 1, 0},
                                               {1, 1, 0}, {0, 1, 0});
    assert(overlap.size() == 2);
    assert(overlap[0].x > 0.7L && overlap[1].y == 1);
}
~~~
