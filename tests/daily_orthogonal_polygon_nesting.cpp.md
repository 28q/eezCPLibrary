---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/OrthogonalPolygonNesting.hpp
    title: "\u76F4\u4EA4\u591A\u89D2\u5F62\u306E\u8F2A\u90ED\u306E\u5305\u542B\u95A2\
      \u4FC2\u3068\u7A74\u3092\u9664\u3044\u305F\u9762\u7A4D"
  - icon: ':warning:'
    path: daily/geometry/SimplePolygon.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u3068\u5185\u5916\u5224\
      \u5B9A"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/SimplePolygon.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html\n\
    #line 9 \"daily/geometry/SimplePolygon.hpp\"\n#include <utility>\n\nnamespace\
    \ eez::daily {\n\ninline std::int64_t signed_area_twice(std::span<const IntPoint>\
    \ p) {\n    std::int64_t sum = 0;\n    for (std::size_t i = 0, j = p.empty() ?\
    \ 0 : p.size() - 1; i < p.size(); j = i++) {\n        const auto a = p[j], b =\
    \ p[i];\n        const auto v = a.x * b.y - a.y * b.x;\n        if ((v > 0 &&\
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
    }\n\n} // namespace eez::daily\n#line 3 \"tests/daily_orthogonal_polygon_nesting.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ I=std::int64_t;\nusing U=std::uint64_t;\nusing Ring=std::vector<IntPoint>;\n\
    using Rings=std::vector<Ring>;\nusing Id=std::size_t;\n\nstatic Ring rect(I x,I\
    \ y,I X,I Y) { return { {x,y}, {X,y}, {X,Y}, {x,Y} }; }\n\nstatic void verify(const\
    \ Rings& rings) {\n    const auto ans=orthogonal_polygon_nesting(rings);\n   \
    \ assert(ans.rings.size()==rings.size());\n    std::vector<U> a;\n    for (const\
    \ auto& p : rings) {\n        const auto v=signed_area_twice(p);\n        a.push_back(v<0\
    \ ? -v : v);\n    }\n    std::vector<std::optional<Id>> parent(rings.size());\n\
    \    auto exclusive=a;\n    for (Id i=0; i<rings.size(); ++i) {\n        for (Id\
    \ j=0;j<rings.size();++j) if (i!=j) {\n            const auto q=polygon_location(rings[j],rings[i].front());\n\
    \            assert(q!=PolygonLocation::boundary);\n            if (q==PolygonLocation::inside\
    \ && (!parent[i] || a[j]<a[*parent[i]])) parent[i]=j;\n        }\n        assert(ans.rings[i].parent==parent[i]);\n\
    \        if (parent[i]) exclusive[*parent[i]]-=a[i];\n    }\n    U fill=0;\n \
    \   for (Id i=0; i<rings.size(); ++i) {\n        Id depth=0;\n        for (auto\
    \ q=parent[i];q;q=parent[*q]) ++depth;\n        assert(ans.rings[i].depth==depth\
    \ && ans.rings[i].area_twice==a[i]);\n        assert(ans.rings[i].exclusive_area_twice==exclusive[i]);\n\
    \        if (depth%2==0) fill+=exclusive[i];\n    }\n    assert(ans.odd_even_area_twice==fill);\n\
    }\n\nint main() {\n    verify({});\n    verify({rect(-1000000000,-1000000000,1000000000,1000000000),\n\
    \            rect(-999999999,-999999999,999999999,999999999),rect(0,0,1,1)});\n\
    \    const Ring u{ {0,0}, {12,0}, {12,12}, {8,12}, {8,4}, {4,4}, {4,12}, {0,12}\
    \ };\n    const Rings knot{rect(-1,-1,13,13), u, rect(1,5,3,11), rect(9,5,11,11),\
    \ rect(5,5,7,11),\n                     rect(1,13+1,3,16), rect(1,17,3,19), rect(14,0,16,12)};\n\
    \    verify(knot);\n\n    std::mt19937 rng(54661);\n    for (int t=0; t<4900;\
    \ ++t) {\n        Rings p;\n        for (int j=0; j<1+int(rng()%5); ++j) {\n \
    \           for (auto a : knot) {\n                if (rng()%4 == 0) continue;\n\
    \                for (auto& v : a) {\n                    if (t%3==0) std::swap(v.x,v.y);\n\
    \                    if (t%5==0) v.x=-v.x;\n                    v.x += 30*j;\n\
    \                    v.y += 10*(t%7);\n                }\n                if (rng()%2)\
    \ std::reverse(a.begin(),a.end());\n                std::rotate(a.begin(),a.begin()+rng()%a.size(),a.end());\n\
    \                p.push_back(std::move(a));\n            }\n        }\n      \
    \  const auto emit=[&](auto&& self,I x,I y,I X,I Y,int depth) -> void {\n    \
    \        if (depth<0 || X-x<3 || Y-y<3) return;\n            if (rng()%4) p.push_back(rect(x,y,X,Y));\n\
    \            if (rng()%2) {\n                const auto mid=(x+X)/2;\n       \
    \         self(self,x+1,y+1,mid-1,Y-1,depth-1);\n                self(self,mid+1,y+1,X-1,Y-1,depth-1);\n\
    \            } else {\n                const auto mid=(y+Y)/2;\n             \
    \   self(self,x+1,y+1,X-1,mid-1,depth-1);\n                self(self,x+1,mid+1,X-1,Y-1,depth-1);\n\
    \            }\n        };\n        emit(emit,300,300,500,500,4);\n        std::shuffle(p.begin(),p.end(),rng);\n\
    \        verify(p);\n    }\n\n    bool threw=false;\n    try { (void)orthogonal_polygon_nesting(Rings{\
    \ { {0,0},{3,0},{3,1},{0,2} } }); }\n    catch (const std::invalid_argument&)\
    \ { threw=true; }\n    assert(threw);\n\n    Rings deep;\n    constexpr Id n=90000;\n\
    \    for (I i=1;i<=I(n);++i) deep.push_back(rect(-i,-i,i,i));\n    const auto\
    \ ans=orthogonal_polygon_nesting(deep);\n    U fill=0;\n    for (Id i=0;i<n;++i)\
    \ {\n        const auto& r=ans.rings[i];\n        assert(r.depth==n-1-i);\n  \
    \      if (i+1<n) assert(r.parent==i+1); else assert(!r.parent);\n        const\
    \ U a=8*U(i+1)*U(i+1)-8*U(i)*U(i);\n        assert(r.exclusive_area_twice==a);\n\
    \        if (r.depth%2==0) fill+=a;\n    }\n    assert(ans.odd_even_area_twice==fill);\n\
    }\n"
  code: "#include \"../daily/geometry/OrthogonalPolygonNesting.hpp\"\n#include \"\
    ../daily/geometry/SimplePolygon.hpp\"\n#include <cassert>\n#include <random>\n\
    \nusing namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\
    using Ring=std::vector<IntPoint>;\nusing Rings=std::vector<Ring>;\nusing Id=std::size_t;\n\
    \nstatic Ring rect(I x,I y,I X,I Y) { return { {x,y}, {X,y}, {X,Y}, {x,Y} }; }\n\
    \nstatic void verify(const Rings& rings) {\n    const auto ans=orthogonal_polygon_nesting(rings);\n\
    \    assert(ans.rings.size()==rings.size());\n    std::vector<U> a;\n    for (const\
    \ auto& p : rings) {\n        const auto v=signed_area_twice(p);\n        a.push_back(v<0\
    \ ? -v : v);\n    }\n    std::vector<std::optional<Id>> parent(rings.size());\n\
    \    auto exclusive=a;\n    for (Id i=0; i<rings.size(); ++i) {\n        for (Id\
    \ j=0;j<rings.size();++j) if (i!=j) {\n            const auto q=polygon_location(rings[j],rings[i].front());\n\
    \            assert(q!=PolygonLocation::boundary);\n            if (q==PolygonLocation::inside\
    \ && (!parent[i] || a[j]<a[*parent[i]])) parent[i]=j;\n        }\n        assert(ans.rings[i].parent==parent[i]);\n\
    \        if (parent[i]) exclusive[*parent[i]]-=a[i];\n    }\n    U fill=0;\n \
    \   for (Id i=0; i<rings.size(); ++i) {\n        Id depth=0;\n        for (auto\
    \ q=parent[i];q;q=parent[*q]) ++depth;\n        assert(ans.rings[i].depth==depth\
    \ && ans.rings[i].area_twice==a[i]);\n        assert(ans.rings[i].exclusive_area_twice==exclusive[i]);\n\
    \        if (depth%2==0) fill+=exclusive[i];\n    }\n    assert(ans.odd_even_area_twice==fill);\n\
    }\n\nint main() {\n    verify({});\n    verify({rect(-1000000000,-1000000000,1000000000,1000000000),\n\
    \            rect(-999999999,-999999999,999999999,999999999),rect(0,0,1,1)});\n\
    \    const Ring u{ {0,0}, {12,0}, {12,12}, {8,12}, {8,4}, {4,4}, {4,12}, {0,12}\
    \ };\n    const Rings knot{rect(-1,-1,13,13), u, rect(1,5,3,11), rect(9,5,11,11),\
    \ rect(5,5,7,11),\n                     rect(1,13+1,3,16), rect(1,17,3,19), rect(14,0,16,12)};\n\
    \    verify(knot);\n\n    std::mt19937 rng(54661);\n    for (int t=0; t<4900;\
    \ ++t) {\n        Rings p;\n        for (int j=0; j<1+int(rng()%5); ++j) {\n \
    \           for (auto a : knot) {\n                if (rng()%4 == 0) continue;\n\
    \                for (auto& v : a) {\n                    if (t%3==0) std::swap(v.x,v.y);\n\
    \                    if (t%5==0) v.x=-v.x;\n                    v.x += 30*j;\n\
    \                    v.y += 10*(t%7);\n                }\n                if (rng()%2)\
    \ std::reverse(a.begin(),a.end());\n                std::rotate(a.begin(),a.begin()+rng()%a.size(),a.end());\n\
    \                p.push_back(std::move(a));\n            }\n        }\n      \
    \  const auto emit=[&](auto&& self,I x,I y,I X,I Y,int depth) -> void {\n    \
    \        if (depth<0 || X-x<3 || Y-y<3) return;\n            if (rng()%4) p.push_back(rect(x,y,X,Y));\n\
    \            if (rng()%2) {\n                const auto mid=(x+X)/2;\n       \
    \         self(self,x+1,y+1,mid-1,Y-1,depth-1);\n                self(self,mid+1,y+1,X-1,Y-1,depth-1);\n\
    \            } else {\n                const auto mid=(y+Y)/2;\n             \
    \   self(self,x+1,y+1,X-1,mid-1,depth-1);\n                self(self,x+1,mid+1,X-1,Y-1,depth-1);\n\
    \            }\n        };\n        emit(emit,300,300,500,500,4);\n        std::shuffle(p.begin(),p.end(),rng);\n\
    \        verify(p);\n    }\n\n    bool threw=false;\n    try { (void)orthogonal_polygon_nesting(Rings{\
    \ { {0,0},{3,0},{3,1},{0,2} } }); }\n    catch (const std::invalid_argument&)\
    \ { threw=true; }\n    assert(threw);\n\n    Rings deep;\n    constexpr Id n=90000;\n\
    \    for (I i=1;i<=I(n);++i) deep.push_back(rect(-i,-i,i,i));\n    const auto\
    \ ans=orthogonal_polygon_nesting(deep);\n    U fill=0;\n    for (Id i=0;i<n;++i)\
    \ {\n        const auto& r=ans.rings[i];\n        assert(r.depth==n-1-i);\n  \
    \      if (i+1<n) assert(r.parent==i+1); else assert(!r.parent);\n        const\
    \ U a=8*U(i+1)*U(i+1)-8*U(i)*U(i);\n        assert(r.exclusive_area_twice==a);\n\
    \        if (r.depth%2==0) fill+=a;\n    }\n    assert(ans.odd_even_area_twice==fill);\n\
    }\n"
  dependsOn:
  - daily/geometry/OrthogonalPolygonNesting.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/SimplePolygon.hpp
  isVerificationFile: false
  path: tests/daily_orthogonal_polygon_nesting.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_orthogonal_polygon_nesting.cpp
layout: document
redirect_from:
- /library/tests/daily_orthogonal_polygon_nesting.cpp
- /library/tests/daily_orthogonal_polygon_nesting.cpp.html
title: tests/daily_orthogonal_polygon_nesting.cpp
---
