---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_mesh_and_incidence.cpp
    title: tests/daily_mesh_and_incidence.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/MaximumCollinearPoints.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MaximumCollinearPoints.hpp
  bundledCode: "#line 2 \"daily/geometry/MaximumCollinearPoints.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/MaximumCollinearPoints.hpp.html\n\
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
    #line 5 \"daily/geometry/MaximumCollinearPoints.hpp\"\n#include <cstddef>\n#line\
    \ 7 \"daily/geometry/MaximumCollinearPoints.hpp\"\n#include <numeric>\n#include\
    \ <optional>\n#include <span>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct CollinearPointChoice {\n    std::vector<std::size_t>\
    \ indices;\n    std::optional<std::pair<std::size_t,std::size_t>> line;\n};\n\n\
    // Multiplicity counts; line is empty when the result has at most one distinct\
    \ coordinate.\ninline CollinearPointChoice maximum_collinear_points(std::span<const\
    \ IntPoint> p){\n    using Id=std::size_t;\n    const Id n=p.size();\n    if(!n)return\
    \ {};\n    Id best=0,best_a=0,best_b=n;\n    using Entry=std::tuple<std::int64_t,std::int64_t,Id>;\n\
    \    std::vector<Entry> direction;\n    direction.reserve(n-1);\n    for(Id i=0;i<n;++i){\n\
    \        direction.clear();\n        Id repeated=0;\n        for(Id j=0;j<n;++j){\n\
    \            auto dx=p[j].x-p[i].x,dy=p[j].y-p[i].y;\n            if(!dx&&!dy){++repeated;continue;}\n\
    \            auto g=std::gcd(dx,dy);\n            if(dx<0||(!dx&&dy<0))g=-g;\n\
    \            direction.emplace_back(dx/g,dy/g,j);\n        }\n        if(repeated>best){best=repeated;best_a=i;best_b=n;}\n\
    \        std::sort(direction.begin(),direction.end());\n        for(Id j=0;j<direction.size();){\n\
    \            auto [dx,dy,k]=direction[j];\n            Id b=j++;\n           \
    \ while(j<direction.size()&&std::get<0>(direction[j])==dx&&std::get<1>(direction[j])==dy)++j;\n\
    \            if(j-b+repeated>best){best=j-b+repeated;best_a=i;best_b=k;}\n   \
    \     }\n    }\n    CollinearPointChoice out;\n    if(best_b!=n)out.line={best_a,best_b};\n\
    \    out.indices.reserve(best);\n    for(Id i=0;i<n;++i){\n        if(best_b==n?p[i]==p[best_a]:cross(p[best_a],p[best_b],p[i])==0)out.indices.push_back(i);\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MaximumCollinearPoints.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/MaximumCollinearPoints.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <numeric>\n#include <optional>\n#include <span>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    struct CollinearPointChoice {\n    std::vector<std::size_t> indices;\n    std::optional<std::pair<std::size_t,std::size_t>>\
    \ line;\n};\n\n// Multiplicity counts; line is empty when the result has at most\
    \ one distinct coordinate.\ninline CollinearPointChoice maximum_collinear_points(std::span<const\
    \ IntPoint> p){\n    using Id=std::size_t;\n    const Id n=p.size();\n    if(!n)return\
    \ {};\n    Id best=0,best_a=0,best_b=n;\n    using Entry=std::tuple<std::int64_t,std::int64_t,Id>;\n\
    \    std::vector<Entry> direction;\n    direction.reserve(n-1);\n    for(Id i=0;i<n;++i){\n\
    \        direction.clear();\n        Id repeated=0;\n        for(Id j=0;j<n;++j){\n\
    \            auto dx=p[j].x-p[i].x,dy=p[j].y-p[i].y;\n            if(!dx&&!dy){++repeated;continue;}\n\
    \            auto g=std::gcd(dx,dy);\n            if(dx<0||(!dx&&dy<0))g=-g;\n\
    \            direction.emplace_back(dx/g,dy/g,j);\n        }\n        if(repeated>best){best=repeated;best_a=i;best_b=n;}\n\
    \        std::sort(direction.begin(),direction.end());\n        for(Id j=0;j<direction.size();){\n\
    \            auto [dx,dy,k]=direction[j];\n            Id b=j++;\n           \
    \ while(j<direction.size()&&std::get<0>(direction[j])==dx&&std::get<1>(direction[j])==dy)++j;\n\
    \            if(j-b+repeated>best){best=j-b+repeated;best_a=i;best_b=k;}\n   \
    \     }\n    }\n    CollinearPointChoice out;\n    if(best_b!=n)out.line={best_a,best_b};\n\
    \    out.indices.reserve(best);\n    for(Id i=0;i<n;++i){\n        if(best_b==n?p[i]==p[best_a]:cross(p[best_a],p[best_b],p[i])==0)out.indices.push_back(i);\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/MaximumCollinearPoints.hpp
  requiredBy:
  - tests/daily_mesh_and_incidence.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/MaximumCollinearPoints.hpp
layout: document
title: "\u6700\u591A\u306E\u70B9\u304C\u4E57\u308B\u76F4\u7DDA\u3068\u5165\u529B\u756A\
  \u53F7"
---

整数座標の点の列に対して、同一直線上に乗る点の最大個数を達成する直線上の全入力番号を求める。点の個数は返された番号列の長さ。

## API

- `maximum_collinear_points(points)`：`span<const IntPoint>` を渡す。
  `indices` は選ばれた点の0始まりの入力番号の昇順列。同座標の複数の入力も別々に数える。
- `line` は同じ直線を指定する座標が異なる2点の入力番号。空入力や全点が同一座標の場合は `line=nullopt`。このときも結果は返り、同一座標だけからなる非空入力なら `indices` に全番号が入る。最適解が複数ならその一つ。

座標は $[-10^9,10^9]$。座標差や外積の範囲を保つための前提で、検査しない。各点からの方向を最大公約数で正規化し、逆向きも同じ方向として数える。
点数 $N$ に対して時間 $O(N^2\log N)$、領域 $O(N)$。

入力サイズが $1$ 以下なら定数時間・領域。

## 適用例

「すべての候補地点のうち、1本の直線に沿って最も多く結べる組を復元する」。
