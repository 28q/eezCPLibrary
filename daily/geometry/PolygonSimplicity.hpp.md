---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_geometry_checks.cpp
    title: tests/daily_geometry_checks.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/IntegerGeometry.hpp\"\n#include <algorithm>\n\
    #include <compare>\n#include <cstdint>\n\nnamespace eez::daily {\n\n// Each coordinate\
    \ must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t x, y;\n    friend\
    \ auto operator<=>(const IntPoint&, const IntPoint&) = default;\n};\n\nconstexpr\
    \ std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n    return (b.x -\
    \ a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr int orientation(IntPoint\
    \ a, IntPoint b, IntPoint c) {\n    auto v = cross(a, b, c);\n    return (v >\
    \ 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint a, IntPoint b, IntPoint\
    \ p) {\n    return cross(a, b, p) == 0 && std::min(a, b) <= p && p <= std::max(a,\
    \ b);\n}\nconstexpr std::int64_t squared_distance(IntPoint a, IntPoint b) {\n\
    \    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x + y * y;\n}\n\nenum\
    \ class SegmentRelation { disjoint, touch, proper_cross, overlap };\nconstexpr\
    \ SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint c, IntPoint\
    \ d) {\n    using R = SegmentRelation;\n    int x = orientation(a, b, c), y =\
    \ orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
    #line 3 \"daily/geometry/PolygonSimplicity.hpp\"\n#include <cstddef>\n#include\
    \ <span>\n\nnamespace eez::daily {\n\nenum class PolygonSimplicityKind { simple,\
    \ too_few_vertices, zero_edge, edge_conflict };\nstruct PolygonSimplicityResult\
    \ {\n    PolygonSimplicityKind kind;\n    std::size_t first=0, second=0;\n};\n\
    \n// No repeated closing vertex. Edge i runs from i to (i+1) mod N.\ninline PolygonSimplicityResult\
    \ polygon_simplicity(std::span<const IntPoint> p) {\n    using K=PolygonSimplicityKind;\n\
    \    const auto n=p.size();\n    if(n<3)return {K::too_few_vertices};\n    for(std::size_t\
    \ i=0;i<n;++i)\n        if(p[i]==p[(i+1)%n])return {K::zero_edge,i,i};\n    for(std::size_t\
    \ i=0;i<n;++i)for(std::size_t j=i+1;j<n;++j){\n        const bool adjacent=j==i+1\
    \ || (i==0 && j==n-1);\n        const auto hit=segment_relation(p[i],p[(i+1)%n],p[j],p[(j+1)%n]);\n\
    \        if (adjacent ? hit!=SegmentRelation::touch : hit!=SegmentRelation::disjoint)\n\
    \            return {K::edge_conflict,i,j};\n    }\n    return {K::simple};\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once\n#include \"IntegerGeometry.hpp\"\n#include <cstddef>\n#include\
    \ <span>\n\nnamespace eez::daily {\n\nenum class PolygonSimplicityKind { simple,\
    \ too_few_vertices, zero_edge, edge_conflict };\nstruct PolygonSimplicityResult\
    \ {\n    PolygonSimplicityKind kind;\n    std::size_t first=0, second=0;\n};\n\
    \n// No repeated closing vertex. Edge i runs from i to (i+1) mod N.\ninline PolygonSimplicityResult\
    \ polygon_simplicity(std::span<const IntPoint> p) {\n    using K=PolygonSimplicityKind;\n\
    \    const auto n=p.size();\n    if(n<3)return {K::too_few_vertices};\n    for(std::size_t\
    \ i=0;i<n;++i)\n        if(p[i]==p[(i+1)%n])return {K::zero_edge,i,i};\n    for(std::size_t\
    \ i=0;i<n;++i)for(std::size_t j=i+1;j<n;++j){\n        const bool adjacent=j==i+1\
    \ || (i==0 && j==n-1);\n        const auto hit=segment_relation(p[i],p[(i+1)%n],p[j],p[(j+1)%n]);\n\
    \        if (adjacent ? hit!=SegmentRelation::touch : hit!=SegmentRelation::disjoint)\n\
    \            return {K::edge_conflict,i,j};\n    }\n    return {K::simple};\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/PolygonSimplicity.hpp
  requiredBy:
  - tests/daily_geometry_checks.cpp
  timestamp: '2026-12-19 02:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PolygonSimplicity.hpp
layout: document
title: "\u591A\u89D2\u5F62\u306E\u5358\u7D14\u6027\u5224\u5B9A\u3068\u4EA4\u5DEE\u8FBA"
---

多角形として並べた整数座標の点列に対して、自己交差・接触・辺の重なりがないかを判定する。

## API

- `polygon_simplicity(points)`：`kind` は `simple`、`too_few_vertices`、`zero_edge`、`edge_conflict` のいずれか。
- `zero_edge` では `first` が長さ0の辺、`edge_conflict` では `first,second` が衝突する辺。辺番号は始点の入力添字。
- 隣り合う2辺は共通端点だけで接してよい。隣接しない辺の端点接触も違反とする。連続する共線頂点は辺が重ならなければよい。

座標は $[-10^9,10^9]$。末尾に始点を繰り返さない。全辺対の位置関係を調べ、時間 $O(N^2)$、追加領域 $O(1)$。
