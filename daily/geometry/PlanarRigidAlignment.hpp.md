---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_regions_and_alignment.cpp
    title: tests/daily_regions_and_alignment.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PlanarRigidAlignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PlanarRigidAlignment.hpp
  bundledCode: "#line 2 \"daily/geometry/PlanarRigidAlignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarRigidAlignment.hpp.html\n\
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
    }\n\n} // namespace eez::daily::planar\n#line 5 \"daily/geometry/PlanarRigidAlignment.hpp\"\
    \n#include <cmath>\n#include <cstddef>\n#include <span>\n#line 9 \"daily/geometry/PlanarRigidAlignment.hpp\"\
    \n\nnamespace eez::daily::planar {\n\nstruct PlanarAlignmentPair {Point source,target;long\
    \ double weight=1;};\nstruct PlanarRigidTransform {\n    Point unit_rotation,\
    \ translation;\n    bool reflected;\n    long double weighted_squared_error;\n\
    \    Point apply(Point p)const{return unit_rotation*(reflected?std::conj(p):p)+translation;}\n\
    };\n\ninline PlanarRigidTransform planar_rigid_alignment(std::span<const PlanarAlignmentPair>\
    \ pairs,\n                                                   bool allow_reflection=false){\n\
    \    long double total=0;\n    Point p{},q{},anchor_p{},anchor_q{};\n    for(const\
    \ auto& [a,b,w]:pairs){\n        const auto valid=[](Point x){return std::abs(x.real())<=1e12L&&std::abs(x.imag())<=1e12L;};\n\
    \        if(!valid(a)||!valid(b)||!(0<=w&&w<=1e12L))throw std::invalid_argument(\"\
    invalid alignment data\");\n        if(w==0)continue;\n        if(total==0){anchor_p=a;anchor_q=b;}\n\
    \        total+=w;\n        p+=(a-anchor_p)*w;q+=(b-anchor_q)*w;\n    }\n    if(total==0)return\
    \ {{1,0},{},false,0};\n    p/=total;q/=total;\n    Point direct{},mirror{};\n\
    \    for(const auto& [a,b,w]:pairs){\n        const auto x=(a-anchor_p)-p,y=(b-anchor_q)-q;\n\
    \        direct+=y*std::conj(x)*w;\n        if(allow_reflection)mirror+=y*x*w;\n\
    \    }\n    bool reflected=allow_reflection&&std::abs(mirror)>std::abs(direct);\n\
    \    const auto h=reflected?mirror:direct;\n    const auto r=h==Point{}?Point(1,0):h/std::abs(h);\n\
    \    const auto orient=[&](Point x){return reflected?std::conj(x):x;};\n    auto\
    \ t=(anchor_q+q)-r*orient(anchor_p+p);\n    long double err=0;\n    for(const\
    \ auto& [a,b,w]:pairs)\n        err+=w*std::norm(r*orient((a-anchor_p)-p)-((b-anchor_q)-q));\n\
    \    return {r,t,reflected,err};\n}\n\n} // namespace eez::daily::planar\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PlanarRigidAlignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PlanarRigidAlignment.hpp.html\n\
    #include \"PlanarProjection.hpp\"\n#include <algorithm>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily::planar\
    \ {\n\nstruct PlanarAlignmentPair {Point source,target;long double weight=1;};\n\
    struct PlanarRigidTransform {\n    Point unit_rotation, translation;\n    bool\
    \ reflected;\n    long double weighted_squared_error;\n    Point apply(Point p)const{return\
    \ unit_rotation*(reflected?std::conj(p):p)+translation;}\n};\n\ninline PlanarRigidTransform\
    \ planar_rigid_alignment(std::span<const PlanarAlignmentPair> pairs,\n       \
    \                                            bool allow_reflection=false){\n \
    \   long double total=0;\n    Point p{},q{},anchor_p{},anchor_q{};\n    for(const\
    \ auto& [a,b,w]:pairs){\n        const auto valid=[](Point x){return std::abs(x.real())<=1e12L&&std::abs(x.imag())<=1e12L;};\n\
    \        if(!valid(a)||!valid(b)||!(0<=w&&w<=1e12L))throw std::invalid_argument(\"\
    invalid alignment data\");\n        if(w==0)continue;\n        if(total==0){anchor_p=a;anchor_q=b;}\n\
    \        total+=w;\n        p+=(a-anchor_p)*w;q+=(b-anchor_q)*w;\n    }\n    if(total==0)return\
    \ {{1,0},{},false,0};\n    p/=total;q/=total;\n    Point direct{},mirror{};\n\
    \    for(const auto& [a,b,w]:pairs){\n        const auto x=(a-anchor_p)-p,y=(b-anchor_q)-q;\n\
    \        direct+=y*std::conj(x)*w;\n        if(allow_reflection)mirror+=y*x*w;\n\
    \    }\n    bool reflected=allow_reflection&&std::abs(mirror)>std::abs(direct);\n\
    \    const auto h=reflected?mirror:direct;\n    const auto r=h==Point{}?Point(1,0):h/std::abs(h);\n\
    \    const auto orient=[&](Point x){return reflected?std::conj(x):x;};\n    auto\
    \ t=(anchor_q+q)-r*orient(anchor_p+p);\n    long double err=0;\n    for(const\
    \ auto& [a,b,w]:pairs)\n        err+=w*std::norm(r*orient((a-anchor_p)-p)-((b-anchor_q)-q));\n\
    \    return {r,t,reflected,err};\n}\n\n} // namespace eez::daily::planar\n"
  dependsOn:
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: daily/geometry/PlanarRigidAlignment.hpp
  requiredBy:
  - tests/daily_regions_and_alignment.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PlanarRigidAlignment.hpp
layout: document
title: "\u5BFE\u5FDC\u70B9\u306E\u5E73\u9762\u525B\u4F53\u5909\u63DB\u3092\u6700\u5C0F\
  \u4E8C\u4E57\u3067\u63A8\u5B9A"
---

平面上の対応点の組と重みに対して、移動後の点と対応先の平方距離の重み付き総和を最小にする回転と平行移動を求める。

## API

名前空間は `eez::daily::planar`。

- `planar_rigid_alignment(pairs,allow_reflection=false)`：`PlanarAlignmentPair{source,target,weight}` の列から `PlanarRigidTransform` を返す。重みの既定値は1。列は `std::span<const PlanarAlignmentPair>`。対応関係は入力で固定し、点の割当・拡大縮小は行わない。
- `apply(p)` は、任意の点に対して、`reflected` が真ならまず $x$ 軸で鏡映し、次に `unit_rotation` を複素数として掛け、最後に `translation` を足す。
- `weighted_squared_error` は重み付き二乗誤差の総和で、平均や平方根ではない。実装中の比較で鏡映による改善がない場合は鏡映なし。回転を決める共分散が0なら回転を恒等にする。空・全重み0なら変換全体が恒等で誤差0。

有限な各座標成分の絶対値・非負重みは $10^{12}$ 以下。違反は `std::invalid_argument`。重み0の点も入力値を検査する。共分散を複素数に集約して回転を決める。時間 $O(N)$、追加領域 $O(1)$。
`long double` で計算するため、極端に小さい残差の相対精度や同値判定は丸めに依存する。

## 適用例

「対応するランドマークを持つ2枚の平面地図の回転角・位置ずれを、拡大縮小せずに合わせる」。
