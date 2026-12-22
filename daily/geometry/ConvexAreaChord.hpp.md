---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_convex_area_chord.cpp
    title: tests/daily_convex_area_chord.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ConvexAreaChord.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexAreaChord.hpp
  bundledCode: "#line 2 \"daily/geometry/ConvexAreaChord.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexAreaChord.hpp.html\n\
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
    #line 5 \"daily/geometry/ConvexAreaChord.hpp\"\n#include <cstddef>\n#line 7 \"\
    daily/geometry/ConvexAreaChord.hpp\"\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\nstruct ConvexAreaChord\
    \ {\n    std::size_t first, last;\n    std::uint64_t area_twice, polygon_area_twice;\n\
    \    std::uint64_t error_whole;\n    std::uint32_t error_numerator, error_denominator;\n\
    };\n\n// Polygon vertices in cyclic order, either orientation, no repeated vertices.\n\
    // Collinear consecutive vertices are allowed; both returned pieces have positive\
    \ area.\ninline std::optional<ConvexAreaChord>\nclosest_convex_area_chord(std::span<const\
    \ IntPoint> polygon, std::uint32_t numerator,\n                         std::uint32_t\
    \ denominator) {\n    using U = std::uint64_t;\n    using Id = std::size_t;\n\
    \    if (!denominator || numerator > denominator)\n        throw std::invalid_argument(\"\
    convex area chord fraction outside [0,1]\");\n    for (const auto p : polygon)\n\
    \        if (p.x < -1000000000LL || p.x > 1000000000LL ||\n            p.y < -1000000000LL\
    \ || p.y > 1000000000LL)\n            throw std::invalid_argument(\"convex area\
    \ chord coordinate outside [-1e9,1e9]\");\n    const Id n = polygon.size();\n\
    \    if (n < 4) return std::nullopt;\n    const auto at = [&](Id i) { return polygon[i<n\
    \ ? i : i-n]; };\n    const auto triangle = [&](Id i,Id j,Id k) -> U {\n     \
    \   const auto c=cross(at(i),at(j),at(k));\n        return c<0 ? U(-c) : U(c);\n\
    \    };\n    U total=0;\n    for (Id i=1; i+1<n; ++i) total+=triangle(0,i,i+1);\n\
    \    if (total < 2) return std::nullopt;\n\n    // Separate the target into integer\
    \ and fractional parts without total*numerator.\n    const U b=denominator, small=(total%b)*numerator;\n\
    \    const U whole=(total/b)*numerator+small/b, frac=small%b;\n    const U threshold=std::clamp(whole+(frac!=0),U(1),total-1);\n\
    \    std::optional<ConvexAreaChord> best;\n    const auto consider = [&](Id i,Id\
    \ j,U a) {\n        if (!a || a==total) return;\n        const std::pair<U,U>\
    \ error = a<=whole ? std::pair{whole-a,frac} :\n            (frac ? std::pair{a-whole-1,b-frac}\
    \ : std::pair{a-whole,U(0)});\n        if (!best || error < std::pair<U,U>{best->error_whole,best->error_numerator})\n\
    \            best=ConvexAreaChord{i,j<n ? j : j-n,a,total,error.first,\n     \
    \                           static_cast<std::uint32_t>(error.second),denominator};\n\
    \    };\n\n    Id j=1;\n    U area=0;\n    for (Id i=0; i<n; ++i) {\n        while\
    \ (j<i+2 || (j+2<i+n && area<threshold)) {\n            area+=triangle(i,j,j+1);\n\
    \            ++j;\n        }\n        consider(i,j,area);\n        if (j>i+2)\
    \ consider(i,j-1,area-triangle(i,j-1,j));\n        area-=triangle(i,i+1,j);\n\
    \    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexAreaChord.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ConvexAreaChord.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n\nnamespace eez::daily {\n\nstruct ConvexAreaChord {\n    std::size_t\
    \ first, last;\n    std::uint64_t area_twice, polygon_area_twice;\n    std::uint64_t\
    \ error_whole;\n    std::uint32_t error_numerator, error_denominator;\n};\n\n\
    // Polygon vertices in cyclic order, either orientation, no repeated vertices.\n\
    // Collinear consecutive vertices are allowed; both returned pieces have positive\
    \ area.\ninline std::optional<ConvexAreaChord>\nclosest_convex_area_chord(std::span<const\
    \ IntPoint> polygon, std::uint32_t numerator,\n                         std::uint32_t\
    \ denominator) {\n    using U = std::uint64_t;\n    using Id = std::size_t;\n\
    \    if (!denominator || numerator > denominator)\n        throw std::invalid_argument(\"\
    convex area chord fraction outside [0,1]\");\n    for (const auto p : polygon)\n\
    \        if (p.x < -1000000000LL || p.x > 1000000000LL ||\n            p.y < -1000000000LL\
    \ || p.y > 1000000000LL)\n            throw std::invalid_argument(\"convex area\
    \ chord coordinate outside [-1e9,1e9]\");\n    const Id n = polygon.size();\n\
    \    if (n < 4) return std::nullopt;\n    const auto at = [&](Id i) { return polygon[i<n\
    \ ? i : i-n]; };\n    const auto triangle = [&](Id i,Id j,Id k) -> U {\n     \
    \   const auto c=cross(at(i),at(j),at(k));\n        return c<0 ? U(-c) : U(c);\n\
    \    };\n    U total=0;\n    for (Id i=1; i+1<n; ++i) total+=triangle(0,i,i+1);\n\
    \    if (total < 2) return std::nullopt;\n\n    // Separate the target into integer\
    \ and fractional parts without total*numerator.\n    const U b=denominator, small=(total%b)*numerator;\n\
    \    const U whole=(total/b)*numerator+small/b, frac=small%b;\n    const U threshold=std::clamp(whole+(frac!=0),U(1),total-1);\n\
    \    std::optional<ConvexAreaChord> best;\n    const auto consider = [&](Id i,Id\
    \ j,U a) {\n        if (!a || a==total) return;\n        const std::pair<U,U>\
    \ error = a<=whole ? std::pair{whole-a,frac} :\n            (frac ? std::pair{a-whole-1,b-frac}\
    \ : std::pair{a-whole,U(0)});\n        if (!best || error < std::pair<U,U>{best->error_whole,best->error_numerator})\n\
    \            best=ConvexAreaChord{i,j<n ? j : j-n,a,total,error.first,\n     \
    \                           static_cast<std::uint32_t>(error.second),denominator};\n\
    \    };\n\n    Id j=1;\n    U area=0;\n    for (Id i=0; i<n; ++i) {\n        while\
    \ (j<i+2 || (j+2<i+n && area<threshold)) {\n            area+=triangle(i,j,j+1);\n\
    \            ++j;\n        }\n        consider(i,j,area);\n        if (j>i+2)\
    \ consider(i,j-1,area-triangle(i,j-1,j));\n        area-=triangle(i,i+1,j);\n\
    \    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/ConvexAreaChord.hpp
  requiredBy:
  - tests/daily_convex_area_chord.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/ConvexAreaChord.hpp
layout: document
title: "\u51F8\u591A\u89D2\u5F62\u306E\u6307\u5B9A\u9762\u7A4D\u6BD4\u306B\u6700\u3082\
  \u8FD1\u3044\u5BFE\u89D2\u7DDA"
---

## 問題

凸多角形の頂点列と比率 $p/q$ に対して、隣り合わない頂点を結ぶ線分で多角形を2つに分ける。
片方の面積が多角形全体の面積の $p/q$ 倍に最も近くなる対角線と、その側を求める。

## API

- `eez::daily::closest_convex_area_chord(polygon,p,q)`：周回順の `IntPoint` 列、$0\le p\le q$、$q>0$ の `uint32_t` を渡す。
- 返値の `first,last` は0始まりの番号。入力順に `first` から `last` まで進む側を選ぶ。必要なら末尾から先頭へ回る。入力を逆向きに並べると「進む側」も反転するため、返値は渡した順序で解釈する。
- `area_twice` と `polygon_area_twice` は選んだ側と全体の面積の2倍。目標との差の2倍は `error_whole + error_numerator / error_denominator` の有理数として返す。`error_denominator=q`、$$0\le\mathrm{error\_numerator}<q$$ で、分数部分は既約とは限らない。
  目標が0または全面積でも、面積0の側は候補に含まれない。同値の選び方は未規定。
- 時計回りと反時計回りに対応し、一直線上の連続頂点を許す。凸・周回順・頂点重複なしは前提で、検査しない。両側が正の面積になる対角線がなければ `nullopt`。
- 各座標は $[-10^9,10^9]$。比率または座標が範囲外なら `invalid_argument`。

~~~cpp
#include "daily/geometry/ConvexAreaChord.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {0,0}, {4,0}, {4,4}, {0,4} };
    const auto v = closest_convex_area_chord(p,1,3);
    assert(v && v->area_twice == 16 && v->polygon_area_twice == 32);
    assert(v->error_whole == 5 && v->error_numerator == 1 && v->error_denominator == 3);
}
~~~

## 計算量

片側の面積が目標以上になる最初の終点と、その直前を調べる。
凸性により終点を進めると面積は非減少、始点を進めると非増加なので、2つの添字を一周ずつ進められる。

頂点数 $N$ に対して時間 $O(N)$、追加空間 $O(1)$。

## 検証問題

- [AtCoder ABC250 F: One Fourth](https://atcoder.jp/contests/abc250/tasks/abc250_f)
