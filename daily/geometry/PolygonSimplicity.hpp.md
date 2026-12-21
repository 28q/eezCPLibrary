---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/geometry/MinimumCostPolygonTriangulation.hpp
    title: "\u5BFE\u89D2\u7DDA\u306E\u8CBB\u7528\u3068\u7981\u6B62\u6761\u4EF6\u304C\
      \u3042\u308B\u6700\u9069\u4E09\u89D2\u5F62\u5206\u5272"
  - icon: ':warning:'
    path: tests/daily_geometry_checks.cpp
    title: tests/daily_geometry_checks.cpp
  - icon: ':warning:'
    path: tests/daily_minimum_cost_polygon_triangulation.cpp
    title: tests/daily_minimum_cost_polygon_triangulation.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PolygonSimplicity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonSimplicity.hpp
  bundledCode: "#line 2 \"daily/geometry/PolygonSimplicity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonSimplicity.hpp.html\n\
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
    #line 4 \"daily/geometry/PolygonSimplicity.hpp\"\n#include <cstddef>\n#include\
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonSimplicity.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PolygonSimplicity.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <cstddef>\n#include <span>\n\nnamespace\
    \ eez::daily {\n\nenum class PolygonSimplicityKind { simple, too_few_vertices,\
    \ zero_edge, edge_conflict };\nstruct PolygonSimplicityResult {\n    PolygonSimplicityKind\
    \ kind;\n    std::size_t first=0, second=0;\n};\n\n// No repeated closing vertex.\
    \ Edge i runs from i to (i+1) mod N.\ninline PolygonSimplicityResult polygon_simplicity(std::span<const\
    \ IntPoint> p) {\n    using K=PolygonSimplicityKind;\n    const auto n=p.size();\n\
    \    if(n<3)return {K::too_few_vertices};\n    for(std::size_t i=0;i<n;++i)\n\
    \        if(p[i]==p[(i+1)%n])return {K::zero_edge,i,i};\n    for(std::size_t i=0;i<n;++i)for(std::size_t\
    \ j=i+1;j<n;++j){\n        const bool adjacent=j==i+1 || (i==0 && j==n-1);\n \
    \       const auto hit=segment_relation(p[i],p[(i+1)%n],p[j],p[(j+1)%n]);\n  \
    \      if (adjacent ? hit!=SegmentRelation::touch : hit!=SegmentRelation::disjoint)\n\
    \            return {K::edge_conflict,i,j};\n    }\n    return {K::simple};\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/PolygonSimplicity.hpp
  requiredBy:
  - tests/daily_geometry_checks.cpp
  - tests/daily_minimum_cost_polygon_triangulation.cpp
  - daily/geometry/MinimumCostPolygonTriangulation.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PolygonSimplicity.hpp
layout: document
title: "\u591A\u89D2\u5F62\u306E\u5358\u7D14\u6027\u5224\u5B9A\u3068\u4EA4\u5DEE\u8FBA"
---

整数座標の点列を閉じた多角形の輪郭とみなし、単純かどうかを判定する。違反があれば、その種類と該当辺を求める。

## API

- `eez::daily::polygon_simplicity(points)`：`IntPoint` 列を受け取り、`kind` と `first,second` を返す。
  - `too_few_vertices`：頂点が3個未満。この判定を最初に行い、辺番号は有効でない。
  - `zero_edge`：長さ0の辺がある。最初の該当辺の番号を `first` と `second` の両方に返す。
  - `edge_conflict`：2辺の交差・接触・重なりが輪郭の条件に違反。`first,second` は最初の違反対を辞書順で返す。
  - `simple`：違反なし。辺番号は有効でない。
- 辺 $i$ は0始まりの入力添字 $i$ から次の頂点まで。最後の辺は先頭の頂点へ戻る。
- 隣り合う2辺は共通端点だけで接してよい。隣接しない辺の端点接触も違反とする。連続する共線頂点は辺が重ならなければよい。

座標は $[-10^9,10^9]$ とし、範囲は検査しない。末尾に始点を繰り返すと長さ0の辺になる。時計回り・反時計回りのどちらでもよい。全辺対の位置関係を調べ、時間 $O(N^2)$、追加領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/geometry/PolygonSimplicity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint bow[]{ {0, 0}, {2, 2}, {0, 2}, {2, 0}};
    const auto result = polygon_simplicity(bow);
    assert(result.kind == PolygonSimplicityKind::edge_conflict);
    assert(result.first == 0 && result.second == 2);
}
~~~
