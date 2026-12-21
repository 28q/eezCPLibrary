---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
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
    - https://28q.github.io/eezCPLibrary/daily/geometry/CirclePolygonArea.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CirclePolygonArea.hpp
  bundledCode: "#line 2 \"daily/geometry/CirclePolygonArea.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/CirclePolygonArea.hpp.html\n\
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
    }\n\n} // namespace eez::daily::planar\n#line 5 \"daily/geometry/CirclePolygonArea.hpp\"\
    \n#include <array>\n#include <cmath>\n#include <cstddef>\n#include <numbers>\n\
    #include <span>\n#line 11 \"daily/geometry/CirclePolygonArea.hpp\"\n\nnamespace\
    \ eez::daily::planar {\n\n// Polygon in cyclic order, either orientation. Returns\
    \ a nonnegative area.\ninline long double circle_polygon_area(\n    std::span<const\
    \ Point> polygon, Point center, long double radius) {\n    if (!std::isfinite(radius)\
    \ || radius < 0) throw std::invalid_argument(\"invalid disk radius\");\n    if\
    \ (polygon.size()<3 || radius==0) return 0;\n    long double sum=0, compensation=0;\n\
    \    auto a=polygon.back()-center;\n    for (auto p:polygon) {\n        auto b=p-center,\
    \ delta=b-a;\n        const auto len=std::abs(delta);\n        if (len!=0) {\n\
    \            auto u=delta/len;\n            const auto along=dot(a,u), away=std::abs(cross(a,u));\n\
    \            std::array<long double,4> cuts{0,len,0,0};\n            std::size_t\
    \ n=2;\n            if (away<radius) {\n                const auto h=std::sqrt((radius-away)*(radius+away));\n\
    \                for (auto x:{-along-h,-along+h}) if (0<x && x<len) cuts[n++]=x;\n\
    \                // At most two interior chord crossings, already sorted by parameter.\n\
    \                if (n==3) std::swap(cuts[1],cuts[2]);\n                if (n==4)\
    \ {std::swap(cuts[1],cuts[2]);std::swap(cuts[2],cuts[3]);}\n            }\n  \
    \          for (std::size_t i=1;i<n;++i) {\n                const auto l=cuts[i-1],\
    \ r=cuts[i];\n                const auto x=l==0?a:a+u*l, y=r==len?b:a+u*r;\n \
    \               auto z=away<radius && std::abs(a+u*((l+r)/2))<radius\n       \
    \             ? cross(x,y) : radius*radius*std::atan2(cross(x,y),dot(x,y));\n\
    \                auto next=sum+(z-compensation);\n                compensation=(next-sum)-(z-compensation);\n\
    \                sum=next;\n            }\n        }\n        a=b;\n    }\n  \
    \  return std::min(std::abs(sum)/2,std::numbers::pi_v<long double>*radius*radius);\n\
    }\n\n} // namespace eez::daily::planar\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CirclePolygonArea.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/CirclePolygonArea.hpp.html\n\
    #include \"PlanarProjection.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cmath>\n#include <cstddef>\n#include <numbers>\n#include <span>\n#include <stdexcept>\n\
    \nnamespace eez::daily::planar {\n\n// Polygon in cyclic order, either orientation.\
    \ Returns a nonnegative area.\ninline long double circle_polygon_area(\n    std::span<const\
    \ Point> polygon, Point center, long double radius) {\n    if (!std::isfinite(radius)\
    \ || radius < 0) throw std::invalid_argument(\"invalid disk radius\");\n    if\
    \ (polygon.size()<3 || radius==0) return 0;\n    long double sum=0, compensation=0;\n\
    \    auto a=polygon.back()-center;\n    for (auto p:polygon) {\n        auto b=p-center,\
    \ delta=b-a;\n        const auto len=std::abs(delta);\n        if (len!=0) {\n\
    \            auto u=delta/len;\n            const auto along=dot(a,u), away=std::abs(cross(a,u));\n\
    \            std::array<long double,4> cuts{0,len,0,0};\n            std::size_t\
    \ n=2;\n            if (away<radius) {\n                const auto h=std::sqrt((radius-away)*(radius+away));\n\
    \                for (auto x:{-along-h,-along+h}) if (0<x && x<len) cuts[n++]=x;\n\
    \                // At most two interior chord crossings, already sorted by parameter.\n\
    \                if (n==3) std::swap(cuts[1],cuts[2]);\n                if (n==4)\
    \ {std::swap(cuts[1],cuts[2]);std::swap(cuts[2],cuts[3]);}\n            }\n  \
    \          for (std::size_t i=1;i<n;++i) {\n                const auto l=cuts[i-1],\
    \ r=cuts[i];\n                const auto x=l==0?a:a+u*l, y=r==len?b:a+u*r;\n \
    \               auto z=away<radius && std::abs(a+u*((l+r)/2))<radius\n       \
    \             ? cross(x,y) : radius*radius*std::atan2(cross(x,y),dot(x,y));\n\
    \                auto next=sum+(z-compensation);\n                compensation=(next-sum)-(z-compensation);\n\
    \                sum=next;\n            }\n        }\n        a=b;\n    }\n  \
    \  return std::min(std::abs(sum)/2,std::numbers::pi_v<long double>*radius*radius);\n\
    }\n\n} // namespace eez::daily::planar\n"
  dependsOn:
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: daily/geometry/CirclePolygonArea.hpp
  requiredBy:
  - tests/daily_convex_and_boundary.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/CirclePolygonArea.hpp
layout: document
title: "\u5186\u677F\u3068\u5358\u7D14\u591A\u89D2\u5F62\u306E\u5171\u901A\u9762\u7A4D"
---

円板と単純な多角形に対して、両方に含まれる領域の面積を求める。

## API

- `eez::daily::planar::circle_polygon_area(polygon, center, radius)`：非負の共通面積を `long double` で返す。
- 頂点は周回順で、時計回り・反時計回りのどちらでもよい。凹多角形にも対応。穴は指定しない。頂点数が3未満または半径が0なら0。ただし、負・非有限な半径はその前に `std::invalid_argument`。

頂点と中心は `PlanarProjection.hpp` の `Point`。有限な座標と半径 $0\le r\le10^{12}$、座標の絶対値 $10^{12}$ 以下を想定する。頂点・中心の有限性や座標の大きさ・半径の上限は検査しない。
辺を円周との交点で分け、内側は三角形、外側は扇形の符号付き面積を加算する。
頂点数 $N$ に対して時間 $O(N)$、追加領域 $O(1)$。丸め誤差を含み、非常に小さな共通面積の相対精度は保証しない。結果は円板の面積を超えないように丸め補正するが、接触や交差の厳密な判定には使えない。
