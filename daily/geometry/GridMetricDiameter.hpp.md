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
    - https://28q.github.io/eezCPLibrary/daily/geometry/GridMetricDiameter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridMetricDiameter.hpp
  bundledCode: "#line 2 \"daily/geometry/GridMetricDiameter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/GridMetricDiameter.hpp.html\n\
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
    #line 5 \"daily/geometry/GridMetricDiameter.hpp\"\n#include <array>\n#include\
    \ <cstddef>\n#line 8 \"daily/geometry/GridMetricDiameter.hpp\"\n#include <optional>\n\
    #include <span>\n#include <utility>\n\nnamespace eez::daily {\n\nenum class GridMetric\
    \ { manhattan, chebyshev };\nstruct GridMetricDiameter {\n    std::size_t first,\
    \ second;\n    std::int64_t distance;\n};\n\ninline std::optional<GridMetricDiameter>\
    \ grid_metric_diameter(\n        std::span<const IntPoint> p, GridMetric metric\
    \ = GridMetric::manhattan) {\n    if (p.empty()) return std::nullopt;\n    if\
    \ (p.size() == 1) return GridMetricDiameter{0,0,0};\n    auto key = [&](IntPoint\
    \ a) -> std::array<std::int64_t,2> {\n        if (metric == GridMetric::manhattan)\
    \ return {a.x + a.y, a.x - a.y};\n        return {a.x, a.y};\n    };\n    std::array<std::size_t,2>\
    \ lo{}, hi{};\n    auto lower = key(p.front()), upper = lower;\n    for (std::size_t\
    \ i = 1; i < p.size(); ++i) {\n        auto x = key(p[i]);\n        for (int j\
    \ = 0; j < 2; ++j) {\n            if (x[j] < lower[j]) { lower[j] = x[j]; lo[j]\
    \ = i; }\n            if (x[j] > upper[j]) { upper[j] = x[j]; hi[j] = i; }\n \
    \       }\n    }\n    GridMetricDiameter best{0,1,0};\n    for (int j = 0; j <\
    \ 2; ++j) {\n        const auto d = upper[j] - lower[j];\n        const auto [a,b]\
    \ = std::minmax(lo[j], hi[j]);\n        if (d > best.distance || (d > 0 && d ==\
    \ best.distance &&\n            std::pair{a,b} < std::pair{best.first,best.second}))\
    \ best = {a,b,d};\n    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridMetricDiameter.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/GridMetricDiameter.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <optional>\n#include <span>\n#include\
    \ <utility>\n\nnamespace eez::daily {\n\nenum class GridMetric { manhattan, chebyshev\
    \ };\nstruct GridMetricDiameter {\n    std::size_t first, second;\n    std::int64_t\
    \ distance;\n};\n\ninline std::optional<GridMetricDiameter> grid_metric_diameter(\n\
    \        std::span<const IntPoint> p, GridMetric metric = GridMetric::manhattan)\
    \ {\n    if (p.empty()) return std::nullopt;\n    if (p.size() == 1) return GridMetricDiameter{0,0,0};\n\
    \    auto key = [&](IntPoint a) -> std::array<std::int64_t,2> {\n        if (metric\
    \ == GridMetric::manhattan) return {a.x + a.y, a.x - a.y};\n        return {a.x,\
    \ a.y};\n    };\n    std::array<std::size_t,2> lo{}, hi{};\n    auto lower = key(p.front()),\
    \ upper = lower;\n    for (std::size_t i = 1; i < p.size(); ++i) {\n        auto\
    \ x = key(p[i]);\n        for (int j = 0; j < 2; ++j) {\n            if (x[j]\
    \ < lower[j]) { lower[j] = x[j]; lo[j] = i; }\n            if (x[j] > upper[j])\
    \ { upper[j] = x[j]; hi[j] = i; }\n        }\n    }\n    GridMetricDiameter best{0,1,0};\n\
    \    for (int j = 0; j < 2; ++j) {\n        const auto d = upper[j] - lower[j];\n\
    \        const auto [a,b] = std::minmax(lo[j], hi[j]);\n        if (d > best.distance\
    \ || (d > 0 && d == best.distance &&\n            std::pair{a,b} < std::pair{best.first,best.second}))\
    \ best = {a,b,d};\n    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/GridMetricDiameter.hpp
  requiredBy:
  - tests/daily_geometry_metrics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/GridMetricDiameter.hpp
layout: document
title: "\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u30FB\u30C1\u30A7\u30D3\u30B7\u30A7\u30D5\
  \u8DDD\u96E2\u306E\u76F4\u5F84"
---

整数座標の点列と距離の種類に対して、マンハッタン距離またはチェビシェフ距離が最大となる添字の組と距離を求める。

## API

- `eez::daily::grid_metric_diameter(points,metric)`：`IntPoint` の列を渡す。座標差を $dx,dy$ として、`GridMetric::manhattan`（既定）は $$\lvert dx\rvert+\lvert dy\rvert$$、`GridMetric::chebyshev` は $$\max(\lvert dx\rvert,\lvert dy\rvert)$$。
- 結果は昇順の0始まり入力番号 `first,second` と距離 `distance`。同距離なら番号対が辞書順最小のものを返す。
- 空なら `std::nullopt`、1点なら番号対 $(0,0)$ と距離 $0$。2点以上では異なる入力番号を返す。座標がすべて同じなら $(0,1)$ と距離0。

各座標は $[-10^9,10^9]$ とし、範囲は検査しない。点数 $N>0$ に対し $O(N)$ 時間・$O(1)$ 追加領域。格子全体を作らず、マンハッタン距離なら $x+y,x-y$、チェビシェフ距離なら $x,y$ ごとの最大値と最小値の差を比較する。

## 使用例

~~~cpp
#include "daily/geometry/GridMetricDiameter.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {0, 0}, {2, 2}, {3, 0}};
    const auto manhattan = grid_metric_diameter(p);
    const auto chebyshev = grid_metric_diameter(p, GridMetric::chebyshev);
    assert(manhattan->first == 0 && manhattan->second == 1 && manhattan->distance == 4);
    assert(chebyshev->first == 0 && chebyshev->second == 2 && chebyshev->distance == 3);
}
~~~
