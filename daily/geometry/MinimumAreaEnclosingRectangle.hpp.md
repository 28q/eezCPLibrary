---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_geometry_checks.cpp
    title: tests/daily_geometry_checks.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/MinimumAreaEnclosingRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MinimumAreaEnclosingRectangle.hpp
  bundledCode: "#line 2 \"daily/geometry/MinimumAreaEnclosingRectangle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/MinimumAreaEnclosingRectangle.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#include <cstdint>\n\nnamespace eez::daily\
    \ {\n\n// Each coordinate must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t\
    \ x, y;\n    friend auto operator<=>(const IntPoint&, const IntPoint&) = default;\n\
    };\n\nconstexpr std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n   \
    \ return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr\
    \ int orientation(IntPoint a, IntPoint b, IntPoint c) {\n    auto v = cross(a,\
    \ b, c);\n    return (v > 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint\
    \ a, IntPoint b, IntPoint p) {\n    return cross(a, b, p) == 0 && std::min(a,\
    \ b) <= p && p <= std::max(a, b);\n}\nconstexpr std::int64_t squared_distance(IntPoint\
    \ a, IntPoint b) {\n    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x +\
    \ y * y;\n}\n\nenum class SegmentRelation { disjoint, touch, proper_cross, overlap\
    \ };\nconstexpr SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint\
    \ c, IntPoint d) {\n    using R = SegmentRelation;\n    int x = orientation(a,\
    \ b, c), y = orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"daily/geometry/PlanarProjection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarProjection.hpp.html\n\
    #line 4 \"daily/geometry/PlanarProjection.hpp\"\n#include <complex>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily::planar {\n\nusing Point = std::complex<long\
    \ double>;\ninline long double dot(Point a, Point b) {\n    return a.real() *\
    \ b.real() + a.imag() * b.imag();\n}\ninline long double cross(Point a, Point\
    \ b) {\n    return a.real() * b.imag() - a.imag() * b.real();\n}\ninline Point\
    \ unit_vector(Point a) {\n    auto len = std::abs(a);\n    if (len == 0) throw\
    \ std::invalid_argument(\"zero planar direction\");\n    return a / len;\n}\n\
    inline Point project_line(Point p, Point a, Point b) {\n    const auto u = unit_vector(b\
    \ - a);\n    return a + dot(p - a, u) * u;\n}\ninline Point project_segment(Point\
    \ p, Point a, Point b) {\n    const auto d = b - a;\n    const auto len = std::abs(d);\n\
    \    if (len == 0) return a;\n    const auto u = d / len;\n    const auto t =\
    \ dot(p - a, u);\n    return t <= 0 ? a : t >= len ? b : a + t * u;\n}\ninline\
    \ Point reflect_line(Point p, Point a, Point b) {\n    auto foot = project_line(p,\
    \ a, b);\n    return foot + (foot - p);\n}\ninline long double distance_line(Point\
    \ p, Point a, Point b) {\n    return std::abs(cross(unit_vector(b - a), p - a));\n\
    }\ninline long double distance_segment(Point p, Point a, Point b) {\n    return\
    \ std::abs(p - project_segment(p, a, b));\n}\n\n} // namespace eez::daily::planar\n\
    #line 5 \"daily/geometry/MinimumAreaEnclosingRectangle.hpp\"\n#include <array>\n\
    #include <cmath>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n\nnamespace eez::daily {\n\nstruct EnclosingRectangle {\n   \
    \ long double area;\n    std::array<planar::Point,4> corners; // CCW, with repetitions\
    \ for degenerate results\n    std::size_t edge;\n};\n\n// Strict CCW convex polygon\
    \ (or segment / point); IntPoint coordinate bounds apply.\ninline std::optional<EnclosingRectangle>\
    \ minimum_area_enclosing_rectangle(\n    std::span<const IntPoint> p) {\n    using\
    \ planar::Point;\n    const auto n=p.size();\n    const auto point=[](IntPoint\
    \ q) {return Point(q.x,q.y);};\n    if(!n)return std::nullopt;\n    if(n<=2) {\n\
    \        auto a=point(p.front()), b=point(p.back());\n        return EnclosingRectangle{0,{a,b,b,a},0};\n\
    \    }\n    auto score=[&](std::size_t i,std::size_t j,int kind) {\n        auto\
    \ a=p[i], b=p[(i+1)%n], c=p[j];\n        if(kind==2)return cross(a,b,c);\n   \
    \     auto d=(b.x-a.x)*(c.x-a.x)+(b.y-a.y)*(c.y-a.y);\n        return kind==0?d:-d;\n\
    \    };\n    std::array<std::size_t,3> support{};\n    for(int k=0;k<3;++k)\n\
    \        for(std::size_t j=0;j<n;++j)\n            if(score(0,j,k)>score(0,support[k],k))support[k]=j;\n\
    \    EnclosingRectangle best{std::numeric_limits<long double>::infinity(),{},0};\n\
    \    for(std::size_t i=0;i<n;++i){\n        for(int k=0;k<3;++k){\n          \
    \  auto& s=support[k];\n            for(std::size_t steps=0;steps<n;++steps){\n\
    \                const auto q=(s+1)%n;\n                if(score(i,q,k)<score(i,s,k))break;\n\
    \                s=q;\n            }\n        }\n        const auto a=point(p[i]),\
    \ d=point(p[(i+1)%n])-a;\n        const auto d2=std::norm(d);\n        const auto\
    \ right=static_cast<long double>(score(i,support[0],0));\n        const auto left=-static_cast<long\
    \ double>(score(i,support[1],1));\n        const auto top=static_cast<long double>(score(i,support[2],2));\n\
    \        const auto rect_area=(right-left)*top/d2;\n        if(rect_area<best.area){\n\
    \            auto u=a+d*(left/d2), v=a+d*(right/d2);\n            auto height=Point(-d.imag(),d.real())*(top/d2);\n\
    \            best={rect_area,{u,v,v+height,u+height},i};\n        }\n    }\n \
    \   return best;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MinimumAreaEnclosingRectangle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/MinimumAreaEnclosingRectangle.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include \"PlanarProjection.hpp\"\n#include\
    \ <array>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n\nnamespace eez::daily {\n\nstruct EnclosingRectangle {\n   \
    \ long double area;\n    std::array<planar::Point,4> corners; // CCW, with repetitions\
    \ for degenerate results\n    std::size_t edge;\n};\n\n// Strict CCW convex polygon\
    \ (or segment / point); IntPoint coordinate bounds apply.\ninline std::optional<EnclosingRectangle>\
    \ minimum_area_enclosing_rectangle(\n    std::span<const IntPoint> p) {\n    using\
    \ planar::Point;\n    const auto n=p.size();\n    const auto point=[](IntPoint\
    \ q) {return Point(q.x,q.y);};\n    if(!n)return std::nullopt;\n    if(n<=2) {\n\
    \        auto a=point(p.front()), b=point(p.back());\n        return EnclosingRectangle{0,{a,b,b,a},0};\n\
    \    }\n    auto score=[&](std::size_t i,std::size_t j,int kind) {\n        auto\
    \ a=p[i], b=p[(i+1)%n], c=p[j];\n        if(kind==2)return cross(a,b,c);\n   \
    \     auto d=(b.x-a.x)*(c.x-a.x)+(b.y-a.y)*(c.y-a.y);\n        return kind==0?d:-d;\n\
    \    };\n    std::array<std::size_t,3> support{};\n    for(int k=0;k<3;++k)\n\
    \        for(std::size_t j=0;j<n;++j)\n            if(score(0,j,k)>score(0,support[k],k))support[k]=j;\n\
    \    EnclosingRectangle best{std::numeric_limits<long double>::infinity(),{},0};\n\
    \    for(std::size_t i=0;i<n;++i){\n        for(int k=0;k<3;++k){\n          \
    \  auto& s=support[k];\n            for(std::size_t steps=0;steps<n;++steps){\n\
    \                const auto q=(s+1)%n;\n                if(score(i,q,k)<score(i,s,k))break;\n\
    \                s=q;\n            }\n        }\n        const auto a=point(p[i]),\
    \ d=point(p[(i+1)%n])-a;\n        const auto d2=std::norm(d);\n        const auto\
    \ right=static_cast<long double>(score(i,support[0],0));\n        const auto left=-static_cast<long\
    \ double>(score(i,support[1],1));\n        const auto top=static_cast<long double>(score(i,support[2],2));\n\
    \        const auto rect_area=(right-left)*top/d2;\n        if(rect_area<best.area){\n\
    \            auto u=a+d*(left/d2), v=a+d*(right/d2);\n            auto height=Point(-d.imag(),d.real())*(top/d2);\n\
    \            best={rect_area,{u,v,v+height,u+height},i};\n        }\n    }\n \
    \   return best;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: daily/geometry/MinimumAreaEnclosingRectangle.hpp
  requiredBy:
  - tests/daily_geometry_checks.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/MinimumAreaEnclosingRectangle.hpp
layout: document
title: "\u51F8\u591A\u89D2\u5F62\u3092\u8986\u3046\u6700\u5C0F\u9762\u7A4D\u9577\u65B9\
  \u5F62"
---

凸多角形に対して、軸に平行とは限らない、全頂点を覆う最小面積の長方形を求める。

## API

- `minimum_area_enclosing_rectangle(points)`：`area` は面積、`corners` は反時計回りの4頂点、`edge` は底辺と平行な元の凸包辺の0始まりの添字（辺は `points[edge]` から次の頂点へ）。
  `corners` は各座標を実部・虚部に持つ `planar::Point` の配列。
- 空なら `nullopt`。頂点数1・2なら面積0、隅は `[a,b,b,a]`（頂点1つなら同じ点4個）、`edge=0`。

頂点は厳密凸な反時計回りの順で、座標は $[-10^9,10^9]$。凸性・順序・座標範囲は呼び出し側の前提で、検査しない。未整列の点群は先に厳密凸包へ変換し、直線上の重複・中間点を除く。
支持点の比較は整数。面積比較と頂点復元は `long double` なので、ほぼ同じ面積の候補の順序は丸め誤差に依存する。
凸包辺を底辺に選び、支持点を回転キャリパーで進めるため、時間 $O(N)$、追加領域 $O(1)$。
