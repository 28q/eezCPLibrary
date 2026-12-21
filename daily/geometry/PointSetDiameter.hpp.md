---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexHull.hpp
    title: "\u70B9\u96C6\u5408\u306E\u51F8\u5305"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_geometry_basics.cpp
    title: tests/daily_geometry_basics.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-furthest-pair-daily.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-furthest-pair-daily.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PointSetDiameter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PointSetDiameter.hpp
  bundledCode: "#line 2 \"daily/geometry/PointSetDiameter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PointSetDiameter.hpp.html\n\
    #line 2 \"daily/geometry/ConvexHull.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html\n\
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
    #line 5 \"daily/geometry/ConvexHull.hpp\"\n#include <cstddef>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Counterclockwise from the lexicographic minimum,\
    \ without a repeated endpoint.\ninline std::vector<IntPoint> convex_hull(std::vector<IntPoint>\
    \ p, bool keep_collinear = false) {\n    std::sort(p.begin(), p.end());\n    p.erase(std::unique(p.begin(),\
    \ p.end()), p.end());\n    if (p.size() < 3) return p;\n    if (keep_collinear\
    \ &&\n        std::all_of(p.begin(), p.end(), [&](IntPoint x) { return cross(p.front(),\
    \ p.back(), x) == 0; }))\n        return p;\n    std::vector<IntPoint> h;\n  \
    \  auto add = [&](IntPoint x, std::size_t start) {\n        while (h.size() >=\
    \ start + 2) {\n            auto z = cross(h[h.size() - 2], h.back(), x);\n  \
    \          if (z > 0 || (keep_collinear && z == 0)) break;\n            h.pop_back();\n\
    \        }\n        h.push_back(x);\n    };\n    for (auto x : p) add(x, 0);\n\
    \    const auto start = h.size() - 1;\n    for (std::size_t i = p.size() - 1;\
    \ i > 0; --i) add(p[i - 1], start);\n    h.pop_back();\n    return h;\n}\n\n}\
    \ // namespace eez::daily\n#line 7 \"daily/geometry/PointSetDiameter.hpp\"\n#include\
    \ <optional>\n#include <span>\n#include <utility>\n#line 11 \"daily/geometry/PointSetDiameter.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct PointSetDiameter {\n    std::size_t first,\
    \ second;\n    std::int64_t distance_squared;\n};\n\n// Choose the lexicographically\
    \ smallest sorted index pair among ties.\ninline std::optional<PointSetDiameter>\
    \ point_set_diameter(std::span<const IntPoint> p) {\n    if (p.empty()) return\
    \ std::nullopt;\n    auto h = convex_hull(std::vector<IntPoint>(p.begin(), p.end()));\n\
    \    if (h.size() == 1) return PointSetDiameter{0, p.size() > 1 ? std::size_t{1}\
    \ : std::size_t{0}, 0};\n    std::vector<std::pair<IntPoint, std::size_t>> keys;\n\
    \    keys.reserve(p.size());\n    for (std::size_t i = 0; i < p.size(); ++i) keys.emplace_back(p[i],\
    \ i);\n    std::sort(keys.begin(), keys.end());\n    std::vector<std::size_t>\
    \ ids;\n    for (auto q : h) ids.push_back(std::lower_bound(keys.begin(), keys.end(),\
    \ std::pair{q, std::size_t{0}})->second);\n    PointSetDiameter best{0, 0, -1};\n\
    \    auto test = [&](std::size_t i, std::size_t j) {\n        auto [a, b] = std::minmax(ids[i],\
    \ ids[j]);\n        auto d = squared_distance(h[i], h[j]);\n        if (d > best.distance_squared\
    \ ||\n            (d == best.distance_squared && std::pair{a, b} < std::pair{best.first,\
    \ best.second}))\n            best = {a, b, d};\n    };\n    const auto m = h.size();\n\
    \    if (m == 2) test(0, 1);\n    else for (std::size_t i = 0, j = 1; i < m; ++i)\
    \ {\n        auto ni = (i + 1) % m;\n        auto area = [&](std::size_t k) {\
    \ return cross(h[i], h[ni], h[k]); };\n        while (area((j + 1) % m) > area(j))\
    \ j = (j + 1) % m;\n        test(i, j); test(ni, j);\n        auto nj = (j + 1)\
    \ % m;\n        if (area(j) == area(nj)) { test(i, nj); test(ni, nj); }\n    }\n\
    \    return best;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PointSetDiameter.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PointSetDiameter.hpp.html\n\
    #include \"ConvexHull.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <optional>\n#include <span>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct PointSetDiameter {\n    std::size_t\
    \ first, second;\n    std::int64_t distance_squared;\n};\n\n// Choose the lexicographically\
    \ smallest sorted index pair among ties.\ninline std::optional<PointSetDiameter>\
    \ point_set_diameter(std::span<const IntPoint> p) {\n    if (p.empty()) return\
    \ std::nullopt;\n    auto h = convex_hull(std::vector<IntPoint>(p.begin(), p.end()));\n\
    \    if (h.size() == 1) return PointSetDiameter{0, p.size() > 1 ? std::size_t{1}\
    \ : std::size_t{0}, 0};\n    std::vector<std::pair<IntPoint, std::size_t>> keys;\n\
    \    keys.reserve(p.size());\n    for (std::size_t i = 0; i < p.size(); ++i) keys.emplace_back(p[i],\
    \ i);\n    std::sort(keys.begin(), keys.end());\n    std::vector<std::size_t>\
    \ ids;\n    for (auto q : h) ids.push_back(std::lower_bound(keys.begin(), keys.end(),\
    \ std::pair{q, std::size_t{0}})->second);\n    PointSetDiameter best{0, 0, -1};\n\
    \    auto test = [&](std::size_t i, std::size_t j) {\n        auto [a, b] = std::minmax(ids[i],\
    \ ids[j]);\n        auto d = squared_distance(h[i], h[j]);\n        if (d > best.distance_squared\
    \ ||\n            (d == best.distance_squared && std::pair{a, b} < std::pair{best.first,\
    \ best.second}))\n            best = {a, b, d};\n    };\n    const auto m = h.size();\n\
    \    if (m == 2) test(0, 1);\n    else for (std::size_t i = 0, j = 1; i < m; ++i)\
    \ {\n        auto ni = (i + 1) % m;\n        auto area = [&](std::size_t k) {\
    \ return cross(h[i], h[ni], h[k]); };\n        while (area((j + 1) % m) > area(j))\
    \ j = (j + 1) % m;\n        test(i, j); test(ni, j);\n        auto nj = (j + 1)\
    \ % m;\n        if (area(j) == area(nj)) { test(i, nj); test(ni, nj); }\n    }\n\
    \    return best;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/ConvexHull.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/PointSetDiameter.hpp
  requiredBy:
  - tests/daily_geometry_basics.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-geometry/yosupo-furthest-pair-daily.test.cpp
documentation_of: daily/geometry/PointSetDiameter.hpp
layout: document
title: "\u70B9\u96C6\u5408\u306E\u76F4\u5F84\u30FB\u6700\u9060\u70B9\u5BFE"
---

整数座標の点列に対して、ユークリッド距離が最大となる入力位置の組と、その平方距離を求める。

## API

- `eez::daily::point_set_diameter(points)`：`IntPoint` の列を受け取り、元の0始まり添字の対 `first, second` と、`int64_t` の平方距離 `distance_squared` を返す。
- 2点以上なら異なる添字を選ぶ。同距離なら、添字を昇順に並べた対が辞書順最小のものを選ぶ。
  空なら `nullopt`、1点なら $(0,0)$、2点以上がすべて同じ座標なら $(0,1)$ を返す。後二者の平方距離は0。

各座標の絶対値は $10^9$ 以下。範囲は検査しない。

## 計算量

入力長 $N\ge2$ で $O(N\log N)$ 時間・$O(N)$ 空間。$N\le1$ は定数時間・空間。
凸包の構築と元の添字の対応付けを行った後、最遠候補を回転キャリパー法で列挙する段階は凸包の頂点数に対して線形。

## 使用例

~~~cpp
#include "daily/geometry/PointSetDiameter.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<IntPoint> points{ {0, 0}, {2, 2}, {0, 2}, {2, 0}, {0, 0}};
    const auto answer = point_set_diameter(points);
    assert(answer && answer->first == 0 && answer->second == 1 && answer->distance_squared == 8);
}
~~~
