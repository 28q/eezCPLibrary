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
    path: benchmarks/triangulated_polygon_path.cpp
    title: benchmarks/triangulated_polygon_path.cpp
  - icon: ':warning:'
    path: fast/geometry/TriangulatedPolygonPath.hpp
    title: "\u4E09\u89D2\u5F62\u5206\u5272\u3092\u4F7F\u3046\u5358\u7D14\u591A\u89D2\
      \u5F62\u5185\u306E\u6700\u77ED\u7D4C\u8DEF"
  - icon: ':warning:'
    path: tests/daily_solid_and_visibility.cpp
    title: tests/daily_solid_and_visibility.cpp
  - icon: ':warning:'
    path: tests/triangulated_polygon_path.cpp
    title: tests/triangulated_polygon_path.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PolygonVisibilityPath.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonVisibilityPath.hpp
  bundledCode: "#line 2 \"daily/geometry/PolygonVisibilityPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonVisibilityPath.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 5 \"daily/geometry/PolygonVisibilityPath.hpp\"\
    \n#include <cmath>\n#line 8 \"daily/geometry/PolygonVisibilityPath.hpp\"\n#include\
    \ <optional>\n#line 11 \"daily/geometry/PolygonVisibilityPath.hpp\"\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct PolygonVisibilityPath {\n    long\
    \ double length;\n    std::vector<IntPoint> points;\n};\n\n// Closed simple polygon,\
    \ including travel along its boundary.\ninline std::optional<PolygonVisibilityPath>\
    \ shortest_path_in_simple_polygon(\n    std::span<const IntPoint> polygon,IntPoint\
    \ start,IntPoint goal){\n    auto n=polygon.size();\n    if(n<3)throw std::invalid_argument(\"\
    fewer than three polygon vertices\");\n    auto area=signed_area_twice(polygon);\n\
    \    if(area==0)throw std::invalid_argument(\"zero visibility polygon area\");\n\
    \    if(polygon_location(polygon,start)==PolygonLocation::outside||\n       polygon_location(polygon,goal)==PolygonLocation::outside)return\
    \ std::nullopt;\n    if(start==goal)return PolygonVisibilityPath{0,{start}};\n\
    \    std::vector<IntPoint> p(polygon.begin(),polygon.end());\n    if(area<0)std::reverse(p.begin(),p.end());\n\
    \    for(std::size_t i=0;i<n;++i)\n        if(p[i]==p[(i+1)%n])throw std::invalid_argument(\"\
    zero visibility polygon edge\");\n    const auto insert=[&](IntPoint x){\n   \
    \     auto it=std::find(p.begin(),p.end(),x);\n        if(it!=p.end())return static_cast<std::size_t>(it-p.begin());\n\
    \        p.push_back(x);return p.size()-1;\n    };\n    const auto src=insert(start),dst=insert(goal);\n\
    \    const auto wedge=[&](IntPoint prev,IntPoint v,IntPoint next,IntPoint x){\n\
    \        const bool l=cross(prev,v,x)>=0,r=cross(v,next,x)>=0;\n        return\
    \ cross(prev,v,next)<0 ? (l||r) : (l&&r);\n    };\n    const auto visible=[&](IntPoint\
    \ a,IntPoint b){\n        for(std::size_t i=0;i<n;++i){\n            auto u=p[i],v=p[(i+1)%n],w=p[(i+n-1)%n];\n\
    \            if(segment_relation(a,b,u,v)==SegmentRelation::proper_cross)return\
    \ false;\n            if(on_segment(a,b,u)&&(!wedge(w,u,v,a)||!wedge(w,u,v,b)))return\
    \ false;\n            if(a!=u&&a!=v&&on_segment(u,v,a)&&cross(u,v,b)<0)return\
    \ false;\n            if(b!=u&&b!=v&&on_segment(u,v,b)&&cross(u,v,a)<0)return\
    \ false;\n        }\n        return true;\n    };\n    const auto total=p.size();\n\
    \    const auto infinity=std::numeric_limits<long double>::infinity();\n    std::vector<long\
    \ double> d(total,infinity);\n    std::vector<std::size_t> prev(total,total);\n\
    \    std::vector<bool> done(total);\n    d[src]=0;\n    for(std::size_t it=0;it<total;++it){\n\
    \        auto u=total;\n        for(std::size_t j=0;j<total;++j)if(!done[j]&&(u==total||d[j]<d[u]))u=j;\n\
    \        if(u==total||d[u]==infinity||u==dst)break;\n        done[u]=true;\n \
    \       for(std::size_t v=0;v<total;++v)if(!done[v]){\n            auto value=d[u]+std::hypot(static_cast<long\
    \ double>(p[u].x-p[v].x),\n                                      static_cast<long\
    \ double>(p[u].y-p[v].y));\n            if(value<d[v]&&visible(p[u],p[v])){d[v]=value;prev[v]=u;}\n\
    \        }\n    }\n    if(d[dst]==infinity)return std::nullopt;\n    PolygonVisibilityPath\
    \ out{d[dst],{}};\n    for(auto v=dst;v!=total;v=prev[v])out.points.push_back(p[v]);\n\
    \    std::reverse(out.points.begin(),out.points.end());\n    return out;\n}\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonVisibilityPath.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PolygonVisibilityPath.hpp.html\n\
    #include \"SimplePolygon.hpp\"\n#include <algorithm>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct PolygonVisibilityPath\
    \ {\n    long double length;\n    std::vector<IntPoint> points;\n};\n\n// Closed\
    \ simple polygon, including travel along its boundary.\ninline std::optional<PolygonVisibilityPath>\
    \ shortest_path_in_simple_polygon(\n    std::span<const IntPoint> polygon,IntPoint\
    \ start,IntPoint goal){\n    auto n=polygon.size();\n    if(n<3)throw std::invalid_argument(\"\
    fewer than three polygon vertices\");\n    auto area=signed_area_twice(polygon);\n\
    \    if(area==0)throw std::invalid_argument(\"zero visibility polygon area\");\n\
    \    if(polygon_location(polygon,start)==PolygonLocation::outside||\n       polygon_location(polygon,goal)==PolygonLocation::outside)return\
    \ std::nullopt;\n    if(start==goal)return PolygonVisibilityPath{0,{start}};\n\
    \    std::vector<IntPoint> p(polygon.begin(),polygon.end());\n    if(area<0)std::reverse(p.begin(),p.end());\n\
    \    for(std::size_t i=0;i<n;++i)\n        if(p[i]==p[(i+1)%n])throw std::invalid_argument(\"\
    zero visibility polygon edge\");\n    const auto insert=[&](IntPoint x){\n   \
    \     auto it=std::find(p.begin(),p.end(),x);\n        if(it!=p.end())return static_cast<std::size_t>(it-p.begin());\n\
    \        p.push_back(x);return p.size()-1;\n    };\n    const auto src=insert(start),dst=insert(goal);\n\
    \    const auto wedge=[&](IntPoint prev,IntPoint v,IntPoint next,IntPoint x){\n\
    \        const bool l=cross(prev,v,x)>=0,r=cross(v,next,x)>=0;\n        return\
    \ cross(prev,v,next)<0 ? (l||r) : (l&&r);\n    };\n    const auto visible=[&](IntPoint\
    \ a,IntPoint b){\n        for(std::size_t i=0;i<n;++i){\n            auto u=p[i],v=p[(i+1)%n],w=p[(i+n-1)%n];\n\
    \            if(segment_relation(a,b,u,v)==SegmentRelation::proper_cross)return\
    \ false;\n            if(on_segment(a,b,u)&&(!wedge(w,u,v,a)||!wedge(w,u,v,b)))return\
    \ false;\n            if(a!=u&&a!=v&&on_segment(u,v,a)&&cross(u,v,b)<0)return\
    \ false;\n            if(b!=u&&b!=v&&on_segment(u,v,b)&&cross(u,v,a)<0)return\
    \ false;\n        }\n        return true;\n    };\n    const auto total=p.size();\n\
    \    const auto infinity=std::numeric_limits<long double>::infinity();\n    std::vector<long\
    \ double> d(total,infinity);\n    std::vector<std::size_t> prev(total,total);\n\
    \    std::vector<bool> done(total);\n    d[src]=0;\n    for(std::size_t it=0;it<total;++it){\n\
    \        auto u=total;\n        for(std::size_t j=0;j<total;++j)if(!done[j]&&(u==total||d[j]<d[u]))u=j;\n\
    \        if(u==total||d[u]==infinity||u==dst)break;\n        done[u]=true;\n \
    \       for(std::size_t v=0;v<total;++v)if(!done[v]){\n            auto value=d[u]+std::hypot(static_cast<long\
    \ double>(p[u].x-p[v].x),\n                                      static_cast<long\
    \ double>(p[u].y-p[v].y));\n            if(value<d[v]&&visible(p[u],p[v])){d[v]=value;prev[v]=u;}\n\
    \        }\n    }\n    if(d[dst]==infinity)return std::nullopt;\n    PolygonVisibilityPath\
    \ out{d[dst],{}};\n    for(auto v=dst;v!=total;v=prev[v])out.points.push_back(p[v]);\n\
    \    std::reverse(out.points.begin(),out.points.end());\n    return out;\n}\n\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/SimplePolygon.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/PolygonVisibilityPath.hpp
  requiredBy:
  - tests/triangulated_polygon_path.cpp
  - tests/daily_solid_and_visibility.cpp
  - fast/geometry/TriangulatedPolygonPath.hpp
  - benchmarks/triangulated_polygon_path.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PolygonVisibilityPath.hpp
layout: document
title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u5185\u90E8\u3092\u901A\u308B2\u70B9\u9593\
  \u6700\u77ED\u8DEF"
---

穴のない単純多角形と2点に対して、多角形の内部または境界だけを通る最短経路を求める。

## API

- `shortest_path_in_simple_polygon(polygon,start,goal)`：`length` に経路長、`points` に始点・曲がる頂点・終点の列を返す。端点が外部なら `nullopt`。始点と終点が多角形内または境界上で同じなら、長さ0とその点1個を返す。
- 多角形は向きがどちらでもよい周回順。閉じるために始点を繰り返さない。単純性と座標範囲は呼び出し側の前提で、検査しない。
  頂点数3未満と符号付き面積0は `std::invalid_argument`。通常の探索に進む場合は長さ0の辺も拒否する。

入力の `IntPoint` 座標は $[-10^9,10^9]$。靴紐和の途中値は符号付き64ビットに収まること。
可視性は整数で判定するが、経路長の比較・出力は `long double`。
頂点間の可視性を必要になったときに判定して密な Dijkstra 法を行う。時間 $O(N^3)$、領域 $O(N)$。

## 適用例

「凹形の敷地から外に出ずに、入口から出口までを結ぶ最短の折れ線を求める」。
