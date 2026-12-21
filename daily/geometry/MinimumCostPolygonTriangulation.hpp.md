---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PolygonSimplicity.hpp
    title: "\u591A\u89D2\u5F62\u306E\u5358\u7D14\u6027\u5224\u5B9A\u3068\u4EA4\u5DEE\
      \u8FBA"
  - icon: ':warning:'
    path: daily/geometry/SimplePolygon.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u3068\u5185\u5916\u5224\
      \u5B9A"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_minimum_cost_polygon_triangulation.cpp
    title: tests/daily_minimum_cost_polygon_triangulation.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/MinimumCostPolygonTriangulation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MinimumCostPolygonTriangulation.hpp
  bundledCode: "#line 2 \"daily/geometry/MinimumCostPolygonTriangulation.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/geometry/MinimumCostPolygonTriangulation.hpp.html\n\
    #line 2 \"daily/geometry/PolygonSimplicity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonSimplicity.hpp.html\n\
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
    #line 4 \"daily/geometry/PolygonSimplicity.hpp\"\n#include <cstddef>\n#include\
    \ <span>\n\nnamespace eez::daily {\n\nenum class PolygonSimplicityKind { simple,\
    \ too_few_vertices, zero_edge, edge_conflict };\nstruct PolygonSimplicityResult\
    \ {\n    PolygonSimplicityKind kind;\n    std::size_t first=0, second=0;\n};\n\
    \n// No repeated closing vertex. Edge i runs from i to (i+1) mod N.\ninline PolygonSimplicityResult\
    \ polygon_simplicity(std::span<const IntPoint> p) {\n    using K=PolygonSimplicityKind;\n\
    \    const auto n=p.size();\n    if(n<3)return {K::too_few_vertices};\n    for(std::size_t\
    \ i=0;i<n;++i)\n        if(p[i]==p[(i+1)%n])return {K::zero_edge,i,i};\n    for(std::size_t\
    \ i=0;i<n;++i)for(std::size_t j=i+1;j<n;++j){\n        const bool adjacent=j==i+1\
    \ || (i==0 && j==n-1);\n        const auto hit=segment_relation(p[i],p[(i+1)%n],p[j],p[(j+1)%n]);\n\
    \        if (adjacent ? hit!=SegmentRelation::touch : hit!=SegmentRelation::disjoint)\n\
    \            return {K::edge_conflict,i,j};\n    }\n    return {K::simple};\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/SimplePolygon.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html\n\
    #line 6 \"daily/geometry/SimplePolygon.hpp\"\n#include <limits>\n#line 8 \"daily/geometry/SimplePolygon.hpp\"\
    \n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\ninline\
    \ std::int64_t signed_area_twice(std::span<const IntPoint> p) {\n    std::int64_t\
    \ sum = 0;\n    for (std::size_t i = 0, j = p.empty() ? 0 : p.size() - 1; i <\
    \ p.size(); j = i++) {\n        const auto a = p[j], b = p[i];\n        const\
    \ auto v = a.x * b.y - a.y * b.x;\n        if ((v > 0 && sum > std::numeric_limits<std::int64_t>::max()\
    \ - v) ||\n            (v < 0 && sum < std::numeric_limits<std::int64_t>::min()\
    \ - v))\n            throw std::overflow_error(\"polygon signed area prefix overflows\"\
    );\n        sum += v;\n    }\n    return sum;\n}\n\nenum class PolygonLocation\
    \ { outside, boundary, inside };\ninline PolygonLocation polygon_location(std::span<const\
    \ IntPoint> p, IntPoint q) {\n    bool inside = false;\n    for (std::size_t i\
    \ = 0, j = p.empty() ? 0 : p.size() - 1; i < p.size(); j = i++) {\n        auto\
    \ a = p[j], b = p[i];\n        if (on_segment(a, b, q)) return PolygonLocation::boundary;\n\
    \        if (a.y > b.y) std::swap(a, b);\n        if (a.y <= q.y && q.y < b.y\
    \ && cross(a, b, q) > 0) inside = !inside;\n    }\n    return inside ? PolygonLocation::inside\
    \ : PolygonLocation::outside;\n}\n\n} // namespace eez::daily\n#line 6 \"daily/geometry/MinimumCostPolygonTriangulation.hpp\"\
    \n#include <array>\n#line 10 \"daily/geometry/MinimumCostPolygonTriangulation.hpp\"\
    \n#include <optional>\n#line 14 \"daily/geometry/MinimumCostPolygonTriangulation.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily {\n\nstruct MinimumCostPolygonTriangulation\
    \ {\n    std::int64_t cost;\n    std::vector<std::array<std::size_t,3>> triangles;\n\
    \    std::vector<std::pair<std::size_t,std::size_t>> diagonals;\n};\n\n// cost(i,j)\
    \ gives the cost of a valid interior diagonal, or nullopt to forbid it.\ntemplate<class\
    \ Cost>\nstd::optional<MinimumCostPolygonTriangulation>\nminimum_cost_polygon_triangulation(std::span<const\
    \ IntPoint> p,Cost cost) {\n    using Id=std::size_t;\n    using I=std::int64_t;\n\
    \    constexpr I inf=std::numeric_limits<I>::max(),limit=1000000000000LL;\n  \
    \  const Id n=p.size();\n    if (n>9000000) throw std::length_error(\"weighted\
    \ polygon triangulation length limit\");\n    for (const auto a:p) {\n       \
    \ constexpr I bound=500000000;\n        if (a.x < -bound || a.x > bound || a.y\
    \ < -bound || a.y > bound)\n            throw std::invalid_argument(\"weighted\
    \ polygon triangulation coordinate outside [-5e8,5e8]\");\n    }\n    if (polygon_simplicity(p).kind!=PolygonSimplicityKind::simple)\n\
    \        throw std::invalid_argument(\"weighted polygon triangulation needs a\
    \ simple polygon\");\n    const Id corner=static_cast<Id>(std::min_element(p.begin(),p.end())-p.begin());\n\
    \    const bool ccw=cross(p[corner ? corner-1 : n-1],p[corner],p[(corner+1)%n])>0;\n\
    \n    std::vector<IntPoint> scaled;\n    scaled.reserve(n);\n    for (const auto\
    \ a:p) scaled.push_back({2*a.x,2*a.y});\n    const auto valid=[&](Id i,Id j) {\n\
    \        for (Id k=0;k<n;++k) {\n            const Id l=(k+1)%n;\n           \
    \ const auto x=segment_relation(p[i],p[j],p[k],p[l]);\n            if (x==SegmentRelation::disjoint)\
    \ continue;\n            if (x==SegmentRelation::touch && (i==k || i==l || j==k\
    \ || j==l)) continue;\n            return false;\n        }\n        return polygon_location(scaled,{p[i].x+p[j].x,p[i].y+p[j].y})==PolygonLocation::inside;\n\
    \    };\n\n    std::vector<I> weights,dp;\n    std::vector<std::uint32_t> split;\n\
    \    if (n>dp.max_size()/n || n>split.max_size()/n)\n        throw std::length_error(\"\
    weighted polygon triangulation table too large\");\n    const auto id=[&](Id i,Id\
    \ j) {return i*n+j;};\n    weights.resize(n*n,inf);\n    dp.resize(n*n,inf);\n\
    \    split.resize(n*n);\n    for (Id i=0;i<n;++i) for (Id j=i+1;j<n;++j) {\n \
    \       if (j==i+1 || (i==0 && j==n-1)) weights[id(i,j)]=0;\n        else if (valid(i,j))\
    \ {\n            const std::optional<I> w=cost(i,j);\n            if (!w) continue;\n\
    \            if (*w < -limit || *w > limit)\n                throw std::invalid_argument(\"\
    weighted polygon triangulation cost outside [-1e12,1e12]\");\n            weights[id(i,j)]=*w;\n\
    \        }\n    }\n    for (Id i=0;i+1<n;++i) dp[id(i,i+1)]=0;\n    for (Id len=2;len<n;++len)\
    \ for (Id l=0;l+len<n;++l) {\n        const Id r=l+len,at=id(l,r);\n        if\
    \ (weights[at]==inf) continue;\n        for (Id k=l+1;k<r;++k) {\n           \
    \ const I a=dp[id(l,k)],b=dp[id(k,r)];\n            if (a==inf || b==inf) continue;\n\
    \            const auto z=cross(p[l],p[k],p[r]);\n            if (ccw ? z<=0 :\
    \ z>=0) continue;\n            const I v=a+b+weights[at];\n            if (v<dp[at])\
    \ {\n                dp[at]=v;\n                split[at]=static_cast<std::uint32_t>(k);\n\
    \            }\n        }\n    }\n    if (dp[id(0,n-1)]==inf) return std::nullopt;\n\
    \    MinimumCostPolygonTriangulation out{dp[id(0,n-1)],{},{}};\n    std::vector<std::pair<Id,Id>>\
    \ stack{ {0,n-1} };\n    while (!stack.empty()) {\n        const auto [l,r]=stack.back();\n\
    \        stack.pop_back();\n        if (r==l+1) continue;\n        const Id k=split[id(l,r)];\n\
    \        if (!(l==0 && r==n-1)) out.diagonals.emplace_back(l,r);\n        out.triangles.push_back(ccw\
    \ ? std::array{l,k,r} : std::array{l,r,k});\n        stack.emplace_back(l,k);\n\
    \        stack.emplace_back(k,r);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MinimumCostPolygonTriangulation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/MinimumCostPolygonTriangulation.hpp.html\n\
    #include \"PolygonSimplicity.hpp\"\n#include \"SimplePolygon.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct MinimumCostPolygonTriangulation\
    \ {\n    std::int64_t cost;\n    std::vector<std::array<std::size_t,3>> triangles;\n\
    \    std::vector<std::pair<std::size_t,std::size_t>> diagonals;\n};\n\n// cost(i,j)\
    \ gives the cost of a valid interior diagonal, or nullopt to forbid it.\ntemplate<class\
    \ Cost>\nstd::optional<MinimumCostPolygonTriangulation>\nminimum_cost_polygon_triangulation(std::span<const\
    \ IntPoint> p,Cost cost) {\n    using Id=std::size_t;\n    using I=std::int64_t;\n\
    \    constexpr I inf=std::numeric_limits<I>::max(),limit=1000000000000LL;\n  \
    \  const Id n=p.size();\n    if (n>9000000) throw std::length_error(\"weighted\
    \ polygon triangulation length limit\");\n    for (const auto a:p) {\n       \
    \ constexpr I bound=500000000;\n        if (a.x < -bound || a.x > bound || a.y\
    \ < -bound || a.y > bound)\n            throw std::invalid_argument(\"weighted\
    \ polygon triangulation coordinate outside [-5e8,5e8]\");\n    }\n    if (polygon_simplicity(p).kind!=PolygonSimplicityKind::simple)\n\
    \        throw std::invalid_argument(\"weighted polygon triangulation needs a\
    \ simple polygon\");\n    const Id corner=static_cast<Id>(std::min_element(p.begin(),p.end())-p.begin());\n\
    \    const bool ccw=cross(p[corner ? corner-1 : n-1],p[corner],p[(corner+1)%n])>0;\n\
    \n    std::vector<IntPoint> scaled;\n    scaled.reserve(n);\n    for (const auto\
    \ a:p) scaled.push_back({2*a.x,2*a.y});\n    const auto valid=[&](Id i,Id j) {\n\
    \        for (Id k=0;k<n;++k) {\n            const Id l=(k+1)%n;\n           \
    \ const auto x=segment_relation(p[i],p[j],p[k],p[l]);\n            if (x==SegmentRelation::disjoint)\
    \ continue;\n            if (x==SegmentRelation::touch && (i==k || i==l || j==k\
    \ || j==l)) continue;\n            return false;\n        }\n        return polygon_location(scaled,{p[i].x+p[j].x,p[i].y+p[j].y})==PolygonLocation::inside;\n\
    \    };\n\n    std::vector<I> weights,dp;\n    std::vector<std::uint32_t> split;\n\
    \    if (n>dp.max_size()/n || n>split.max_size()/n)\n        throw std::length_error(\"\
    weighted polygon triangulation table too large\");\n    const auto id=[&](Id i,Id\
    \ j) {return i*n+j;};\n    weights.resize(n*n,inf);\n    dp.resize(n*n,inf);\n\
    \    split.resize(n*n);\n    for (Id i=0;i<n;++i) for (Id j=i+1;j<n;++j) {\n \
    \       if (j==i+1 || (i==0 && j==n-1)) weights[id(i,j)]=0;\n        else if (valid(i,j))\
    \ {\n            const std::optional<I> w=cost(i,j);\n            if (!w) continue;\n\
    \            if (*w < -limit || *w > limit)\n                throw std::invalid_argument(\"\
    weighted polygon triangulation cost outside [-1e12,1e12]\");\n            weights[id(i,j)]=*w;\n\
    \        }\n    }\n    for (Id i=0;i+1<n;++i) dp[id(i,i+1)]=0;\n    for (Id len=2;len<n;++len)\
    \ for (Id l=0;l+len<n;++l) {\n        const Id r=l+len,at=id(l,r);\n        if\
    \ (weights[at]==inf) continue;\n        for (Id k=l+1;k<r;++k) {\n           \
    \ const I a=dp[id(l,k)],b=dp[id(k,r)];\n            if (a==inf || b==inf) continue;\n\
    \            const auto z=cross(p[l],p[k],p[r]);\n            if (ccw ? z<=0 :\
    \ z>=0) continue;\n            const I v=a+b+weights[at];\n            if (v<dp[at])\
    \ {\n                dp[at]=v;\n                split[at]=static_cast<std::uint32_t>(k);\n\
    \            }\n        }\n    }\n    if (dp[id(0,n-1)]==inf) return std::nullopt;\n\
    \    MinimumCostPolygonTriangulation out{dp[id(0,n-1)],{},{}};\n    std::vector<std::pair<Id,Id>>\
    \ stack{ {0,n-1} };\n    while (!stack.empty()) {\n        const auto [l,r]=stack.back();\n\
    \        stack.pop_back();\n        if (r==l+1) continue;\n        const Id k=split[id(l,r)];\n\
    \        if (!(l==0 && r==n-1)) out.diagonals.emplace_back(l,r);\n        out.triangles.push_back(ccw\
    \ ? std::array{l,k,r} : std::array{l,r,k});\n        stack.emplace_back(l,k);\n\
    \        stack.emplace_back(k,r);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/geometry/PolygonSimplicity.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/SimplePolygon.hpp
  isVerificationFile: false
  path: daily/geometry/MinimumCostPolygonTriangulation.hpp
  requiredBy:
  - tests/daily_minimum_cost_polygon_triangulation.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/MinimumCostPolygonTriangulation.hpp
layout: document
title: "\u5BFE\u89D2\u7DDA\u306E\u8CBB\u7528\u3068\u7981\u6B62\u6761\u4EF6\u304C\u3042\
  \u308B\u6700\u9069\u4E09\u89D2\u5F62\u5206\u5272"
---

## 問題

整数頂点の単純多角形と、各対角線を使う費用・可否に対して、元の頂点だけを使って正の面積の三角形に分割する。
使用する対角線の費用の総和が最小となる分割を求める。

## API

- `eez::daily::minimum_cost_polygon_triangulation(polygon,cost)`：穴のない単純多角形を周回順に渡す。時計回り・反時計回りとも可で、周上の共線点を許す。
- `cost(i,j)`：有効な内部対角線の費用を `optional<int64_t>` で返す。$i<j$。禁止なら `nullopt`。元の境界辺には費用を課さず、関数も呼ばない。
- 返値は最小費用 `cost`、反時計回りの元の頂点番号で表す `triangles` と `diagonals`。条件を満たす分割がなければ `nullopt`。
- 各座標は $[-5\times10^8,5\times10^8]$、費用は $[-10^{12},10^{12}]$。範囲外や単純でない輪郭は `invalid_argument`。頂点数と表領域に上限がある。

~~~cpp
#include "daily/geometry/MinimumCostPolygonTriangulation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {0,0},{2,0},{2,2},{0,2} };
    const auto t=minimum_cost_polygon_triangulation(p,[](std::size_t i,std::size_t) {
        return i==0 ? 7 : -2;
    });
    assert(t && t->cost==-2 && t->diagonals.size()==1);
}
~~~

## 計算量

対角線と境界の交差、および対角線の中点の位置を調べて、使える内部対角線を作る。
境界の連続区間ごとに、その両端を含む三角形を選ぶ区間DPを行う。

頂点数 $N$ に対して時間 $O(N^3)$、領域 $O(N^2)$。費用関数を定数時間とする。
