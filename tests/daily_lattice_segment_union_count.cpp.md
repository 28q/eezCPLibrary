---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/LatticeSegmentUnionCount.hpp
    title: "\u7DDA\u5206\u306E\u548C\u96C6\u5408\u4E0A\u306E\u683C\u5B50\u70B9\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/LatticeSegmentUnionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/LatticeSegmentUnionCount.hpp.html\n\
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
    #line 5 \"daily/geometry/LatticeSegmentUnionCount.hpp\"\n#include <cstddef>\n\
    #line 7 \"daily/geometry/LatticeSegmentUnionCount.hpp\"\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct LatticeSegment\
    \ { IntPoint a,b; };\n\ninline std::uint64_t lattice_segment_union_count(std::span<const\
    \ LatticeSegment> input) {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    auto det=[](IntPoint a,IntPoint b) { return a.x*b.y-a.y*b.x; };\n    auto\
    \ delta=[](IntPoint a,IntPoint b) { return IntPoint{b.x-a.x,b.y-a.y}; };\n   \
    \ auto check=[](IntPoint p) {\n        constexpr I bound=1000000000;\n       \
    \ if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)\n          \
    \  throw std::out_of_range(\"lattice segment coordinate out of range\");\n   \
    \ };\n    struct Entry { IntPoint direction; I offset; LatticeSegment segment;\
    \ };\n    std::vector<Entry> lines;\n    std::vector<IntPoint> single;\n    for\
    \ (auto [a,b]:input) {\n        check(a); check(b);\n        if (a==b) { single.push_back(a);\
    \ continue; }\n        if (b<a) std::swap(a,b);\n        auto d=delta(a,b);\n\
    \        const auto g=std::gcd(d.x,d.y);\n        d.x/=g; d.y/=g;\n        lines.push_back({d,det(d,a),{a,b}});\n\
    \    }\n    std::sort(lines.begin(),lines.end(),[](const Entry& a,const Entry&\
    \ b) {\n        return std::tie(a.direction,a.offset,a.segment.a,a.segment.b)\n\
    \             < std::tie(b.direction,b.offset,b.segment.a,b.segment.b);\n    });\n\
    \    std::vector<LatticeSegment> merged;\n    for (std::size_t l=0;l<lines.size();)\
    \ {\n        auto s=lines[l].segment;\n        auto r=l+1;\n        for (;r<lines.size()\
    \ && lines[l].direction==lines[r].direction &&\n                lines[l].offset==lines[r].offset;++r)\
    \ {\n            const auto next=lines[r].segment;\n            if (next.a<=s.b)\
    \ s.b=std::max(s.b,next.b);\n            else { merged.push_back(s); s=next; }\n\
    \        }\n        merged.push_back(s);\n        l=r;\n    }\n    auto common=[&](LatticeSegment\
    \ a,LatticeSegment b)->std::optional<IntPoint> {\n        const auto d=delta(a.a,a.b),e=delta(b.a,b.b);\n\
    \        auto den=det(d,e),num=det(delta(a.a,b.a),e);\n        if (!den) return\
    \ std::nullopt;\n        if (den<0) { den=-den; num=-num; }\n        if (num<0\
    \ || num>den) return std::nullopt;\n        const auto g=std::gcd(den,num);\n\
    \        den/=g; num/=g;\n        if (d.x%den || d.y%den) return std::nullopt;\n\
    \        // Both products are bounded by the coordinate differences since 0<=num<=den.\n\
    \        const IntPoint p{a.a.x+(d.x/den)*num,a.a.y+(d.y/den)*num};\n        if\
    \ (!on_segment(b.a,b.b,p)) return std::nullopt;\n        return p;\n    };\n\n\
    \    U answer=0;\n    std::vector<IntPoint> repeated;\n    repeated.reserve(merged.size());\n\
    \    for (std::size_t i=0;i<merged.size();++i) {\n        repeated.clear();\n\
    \        for (std::size_t j=0;j<i;++j)\n            if (const auto p=common(merged[i],merged[j]))\
    \ repeated.push_back(*p);\n        std::sort(repeated.begin(),repeated.end());\n\
    \        const auto repeats=std::unique(repeated.begin(),repeated.end())-repeated.begin();\n\
    \        const auto d=delta(merged[i].a,merged[i].b);\n        answer+=U(std::gcd(d.x,d.y))+1-U(repeats);\n\
    \    }\n    std::sort(single.begin(),single.end());\n    single.erase(std::unique(single.begin(),single.end()),single.end());\n\
    \    for (auto p:single)\n        if (std::none_of(merged.begin(),merged.end(),[&](auto\
    \ s){return on_segment(s.a,s.b,p);}))\n            ++answer;\n    return answer;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/daily_lattice_segment_union_count.cpp\"\
    \n#include <cassert>\n#include <random>\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    \nint main() {\n    const LatticeSegment a[]={\n        {{0,0},{4,4}},{{-1,5},{4,0}},{{4,0},{4,4}},{{5,2},{11,2}},{{6,1},{6,7}},\n\
    \        {{5,6},{11,6}},{{10,1},{10,7}},{{7,0},{9,8}},{{10,-1},{11,-1}}};\n  \
    \  const LatticeSegment b[]={\n        {{-1,2},{1,2}},{{-1,0},{1,0}},{{-1,0},{0,3}},{{0,3},{1,0}}};\n\
    \    assert(lattice_segment_union_count(a)==42);\n    assert(lattice_segment_union_count(b)==7);\n\
    \    std::mt19937 rng(482001);\n    for (int t=0;t<4300;++t) {\n        std::vector<LatticeSegment>\
    \ p(rng()%24);\n        for (auto& s:p) {\n            s={{int(rng()%15)-7,int(rng()%15)-7},{int(rng()%15)-7,int(rng()%15)-7}};\n\
    \            if (rng()%5==0) s.b=s.a;\n            if (&s!=p.data() && rng()%6==0)\
    \ s=p.front();\n        }\n        std::uint64_t want=0;\n        for (I x=-7;x<=7;++x)\
    \ for (I y=-7;y<=7;++y) {\n            bool ok=false;\n            for (auto s:p)\
    \ {\n                const auto dx=s.b.x-s.a.x,dy=s.b.y-s.a.y;\n             \
    \   if ((x-s.a.x)*dy==(y-s.a.y)*dx &&\n                    std::min(s.a.x,s.b.x)<=x\
    \ && x<=std::max(s.a.x,s.b.x) &&\n                    std::min(s.a.y,s.b.y)<=y\
    \ && y<=std::max(s.a.y,s.b.y)) { ok=true; break; }\n            }\n          \
    \  want+=ok;\n        }\n        assert(lattice_segment_union_count(p)==want);\n\
    \    }\n    constexpr I c=1000000000;\n    const LatticeSegment wide[]={\n   \
    \     {{-c,-c},{c,c}},{{-c,c},{c,-c}},{{0,-c},{0,c}},{{-c,0},{c,0}},\n       \
    \ {{0,0},{c,0}},{{3,0},{3,0}},{{0,0},{0,0}}};\n    assert(lattice_segment_union_count(wide)==8000000001ULL);\n\
    \    const LatticeSegment noninteger[]={{{-c,0},{c,1}},{{0,-c},{0,c}}};\n    assert(lattice_segment_union_count(noninteger)==2000000003ULL);\n\
    \    std::vector<LatticeSegment> grid;\n    for (int i=0;i<600;++i) {\n      \
    \  grid.push_back({{0,i},{599,i}});\n        grid.push_back({{i,0},{i,599}});\n\
    \    }\n    assert(lattice_segment_union_count(grid)==360000);\n}\n"
  code: "#include \"../daily/geometry/LatticeSegmentUnionCount.hpp\"\n#include <cassert>\n\
    #include <random>\nusing namespace eez::daily;\nusing I=std::int64_t;\n\nint main()\
    \ {\n    const LatticeSegment a[]={\n        {{0,0},{4,4}},{{-1,5},{4,0}},{{4,0},{4,4}},{{5,2},{11,2}},{{6,1},{6,7}},\n\
    \        {{5,6},{11,6}},{{10,1},{10,7}},{{7,0},{9,8}},{{10,-1},{11,-1}}};\n  \
    \  const LatticeSegment b[]={\n        {{-1,2},{1,2}},{{-1,0},{1,0}},{{-1,0},{0,3}},{{0,3},{1,0}}};\n\
    \    assert(lattice_segment_union_count(a)==42);\n    assert(lattice_segment_union_count(b)==7);\n\
    \    std::mt19937 rng(482001);\n    for (int t=0;t<4300;++t) {\n        std::vector<LatticeSegment>\
    \ p(rng()%24);\n        for (auto& s:p) {\n            s={{int(rng()%15)-7,int(rng()%15)-7},{int(rng()%15)-7,int(rng()%15)-7}};\n\
    \            if (rng()%5==0) s.b=s.a;\n            if (&s!=p.data() && rng()%6==0)\
    \ s=p.front();\n        }\n        std::uint64_t want=0;\n        for (I x=-7;x<=7;++x)\
    \ for (I y=-7;y<=7;++y) {\n            bool ok=false;\n            for (auto s:p)\
    \ {\n                const auto dx=s.b.x-s.a.x,dy=s.b.y-s.a.y;\n             \
    \   if ((x-s.a.x)*dy==(y-s.a.y)*dx &&\n                    std::min(s.a.x,s.b.x)<=x\
    \ && x<=std::max(s.a.x,s.b.x) &&\n                    std::min(s.a.y,s.b.y)<=y\
    \ && y<=std::max(s.a.y,s.b.y)) { ok=true; break; }\n            }\n          \
    \  want+=ok;\n        }\n        assert(lattice_segment_union_count(p)==want);\n\
    \    }\n    constexpr I c=1000000000;\n    const LatticeSegment wide[]={\n   \
    \     {{-c,-c},{c,c}},{{-c,c},{c,-c}},{{0,-c},{0,c}},{{-c,0},{c,0}},\n       \
    \ {{0,0},{c,0}},{{3,0},{3,0}},{{0,0},{0,0}}};\n    assert(lattice_segment_union_count(wide)==8000000001ULL);\n\
    \    const LatticeSegment noninteger[]={{{-c,0},{c,1}},{{0,-c},{0,c}}};\n    assert(lattice_segment_union_count(noninteger)==2000000003ULL);\n\
    \    std::vector<LatticeSegment> grid;\n    for (int i=0;i<600;++i) {\n      \
    \  grid.push_back({{0,i},{599,i}});\n        grid.push_back({{i,0},{i,599}});\n\
    \    }\n    assert(lattice_segment_union_count(grid)==360000);\n}\n"
  dependsOn:
  - daily/geometry/LatticeSegmentUnionCount.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_lattice_segment_union_count.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_lattice_segment_union_count.cpp
layout: document
redirect_from:
- /library/tests/daily_lattice_segment_union_count.cpp
- /library/tests/daily_lattice_segment_union_count.cpp.html
title: tests/daily_lattice_segment_union_count.cpp
---
