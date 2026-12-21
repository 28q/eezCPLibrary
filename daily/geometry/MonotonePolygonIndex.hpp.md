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
    path: tests/daily_regions_and_alignment.cpp
    title: tests/daily_regions_and_alignment.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/MonotonePolygonIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MonotonePolygonIndex.hpp
  bundledCode: "#line 2 \"daily/geometry/MonotonePolygonIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/MonotonePolygonIndex.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 8 \"daily/geometry/MonotonePolygonIndex.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily {\n\nclass MonotonePolygonIndex {\n\
    \    std::vector<IntPoint> lower_,upper_;\n\n    static int relative(const std::vector<IntPoint>&\
    \ chain,IntPoint q){\n        const auto it=std::lower_bound(chain.begin(),chain.end(),q.x,[](IntPoint\
    \ p,auto x){return p.x<x;});\n        if(it->x==q.x){\n            auto last=std::upper_bound(it,chain.end(),q.x,[](auto\
    \ x,IntPoint p){return x<p.x;})-1;\n            if(q.y<std::min(it->y,last->y))return\
    \ -1;\n            if(q.y>std::max(it->y,last->y))return 1;\n            return\
    \ 0;\n        }\n        return orientation(*(it-1),*it,q);\n    }\npublic:\n\
    \    // Simple x-monotone polygon, with vertical edges allowed on either chain.\n\
    \    explicit MonotonePolygonIndex(std::span<const IntPoint> polygon){\n     \
    \   auto n=polygon.size();\n        if(n<3)throw std::invalid_argument(\"too few\
    \ monotone polygon vertices\");\n        auto area=signed_area_twice(polygon);\n\
    \        if(area==0)throw std::invalid_argument(\"zero monotone polygon area\"\
    );\n        const auto l=static_cast<std::size_t>(std::min_element(polygon.begin(),polygon.end())-polygon.begin());\n\
    \        auto r=l;\n        for(std::size_t i=0;i<n;++i)\n            if(polygon[i].x>polygon[r].x||(polygon[i].x==polygon[r].x&&polygon[i].y<polygon[r].y))r=i;\n\
    \        const auto build=[&](std::vector<IntPoint>& a,bool forward){\n      \
    \      auto i=l;\n            a.push_back(polygon[i]);\n            while(i!=r){\n\
    \                i=forward?(i+1)%n:i?i-1:n-1;\n                if(a.back().x>polygon[i].x||a.back()==polygon[i])\n\
    \                    throw std::invalid_argument(\"polygon chains must advance\
    \ in x\");\n                a.push_back(polygon[i]);\n            }\n        };\n\
    \        build(lower_,area>0);build(upper_,area<0);\n    }\n    PolygonLocation\
    \ locate(IntPoint q)const{\n        if(q.x<lower_.front().x||q.x>lower_.back().x)return\
    \ PolygonLocation::outside;\n        auto l=relative(lower_,q),u=relative(upper_,q);\n\
    \        if(l<0||u>0)return PolygonLocation::outside;\n        if(l==0||u==0)return\
    \ PolygonLocation::boundary;\n        return PolygonLocation::inside;\n    }\n\
    };\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MonotonePolygonIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/MonotonePolygonIndex.hpp.html\n\
    #include \"SimplePolygon.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    class MonotonePolygonIndex {\n    std::vector<IntPoint> lower_,upper_;\n\n   \
    \ static int relative(const std::vector<IntPoint>& chain,IntPoint q){\n      \
    \  const auto it=std::lower_bound(chain.begin(),chain.end(),q.x,[](IntPoint p,auto\
    \ x){return p.x<x;});\n        if(it->x==q.x){\n            auto last=std::upper_bound(it,chain.end(),q.x,[](auto\
    \ x,IntPoint p){return x<p.x;})-1;\n            if(q.y<std::min(it->y,last->y))return\
    \ -1;\n            if(q.y>std::max(it->y,last->y))return 1;\n            return\
    \ 0;\n        }\n        return orientation(*(it-1),*it,q);\n    }\npublic:\n\
    \    // Simple x-monotone polygon, with vertical edges allowed on either chain.\n\
    \    explicit MonotonePolygonIndex(std::span<const IntPoint> polygon){\n     \
    \   auto n=polygon.size();\n        if(n<3)throw std::invalid_argument(\"too few\
    \ monotone polygon vertices\");\n        auto area=signed_area_twice(polygon);\n\
    \        if(area==0)throw std::invalid_argument(\"zero monotone polygon area\"\
    );\n        const auto l=static_cast<std::size_t>(std::min_element(polygon.begin(),polygon.end())-polygon.begin());\n\
    \        auto r=l;\n        for(std::size_t i=0;i<n;++i)\n            if(polygon[i].x>polygon[r].x||(polygon[i].x==polygon[r].x&&polygon[i].y<polygon[r].y))r=i;\n\
    \        const auto build=[&](std::vector<IntPoint>& a,bool forward){\n      \
    \      auto i=l;\n            a.push_back(polygon[i]);\n            while(i!=r){\n\
    \                i=forward?(i+1)%n:i?i-1:n-1;\n                if(a.back().x>polygon[i].x||a.back()==polygon[i])\n\
    \                    throw std::invalid_argument(\"polygon chains must advance\
    \ in x\");\n                a.push_back(polygon[i]);\n            }\n        };\n\
    \        build(lower_,area>0);build(upper_,area<0);\n    }\n    PolygonLocation\
    \ locate(IntPoint q)const{\n        if(q.x<lower_.front().x||q.x>lower_.back().x)return\
    \ PolygonLocation::outside;\n        auto l=relative(lower_,q),u=relative(upper_,q);\n\
    \        if(l<0||u>0)return PolygonLocation::outside;\n        if(l==0||u==0)return\
    \ PolygonLocation::boundary;\n        return PolygonLocation::inside;\n    }\n\
    };\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/SimplePolygon.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/MonotonePolygonIndex.hpp
  requiredBy:
  - tests/daily_regions_and_alignment.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/MonotonePolygonIndex.hpp
layout: document
title: "x\u5358\u8ABF\u306A\u51F9\u591A\u89D2\u5F62\u306E\u70B9\u5305\u542B\u3092\u4E8C\
  \u5206\u63A2\u7D22"
---

## 問題

$x$ 座標に関して単調な単純多角形と問い合わせ点に対して、その点が内部・境界・外部のどこにあるかを求める。

## API

- `MonotonePolygonIndex(points)`：周回順の多角形を下側と上側の2本の鎖に分けて前処理する。頂点数 $N\ge3$ で、周回向きは任意。頂点不足、面積0、構築中に検出した後戻りや隣接する重複点は `std::invalid_argument`。
- `locate(p)`：`PolygonLocation::inside, boundary, outside` を返す。鉛直辺上の点も境界と判定する。

全頂点と問い合わせ点は `IntPoint`、各座標は $[-10^9,10^9]$ を前提とする（範囲は検査しない）。構築中の靴紐和の部分和が符号付き64ビットに収まらなければ `std::overflow_error`。
穴・自己交差・閉じるための始点の繰り返しを含まない。各鉛直直線と多角形の共通部分が空または一つの閉区間であることを前提とする。構築が成功しても単純性が検証されたことにはならない。
構築時間・領域は $O(N)$、照会時間は $O(\log N)$。

## 適用例

「稜線と谷線で囲まれた、横方向に単調な領域に点が入るかを多数判定する」。
