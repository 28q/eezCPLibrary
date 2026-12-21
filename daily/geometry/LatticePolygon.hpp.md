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
    path: tests/daily_grid_and_lattice.cpp
    title: tests/daily_grid_and_lattice.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/LatticePolygon.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LatticePolygon.hpp
  bundledCode: "#line 2 \"daily/geometry/LatticePolygon.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/LatticePolygon.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 7 \"daily/geometry/LatticePolygon.hpp\"\n\
    #include <numeric>\n#line 10 \"daily/geometry/LatticePolygon.hpp\"\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct LatticePolygonCounts {\n    std::uint64_t area_twice,\
    \ boundary, interior;\n};\n\n// Simple outer ring, disjoint simple holes strictly\
    \ inside it. Orientation is irrelevant.\ninline LatticePolygonCounts lattice_polygon_counts(\n\
    \    std::span<const IntPoint> outer, std::span<const std::vector<IntPoint>> holes\
    \ = {}) {\n    using U = std::uint64_t;\n    const auto magnitude = [](std::int64_t\
    \ x) {\n        return x < 0 ? U(0) - U(x) : U(x);\n    };\n    const auto area\
    \ = [&](std::span<const IntPoint> ring) {\n        if (ring.size() < 3) throw\
    \ std::invalid_argument(\"lattice ring has fewer than three vertices\");\n   \
    \     auto a = magnitude(signed_area_twice(ring));\n        if (a == 0) throw\
    \ std::invalid_argument(\"zero lattice ring area\");\n        return a;\n    };\n\
    \    U a = area(outer), b = 0;\n    const auto add_boundary = [&](std::span<const\
    \ IntPoint> ring) {\n        auto p = ring.back();\n        for (auto q : ring)\
    \ {\n            auto g = std::gcd(magnitude(q.x - p.x), magnitude(q.y - p.y));\n\
    \            if (g == 0) throw std::invalid_argument(\"repeated lattice ring vertex\"\
    );\n            if (b > std::numeric_limits<U>::max() - g)\n                throw\
    \ std::overflow_error(\"lattice polygon boundary overflow\");\n            b +=\
    \ g;\n            p = q;\n        }\n    };\n    add_boundary(outer);\n    for\
    \ (const auto& h : holes) {\n        auto z = area(h);\n        if (z >= a) throw\
    \ std::invalid_argument(\"holes consume the outer area\");\n        a -= z;\n\
    \        add_boundary(h);\n    }\n    auto left = a / 2 + 1;\n    if ((a ^ b)\
    \ & 1 || left < b / 2 || left - b / 2 < holes.size())\n        throw std::invalid_argument(\"\
    inconsistent lattice polygon\");\n    return {a, b, left - b / 2 - holes.size()};\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LatticePolygon.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/LatticePolygon.hpp.html\n\
    #include \"SimplePolygon.hpp\"\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct LatticePolygonCounts {\n    std::uint64_t\
    \ area_twice, boundary, interior;\n};\n\n// Simple outer ring, disjoint simple\
    \ holes strictly inside it. Orientation is irrelevant.\ninline LatticePolygonCounts\
    \ lattice_polygon_counts(\n    std::span<const IntPoint> outer, std::span<const\
    \ std::vector<IntPoint>> holes = {}) {\n    using U = std::uint64_t;\n    const\
    \ auto magnitude = [](std::int64_t x) {\n        return x < 0 ? U(0) - U(x) :\
    \ U(x);\n    };\n    const auto area = [&](std::span<const IntPoint> ring) {\n\
    \        if (ring.size() < 3) throw std::invalid_argument(\"lattice ring has fewer\
    \ than three vertices\");\n        auto a = magnitude(signed_area_twice(ring));\n\
    \        if (a == 0) throw std::invalid_argument(\"zero lattice ring area\");\n\
    \        return a;\n    };\n    U a = area(outer), b = 0;\n    const auto add_boundary\
    \ = [&](std::span<const IntPoint> ring) {\n        auto p = ring.back();\n   \
    \     for (auto q : ring) {\n            auto g = std::gcd(magnitude(q.x - p.x),\
    \ magnitude(q.y - p.y));\n            if (g == 0) throw std::invalid_argument(\"\
    repeated lattice ring vertex\");\n            if (b > std::numeric_limits<U>::max()\
    \ - g)\n                throw std::overflow_error(\"lattice polygon boundary overflow\"\
    );\n            b += g;\n            p = q;\n        }\n    };\n    add_boundary(outer);\n\
    \    for (const auto& h : holes) {\n        auto z = area(h);\n        if (z >=\
    \ a) throw std::invalid_argument(\"holes consume the outer area\");\n        a\
    \ -= z;\n        add_boundary(h);\n    }\n    auto left = a / 2 + 1;\n    if ((a\
    \ ^ b) & 1 || left < b / 2 || left - b / 2 < holes.size())\n        throw std::invalid_argument(\"\
    inconsistent lattice polygon\");\n    return {a, b, left - b / 2 - holes.size()};\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/SimplePolygon.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/LatticePolygon.hpp
  requiredBy:
  - tests/daily_grid_and_lattice.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/LatticePolygon.hpp
layout: document
title: "\u683C\u5B50\u591A\u89D2\u5F62\u306E\u5185\u90E8\u70B9\u30FB\u5883\u754C\u70B9\
  \u306E\u500B\u6570"
---

外周と穴の頂点が整数座標の多角形に対して、穴をくり抜いた領域の内部・境界の格子点数と、面積の2倍を求める。

## API

- `eez::daily::lattice_polygon_counts(outer, holes={})`：
  `area_twice` は穴の面積を除いた面積の2倍、`boundary` は外周と穴の縁の格子点数、`interior` は領域の厳密な内部の格子点数。
  穴の縁は境界に含め、穴の内部は数えない。いずれも `uint64_t`。
- 各周は `IntPoint` の3点以上の列。始点は末尾に書かない。向きは外周・穴それぞれ任意。
- 外周と各穴は単純で、穴は外周の厳密な内部にあり、互いに接触・交差・包含しないこと。
  単純性や穴の配置を検査するAPIではない。

座標の絶対値は $10^9$ 以下とする。各周の符号付き面積の計算で途中の和が `int64_t` を超えるか、
境界点の合計が `uint64_t` を超えると `overflow_error`。
周が3点未満、面積0、隣接頂点が重複している場合など、一部の不正入力には `invalid_argument`。

## 計算量

外周と全穴の頂点数の合計を $N$、座標の絶対値の上限を $C$ とすると、時間 $O(N\log C)$、追加領域 $O(1)$。$C\le1$ では線形時間。
境界点数を辺の座標差の最大公約数で数え、面積を $A$、境界点数を $B$、穴数を $H$ とする Pick の定理 $I=A-B/2+1-H$ を使う。

## 使用例

~~~cpp
#include "daily/geometry/LatticePolygon.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    const std::vector<IntPoint> outer{ {0, 0}, {3, 0}, {3, 3}, {0, 3}};
    const std::vector<std::vector<IntPoint>> holes{
        { {1, 1}, {1, 2}, {2, 2}, {2, 1}}
    };
    const auto result = lattice_polygon_counts(outer, holes);
    assert(result.area_twice == 16 && result.boundary == 16 && result.interior == 0);
}
~~~
