---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/SimplePolygon.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u3068\u5185\u5916\u5224\
      \u5B9A"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/triangulated_polygon_path.cpp
    title: benchmarks/triangulated_polygon_path.cpp
  - icon: ':warning:'
    path: tests/daily_polygon_algorithms.cpp
    title: tests/daily_polygon_algorithms.cpp
  - icon: ':warning:'
    path: tests/triangulated_polygon_path.cpp
    title: tests/triangulated_polygon_path.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PolygonTriangulation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonTriangulation.hpp
  bundledCode: "#line 2 \"daily/geometry/PolygonTriangulation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonTriangulation.hpp.html\n\
    #line 2 \"daily/geometry/SimplePolygon.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html\n\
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
    #line 4 \"daily/geometry/SimplePolygon.hpp\"\n#include <cstddef>\n#line 6 \"daily/geometry/SimplePolygon.hpp\"\
    \n#include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\n\ninline std::int64_t signed_area_twice(std::span<const\
    \ IntPoint> p) {\n    std::int64_t sum = 0;\n    for (std::size_t i = 0, j = p.empty()\
    \ ? 0 : p.size() - 1; i < p.size(); j = i++) {\n        const auto a = p[j], b\
    \ = p[i];\n        const auto v = a.x * b.y - a.y * b.x;\n        if ((v > 0 &&\
    \ sum > std::numeric_limits<std::int64_t>::max() - v) ||\n            (v < 0 &&\
    \ sum < std::numeric_limits<std::int64_t>::min() - v))\n            throw std::overflow_error(\"\
    polygon signed area prefix overflows\");\n        sum += v;\n    }\n    return\
    \ sum;\n}\n\nenum class PolygonLocation { outside, boundary, inside };\ninline\
    \ PolygonLocation polygon_location(std::span<const IntPoint> p, IntPoint q) {\n\
    \    bool inside = false;\n    for (std::size_t i = 0, j = p.empty() ? 0 : p.size()\
    \ - 1; i < p.size(); j = i++) {\n        auto a = p[j], b = p[i];\n        if\
    \ (on_segment(a, b, q)) return PolygonLocation::boundary;\n        if (a.y > b.y)\
    \ std::swap(a, b);\n        if (a.y <= q.y && q.y < b.y && cross(a, b, q) > 0)\
    \ inside = !inside;\n    }\n    return inside ? PolygonLocation::inside : PolygonLocation::outside;\n\
    }\n\n} // namespace eez::daily\n#line 5 \"daily/geometry/PolygonTriangulation.hpp\"\
    \n#include <array>\n#line 9 \"daily/geometry/PolygonTriangulation.hpp\"\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\n// Simple polygon, cyclic vertices without\
    \ repeated closing vertex.\ninline std::vector<std::array<std::size_t,3>> triangulate_simple_polygon(\n\
    \    std::span<const IntPoint> p) {\n    using Index=std::size_t;\n    const auto\
    \ n=p.size();\n    if (n<3) return {};\n    const auto area=signed_area_twice(p);\n\
    \    if (area==0) throw std::invalid_argument(\"zero triangulation area\");\n\n\
    \    std::vector<Index> next(n), prev(n), blockers(n);\n    std::vector<bool>\
    \ live(n,true), strict(n);\n    for (Index i=0;i<n;++i) {\n        auto j=(i+1)%n,\
    \ k=i?i-1:n-1;\n        if (p[i]==p[j]) throw std::invalid_argument(\"zero triangulation\
    \ edge\");\n        if (area<0) std::swap(j,k);\n        next[i]=j;prev[i]=k;\n\
    \    }\n    const auto inside=[&](Index ear, Index j) {\n        const auto a=prev[ear],\
    \ c=next[ear];\n        return j!=a && j!=ear && j!=c &&\n            cross(p[a],p[ear],p[j])>=0\
    \ && cross(p[ear],p[c],p[j])>=0 &&\n            cross(p[c],p[a],p[j])>=0;\n  \
    \  };\n    const auto update=[&](Index i) {\n        strict[i]=cross(p[prev[i]],p[i],p[next[i]])>0;\n\
    \        blockers[i]=0;\n        if (strict[i])\n            for (Index j=0;j<n;++j)\
    \ if (live[j] && inside(i,j)) ++blockers[i];\n    };\n    for (Index i=0;i<n;++i)\
    \ update(i);\n    std::vector<std::array<Index,3>> out;\n    out.reserve(n-2);\n\
    \    while (out.size()<n-2) {\n        Index ear=0;\n        while (ear<n && (!live[ear]\
    \ || !strict[ear] || blockers[ear])) ++ear;\n        if (ear==n) throw std::invalid_argument(\"\
    no triangulation ear\");\n        auto a=prev[ear], c=next[ear];\n        out.push_back({a,ear,c});\n\
    \        live[ear]=false;\n        if (out.size()==n-2) break;\n        next[a]=c;prev[c]=a;\n\
    \        for (Index i=0;i<n;++i)\n            if (live[i] && i!=a && i!=c && strict[i]\
    \ && inside(i,ear)) --blockers[i];\n        update(a);update(c);\n    }\n    return\
    \ out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonTriangulation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PolygonTriangulation.hpp.html\n\
    #include \"SimplePolygon.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstddef>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Simple polygon, cyclic vertices without repeated closing\
    \ vertex.\ninline std::vector<std::array<std::size_t,3>> triangulate_simple_polygon(\n\
    \    std::span<const IntPoint> p) {\n    using Index=std::size_t;\n    const auto\
    \ n=p.size();\n    if (n<3) return {};\n    const auto area=signed_area_twice(p);\n\
    \    if (area==0) throw std::invalid_argument(\"zero triangulation area\");\n\n\
    \    std::vector<Index> next(n), prev(n), blockers(n);\n    std::vector<bool>\
    \ live(n,true), strict(n);\n    for (Index i=0;i<n;++i) {\n        auto j=(i+1)%n,\
    \ k=i?i-1:n-1;\n        if (p[i]==p[j]) throw std::invalid_argument(\"zero triangulation\
    \ edge\");\n        if (area<0) std::swap(j,k);\n        next[i]=j;prev[i]=k;\n\
    \    }\n    const auto inside=[&](Index ear, Index j) {\n        const auto a=prev[ear],\
    \ c=next[ear];\n        return j!=a && j!=ear && j!=c &&\n            cross(p[a],p[ear],p[j])>=0\
    \ && cross(p[ear],p[c],p[j])>=0 &&\n            cross(p[c],p[a],p[j])>=0;\n  \
    \  };\n    const auto update=[&](Index i) {\n        strict[i]=cross(p[prev[i]],p[i],p[next[i]])>0;\n\
    \        blockers[i]=0;\n        if (strict[i])\n            for (Index j=0;j<n;++j)\
    \ if (live[j] && inside(i,j)) ++blockers[i];\n    };\n    for (Index i=0;i<n;++i)\
    \ update(i);\n    std::vector<std::array<Index,3>> out;\n    out.reserve(n-2);\n\
    \    while (out.size()<n-2) {\n        Index ear=0;\n        while (ear<n && (!live[ear]\
    \ || !strict[ear] || blockers[ear])) ++ear;\n        if (ear==n) throw std::invalid_argument(\"\
    no triangulation ear\");\n        auto a=prev[ear], c=next[ear];\n        out.push_back({a,ear,c});\n\
    \        live[ear]=false;\n        if (out.size()==n-2) break;\n        next[a]=c;prev[c]=a;\n\
    \        for (Index i=0;i<n;++i)\n            if (live[i] && i!=a && i!=c && strict[i]\
    \ && inside(i,ear)) --blockers[i];\n        update(a);update(c);\n    }\n    return\
    \ out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/SimplePolygon.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/PolygonTriangulation.hpp
  requiredBy:
  - tests/triangulated_polygon_path.cpp
  - tests/daily_polygon_algorithms.cpp
  - benchmarks/triangulated_polygon_path.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PolygonTriangulation.hpp
layout: document
title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u4E09\u89D2\u5F62\u5206\u5272"
---

## 問題

単純多角形の頂点列に対して、元の頂点だけを使って内部を三角形に分割する。

## API

- `triangulate_simple_polygon(points)`：元の 0-indexed 頂点番号を3個ずつ反時計回りの順で返す。入力が有効で $N\ge3$ なら、面積が正の三角形を $N-2$ 個返す。
- 入力は周回順で、時計回り・反時計回りのどちらでもよい。3頂点未満では空の列を返す。

`IntPoint` 座標は $[-10^9,10^9]$。閉じるための始点の繰り返し、穴、自己交差は不可。周上の途中の共線点は可。
靴紐和の途中値は符号付き64ビットに収まること。多角形の単純性は前提で、網羅的には検査しない。面積0、隣接する重複頂点、耳が見つからない場合には `std::invalid_argument` を送出する。
耳切り法で、各候補の三角形を妨げる頂点数を保持する。時間 $O(N^2)$、領域 $O(N)$。
