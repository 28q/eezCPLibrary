---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_orthogonal_polygon_nesting.cpp
    title: tests/daily_orthogonal_polygon_nesting.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalPolygonNesting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/OrthogonalPolygonNesting.hpp
  bundledCode: "#line 2 \"daily/geometry/OrthogonalPolygonNesting.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalPolygonNesting.hpp.html\n\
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
    #line 5 \"daily/geometry/OrthogonalPolygonNesting.hpp\"\n#include <cstddef>\n\
    #line 7 \"daily/geometry/OrthogonalPolygonNesting.hpp\"\n#include <limits>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct OrthogonalNestingRing {\n    std::optional<std::size_t>\
    \ parent;\n    std::size_t depth = 0;\n    std::uint64_t area_twice = 0, exclusive_area_twice\
    \ = 0;\n};\nstruct OrthogonalPolygonNesting {\n    std::vector<OrthogonalNestingRing>\
    \ rings;\n    std::uint64_t odd_even_area_twice = 0;\n};\n\n// Rings are simple\
    \ orthogonal polygons with pairwise disjoint boundaries.\ninline OrthogonalPolygonNesting\n\
    orthogonal_polygon_nesting(std::span<const std::vector<IntPoint>> rings) {\n \
    \   using S = std::int64_t;\n    using U = std::uint64_t;\n    using Id = std::size_t;\n\
    \    struct Edge { S x, lo, hi; Id ring; bool east_inside; };\n    struct Probe\
    \ { S x, y_twice; Id ring; };\n    std::vector<Edge> edges;\n    std::vector<Probe>\
    \ probes;\n    std::vector<S> ys;\n    OrthogonalPolygonNesting out;\n    out.rings.resize(rings.size());\n\
    \    for (Id id=0; id<rings.size(); ++id) {\n        const auto& p = rings[id];\n\
    \        if (p.size() < 4) throw std::invalid_argument(\"orthogonal polygon nesting:\
    \ short ring\");\n        constexpr S b = 1000000000LL;\n        for (const auto\
    \ a : p)\n            if (a.x < -b || a.x > b || a.y < -b || a.y > b)\n      \
    \          throw std::invalid_argument(\"orthogonal polygon nesting coordinate\
    \ outside [-1e9,1e9]\");\n        U area = 0;\n        for (Id i=0,j=p.size()-1;\
    \ i<p.size(); j=i++) {\n            const auto a = p[j], v = p[i];\n         \
    \   if ((a.x == v.x) == (a.y == v.y))\n                throw std::invalid_argument(\"\
    orthogonal polygon nesting: invalid axis-aligned edge\");\n            area +=\
    \ U(a.x*v.y-a.y*v.x);\n        }\n        if (!area) throw std::invalid_argument(\"\
    orthogonal polygon nesting: zero area\");\n        // A simple ring in the coordinate\
    \ box has doubled area at most 8e18.\n        // Modular accumulation is exact\
    \ even when intermediate shoelace prefixes overflow signed 64 bits.\n        const\
    \ bool ccw = area <= U(std::numeric_limits<S>::max());\n        auto& entry =\
    \ out.rings[id];\n        entry.area_twice = entry.exclusive_area_twice = ccw\
    \ ? area : U(0)-area;\n        Probe probe{std::numeric_limits<S>::max(),0,id};\n\
    \        for (Id i=0,j=p.size()-1; i<p.size(); j=i++) {\n            const auto\
    \ a=p[j], v=p[i];\n            if (a.x != v.x) continue;\n            const S\
    \ lo=std::min(a.y,v.y), hi=std::max(a.y,v.y);\n            edges.push_back({a.x,lo,hi,id,(v.y\
    \ < a.y) == ccw});\n            if (a.x < probe.x) probe={a.x,2*lo+1,id};\n  \
    \      }\n        probes.push_back(probe);\n        ys.push_back(probe.y_twice);\n\
    \    }\n\n    std::sort(edges.begin(),edges.end(),[](auto a, auto b) {return a.x\
    \ < b.x;});\n    std::sort(probes.begin(),probes.end(),[](auto a, auto b) {return\
    \ a.x < b.x;});\n    std::sort(ys.begin(),ys.end());\n    ys.erase(std::unique(ys.begin(),ys.end()),ys.end());\n\
    \    const auto lower = [&](S y) {return Id(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());};\n\
    \    const Id base=ys.size();\n    std::vector<Id> latest(2*base);\n    Id at=0;\n\
    \    for (const auto q : probes) {\n        while (at<edges.size() && edges[at].x\
    \ < q.x) {\n            const auto e=edges[at++];\n            Id l=base+lower(2*e.lo),\
    \ r=base+lower(2*e.hi);\n            for (;l<r;l/=2,r/=2) {\n                if\
    \ (l&1) latest[l++]=at;\n                if (r&1) latest[--r]=at;\n          \
    \  }\n        }\n        Id hit=0;\n        for (Id i=base+lower(q.y_twice); i;\
    \ i/=2) hit=std::max(hit,latest[i]);\n        if (!hit) continue;\n        const\
    \ auto e=edges[hit-1];\n        auto& entry=out.rings[q.ring];\n        const\
    \ auto& left=out.rings[e.ring];\n        entry.parent=e.east_inside ? std::optional<Id>(e.ring)\
    \ : left.parent;\n        if (entry.parent) entry.depth=out.rings[*entry.parent].depth+1;\n\
    \    }\n\n    for (const auto& ring : out.rings)\n        if (ring.parent) out.rings[*ring.parent].exclusive_area_twice\
    \ -= ring.area_twice;\n    for (const auto& ring : out.rings)\n        if (ring.depth\
    \ % 2 == 0) out.odd_even_area_twice += ring.exclusive_area_twice;\n    return\
    \ out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/OrthogonalPolygonNesting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalPolygonNesting.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct OrthogonalNestingRing\
    \ {\n    std::optional<std::size_t> parent;\n    std::size_t depth = 0;\n    std::uint64_t\
    \ area_twice = 0, exclusive_area_twice = 0;\n};\nstruct OrthogonalPolygonNesting\
    \ {\n    std::vector<OrthogonalNestingRing> rings;\n    std::uint64_t odd_even_area_twice\
    \ = 0;\n};\n\n// Rings are simple orthogonal polygons with pairwise disjoint boundaries.\n\
    inline OrthogonalPolygonNesting\northogonal_polygon_nesting(std::span<const std::vector<IntPoint>>\
    \ rings) {\n    using S = std::int64_t;\n    using U = std::uint64_t;\n    using\
    \ Id = std::size_t;\n    struct Edge { S x, lo, hi; Id ring; bool east_inside;\
    \ };\n    struct Probe { S x, y_twice; Id ring; };\n    std::vector<Edge> edges;\n\
    \    std::vector<Probe> probes;\n    std::vector<S> ys;\n    OrthogonalPolygonNesting\
    \ out;\n    out.rings.resize(rings.size());\n    for (Id id=0; id<rings.size();\
    \ ++id) {\n        const auto& p = rings[id];\n        if (p.size() < 4) throw\
    \ std::invalid_argument(\"orthogonal polygon nesting: short ring\");\n       \
    \ constexpr S b = 1000000000LL;\n        for (const auto a : p)\n            if\
    \ (a.x < -b || a.x > b || a.y < -b || a.y > b)\n                throw std::invalid_argument(\"\
    orthogonal polygon nesting coordinate outside [-1e9,1e9]\");\n        U area =\
    \ 0;\n        for (Id i=0,j=p.size()-1; i<p.size(); j=i++) {\n            const\
    \ auto a = p[j], v = p[i];\n            if ((a.x == v.x) == (a.y == v.y))\n  \
    \              throw std::invalid_argument(\"orthogonal polygon nesting: invalid\
    \ axis-aligned edge\");\n            area += U(a.x*v.y-a.y*v.x);\n        }\n\
    \        if (!area) throw std::invalid_argument(\"orthogonal polygon nesting:\
    \ zero area\");\n        // A simple ring in the coordinate box has doubled area\
    \ at most 8e18.\n        // Modular accumulation is exact even when intermediate\
    \ shoelace prefixes overflow signed 64 bits.\n        const bool ccw = area <=\
    \ U(std::numeric_limits<S>::max());\n        auto& entry = out.rings[id];\n  \
    \      entry.area_twice = entry.exclusive_area_twice = ccw ? area : U(0)-area;\n\
    \        Probe probe{std::numeric_limits<S>::max(),0,id};\n        for (Id i=0,j=p.size()-1;\
    \ i<p.size(); j=i++) {\n            const auto a=p[j], v=p[i];\n            if\
    \ (a.x != v.x) continue;\n            const S lo=std::min(a.y,v.y), hi=std::max(a.y,v.y);\n\
    \            edges.push_back({a.x,lo,hi,id,(v.y < a.y) == ccw});\n           \
    \ if (a.x < probe.x) probe={a.x,2*lo+1,id};\n        }\n        probes.push_back(probe);\n\
    \        ys.push_back(probe.y_twice);\n    }\n\n    std::sort(edges.begin(),edges.end(),[](auto\
    \ a, auto b) {return a.x < b.x;});\n    std::sort(probes.begin(),probes.end(),[](auto\
    \ a, auto b) {return a.x < b.x;});\n    std::sort(ys.begin(),ys.end());\n    ys.erase(std::unique(ys.begin(),ys.end()),ys.end());\n\
    \    const auto lower = [&](S y) {return Id(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());};\n\
    \    const Id base=ys.size();\n    std::vector<Id> latest(2*base);\n    Id at=0;\n\
    \    for (const auto q : probes) {\n        while (at<edges.size() && edges[at].x\
    \ < q.x) {\n            const auto e=edges[at++];\n            Id l=base+lower(2*e.lo),\
    \ r=base+lower(2*e.hi);\n            for (;l<r;l/=2,r/=2) {\n                if\
    \ (l&1) latest[l++]=at;\n                if (r&1) latest[--r]=at;\n          \
    \  }\n        }\n        Id hit=0;\n        for (Id i=base+lower(q.y_twice); i;\
    \ i/=2) hit=std::max(hit,latest[i]);\n        if (!hit) continue;\n        const\
    \ auto e=edges[hit-1];\n        auto& entry=out.rings[q.ring];\n        const\
    \ auto& left=out.rings[e.ring];\n        entry.parent=e.east_inside ? std::optional<Id>(e.ring)\
    \ : left.parent;\n        if (entry.parent) entry.depth=out.rings[*entry.parent].depth+1;\n\
    \    }\n\n    for (const auto& ring : out.rings)\n        if (ring.parent) out.rings[*ring.parent].exclusive_area_twice\
    \ -= ring.area_twice;\n    for (const auto& ring : out.rings)\n        if (ring.depth\
    \ % 2 == 0) out.odd_even_area_twice += ring.exclusive_area_twice;\n    return\
    \ out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/OrthogonalPolygonNesting.hpp
  requiredBy:
  - tests/daily_orthogonal_polygon_nesting.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/OrthogonalPolygonNesting.hpp
layout: document
title: "\u76F4\u4EA4\u591A\u89D2\u5F62\u306E\u8F2A\u90ED\u306E\u5305\u542B\u95A2\u4FC2\
  \u3068\u7A74\u3092\u9664\u3044\u305F\u9762\u7A4D"
---

## 問題

辺が座標軸に平行な単純多角形の輪郭集合に対して、各輪郭を直接含む最小の輪郭と、入れ子の深さを求める。
また、各輪郭から子の輪郭の内部を除いた面積と、奇数個の輪郭の内部にある領域の面積を求める。

## API

- `eez::daily::orthogonal_polygon_nesting(rings)`：輪郭の列を `span<const vector<IntPoint>>` で渡す。
- 返値の `rings[i]` は元の入力順。空入力の結果は空の輪郭列と面積0。`parent` は0始まりの番号または `nullopt`、外側の根の `depth` は0。
- `area_twice` は輪郭の面積の2倍、`exclusive_area_twice` は直接の子の面積を除いた値。全体の偶奇塗りつぶしの面積の2倍は `odd_even_area_twice`。面積の各値は `uint64_t`。
  深さ0の外側輪郭を塗り、深さ1を穴にし、深さ2の島を再び塗る（以後も交互）。
- 輪郭は任意の向きで、終端に始点を重ねない。輪郭同士の境界は接触・交差しないこと。単純性と境界の非接触は呼び出し側の前提で、検査しない。
- 各座標は $[-10^9,10^9]$。頂点4個未満、斜辺、長さ0の辺、面積0、範囲外の座標は `invalid_argument`。

~~~cpp
#include "daily/geometry/OrthogonalPolygonNesting.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<IntPoint> rings[]{
        { {1,1}, {2,1}, {2,2}, {1,2} },
        { {0,0}, {4,0}, {4,4}, {0,4} }
    };
    const auto x = orthogonal_polygon_nesting(rings);
    assert(x.rings[0].parent == 1 && x.rings[0].depth == 1);
    assert(x.odd_even_area_twice == 30);
}
~~~

## 計算量

各輪郭の左端の垂直辺から左へ半整数の高さでレイを伸ばす。
最初に当たる辺の右側が内部ならその輪郭が親、外部ならその輪郭の親を引き継ぐ。
辺とレイを $x$ の昇順に処理し、高さの区間を最後に覆った垂直辺を管理する。

全辺数 $E$ に対して時間 $O(E\log E)$、領域 $O(E)$。
