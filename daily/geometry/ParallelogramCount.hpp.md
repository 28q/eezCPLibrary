---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_plane_and_rook.cpp
    title: tests/daily_plane_and_rook.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ParallelogramCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ParallelogramCount.hpp
  bundledCode: "#line 2 \"daily/geometry/ParallelogramCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ParallelogramCount.hpp.html\n\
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
    #line 5 \"daily/geometry/ParallelogramCount.hpp\"\n#include <cstddef>\n#line 7\
    \ \"daily/geometry/ParallelogramCount.hpp\"\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\n\
    namespace eez::daily {\n\ninline std::uint64_t count_nondegenerate_parallelograms(std::span<const\
    \ IntPoint> points) {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    std::vector<IntPoint> p(points.begin(),points.end());\n    std::sort(p.begin(),p.end());\n\
    \    p.erase(std::unique(p.begin(),p.end()),p.end());\n    struct Diagonal { I\
    \ sx,sy,dx,dy; };\n    std::vector<Diagonal> d;\n    for(std::size_t i=0;i<p.size();++i)for(std::size_t\
    \ j=i+1;j<p.size();++j){\n        auto a=p[i],b=p[j];\n        auto x=b.x-a.x,y=b.y-a.y;\n\
    \        // Sorting the endpoints already makes (x,y) lexicographically positive.\n\
    \        auto g=std::gcd(x,y);\n        d.push_back({a.x+b.x,a.y+b.y,x/g,y/g});\n\
    \    }\n    std::sort(d.begin(),d.end(),[](auto a,auto b) {\n        return std::tie(a.sx,a.sy,a.dx,a.dy)<std::tie(b.sx,b.sy,b.dx,b.dy);\n\
    \    });\n    U ans=0;\n    for(std::size_t i=0,start=0,run=0;i<d.size();++i)\
    \ {\n        if(i==0||d[i].sx!=d[i-1].sx||d[i].sy!=d[i-1].sy)start=run=i;\n  \
    \      else if(d[i].dx!=d[i-1].dx||d[i].dy!=d[i-1].dy)run=i;\n        const U\
    \ add=run-start;\n        if(add>std::numeric_limits<U>::max()-ans)\n        \
    \    throw std::overflow_error(\"parallelogram count\");\n        ans+=add;\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ParallelogramCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ParallelogramCount.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ninline std::uint64_t count_nondegenerate_parallelograms(std::span<const IntPoint>\
    \ points) {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n    std::vector<IntPoint>\
    \ p(points.begin(),points.end());\n    std::sort(p.begin(),p.end());\n    p.erase(std::unique(p.begin(),p.end()),p.end());\n\
    \    struct Diagonal { I sx,sy,dx,dy; };\n    std::vector<Diagonal> d;\n    for(std::size_t\
    \ i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j){\n        auto a=p[i],b=p[j];\n\
    \        auto x=b.x-a.x,y=b.y-a.y;\n        // Sorting the endpoints already makes\
    \ (x,y) lexicographically positive.\n        auto g=std::gcd(x,y);\n        d.push_back({a.x+b.x,a.y+b.y,x/g,y/g});\n\
    \    }\n    std::sort(d.begin(),d.end(),[](auto a,auto b) {\n        return std::tie(a.sx,a.sy,a.dx,a.dy)<std::tie(b.sx,b.sy,b.dx,b.dy);\n\
    \    });\n    U ans=0;\n    for(std::size_t i=0,start=0,run=0;i<d.size();++i)\
    \ {\n        if(i==0||d[i].sx!=d[i-1].sx||d[i].sy!=d[i-1].sy)start=run=i;\n  \
    \      else if(d[i].dx!=d[i-1].dx||d[i].dy!=d[i-1].dy)run=i;\n        const U\
    \ add=run-start;\n        if(add>std::numeric_limits<U>::max()-ans)\n        \
    \    throw std::overflow_error(\"parallelogram count\");\n        ans+=add;\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/ParallelogramCount.hpp
  requiredBy:
  - tests/daily_plane_and_rook.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/ParallelogramCount.hpp
layout: document
title: "\u70B9\u96C6\u5408\u306E\u975E\u9000\u5316\u306A\u5E73\u884C\u56DB\u8FBA\u5F62\
  \u306E\u500B\u6570"
---

整数座標の点集合に対して、4点を頂点とする面積が正の平行四辺形の個数を求める。

## API

- `count_nondegenerate_parallelograms(points)`：`span<const IntPoint>` を渡す。頂点の4座標の集合を1つとして数え、符号なし64ビットで返す。
- `IntPoint` 座標は $[-10^9,10^9]$。座標範囲は前提で、検査しない。同座標の入力は1点にまとめる。個数が型に収まらなければ `std::overflow_error`。

中点の座標を2倍して整数のまま比較し、中点が一致して方向が異なる対角線の組を数える。正方形や長方形も含むが、4点が1直線上に並ぶ場合は数えない。異なる点座標の数を $N$、入力長を $M$ として、時間 $O(M\log M+N^2\log N)$、領域 $O(M+N^2)$。

入力長 $1$ 以下なら定数時間。異なる点が $1$ 個なら二重ループの費用は入力の整列に含まれる。

## 適用例

「格子点の集合から4点を選び、面積が0でない平行四辺形を作る方法を数える」。
