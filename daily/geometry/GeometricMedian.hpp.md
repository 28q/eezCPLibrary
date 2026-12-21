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
    - https://28q.github.io/eezCPLibrary/daily/geometry/GeometricMedian.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GeometricMedian.hpp
  bundledCode: "#line 2 \"daily/geometry/GeometricMedian.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/GeometricMedian.hpp.html\n\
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
    }\n\n} // namespace eez::daily::planar\n#line 5 \"daily/geometry/GeometricMedian.hpp\"\
    \n#include <cmath>\n#include <cstddef>\n#include <limits>\n#include <span>\n#line\
    \ 10 \"daily/geometry/GeometricMedian.hpp\"\n\nnamespace eez::daily::planar {\n\
    \nstruct WeightedPlanarPoint { Point point; long double weight; };\nstruct GeometricMedianResult\
    \ {\n    Point point;\n    long double objective, gap_upper_estimate;\n    std::size_t\
    \ iterations;\n    bool converged;\n};\n\n// Modified Weiszfeld, with a subgradient\
    \ certificate on the input bounding box.\ninline GeometricMedianResult geometric_median(std::span<const\
    \ WeightedPlanarPoint> sites,\n                                              \
    \ long double abs_gap=1e-9L,\n                                               std::size_t\
    \ max_iterations=512) {\n    if(!std::isfinite(abs_gap)||abs_gap<0)throw std::invalid_argument(\"\
    invalid median tolerance\");\n    long double wmax=0;\n    for(auto [p,w]:sites){\n\
    \        constexpr auto limit=1e12L;\n        if(!(std::abs(p.real())<=limit&&std::abs(p.imag())<=limit&&0<=w&&w<=limit))\n\
    \            throw std::invalid_argument(\"invalid weighted planar point\");\n\
    \        wmax=std::max(wmax,w);\n    }\n    if(wmax==0)return {{},0,0,0,true};\n\
    \    long double lo_x=1e12L,lo_y=1e12L,hi_x=-1e12L,hi_y=-1e12L;\n    const auto\
    \ clamp=[&](Point q){\n        return Point(std::clamp(q.real(),lo_x,hi_x),std::clamp(q.imag(),lo_y,hi_y));\n\
    \    };\n    Point x{};\n    long double total=0;\n    for(auto [p,w]:sites)if(w>0){\n\
    \        const auto a=w/wmax;\n        total+=a;x+=p*a;\n        lo_x=std::min(lo_x,p.real());hi_x=std::max(hi_x,p.real());\n\
    \        lo_y=std::min(lo_y,p.imag());hi_y=std::max(hi_y,p.imag());\n    }\n \
    \   x=clamp(x/total);\n    for(std::size_t it=0;;++it){\n        Point g{};\n\
    \        long double value=0, at_x=0, min_distance=std::numeric_limits<long double>::infinity();\n\
    \        for(auto [p,w]:sites)if(w>0){\n            const auto a=w/wmax;\n   \
    \         auto v=x-p;auto d=std::abs(v);\n            if(d==0)at_x+=a;\n     \
    \       else{\n                min_distance=std::min(min_distance,d);\n      \
    \          g+=(v/d)*a;\n                value+=a*d;\n            }\n        }\n\
    \        const auto magnitude=std::abs(g);\n        const auto fraction=magnitude<=at_x?0.L:1-at_x/magnitude;\n\
    \        const auto s=g*fraction;\n        const auto dx=s.real()>=0?x.real()-lo_x:x.real()-hi_x;\n\
    \        const auto dy=s.imag()>=0?x.imag()-lo_y:x.imag()-hi_y;\n        const\
    \ auto gap=wmax*(s.real()*dx+s.imag()*dy);\n        GeometricMedianResult out{x,value*wmax,gap,it,gap<=abs_gap};\n\
    \        if(out.converged||it==max_iterations)return out;\n        long double\
    \ weight=0;\n        Point correction{};\n        for(auto [p,w]:sites)if(w>0){\n\
    \            auto v=p-x; auto d=std::abs(v);\n            if(d>0){\n         \
    \       auto a=(w/wmax)*(min_distance/d);\n                weight+=a;\n      \
    \          correction+=v*a;\n            }\n        }\n        if(weight==0)return\
    \ out;\n        auto next=clamp(x+(correction/weight)*fraction);\n        if(next==x)return\
    \ out;\n        x=next;\n    }\n}\n\n} // namespace eez::daily::planar\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GeometricMedian.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/GeometricMedian.hpp.html\n\
    #include \"PlanarProjection.hpp\"\n#include <algorithm>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\nnamespace\
    \ eez::daily::planar {\n\nstruct WeightedPlanarPoint { Point point; long double\
    \ weight; };\nstruct GeometricMedianResult {\n    Point point;\n    long double\
    \ objective, gap_upper_estimate;\n    std::size_t iterations;\n    bool converged;\n\
    };\n\n// Modified Weiszfeld, with a subgradient certificate on the input bounding\
    \ box.\ninline GeometricMedianResult geometric_median(std::span<const WeightedPlanarPoint>\
    \ sites,\n                                               long double abs_gap=1e-9L,\n\
    \                                               std::size_t max_iterations=512)\
    \ {\n    if(!std::isfinite(abs_gap)||abs_gap<0)throw std::invalid_argument(\"\
    invalid median tolerance\");\n    long double wmax=0;\n    for(auto [p,w]:sites){\n\
    \        constexpr auto limit=1e12L;\n        if(!(std::abs(p.real())<=limit&&std::abs(p.imag())<=limit&&0<=w&&w<=limit))\n\
    \            throw std::invalid_argument(\"invalid weighted planar point\");\n\
    \        wmax=std::max(wmax,w);\n    }\n    if(wmax==0)return {{},0,0,0,true};\n\
    \    long double lo_x=1e12L,lo_y=1e12L,hi_x=-1e12L,hi_y=-1e12L;\n    const auto\
    \ clamp=[&](Point q){\n        return Point(std::clamp(q.real(),lo_x,hi_x),std::clamp(q.imag(),lo_y,hi_y));\n\
    \    };\n    Point x{};\n    long double total=0;\n    for(auto [p,w]:sites)if(w>0){\n\
    \        const auto a=w/wmax;\n        total+=a;x+=p*a;\n        lo_x=std::min(lo_x,p.real());hi_x=std::max(hi_x,p.real());\n\
    \        lo_y=std::min(lo_y,p.imag());hi_y=std::max(hi_y,p.imag());\n    }\n \
    \   x=clamp(x/total);\n    for(std::size_t it=0;;++it){\n        Point g{};\n\
    \        long double value=0, at_x=0, min_distance=std::numeric_limits<long double>::infinity();\n\
    \        for(auto [p,w]:sites)if(w>0){\n            const auto a=w/wmax;\n   \
    \         auto v=x-p;auto d=std::abs(v);\n            if(d==0)at_x+=a;\n     \
    \       else{\n                min_distance=std::min(min_distance,d);\n      \
    \          g+=(v/d)*a;\n                value+=a*d;\n            }\n        }\n\
    \        const auto magnitude=std::abs(g);\n        const auto fraction=magnitude<=at_x?0.L:1-at_x/magnitude;\n\
    \        const auto s=g*fraction;\n        const auto dx=s.real()>=0?x.real()-lo_x:x.real()-hi_x;\n\
    \        const auto dy=s.imag()>=0?x.imag()-lo_y:x.imag()-hi_y;\n        const\
    \ auto gap=wmax*(s.real()*dx+s.imag()*dy);\n        GeometricMedianResult out{x,value*wmax,gap,it,gap<=abs_gap};\n\
    \        if(out.converged||it==max_iterations)return out;\n        long double\
    \ weight=0;\n        Point correction{};\n        for(auto [p,w]:sites)if(w>0){\n\
    \            auto v=p-x; auto d=std::abs(v);\n            if(d>0){\n         \
    \       auto a=(w/wmax)*(min_distance/d);\n                weight+=a;\n      \
    \          correction+=v*a;\n            }\n        }\n        if(weight==0)return\
    \ out;\n        auto next=clamp(x+(correction/weight)*fraction);\n        if(next==x)return\
    \ out;\n        x=next;\n    }\n}\n\n} // namespace eez::daily::planar\n"
  dependsOn:
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: daily/geometry/GeometricMedian.hpp
  requiredBy:
  - tests/daily_plane_and_rook.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/GeometricMedian.hpp
layout: document
title: "\u5E73\u9762\u4E0A\u306E\u91CD\u307F\u4ED8\u304D\u5E7E\u4F55\u4E2D\u592E\u5024"
---

非負重みつきの点集合に対して、各点までのユークリッド距離の重み付き総和が最小となる位置を近似する。

## API

- `eez::daily::planar::geometric_median(sites, abs_gap, max_iterations)`：点 `point`、その点での目的値 `objective`、推定ギャップ `gap_upper_estimate`、更新回数 `iterations`、収束フラグ `converged`。絶対許容値の既定は $10^{-9}$、更新上限は512。
- `WeightedPlanarPoint{point,weight}` の各座標成分は有限で絶対値 $10^{12}$ 以下、重みは $[0,10^{12}]$。有限非負でない許容値や不正な点・重みは `std::invalid_argument`。妥当性検査の後で重み0を無視する。空または全点の重みが0なら、原点・費用0・更新0で収束済み。
- `gap_upper_estimate` は入力の外接箱上の劣勾配不等式による現在の目的値と最適値の差の推定上限。座標距離の誤差ではなく、丸め誤差の保証もない。`converged` はこの値が非負の許容誤差 `abs_gap` 以下になったことを表す。反復上限や丸めにより、未収束のまま現在の候補を返すことがある。`max_iterations=0` なら初期候補のみ評価する。

現在点と一致する入力点の重みをまとめて扱う修正 Weiszfeld 法を使う。
点数 $N$、実際の反復回数 $T$ に対して時間 $O(NT)$、追加領域 $O(1)$。反復しない場合でも入力の検査は $O(N)$。

## 適用例

「顧客ごとの需要を重みとして、直線距離の総費用が最小になる施設の位置を求める」。
