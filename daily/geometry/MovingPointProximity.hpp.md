---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_curve_and_box.cpp
    title: tests/daily_curve_and_box.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/MovingPointProximity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MovingPointProximity.hpp
  bundledCode: "#line 2 \"daily/geometry/MovingPointProximity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/MovingPointProximity.hpp.html\n\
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
    }\n\n} // namespace eez::daily::planar\n#line 5 \"daily/geometry/MovingPointProximity.hpp\"\
    \n#include <cmath>\n#include <optional>\n#line 8 \"daily/geometry/MovingPointProximity.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily::planar {\n\nstruct MovingPlanarPoint\
    \ {Point position,velocity;}; // position at t=0\n\ninline std::optional<std::pair<long\
    \ double,long double>> moving_point_proximity(\n    MovingPlanarPoint a,MovingPlanarPoint\
    \ b,long double radius,long double lo,long double hi){\n    const auto valid=[](Point\
    \ p){return std::abs(p.real())<=1e12L&&std::abs(p.imag())<=1e12L;};\n    if(!(std::abs(lo)<=1e12L&&std::abs(hi)<=1e12L&&lo<=hi&&0<=radius&&radius<=1e12L&&\n\
    \         valid(a.position)&&valid(a.velocity)&&valid(b.position)&&valid(b.velocity)))\n\
    \        throw std::invalid_argument(\"invalid proximity query\");\n    auto base=a.position-b.position,\
    \ v=a.velocity-b.velocity;\n    auto speed=std::abs(v);\n    if(speed==0){\n \
    \       if(std::abs(base)<=radius)return std::pair{lo,hi};\n        return std::nullopt;\n\
    \    }\n    auto u=v/speed;\n    auto side=std::abs(cross(u,base));\n    if(side>radius)return\
    \ std::nullopt;\n    auto along=dot(u,base);\n    const auto product=(radius-side)*(radius+side);\n\
    \    const auto half=side==0?radius:product>0?std::sqrt(product):\n        std::sqrt(radius-side)*std::sqrt(radius+side);\n\
    \    auto enter=std::max(lo,(-half-along)/speed);\n    auto leave=std::min(hi,(half-along)/speed);\n\
    \    if(enter>leave)return std::nullopt;\n    return std::pair{enter,leave};\n\
    }\n\n} // namespace eez::daily::planar\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MovingPointProximity.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/MovingPointProximity.hpp.html\n\
    #include \"PlanarProjection.hpp\"\n#include <algorithm>\n#include <cmath>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily::planar\
    \ {\n\nstruct MovingPlanarPoint {Point position,velocity;}; // position at t=0\n\
    \ninline std::optional<std::pair<long double,long double>> moving_point_proximity(\n\
    \    MovingPlanarPoint a,MovingPlanarPoint b,long double radius,long double lo,long\
    \ double hi){\n    const auto valid=[](Point p){return std::abs(p.real())<=1e12L&&std::abs(p.imag())<=1e12L;};\n\
    \    if(!(std::abs(lo)<=1e12L&&std::abs(hi)<=1e12L&&lo<=hi&&0<=radius&&radius<=1e12L&&\n\
    \         valid(a.position)&&valid(a.velocity)&&valid(b.position)&&valid(b.velocity)))\n\
    \        throw std::invalid_argument(\"invalid proximity query\");\n    auto base=a.position-b.position,\
    \ v=a.velocity-b.velocity;\n    auto speed=std::abs(v);\n    if(speed==0){\n \
    \       if(std::abs(base)<=radius)return std::pair{lo,hi};\n        return std::nullopt;\n\
    \    }\n    auto u=v/speed;\n    auto side=std::abs(cross(u,base));\n    if(side>radius)return\
    \ std::nullopt;\n    auto along=dot(u,base);\n    const auto product=(radius-side)*(radius+side);\n\
    \    const auto half=side==0?radius:product>0?std::sqrt(product):\n        std::sqrt(radius-side)*std::sqrt(radius+side);\n\
    \    auto enter=std::max(lo,(-half-along)/speed);\n    auto leave=std::min(hi,(half-along)/speed);\n\
    \    if(enter>leave)return std::nullopt;\n    return std::pair{enter,leave};\n\
    }\n\n} // namespace eez::daily::planar\n"
  dependsOn:
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: daily/geometry/MovingPointProximity.hpp
  requiredBy:
  - tests/daily_curve_and_box.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/MovingPointProximity.hpp
layout: document
title: "\u7B49\u901F\u3067\u79FB\u52D5\u3059\u308B\u5E73\u9762\u4E0A\u306E2\u70B9\u304C\
  \u8FD1\u63A5\u3059\u308B\u6642\u523B"
---

等速直線運動をする2点と距離の上限、対象の時間範囲に対して、点間距離が上限以下になる時刻の区間を求める。

## API

- `eez::daily::planar::moving_point_proximity(a,b,radius,lo,hi)`：閉区間 $[lo,hi]$ 内で距離条件を満たす最初・最後の時刻を返す。距離が上限と等しい場合も含める。該当時刻がなければ `nullopt`、1点だけならペアの両方が同じ時刻。
- `MovingPlanarPoint{position,velocity}` の位置は時刻0の値。時刻 $t$ の位置は $p+tv$。相対速度0なら、条件が全範囲で成立するか全範囲で不成立かのどちらか。負の時刻も指定できる。

値は `long double`。位置・速度成分・時刻・非負半径は有限で、絶対値が $10^{12}$ 以下、かつ $lo\le hi$ が必要。違反には `invalid_argument`。時間・領域は $O(1)$。
距離や時刻の厳密な境界判定は保証しない。接する場合や極めて短い区間では浮動小数点の丸めによって結果が変わることがある。

## 適用例

「2台の移動物体が一定距離以内になる時間帯の開始・終了を求める」。

## 使用例

~~~cpp
#include "daily/geometry/MovingPointProximity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::planar;
    const MovingPlanarPoint a{Point(0, 0), Point(1, 0)};
    const MovingPlanarPoint b{Point(0, 1), Point(0, 0)};
    const auto hit = moving_point_proximity(a, b, 1, -1, 1);
    assert(hit && hit->first == 0 && hit->second == 0);
}
~~~
