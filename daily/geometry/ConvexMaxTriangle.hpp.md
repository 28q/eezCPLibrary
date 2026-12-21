---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_polygon_algorithms.cpp
    title: tests/daily_polygon_algorithms.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ConvexMaxTriangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexMaxTriangle.hpp
  bundledCode: "#line 2 \"daily/geometry/ConvexMaxTriangle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexMaxTriangle.hpp.html\n\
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
    #line 4 \"daily/geometry/ConvexMaxTriangle.hpp\"\n#include <array>\n#include <cstddef>\n\
    #line 7 \"daily/geometry/ConvexMaxTriangle.hpp\"\n#include <optional>\n#include\
    \ <span>\n\nnamespace eez::daily {\n\nstruct ConvexTriangle {\n    std::array<std::size_t,3>\
    \ indices;\n    std::int64_t area_twice;\n};\n\n// Strictly convex CCW polygon,\
    \ each coordinate in [-10^9, 10^9].\ninline std::optional<ConvexTriangle> convex_max_triangle(std::span<const\
    \ IntPoint> p) {\n    const auto n=p.size();\n    if (n<3) return std::nullopt;\n\
    \    ConvexTriangle ans{{0,1,2},cross(p[0],p[1],p[2])};\n    for (std::size_t\
    \ i=0;i+2<n;++i) {\n        std::size_t k=i+2;\n        for (auto j=i+1;j+1<n;++j)\
    \ {\n            if(k<=j) k=j+1;\n            auto area=cross(p[i],p[j],p[k]);\n\
    \            while (k+1<n) {\n                auto next=cross(p[i],p[j],p[k+1]);\n\
    \                if (next<area) break;\n                ++k;\n               \
    \ area=next;\n            }\n            if (area>ans.area_twice) ans={{i,j,k},area};\n\
    \        }\n    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexMaxTriangle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ConvexMaxTriangle.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <optional>\n#include <span>\n\nnamespace eez::daily {\n\n\
    struct ConvexTriangle {\n    std::array<std::size_t,3> indices;\n    std::int64_t\
    \ area_twice;\n};\n\n// Strictly convex CCW polygon, each coordinate in [-10^9,\
    \ 10^9].\ninline std::optional<ConvexTriangle> convex_max_triangle(std::span<const\
    \ IntPoint> p) {\n    const auto n=p.size();\n    if (n<3) return std::nullopt;\n\
    \    ConvexTriangle ans{{0,1,2},cross(p[0],p[1],p[2])};\n    for (std::size_t\
    \ i=0;i+2<n;++i) {\n        std::size_t k=i+2;\n        for (auto j=i+1;j+1<n;++j)\
    \ {\n            if(k<=j) k=j+1;\n            auto area=cross(p[i],p[j],p[k]);\n\
    \            while (k+1<n) {\n                auto next=cross(p[i],p[j],p[k+1]);\n\
    \                if (next<area) break;\n                ++k;\n               \
    \ area=next;\n            }\n            if (area>ans.area_twice) ans={{i,j,k},area};\n\
    \        }\n    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/ConvexMaxTriangle.hpp
  requiredBy:
  - tests/daily_polygon_algorithms.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/ConvexMaxTriangle.hpp
layout: document
title: "\u51F8\u591A\u89D2\u5F62\u306E\u9802\u70B9\u304B\u3089\u6700\u5927\u9762\u7A4D\
  \u306E\u4E09\u89D2\u5F62"
---

凸多角形の頂点列に対して、そのうち3頂点を結んだ三角形の最大面積と頂点の添字を求める。

## API

- `eez::daily::convex_max_triangle(points)`：`std::span<const IntPoint>` を受け取り、`std::optional<ConvexTriangle>` を返す。`indices` は渡した頂点列上の昇順の0始まり添字、`area_twice` は正の面積の2倍（`std::int64_t`）。最大面積が複数なら一例。3頂点未満では `std::nullopt`。

入力は厳密凸で反時計回りの周回順。座標は $[-10^9,10^9]$。同じ始点を末尾に追加せず、途中の共線点を除く。実装は順序や凸性を検査しない。凸包で前処理したときの戻り値は凸包上の添字であり、最初の点集合の番号が必要なら対応を保持する。
1頂点を固定し、次の頂点を進めながら外積最大の頂点を単調に更新する。時間 $O(N^2)$、追加領域 $O(1)$。
