---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_geometry_metrics.cpp
    title: tests/daily_geometry_metrics.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ConvexEnclosingStrip.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexEnclosingStrip.hpp
  bundledCode: "#line 2 \"daily/geometry/ConvexEnclosingStrip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexEnclosingStrip.hpp.html\n\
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
    #line 4 \"daily/geometry/ConvexEnclosingStrip.hpp\"\n#include <cmath>\n#include\
    \ <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\nnamespace\
    \ eez::daily {\n\nstruct ConvexEnclosingStrip {\n    std::size_t edge_start, opposite;\n\
    \    long double width;\n};\n\n// Strict CCW convex vertices, without a repeated\
    \ endpoint.\ninline std::optional<ConvexEnclosingStrip> minimum_convex_strip(std::span<const\
    \ IntPoint> p) {\n    const auto n = p.size();\n    if (n == 0) return std::nullopt;\n\
    \    if (n < 3) return ConvexEnclosingStrip{0,n-1,0};\n    ConvexEnclosingStrip\
    \ best{0,0,std::numeric_limits<long double>::infinity()};\n    for (std::size_t\
    \ i = 0, j = 1; i < n; ++i) {\n        const auto k = (i + 1) % n;\n        auto\
    \ area = [&](std::size_t m) { return cross(p[i],p[k],p[m]); };\n        while\
    \ (area((j + 1) % n) > area(j)) j = (j + 1) % n;\n        const auto width = area(j)\
    \ / std::sqrt(static_cast<long double>(squared_distance(p[i],p[k])));\n      \
    \  if (width < best.width) best = {i,j,width};\n    }\n    return best;\n}\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexEnclosingStrip.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ConvexEnclosingStrip.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <cmath>\n#include <cstddef>\n#include\
    \ <limits>\n#include <optional>\n#include <span>\n\nnamespace eez::daily {\n\n\
    struct ConvexEnclosingStrip {\n    std::size_t edge_start, opposite;\n    long\
    \ double width;\n};\n\n// Strict CCW convex vertices, without a repeated endpoint.\n\
    inline std::optional<ConvexEnclosingStrip> minimum_convex_strip(std::span<const\
    \ IntPoint> p) {\n    const auto n = p.size();\n    if (n == 0) return std::nullopt;\n\
    \    if (n < 3) return ConvexEnclosingStrip{0,n-1,0};\n    ConvexEnclosingStrip\
    \ best{0,0,std::numeric_limits<long double>::infinity()};\n    for (std::size_t\
    \ i = 0, j = 1; i < n; ++i) {\n        const auto k = (i + 1) % n;\n        auto\
    \ area = [&](std::size_t m) { return cross(p[i],p[k],p[m]); };\n        while\
    \ (area((j + 1) % n) > area(j)) j = (j + 1) % n;\n        const auto width = area(j)\
    \ / std::sqrt(static_cast<long double>(squared_distance(p[i],p[k])));\n      \
    \  if (width < best.width) best = {i,j,width};\n    }\n    return best;\n}\n\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/ConvexEnclosingStrip.hpp
  requiredBy:
  - tests/daily_geometry_metrics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/ConvexEnclosingStrip.hpp
layout: document
title: "\u51F8\u591A\u89D2\u5F62\u3092\u631F\u3080\u6700\u5C0F\u5E45\u306E\u5E73\u884C\
  \u5E2F"
---

凸多角形に対して、全頂点を挟む2本の平行な直線の最小間隔と、その支持点を求める。

## API

- `eez::daily::minimum_convex_strip(vertices)`：`std::span<const IntPoint>` を受け取り、`std::optional<ConvexEnclosingStrip>` を返す。`width` は最小幅の近似値。 `edge_start` から次の頂点に向かう辺が一方の直線を定め、`opposite` の頂点がその対向支持点。いずれの添字も0始まりで、最後の頂点の次は最初の頂点。
- 空なら `std::nullopt`。1・2頂点なら幅0、`edge_start=0` と `opposite=N-1`。1頂点では支持辺を表す実際の線分はない。
- 3頂点以上の入力は反時計回りの真に凸な頂点列（途中の一直線上の頂点と末尾の重複始点を除く）。点集合から出発する場合は、[ConvexHull.hpp](https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html) を別途インクルードし、`eez::daily::convex_hull(points)` の既定値で前処理できる。

各座標は $[-10^9,10^9]$。頂点数 $N$ に対し $O(N)$ 時間・$O(1)$ 追加空間。支持点の判定には整数の外積を使うが、幅の比較と値は `long double`。ほぼ同じ幅を区別する厳密な順位や、同点時の支持点は保証しない。
