---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ArgumentSort.hpp
    title: "\u6574\u6570\u70B9\u306E\u504F\u89D2\u30BD\u30FC\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_triangle_point_containment_counts.cpp
    title: tests/daily_triangle_point_containment_counts.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/TrianglePointContainmentCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/TrianglePointContainmentCounts.hpp
  bundledCode: "#line 2 \"daily/geometry/TrianglePointContainmentCounts.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/geometry/TrianglePointContainmentCounts.hpp.html\n\
    #line 2 \"daily/geometry/ArgumentSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ArgumentSort.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Integer x,y in [-2e9,2e9]. Angle in (-pi,pi], and the origin has angle\
    \ zero.\nstruct ArgumentLess {\n    template<class Point>\n    constexpr bool\
    \ operator()(const Point& a, const Point& b) const {\n        auto sector = [](const\
    \ auto& p) {\n            if (p.y < 0) return 0;\n            if (p.y > 0) return\
    \ 2;\n            return p.x < 0 ? 3 : 1;\n        };\n        const int x = sector(a),\
    \ y = sector(b);\n        if (x != y) return x < y;\n        return std::int64_t(a.x)\
    \ * std::int64_t(b.y) > std::int64_t(a.y) * std::int64_t(b.x);\n    }\n};\n\n\
    template<class Point>\nvoid sort_by_argument(std::vector<Point>& p) {\n    std::stable_sort(p.begin(),\
    \ p.end(), ArgumentLess{});\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/IntegerGeometry.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #line 4 \"daily/geometry/IntegerGeometry.hpp\"\n#include <compare>\n#line 6 \"\
    daily/geometry/IntegerGeometry.hpp\"\n\nnamespace eez::daily {\n\n// Each coordinate\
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
    #line 6 \"daily/geometry/TrianglePointContainmentCounts.hpp\"\n#include <cstddef>\n\
    #line 8 \"daily/geometry/TrianglePointContainmentCounts.hpp\"\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#line 12 \"daily/geometry/TrianglePointContainmentCounts.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct TrianglePointContainmentCounts {\n    std::uint64_t\
    \ interior, boundary, outside;\n};\n\ninline TrianglePointContainmentCounts\n\
    triangle_point_containment_counts(std::span<const IntPoint> points, IntPoint q)\
    \ {\n    using U = std::uint64_t;\n    using I = std::size_t;\n    if (points.size()\
    \ > 4800000)\n        throw std::length_error(\"triangle point containment count\
    \ needs at most 4800000 points\");\n    const auto validate = [](IntPoint p) {\n\
    \        constexpr auto b = 1000000000LL;\n        if (p.x < -b || p.x > b ||\
    \ p.y < -b || p.y > b)\n            throw std::invalid_argument(\"triangle point\
    \ containment coordinate outside [-1e9,1e9]\");\n    };\n    validate(q);\n  \
    \  std::vector<IntPoint> dirs;\n    dirs.reserve(points.size());\n    for (auto\
    \ p : points) {\n        validate(p);\n        p.x -= q.x;\n        p.y -= q.y;\n\
    \        const auto g = std::gcd(p.x,p.y);\n        if (g) dirs.push_back({p.x/g,p.y/g});\n\
    \    }\n    const auto choose3 = [](U n) -> U {\n        if (n < 3) return 0;\n\
    \        U a = n, b = n - 1, c = n - 2;\n        if (a % 2 == 0) a /= 2; else\
    \ b /= 2;\n        if (a % 3 == 0) a /= 3; else if (b % 3 == 0) b /= 3; else c\
    \ /= 3;\n        return a * b * c;\n    };\n    std::sort(dirs.begin(), dirs.end(),\
    \ ArgumentLess{});\n    struct Group { IntPoint direction; U count; };\n    std::vector<Group>\
    \ groups;\n    for (const auto v : dirs) {\n        if (groups.empty() || groups.back().direction\
    \ != v) groups.push_back({v, 1});\n        else ++groups.back().count;\n    }\n\
    \    const I m = groups.size();\n    const auto opposite = [&](I i, I j) {\n \
    \       const auto a = groups[i].direction, b = groups[j].direction;\n       \
    \ return a.x == -b.x && a.y == -b.y;\n    };\n\n    const auto semicircle_triples\
    \ = [&](bool closed) {\n        U sum = 0, answer = 0;\n        I r = 0;\n   \
    \     for (I i = 0; i < m; ++i) {\n            while (r < i + m) {\n         \
    \       const auto a = groups[i].direction, b = groups[r % m].direction;\n   \
    \             const bool forward = a.x * b.y > a.y * b.x;\n                if\
    \ (r != i && !forward && !(closed && opposite(i,r % m))) break;\n            \
    \    sum += groups[r++ % m].count;\n            }\n            const U start =\
    \ groups[i].count;\n            U ways = choose3(sum) - choose3(sum - start);\n\
    \            const I last = (r - 1) % m;\n            if (closed && i > last &&\
    \ opposite(i,last)) {\n                // A triple using only these two antipodal\
    \ rays has two valid starts.\n                // Remove it from one window before\
    \ adding, keeping the total in uint64_t.\n                const U end = groups[last].count;\n\
    \                ways -= choose3(start + end) - choose3(start) - choose3(end);\n\
    \            }\n            answer += ways;\n            sum -= start;\n     \
    \   }\n        return answer;\n    };\n\n    const U interior = choose3(dirs.size())\
    \ - semicircle_triples(true);\n    const U outside = semicircle_triples(false);\n\
    \    return {interior, choose3(points.size()) - interior - outside, outside};\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/TrianglePointContainmentCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/TrianglePointContainmentCounts.hpp.html\n\
    #include \"ArgumentSort.hpp\"\n#include \"IntegerGeometry.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <numeric>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct TrianglePointContainmentCounts\
    \ {\n    std::uint64_t interior, boundary, outside;\n};\n\ninline TrianglePointContainmentCounts\n\
    triangle_point_containment_counts(std::span<const IntPoint> points, IntPoint q)\
    \ {\n    using U = std::uint64_t;\n    using I = std::size_t;\n    if (points.size()\
    \ > 4800000)\n        throw std::length_error(\"triangle point containment count\
    \ needs at most 4800000 points\");\n    const auto validate = [](IntPoint p) {\n\
    \        constexpr auto b = 1000000000LL;\n        if (p.x < -b || p.x > b ||\
    \ p.y < -b || p.y > b)\n            throw std::invalid_argument(\"triangle point\
    \ containment coordinate outside [-1e9,1e9]\");\n    };\n    validate(q);\n  \
    \  std::vector<IntPoint> dirs;\n    dirs.reserve(points.size());\n    for (auto\
    \ p : points) {\n        validate(p);\n        p.x -= q.x;\n        p.y -= q.y;\n\
    \        const auto g = std::gcd(p.x,p.y);\n        if (g) dirs.push_back({p.x/g,p.y/g});\n\
    \    }\n    const auto choose3 = [](U n) -> U {\n        if (n < 3) return 0;\n\
    \        U a = n, b = n - 1, c = n - 2;\n        if (a % 2 == 0) a /= 2; else\
    \ b /= 2;\n        if (a % 3 == 0) a /= 3; else if (b % 3 == 0) b /= 3; else c\
    \ /= 3;\n        return a * b * c;\n    };\n    std::sort(dirs.begin(), dirs.end(),\
    \ ArgumentLess{});\n    struct Group { IntPoint direction; U count; };\n    std::vector<Group>\
    \ groups;\n    for (const auto v : dirs) {\n        if (groups.empty() || groups.back().direction\
    \ != v) groups.push_back({v, 1});\n        else ++groups.back().count;\n    }\n\
    \    const I m = groups.size();\n    const auto opposite = [&](I i, I j) {\n \
    \       const auto a = groups[i].direction, b = groups[j].direction;\n       \
    \ return a.x == -b.x && a.y == -b.y;\n    };\n\n    const auto semicircle_triples\
    \ = [&](bool closed) {\n        U sum = 0, answer = 0;\n        I r = 0;\n   \
    \     for (I i = 0; i < m; ++i) {\n            while (r < i + m) {\n         \
    \       const auto a = groups[i].direction, b = groups[r % m].direction;\n   \
    \             const bool forward = a.x * b.y > a.y * b.x;\n                if\
    \ (r != i && !forward && !(closed && opposite(i,r % m))) break;\n            \
    \    sum += groups[r++ % m].count;\n            }\n            const U start =\
    \ groups[i].count;\n            U ways = choose3(sum) - choose3(sum - start);\n\
    \            const I last = (r - 1) % m;\n            if (closed && i > last &&\
    \ opposite(i,last)) {\n                // A triple using only these two antipodal\
    \ rays has two valid starts.\n                // Remove it from one window before\
    \ adding, keeping the total in uint64_t.\n                const U end = groups[last].count;\n\
    \                ways -= choose3(start + end) - choose3(start) - choose3(end);\n\
    \            }\n            answer += ways;\n            sum -= start;\n     \
    \   }\n        return answer;\n    };\n\n    const U interior = choose3(dirs.size())\
    \ - semicircle_triples(true);\n    const U outside = semicircle_triples(false);\n\
    \    return {interior, choose3(points.size()) - interior - outside, outside};\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/ArgumentSort.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/TrianglePointContainmentCounts.hpp
  requiredBy:
  - tests/daily_triangle_point_containment_counts.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/TrianglePointContainmentCounts.hpp
layout: document
title: "\u6307\u5B9A\u70B9\u3092\u542B\u3080\u4E09\u89D2\u5F62\u306E\u5185\u5916\u30FB\
  \u5883\u754C\u5225\u6570\u3048\u4E0A\u3052"
---

## 問題

整数座標の点列と指定点 $q$ に対して、相異なる3つの入力番号を選ぶ。
選んだ点の凸包について、$q$ が内部・境界上・外部になる三点組をそれぞれ数える。
同じ座標の入力は区別し、退化した線分や点に $q$ が乗る場合は境界とする。

## API

- `eez::daily::triangle_point_containment_counts(points,q)`：`IntPoint` の列と指定点を渡す。返値は `interior`、`boundary`、`outside` の3つの `uint64_t`。
- 順序は区別しない。指定点と同じ座標の点を含む三点組は境界に数える。
- 指定点 $q$ を含む各座標は $[-10^9,10^9]$。範囲外なら `invalid_argument`。点数が $4\,800\,000$ を超えると `length_error`。

~~~cpp
#include "daily/geometry/TrianglePointContainmentCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {-2,-1}, {2,-1}, {0,3}, {0,0} };
    const auto count = triangle_point_containment_counts(p, {0,0});
    assert(count.interior == 1 && count.boundary == 3 && count.outside == 0);
}
~~~

## 計算量

指定点を始点とする方向を偏角順に並べる。3点の方向が開半円に収まると外部、閉半円にも収まらなければ内部。
どちらでもない組は境界（たとえば、$q$ を挟む退化線分）。$q$ と同じ座標を選んだ組は方向を持たないので別扱い。
2つの反対方向にだけ乗る組は閉半円の数え上げで2度現れるため補正する。

点数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
