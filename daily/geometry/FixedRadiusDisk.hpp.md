---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/CircleIntersection.hpp
    title: "\u5186\u30FB\u76F4\u7DDA\u304A\u3088\u3073\u4E8C\u5186\u306E\u4EA4\u70B9"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_geometric_search.cpp
    title: tests/daily_geometric_search.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/FixedRadiusDisk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/FixedRadiusDisk.hpp
  bundledCode: "#line 2 \"daily/geometry/FixedRadiusDisk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/FixedRadiusDisk.hpp.html\n\
    #line 2 \"daily/geometry/CircleIntersection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/CircleIntersection.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cmath>\n#include <limits>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n\nstruct RealPoint { long double\
    \ x, y; };\nstruct Circle { RealPoint center; long double radius; };\nenum class\
    \ IntersectionCount { none, one, two, coincident };\nstruct CircleIntersection\
    \ {\n    IntersectionCount count;\n    std::array<RealPoint, 2> points{};\n};\n\
    \nnamespace circle_intersection_detail {\ninline CircleIntersection chord(RealPoint\
    \ p, RealPoint normal, long double half, bool tangent) {\n    if (tangent) return\
    \ {IntersectionCount::one, {p, p}};\n    return {IntersectionCount::two, {{{p.x\
    \ - half * normal.x, p.y - half * normal.y},\n                               \
    \       {p.x + half * normal.x, p.y + half * normal.y}}}};\n}\ninline void validate(Circle\
    \ c, long double eps) {\n    if (!std::isfinite(c.radius) || c.radius < 0 || !std::isfinite(eps)\
    \ || eps < 0)\n        throw std::invalid_argument(\"invalid radius or epsilon\"\
    );\n}\n}\n\ninline constexpr long double circle_intersection_epsilon =\n    64\
    \ * std::numeric_limits<long double>::epsilon();\n\n// Intersection with the infinite\
    \ line through distinct points a and b.\ninline CircleIntersection intersect_circle_line(Circle\
    \ c, RealPoint a, RealPoint b,\n                                             \
    \   long double eps = circle_intersection_epsilon) {\n    using namespace circle_intersection_detail;\n\
    \    validate(c, eps);\n    auto dx = b.x - a.x, dy = b.y - a.y, len = std::hypot(dx,\
    \ dy);\n    if (len == 0) throw std::invalid_argument(\"line needs distinct points\"\
    );\n    RealPoint d{dx / len, dy / len};\n    const auto v = (c.center.x - a.x)\
    \ * d.y - (c.center.y - a.y) * d.x;\n    auto h = std::abs(v), r = c.radius, tol\
    \ = eps * std::max(h, r);\n    if (h - r > tol) return {IntersectionCount::none};\n\
    \    RealPoint foot{c.center.x - v * d.y, c.center.y + v * d.x};\n    const bool\
    \ tangent = std::abs(h - r) <= tol;\n    return chord(foot, d, tangent ? 0 : std::sqrt((r\
    \ - h) * (r + h)), tangent);\n}\n\ninline CircleIntersection intersect_circles(Circle\
    \ a, Circle b,\n                                           long double eps = circle_intersection_epsilon)\
    \ {\n    using namespace circle_intersection_detail;\n    validate(a, eps); validate(b,\
    \ eps);\n    auto dx = b.center.x - a.center.x, dy = b.center.y - a.center.y;\n\
    \    auto d = std::hypot(dx, dy), r = a.radius, s = b.radius;\n    if (d == 0)\
    \ {\n        if (r != s) return {IntersectionCount::none};\n        if (r == 0)\
    \ return {IntersectionCount::one, {a.center, a.center}};\n        return {IntersectionCount::coincident};\n\
    \    }\n    const auto sum = r + s, diff = std::abs(r - s);\n    const auto outer_tol\
    \ = eps * std::max(d, sum), inner_tol = eps * std::max(d, diff);\n    const auto\
    \ outer = sum - d, inner = d - diff;\n    if (outer < -outer_tol || inner < -inner_tol)\
    \ return {IntersectionCount::none};\n    const auto x = ((r - s) / d * (r + s)\
    \ + d) / 2;\n    RealPoint v{dx / d, dy / d}, mid{a.center.x + x * v.x, a.center.y\
    \ + x * v.y};\n    const bool tangent = outer <= outer_tol || inner <= inner_tol;\n\
    \    // Factorization avoids subtracting nearly equal squares close to tangency.\n\
    \    auto half = tangent ? 0 : std::sqrt((outer * (sum + d)) * ((inner / d) *\
    \ ((d + diff) / d))) / 2;\n    return chord(mid, {-v.y, v.x}, half, tangent);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/IntegerGeometry.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #line 4 \"daily/geometry/IntegerGeometry.hpp\"\n#include <compare>\n#include <cstdint>\n\
    \nnamespace eez::daily {\n\n// Each coordinate must lie in [-10^9, 10^9].\nstruct\
    \ IntPoint {\n    std::int64_t x, y;\n    friend auto operator<=>(const IntPoint&,\
    \ const IntPoint&) = default;\n};\n\nconstexpr std::int64_t cross(IntPoint a,\
    \ IntPoint b, IntPoint c) {\n    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y)\
    \ * (c.x - a.x);\n}\nconstexpr int orientation(IntPoint a, IntPoint b, IntPoint\
    \ c) {\n    auto v = cross(a, b, c);\n    return (v > 0) - (v < 0);\n}\nconstexpr\
    \ bool on_segment(IntPoint a, IntPoint b, IntPoint p) {\n    return cross(a, b,\
    \ p) == 0 && std::min(a, b) <= p && p <= std::max(a, b);\n}\nconstexpr std::int64_t\
    \ squared_distance(IntPoint a, IntPoint b) {\n    auto x = a.x - b.x, y = a.y\
    \ - b.y;\n    return x * x + y * y;\n}\n\nenum class SegmentRelation { disjoint,\
    \ touch, proper_cross, overlap };\nconstexpr SegmentRelation segment_relation(IntPoint\
    \ a, IntPoint b, IntPoint c, IntPoint d) {\n    using R = SegmentRelation;\n \
    \   int x = orientation(a, b, c), y = orientation(a, b, d);\n    int u = orientation(c,\
    \ d, a), v = orientation(c, d, b);\n    if (!(x || y || u || v)) {\n        auto\
    \ lo = std::max(std::min(a, b), std::min(c, d));\n        auto hi = std::min(std::max(a,\
    \ b), std::max(c, d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch\
    \ : R::overlap;\n    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n\
    \    if (on_segment(a, b, c) || on_segment(a, b, d) ||\n        on_segment(c,\
    \ d, a) || on_segment(c, d, b)) return R::touch;\n    return R::disjoint;\n}\n\
    \n} // namespace eez::daily\n#line 7 \"daily/geometry/FixedRadiusDisk.hpp\"\n\
    #include <cstddef>\n#line 9 \"daily/geometry/FixedRadiusDisk.hpp\"\n#include <numbers>\n\
    #include <optional>\n#include <span>\n#line 13 \"daily/geometry/FixedRadiusDisk.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily {\n\nstruct FixedRadiusDisk { RealPoint\
    \ center; std::size_t covered; };\n\ninline std::optional<FixedRadiusDisk> max_fixed_radius_disk(std::span<const\
    \ IntPoint> p,\n                                                           long\
    \ double radius) {\n    if(radius<0 || !std::isfinite(radius))throw std::invalid_argument(\"\
    invalid fixed disk radius\");\n    if(p.empty())return std::nullopt;\n    auto\
    \ real=[](IntPoint q){return RealPoint{static_cast<long double>(q.x),static_cast<long\
    \ double>(q.y)};};\n    constexpr long double eps=64*std::numeric_limits<long\
    \ double>::epsilon();\n    constexpr auto tau=2*std::numbers::pi_v<long double>;\n\
    \    if(radius>=3e9L)return FixedRadiusDisk{real(p.front()),p.size()};\n    const\
    \ auto diam=2*radius;\n    struct Event {long double angle;bool enter;};\n   \
    \ std::vector<Event> events;\n    FixedRadiusDisk best{real(p.front()),0};\n \
    \   for(auto a:p){\n        events.clear();\n        std::size_t votes=0;\n  \
    \      for(auto b:p){\n            if(a==b){++votes;continue;}\n            const\
    \ auto d=std::sqrt(static_cast<long double>(squared_distance(a,b)));\n       \
    \     if(d-diam>eps*d)continue;\n            // The center must have angular difference\
    \ at most half from a->b.\n            const auto gap=std::max(0.L,diam-d);\n\
    \            const auto half=std::atan2(std::sqrt(gap*(diam+d)),d)+eps;\n    \
    \        auto l=std::atan2(static_cast<long double>(b.y-a.y),static_cast<long\
    \ double>(b.x-a.x))-half;\n            if(l<0)l+=tau;\n            const auto\
    \ r=l+2*half;\n            events.push_back({l,true});events.push_back({r,false});\n\
    \            events.push_back({l+tau,true});events.push_back({r+tau,false});\n\
    \        }\n        if(votes>best.covered)best={real(a),votes};\n        std::sort(events.begin(),events.end(),[](auto\
    \ a,auto b){\n            return a.angle!=b.angle ? a.angle<b.angle : a.enter>b.enter;\n\
    \        });\n        for(auto [angle,enter]:events){\n            if(!enter){--votes;continue;}\n\
    \            if(++votes>best.covered){\n                best={{a.x+radius*std::cos(angle),a.y+radius*std::sin(angle)},votes};\n\
    \            }\n        }\n    }\n    // Recount the reported witness, allowing\
    \ roundoff after translating the center.\n    const auto scale=std::max({1.L,radius,std::abs(best.center.x),std::abs(best.center.y)});\n\
    \    best.covered=0;\n    for(auto q:p)\n        if(std::hypot(q.x-best.center.x,q.y-best.center.y)<=radius+4*eps*scale)++best.covered;\n\
    \    return best;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/FixedRadiusDisk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/FixedRadiusDisk.hpp.html\n\
    #include \"CircleIntersection.hpp\"\n#include \"IntegerGeometry.hpp\"\n#include\
    \ <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n#include\
    \ <numbers>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct FixedRadiusDisk { RealPoint center;\
    \ std::size_t covered; };\n\ninline std::optional<FixedRadiusDisk> max_fixed_radius_disk(std::span<const\
    \ IntPoint> p,\n                                                           long\
    \ double radius) {\n    if(radius<0 || !std::isfinite(radius))throw std::invalid_argument(\"\
    invalid fixed disk radius\");\n    if(p.empty())return std::nullopt;\n    auto\
    \ real=[](IntPoint q){return RealPoint{static_cast<long double>(q.x),static_cast<long\
    \ double>(q.y)};};\n    constexpr long double eps=64*std::numeric_limits<long\
    \ double>::epsilon();\n    constexpr auto tau=2*std::numbers::pi_v<long double>;\n\
    \    if(radius>=3e9L)return FixedRadiusDisk{real(p.front()),p.size()};\n    const\
    \ auto diam=2*radius;\n    struct Event {long double angle;bool enter;};\n   \
    \ std::vector<Event> events;\n    FixedRadiusDisk best{real(p.front()),0};\n \
    \   for(auto a:p){\n        events.clear();\n        std::size_t votes=0;\n  \
    \      for(auto b:p){\n            if(a==b){++votes;continue;}\n            const\
    \ auto d=std::sqrt(static_cast<long double>(squared_distance(a,b)));\n       \
    \     if(d-diam>eps*d)continue;\n            // The center must have angular difference\
    \ at most half from a->b.\n            const auto gap=std::max(0.L,diam-d);\n\
    \            const auto half=std::atan2(std::sqrt(gap*(diam+d)),d)+eps;\n    \
    \        auto l=std::atan2(static_cast<long double>(b.y-a.y),static_cast<long\
    \ double>(b.x-a.x))-half;\n            if(l<0)l+=tau;\n            const auto\
    \ r=l+2*half;\n            events.push_back({l,true});events.push_back({r,false});\n\
    \            events.push_back({l+tau,true});events.push_back({r+tau,false});\n\
    \        }\n        if(votes>best.covered)best={real(a),votes};\n        std::sort(events.begin(),events.end(),[](auto\
    \ a,auto b){\n            return a.angle!=b.angle ? a.angle<b.angle : a.enter>b.enter;\n\
    \        });\n        for(auto [angle,enter]:events){\n            if(!enter){--votes;continue;}\n\
    \            if(++votes>best.covered){\n                best={{a.x+radius*std::cos(angle),a.y+radius*std::sin(angle)},votes};\n\
    \            }\n        }\n    }\n    // Recount the reported witness, allowing\
    \ roundoff after translating the center.\n    const auto scale=std::max({1.L,radius,std::abs(best.center.x),std::abs(best.center.y)});\n\
    \    best.covered=0;\n    for(auto q:p)\n        if(std::hypot(q.x-best.center.x,q.y-best.center.y)<=radius+4*eps*scale)++best.covered;\n\
    \    return best;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/CircleIntersection.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/FixedRadiusDisk.hpp
  requiredBy:
  - tests/daily_geometric_search.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/FixedRadiusDisk.hpp
layout: document
title: "\u56FA\u5B9A\u534A\u5F84\u306E\u5186\u677F\u306B\u5165\u308B\u70B9\u306E\u6700\
  \u5927\u500B\u6570"
---

整数座標の点列と固定半径に対して、その閉円板で覆える入力点の最大個数と、それを達成する中心を数値計算で求める。

## API

- `eez::daily::max_fixed_radius_disk(points,radius)`：`IntPoint` の列を受け取り、`RealPoint` の中心 `center` と整数の個数 `covered` を返す。点がなければ `nullopt`。
- 同じ座標の入力点が複数ある場合も、入力点ごとに数える。半径0を許す。半径が非有限または負なら、点列が空でも `invalid_argument`。
- 各座標は $[-10^9,10^9]$ を使う。範囲は検査しない。角度と中心は `long double` で計算する。
返す個数は、その中心に対して丸めを見込んだ許容値つきの距離比較で数え直した値。境界にごく近い点について、厳密な分類や最適個数は保証しない。

円板の境界上に1点を置き、他の点を含む中心の角度区間を列挙して掃引する。
入力点数 $N\ge2$ で時間 $O(N^2\log N)$、追加領域 $O(N)$。点が0個・1個なら定数時間。半径が $3\cdot10^9$ 以上なら、座標範囲内のどの入力点を中心に選んでも全点が入るため、先頭点を中心として定数時間で返す。

## 使用例

~~~cpp
#include "daily/geometry/FixedRadiusDisk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<IntPoint> p{ {0, 0}, {0, 0}, {5, 0}};
    const auto result = max_fixed_radius_disk(p, 0);
    assert(result && result->covered == 2);
}
~~~
