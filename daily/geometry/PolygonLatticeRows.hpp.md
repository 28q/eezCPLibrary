---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_polygon_lattice_rows.cpp
    title: tests/daily_polygon_lattice_rows.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PolygonLatticeRows.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonLatticeRows.hpp
  bundledCode: "#line 2 \"daily/geometry/PolygonLatticeRows.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonLatticeRows.hpp.html\n\
    #line 2 \"daily/math/RationalCompare.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/RationalCompare.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\n\n// Compare\
    \ a/b and c/d without forming cross-products. Denominators must be nonzero.\n\
    constexpr int rational_compare(std::int64_t a, std::int64_t b,\n             \
    \                  std::int64_t c, std::int64_t d) {\n    using U = std::uint64_t;\n\
    \    if (!b || !d) throw std::invalid_argument(\"zero rational denominator\");\n\
    \    const auto magnitude = [](std::int64_t x) {\n        const auto y = static_cast<U>(x);\n\
    \        return x < 0 ? U{0} - y : y;\n    };\n    const bool na = a != 0 && ((a\
    \ < 0) != (b < 0));\n    const bool nc = c != 0 && ((c < 0) != (d < 0));\n   \
    \ if (na != nc) return na ? -1 : 1;\n    int sign = na ? -1 : 1;\n    U p = magnitude(a),\
    \ q = magnitude(b), r = magnitude(c), s = magnitude(d);\n    while (true) {\n\
    \        const U i = p / q, j = r / s;\n        if (i != j) return i < j ? -sign\
    \ : sign;\n        const U x = p % q, y = r % s;\n        if (!x || !y) return\
    \ x == y ? 0 : (!x ? -sign : sign);\n        p = q; q = x;\n        r = s; s =\
    \ y;\n        sign = -sign;\n    }\n}\n\n} // namespace eez::daily\n#line 2 \"\
    daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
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
    \n} // namespace eez::daily\n#line 6 \"daily/geometry/PolygonLatticeRows.hpp\"\
    \n#include <cstddef>\n#line 8 \"daily/geometry/PolygonLatticeRows.hpp\"\n#include\
    \ <set>\n#include <span>\n#line 11 \"daily/geometry/PolygonLatticeRows.hpp\"\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct PolygonLatticeRow {\n    std::vector<std::pair<std::int64_t,std::int64_t>>\
    \ intervals; // inclusive\n    std::uint64_t count=0;\n};\n\n// Simple rings with\
    \ pairwise disjoint boundaries; filled by the even-odd rule.\ninline std::vector<PolygonLatticeRow>\n\
    polygon_lattice_rows(std::span<const std::vector<IntPoint>> rings,\n         \
    \            std::span<const std::int64_t> heights) {\n    using I=std::int64_t;\n\
    \    using Id=std::size_t;\n    struct Edge { IntPoint low,high; };\n    struct\
    \ Event { I y; Id edge; bool enter; };\n    std::vector<Edge> edges;\n    std::vector<Event>\
    \ events;\n    std::vector<std::tuple<I,I,I>> horizontal; // y, left, right; also\
    \ singleton vertices\n    for (const auto& ring:rings) {\n        if (ring.size()<3)\
    \ throw std::invalid_argument(\"polygon lattice rows need nondegenerate rings\"\
    );\n        for (const auto p:ring)\n            if (p.x < -1000000000LL || p.x\
    \ > 1000000000LL ||\n                p.y < -1000000000LL || p.y > 1000000000LL)\n\
    \                throw std::invalid_argument(\"polygon lattice rows coordinate\
    \ outside [-1e9,1e9]\");\n        for (Id i=0,j=ring.size()-1;i<ring.size();j=i++)\
    \ {\n            auto a=ring[j],b=ring[i];\n            if (a==b) throw std::invalid_argument(\"\
    polygon lattice rows zero edge\");\n            horizontal.emplace_back(b.y,b.x,b.x);\n\
    \            if (a.y==b.y) horizontal.emplace_back(a.y,std::min(a.x,b.x),std::max(a.x,b.x));\n\
    \            else {\n                if (a.y>b.y) std::swap(a,b);\n          \
    \      const Id e=edges.size();\n                edges.push_back({a,b});\n   \
    \             events.push_back({a.y,e,true});\n                events.push_back({b.y,e,false});\n\
    \            }\n        }\n    }\n    std::sort(horizontal.begin(),horizontal.end());\n\
    \    std::sort(events.begin(),events.end(),[](Event a,Event b){return a.y<b.y;});\n\
    \    std::vector<std::pair<I,Id>> queries;\n    queries.reserve(heights.size());\n\
    \    for (Id i=0;i<heights.size();++i) queries.emplace_back(heights[i],i);\n \
    \   std::sort(queries.begin(),queries.end());\n\n    I sweep=0;\n    const auto\
    \ at=[&](Id i) {\n        const auto [a,b]=edges[i];\n        return std::pair{a.x*(b.y-sweep)+b.x*(sweep-a.y),b.y-a.y};\n\
    \    };\n    auto less=[&](Id i,Id j) {\n        if (i==j) return false;\n   \
    \     const auto a=at(i),b=at(j);\n        const int c=rational_compare(a.first,a.second,b.first,b.second);\n\
    \        if (c) return c<0;\n        const auto x=edges[i],y=edges[j];\n     \
    \   const int slope=rational_compare(x.high.x-x.low.x,a.second,y.high.x-y.low.x,b.second);\n\
    \        return slope ? slope<0 : i<j;\n    };\n    std::set<Id,decltype(less)>\
    \ active(less);\n    std::vector<decltype(active)::iterator> where(edges.size(),active.end());\n\
    \    std::vector<PolygonLatticeRow> out(heights.size());\n    std::vector<std::pair<I,I>>\
    \ inside;\n    Id event=0,wall=0,last=heights.size();\n    for (const auto& [y,id]:queries)\
    \ {\n        if (last!=heights.size() && heights[last]==y) {\n            out[id]=out[last];\n\
    \            continue;\n        }\n        last=id;\n        while (event<events.size()\
    \ && events[event].y<=y) {\n            const auto row=events[event].y;\n    \
    \        Id stop=event;\n            while (stop<events.size() && events[stop].y==row)\
    \ {\n                const auto e=events[stop++];\n                if (!e.enter)\
    \ active.erase(where[e.edge]);\n            }\n            // Nonintersecting\
    \ surviving edges keep their relative order.\n            sweep=row;\n       \
    \     for (;event<stop;++event)\n                if (events[event].enter) where[events[event].edge]=active.insert(events[event].edge).first;\n\
    \        }\n        sweep=y;\n        if (active.size()%2) throw std::invalid_argument(\"\
    invalid polygon lattice row crossings\");\n        inside.clear();\n        for\
    \ (auto it=active.begin();it!=active.end();) {\n            const auto [ln,ld]=at(*it++);\n\
    \            const auto [rn,rd]=at(*it++);\n            const I l=ln/ld+(ln%ld>0),r=rn/rd-(rn%rd<0);\n\
    \            if (l<=r) inside.emplace_back(l,r);\n        }\n\n        while (wall<horizontal.size()\
    \ && std::get<0>(horizontal[wall])<y) ++wall;\n        auto& result=out[id];\n\
    \        const auto append=[&](I a,I b) {\n            auto& v=result.intervals;\n\
    \            if (v.empty() || a>v.back().second+1) v.emplace_back(a,b);\n    \
    \        else v.back().second=std::max(v.back().second,b);\n        };\n     \
    \   for (Id i=0;i<inside.size() ||\n                    (wall<horizontal.size()\
    \ && std::get<0>(horizontal[wall])==y);) {\n            const bool have_wall=wall<horizontal.size()\
    \ && std::get<0>(horizontal[wall])==y;\n            if (!have_wall || (i<inside.size()\
    \ && inside[i].first<=std::get<1>(horizontal[wall]))) {\n                append(inside[i].first,inside[i].second);\n\
    \                ++i;\n            } else {\n                const auto [row,a,b]=horizontal[wall++];\n\
    \                (void)row;\n                append(a,b);\n            }\n   \
    \     }\n        for (const auto& [a,b]:result.intervals) result.count+=static_cast<std::uint64_t>(b-a+1);\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonLatticeRows.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PolygonLatticeRows.hpp.html\n\
    #include \"../math/RationalCompare.hpp\"\n#include \"IntegerGeometry.hpp\"\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct PolygonLatticeRow {\n    std::vector<std::pair<std::int64_t,std::int64_t>>\
    \ intervals; // inclusive\n    std::uint64_t count=0;\n};\n\n// Simple rings with\
    \ pairwise disjoint boundaries; filled by the even-odd rule.\ninline std::vector<PolygonLatticeRow>\n\
    polygon_lattice_rows(std::span<const std::vector<IntPoint>> rings,\n         \
    \            std::span<const std::int64_t> heights) {\n    using I=std::int64_t;\n\
    \    using Id=std::size_t;\n    struct Edge { IntPoint low,high; };\n    struct\
    \ Event { I y; Id edge; bool enter; };\n    std::vector<Edge> edges;\n    std::vector<Event>\
    \ events;\n    std::vector<std::tuple<I,I,I>> horizontal; // y, left, right; also\
    \ singleton vertices\n    for (const auto& ring:rings) {\n        if (ring.size()<3)\
    \ throw std::invalid_argument(\"polygon lattice rows need nondegenerate rings\"\
    );\n        for (const auto p:ring)\n            if (p.x < -1000000000LL || p.x\
    \ > 1000000000LL ||\n                p.y < -1000000000LL || p.y > 1000000000LL)\n\
    \                throw std::invalid_argument(\"polygon lattice rows coordinate\
    \ outside [-1e9,1e9]\");\n        for (Id i=0,j=ring.size()-1;i<ring.size();j=i++)\
    \ {\n            auto a=ring[j],b=ring[i];\n            if (a==b) throw std::invalid_argument(\"\
    polygon lattice rows zero edge\");\n            horizontal.emplace_back(b.y,b.x,b.x);\n\
    \            if (a.y==b.y) horizontal.emplace_back(a.y,std::min(a.x,b.x),std::max(a.x,b.x));\n\
    \            else {\n                if (a.y>b.y) std::swap(a,b);\n          \
    \      const Id e=edges.size();\n                edges.push_back({a,b});\n   \
    \             events.push_back({a.y,e,true});\n                events.push_back({b.y,e,false});\n\
    \            }\n        }\n    }\n    std::sort(horizontal.begin(),horizontal.end());\n\
    \    std::sort(events.begin(),events.end(),[](Event a,Event b){return a.y<b.y;});\n\
    \    std::vector<std::pair<I,Id>> queries;\n    queries.reserve(heights.size());\n\
    \    for (Id i=0;i<heights.size();++i) queries.emplace_back(heights[i],i);\n \
    \   std::sort(queries.begin(),queries.end());\n\n    I sweep=0;\n    const auto\
    \ at=[&](Id i) {\n        const auto [a,b]=edges[i];\n        return std::pair{a.x*(b.y-sweep)+b.x*(sweep-a.y),b.y-a.y};\n\
    \    };\n    auto less=[&](Id i,Id j) {\n        if (i==j) return false;\n   \
    \     const auto a=at(i),b=at(j);\n        const int c=rational_compare(a.first,a.second,b.first,b.second);\n\
    \        if (c) return c<0;\n        const auto x=edges[i],y=edges[j];\n     \
    \   const int slope=rational_compare(x.high.x-x.low.x,a.second,y.high.x-y.low.x,b.second);\n\
    \        return slope ? slope<0 : i<j;\n    };\n    std::set<Id,decltype(less)>\
    \ active(less);\n    std::vector<decltype(active)::iterator> where(edges.size(),active.end());\n\
    \    std::vector<PolygonLatticeRow> out(heights.size());\n    std::vector<std::pair<I,I>>\
    \ inside;\n    Id event=0,wall=0,last=heights.size();\n    for (const auto& [y,id]:queries)\
    \ {\n        if (last!=heights.size() && heights[last]==y) {\n            out[id]=out[last];\n\
    \            continue;\n        }\n        last=id;\n        while (event<events.size()\
    \ && events[event].y<=y) {\n            const auto row=events[event].y;\n    \
    \        Id stop=event;\n            while (stop<events.size() && events[stop].y==row)\
    \ {\n                const auto e=events[stop++];\n                if (!e.enter)\
    \ active.erase(where[e.edge]);\n            }\n            // Nonintersecting\
    \ surviving edges keep their relative order.\n            sweep=row;\n       \
    \     for (;event<stop;++event)\n                if (events[event].enter) where[events[event].edge]=active.insert(events[event].edge).first;\n\
    \        }\n        sweep=y;\n        if (active.size()%2) throw std::invalid_argument(\"\
    invalid polygon lattice row crossings\");\n        inside.clear();\n        for\
    \ (auto it=active.begin();it!=active.end();) {\n            const auto [ln,ld]=at(*it++);\n\
    \            const auto [rn,rd]=at(*it++);\n            const I l=ln/ld+(ln%ld>0),r=rn/rd-(rn%rd<0);\n\
    \            if (l<=r) inside.emplace_back(l,r);\n        }\n\n        while (wall<horizontal.size()\
    \ && std::get<0>(horizontal[wall])<y) ++wall;\n        auto& result=out[id];\n\
    \        const auto append=[&](I a,I b) {\n            auto& v=result.intervals;\n\
    \            if (v.empty() || a>v.back().second+1) v.emplace_back(a,b);\n    \
    \        else v.back().second=std::max(v.back().second,b);\n        };\n     \
    \   for (Id i=0;i<inside.size() ||\n                    (wall<horizontal.size()\
    \ && std::get<0>(horizontal[wall])==y);) {\n            const bool have_wall=wall<horizontal.size()\
    \ && std::get<0>(horizontal[wall])==y;\n            if (!have_wall || (i<inside.size()\
    \ && inside[i].first<=std::get<1>(horizontal[wall]))) {\n                append(inside[i].first,inside[i].second);\n\
    \                ++i;\n            } else {\n                const auto [row,a,b]=horizontal[wall++];\n\
    \                (void)row;\n                append(a,b);\n            }\n   \
    \     }\n        for (const auto& [a,b]:result.intervals) result.count+=static_cast<std::uint64_t>(b-a+1);\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/RationalCompare.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/PolygonLatticeRows.hpp
  requiredBy:
  - tests/daily_polygon_lattice_rows.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PolygonLatticeRows.hpp
layout: document
title: "\u591A\u89D2\u5F62\u306E\u6C34\u5E73\u683C\u5B50\u884C\u3092\u6574\u6570\u533A\
  \u9593\u3067\u53D6\u5F97"
---

## 問題

整数頂点の輪郭集合と整数の高さの列に対して、各高さで領域に含まれる格子点の $x$ 座標を整数閉区間の列として求める。
輪郭は偶奇規則で塗り、境界点も含める。

## API

- `eez::daily::polygon_lattice_rows(rings,heights)`：周回順の `IntPoint` 輪郭列と `int64_t` の高さ列を渡す。返値は問い合わせの入力順。
- 各行の `intervals` は昇順で重複・隣接のない整数閉区間、`count` はその格子点数。同じ高さを複数回指定してもよい。
- 各輪郭は単純で、輪郭どうしの境界は接触・交差しないこと。向きは任意。単純性と境界非交差は前提で検査しない。
- 頂点座標は $[-10^9,10^9]$。範囲外、頂点3個未満、長さ0の辺は `invalid_argument`。

~~~cpp
#include "daily/geometry/PolygonLatticeRows.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<IntPoint> rings[]{
        { {0,0},{6,0},{6,6},{0,6} }, { {1,1},{5,1},{5,5},{1,5} }
    };
    const std::int64_t y[]{0,2};
    const auto r=polygon_lattice_rows(rings,y);
    assert(r[0].count==7 && r[1].count==4 && r[1].intervals.size()==2);
}
~~~

## 計算量

高さを昇順に走査し、走査線と交わる辺を交点の順に保つ。交点を有理数で比較して対にし、整数座標へ丸める。
水平辺と頂点の境界点を併合する。

全辺数 $N$、問い合わせ数 $Q$、異なる問い合わせ行で処理する交点・境界情報の総数 $K$、返す区間数の合計 $R$ に対して、
時間 $O((N+Q)\log(N+Q)+K+R)$、領域 $O(N+Q+R)$。整数演算は固定幅。
