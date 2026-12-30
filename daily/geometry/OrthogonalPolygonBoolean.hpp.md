---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/GridRegionBoundary.hpp
    title: "\u4E8C\u5024\u683C\u5B50\u306E\u9818\u57DF\u5883\u754C\u9589\u8DEF\u30FB\
      \u7A74\u30FB\u659C\u3081\u63A5\u89E6"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_curve_and_box.cpp
    title: tests/daily_curve_and_box.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalPolygonBoolean.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/OrthogonalPolygonBoolean.hpp
  bundledCode: "#line 2 \"daily/geometry/OrthogonalPolygonBoolean.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalPolygonBoolean.hpp.html\n\
    #line 2 \"daily/geometry/GridRegionBoundary.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/GridRegionBoundary.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nusing GridCorner=std::pair<std::size_t,std::size_t>;\
    \ // (row,column), row grows with y\n\n// Contours oriented with occupied cells\
    \ on the left. At diagonal contacts use 4-connectivity.\ninline std::vector<std::vector<GridCorner>>\n\
    grid_region_boundary(const std::vector<std::vector<bool>>& occupied){\n    const\
    \ auto h=occupied.size(), w=occupied.empty()?0:occupied.front().size();\n    constexpr\
    \ auto limit=std::numeric_limits<std::size_t>::max();\n    if(w==limit||h==limit||h+1>limit/(w+1))throw\
    \ std::length_error(\"grid boundary dimensions\");\n    for(const auto& a:occupied)if(a.size()!=w)throw\
    \ std::invalid_argument(\"ragged boundary grid\");\n    if(h==0||w==0)return {};\n\
    \    const auto stride=w+1,n=(h+1)*stride;\n    std::vector<std::uint8_t> out(n),visited(n);\n\
    \    const auto index=[&](std::size_t r,std::size_t c){return r*stride+c;};\n\
    \    for(std::size_t r=0;r<h;++r)for(std::size_t c=0;c<w;++c)if(occupied[r][c]){\n\
    \        if(r==0||!occupied[r-1][c])out[index(r,c)]|=1;\n        if(c+1==w||!occupied[r][c+1])out[index(r,c+1)]|=2;\n\
    \        if(r+1==h||!occupied[r+1][c])out[index(r+1,c+1)]|=4;\n        if(c==0||!occupied[r][c-1])out[index(r+1,c)]|=8;\n\
    \    }\n    const auto advance=[&](std::size_t v,int d){\n        if(d==0)return\
    \ v+1;\n        if(d==1)return v+stride;\n        if(d==2)return v-1;\n      \
    \  return v-stride;\n    };\n    std::vector<std::vector<GridCorner>> answer;\n\
    \    for(std::size_t i=0;i<n;++i)for(int start=0;start<4;++start){\n        const\
    \ auto mask=(1u<<start);\n        if(!(out[i]&mask)||(visited[i]&mask))continue;\n\
    \        auto v=i;int d=start;\n        auto& ring=answer.emplace_back();\n  \
    \      do{\n            ring.emplace_back(v/stride,v%stride);\n            visited[v]|=1u<<d;\n\
    \            v=advance(v,d);\n            for(int turn:{1,0,3}){\n           \
    \     auto k=(d+turn)%4;\n                if(out[v]&(1u<<k)){d=k;break;}\n   \
    \         }\n        }while(v!=i||d!=start);\n    }\n    return answer;\n}\n\n\
    } // namespace eez::daily\n#line 2 \"daily/geometry/IntegerGeometry.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#line 6 \"daily/geometry/IntegerGeometry.hpp\"\
    \n\nnamespace eez::daily {\n\n// Each coordinate must lie in [-10^9, 10^9].\n\
    struct IntPoint {\n    std::int64_t x, y;\n    friend auto operator<=>(const IntPoint&,\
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
    \n} // namespace eez::daily\n#line 9 \"daily/geometry/OrthogonalPolygonBoolean.hpp\"\
    \n#include <span>\n#line 13 \"daily/geometry/OrthogonalPolygonBoolean.hpp\"\n\n\
    namespace eez::daily {\n\nenum class OrthogonalBoolean : unsigned {\n    intersection=8,\
    \ combine=14, difference=2, reverse_difference=4, symmetric_difference=6\n};\n\
    struct OrthogonalBooleanResult {\n    std::uint64_t area=0,perimeter=0;\n    std::vector<std::vector<IntPoint>>\
    \ contours;\n};\n\n// Even/odd fill for each polygon set. Output is regularized:\
    \ isolated edges/points are omitted.\ninline OrthogonalBooleanResult orthogonal_polygon_boolean(\n\
    \    std::span<const std::vector<IntPoint>> a,std::span<const std::vector<IntPoint>>\
    \ b,\n    OrthogonalBoolean operation,std::size_t cell_budget=2'000'000){\n  \
    \  using I=std::int64_t;\n    using U=std::uint64_t;\n    const auto mask=static_cast<unsigned>(operation);\n\
    \    if(mask>15||(mask&1))throw std::invalid_argument(\"unbounded orthogonal boolean\
    \ operation\");\n    struct Vertical{I x,lo,hi;unsigned bit;};\n    std::vector<I>\
    \ xs,ys;\n    std::vector<Vertical> edges;\n    const auto read=[&](auto rings,unsigned\
    \ bit){\n        for(const auto& ring:rings){\n            if(ring.empty())continue;\n\
    \            if(ring.size()<4)throw std::invalid_argument(\"short orthogonal ring\"\
    );\n            auto prev=ring.back();\n            for(auto p:ring){\n      \
    \          if((p.x==prev.x)==(p.y==prev.y))throw std::invalid_argument(\"invalid\
    \ orthogonal edge\");\n                xs.push_back(p.x);ys.push_back(p.y);\n\
    \                if(p.x==prev.x)edges.push_back({p.x,std::min(p.y,prev.y),std::max(p.y,prev.y),bit});\n\
    \                prev=p;\n            }\n        }\n    };\n    read(a,1);read(b,2);\n\
    \    const auto uniq=[](auto& a){std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());};\n\
    \    uniq(xs);uniq(ys);\n    if(xs.size()<2||ys.size()<2)return {};\n    const\
    \ auto w=xs.size()-1,h=ys.size()-1;\n    if(w>cell_budget/h)throw std::length_error(\"\
    orthogonal boolean cell budget\");\n    std::sort(edges.begin(),edges.end(),[](auto\
    \ l,auto r){return l.x<r.x;});\n    std::vector<unsigned> diff(ys.size());\n \
    \   std::vector<std::vector<bool>> grid(h,std::vector<bool>(w));\n    OrthogonalBooleanResult\
    \ out;\n    std::size_t i=0;\n    constexpr auto lim=std::numeric_limits<U>::max();\n\
    \    for(std::size_t c=0;c<w;++c){\n        while(i<edges.size()&&edges[i].x==xs[c]){\n\
    \            const auto e=edges[i++];\n            diff[std::lower_bound(ys.begin(),ys.end(),e.lo)-ys.begin()]^=e.bit;\n\
    \            diff[std::lower_bound(ys.begin(),ys.end(),e.hi)-ys.begin()]^=e.bit;\n\
    \        }\n        const auto dx=U(xs[c+1])-U(xs[c]);\n        unsigned state=0;\n\
    \        for(std::size_t r=0;r<h;++r){\n            state^=diff[r];\n        \
    \    if(!(mask&(1u<<state)))continue;\n            grid[r][c]=true;\n        \
    \    auto dy=U(ys[r+1])-U(ys[r]);\n            if(dy>(lim-out.area)/dx)throw std::overflow_error(\"\
    orthogonal boolean area\");\n            out.area+=dx*dy;\n        }\n    }\n\
    \    const auto distance=[](I a,I b){return U(std::max(a,b))-U(std::min(a,b));};\n\
    \    for(const auto& ring:grid_region_boundary(grid)){\n        auto& q=out.contours.emplace_back();\n\
    \        for(auto [r,c]:ring)q.push_back({xs[c],ys[r]});\n        auto prev=q.back();\n\
    \        for(auto p:q){\n            const U len=p.x==prev.x?distance(p.y,prev.y):distance(p.x,prev.x);\n\
    \            if(len>lim-out.perimeter)throw std::overflow_error(\"orthogonal boolean\
    \ perimeter\");\n            out.perimeter+=len;\n            prev=p;\n      \
    \  }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/OrthogonalPolygonBoolean.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalPolygonBoolean.hpp.html\n\
    #include \"GridRegionBoundary.hpp\"\n#include \"IntegerGeometry.hpp\"\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nenum class OrthogonalBoolean : unsigned {\n    intersection=8,\
    \ combine=14, difference=2, reverse_difference=4, symmetric_difference=6\n};\n\
    struct OrthogonalBooleanResult {\n    std::uint64_t area=0,perimeter=0;\n    std::vector<std::vector<IntPoint>>\
    \ contours;\n};\n\n// Even/odd fill for each polygon set. Output is regularized:\
    \ isolated edges/points are omitted.\ninline OrthogonalBooleanResult orthogonal_polygon_boolean(\n\
    \    std::span<const std::vector<IntPoint>> a,std::span<const std::vector<IntPoint>>\
    \ b,\n    OrthogonalBoolean operation,std::size_t cell_budget=2'000'000){\n  \
    \  using I=std::int64_t;\n    using U=std::uint64_t;\n    const auto mask=static_cast<unsigned>(operation);\n\
    \    if(mask>15||(mask&1))throw std::invalid_argument(\"unbounded orthogonal boolean\
    \ operation\");\n    struct Vertical{I x,lo,hi;unsigned bit;};\n    std::vector<I>\
    \ xs,ys;\n    std::vector<Vertical> edges;\n    const auto read=[&](auto rings,unsigned\
    \ bit){\n        for(const auto& ring:rings){\n            if(ring.empty())continue;\n\
    \            if(ring.size()<4)throw std::invalid_argument(\"short orthogonal ring\"\
    );\n            auto prev=ring.back();\n            for(auto p:ring){\n      \
    \          if((p.x==prev.x)==(p.y==prev.y))throw std::invalid_argument(\"invalid\
    \ orthogonal edge\");\n                xs.push_back(p.x);ys.push_back(p.y);\n\
    \                if(p.x==prev.x)edges.push_back({p.x,std::min(p.y,prev.y),std::max(p.y,prev.y),bit});\n\
    \                prev=p;\n            }\n        }\n    };\n    read(a,1);read(b,2);\n\
    \    const auto uniq=[](auto& a){std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());};\n\
    \    uniq(xs);uniq(ys);\n    if(xs.size()<2||ys.size()<2)return {};\n    const\
    \ auto w=xs.size()-1,h=ys.size()-1;\n    if(w>cell_budget/h)throw std::length_error(\"\
    orthogonal boolean cell budget\");\n    std::sort(edges.begin(),edges.end(),[](auto\
    \ l,auto r){return l.x<r.x;});\n    std::vector<unsigned> diff(ys.size());\n \
    \   std::vector<std::vector<bool>> grid(h,std::vector<bool>(w));\n    OrthogonalBooleanResult\
    \ out;\n    std::size_t i=0;\n    constexpr auto lim=std::numeric_limits<U>::max();\n\
    \    for(std::size_t c=0;c<w;++c){\n        while(i<edges.size()&&edges[i].x==xs[c]){\n\
    \            const auto e=edges[i++];\n            diff[std::lower_bound(ys.begin(),ys.end(),e.lo)-ys.begin()]^=e.bit;\n\
    \            diff[std::lower_bound(ys.begin(),ys.end(),e.hi)-ys.begin()]^=e.bit;\n\
    \        }\n        const auto dx=U(xs[c+1])-U(xs[c]);\n        unsigned state=0;\n\
    \        for(std::size_t r=0;r<h;++r){\n            state^=diff[r];\n        \
    \    if(!(mask&(1u<<state)))continue;\n            grid[r][c]=true;\n        \
    \    auto dy=U(ys[r+1])-U(ys[r]);\n            if(dy>(lim-out.area)/dx)throw std::overflow_error(\"\
    orthogonal boolean area\");\n            out.area+=dx*dy;\n        }\n    }\n\
    \    const auto distance=[](I a,I b){return U(std::max(a,b))-U(std::min(a,b));};\n\
    \    for(const auto& ring:grid_region_boundary(grid)){\n        auto& q=out.contours.emplace_back();\n\
    \        for(auto [r,c]:ring)q.push_back({xs[c],ys[r]});\n        auto prev=q.back();\n\
    \        for(auto p:q){\n            const U len=p.x==prev.x?distance(p.y,prev.y):distance(p.x,prev.x);\n\
    \            if(len>lim-out.perimeter)throw std::overflow_error(\"orthogonal boolean\
    \ perimeter\");\n            out.perimeter+=len;\n            prev=p;\n      \
    \  }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/GridRegionBoundary.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/OrthogonalPolygonBoolean.hpp
  requiredBy:
  - tests/daily_curve_and_box.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/OrthogonalPolygonBoolean.hpp
layout: document
title: "\u76F4\u4EA4\u591A\u89D2\u5F62\u306E\u8AD6\u7406\u6F14\u7B97\u3068\u5883\u754C\
  \u8F2A\u90ED"
---

軸平行な辺だけを持つ2つの輪郭集合に対して、論理演算後の領域の面積・周長・境界を求める。

## API

- `eez::daily::orthogonal_polygon_boolean(a,b,operation,cell_budget=2000000)`：`a,b` は整数頂点の輪郭の列。`area,perimeter,contours` を返す。
- `OrthogonalBoolean` は `combine`（和）、`intersection`（積）、`difference`（AからBを除く）、`reverse_difference`（BからAを除く）、`symmetric_difference`（片方だけに入る領域）。
- AとBの塗りつぶしは個別に偶奇で定義する。例えば、一方の入力内で2つの輪郭に囲まれる部分は内側とみなさないため、同じ向きで穴を指定できる。
- 輪郭は向き任意。始点を閉じるために繰り返さない。空の輪郭は無視し、それ以外で4頂点未満や長さ0・斜めの辺を含む場合は `invalid_argument`。
- 結果は面積のある成分を正則化した領域。積が点や線分だけなら、面積・周長0、輪郭は空。
- 出力辺の左側に領域がある。輪郭は圧縮格子の辺まで細分され、途中の共線点を含み得る。外周と穴の縁の両方を周長に含める。

座標は `int64_t` 全域。面積または周長が `uint64_t` の上限を超えると `overflow_error`。
全輪郭数を $R$、全頂点数を $N$、相異なるx/y座標からなる圧縮格子のセル数を $S$ とすると、時間 $O(R+N\log N+S)$、領域 $O(N+S)$。セル数が `cell_budget` を超えれば `length_error`。

## 適用例

「縦横の辺でできた2つの敷地図から、重複部分や差分の境界線を復元する」。

## 使用例

~~~cpp
#include "daily/geometry/OrthogonalPolygonBoolean.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::vector<IntPoint>> a{ { {0, 0}, {2, 0}, {2, 2}, {0, 2}}};
    const std::vector<std::vector<IntPoint>> b{ { {1, 0}, {3, 0}, {3, 2}, {1, 2}}};
    const auto common = orthogonal_polygon_boolean(a, b, OrthogonalBoolean::intersection);
    assert(common.area == 2 && common.perimeter == 6 && common.contours.size() == 1);
}
~~~
