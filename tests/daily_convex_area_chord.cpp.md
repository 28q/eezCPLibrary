---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/ConvexAreaChord.hpp
    title: "\u51F8\u591A\u89D2\u5F62\u306E\u6307\u5B9A\u9762\u7A4D\u6BD4\u306B\u6700\
      \u3082\u8FD1\u3044\u5BFE\u89D2\u7DDA"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexHull.hpp
    title: "\u70B9\u96C6\u5408\u306E\u51F8\u5305"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/ConvexAreaChord.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexAreaChord.hpp.html\n\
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
    #line 5 \"daily/geometry/ConvexAreaChord.hpp\"\n#include <cstddef>\n#line 7 \"\
    daily/geometry/ConvexAreaChord.hpp\"\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\nstruct ConvexAreaChord\
    \ {\n    std::size_t first, last;\n    std::uint64_t area_twice, polygon_area_twice;\n\
    \    std::uint64_t error_whole;\n    std::uint32_t error_numerator, error_denominator;\n\
    };\n\n// Polygon vertices in cyclic order, either orientation, no repeated vertices.\n\
    // Collinear consecutive vertices are allowed; both returned pieces have positive\
    \ area.\ninline std::optional<ConvexAreaChord>\nclosest_convex_area_chord(std::span<const\
    \ IntPoint> polygon, std::uint32_t numerator,\n                         std::uint32_t\
    \ denominator) {\n    using U = std::uint64_t;\n    using Id = std::size_t;\n\
    \    if (!denominator || numerator > denominator)\n        throw std::invalid_argument(\"\
    convex area chord fraction outside [0,1]\");\n    for (const auto p : polygon)\n\
    \        if (p.x < -1000000000LL || p.x > 1000000000LL ||\n            p.y < -1000000000LL\
    \ || p.y > 1000000000LL)\n            throw std::invalid_argument(\"convex area\
    \ chord coordinate outside [-1e9,1e9]\");\n    const Id n = polygon.size();\n\
    \    if (n < 4) return std::nullopt;\n    const auto at = [&](Id i) { return polygon[i<n\
    \ ? i : i-n]; };\n    const auto triangle = [&](Id i,Id j,Id k) -> U {\n     \
    \   const auto c=cross(at(i),at(j),at(k));\n        return c<0 ? U(-c) : U(c);\n\
    \    };\n    U total=0;\n    for (Id i=1; i+1<n; ++i) total+=triangle(0,i,i+1);\n\
    \    if (total < 2) return std::nullopt;\n\n    // Separate the target into integer\
    \ and fractional parts without total*numerator.\n    const U b=denominator, small=(total%b)*numerator;\n\
    \    const U whole=(total/b)*numerator+small/b, frac=small%b;\n    const U threshold=std::clamp(whole+(frac!=0),U(1),total-1);\n\
    \    std::optional<ConvexAreaChord> best;\n    const auto consider = [&](Id i,Id\
    \ j,U a) {\n        if (!a || a==total) return;\n        const std::pair<U,U>\
    \ error = a<=whole ? std::pair{whole-a,frac} :\n            (frac ? std::pair{a-whole-1,b-frac}\
    \ : std::pair{a-whole,U(0)});\n        if (!best || error < std::pair<U,U>{best->error_whole,best->error_numerator})\n\
    \            best=ConvexAreaChord{i,j<n ? j : j-n,a,total,error.first,\n     \
    \                           static_cast<std::uint32_t>(error.second),denominator};\n\
    \    };\n\n    Id j=1;\n    U area=0;\n    for (Id i=0; i<n; ++i) {\n        while\
    \ (j<i+2 || (j+2<i+n && area<threshold)) {\n            area+=triangle(i,j,j+1);\n\
    \            ++j;\n        }\n        consider(i,j,area);\n        if (j>i+2)\
    \ consider(i,j-1,area-triangle(i,j-1,j));\n        area-=triangle(i,i+1,j);\n\
    \    }\n    return best;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/ConvexHull.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html\n#line\
    \ 6 \"daily/geometry/ConvexHull.hpp\"\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Counterclockwise from the lexicographic minimum, without a repeated\
    \ endpoint.\ninline std::vector<IntPoint> convex_hull(std::vector<IntPoint> p,\
    \ bool keep_collinear = false) {\n    std::sort(p.begin(), p.end());\n    p.erase(std::unique(p.begin(),\
    \ p.end()), p.end());\n    if (p.size() < 3) return p;\n    if (keep_collinear\
    \ &&\n        std::all_of(p.begin(), p.end(), [&](IntPoint x) { return cross(p.front(),\
    \ p.back(), x) == 0; }))\n        return p;\n    std::vector<IntPoint> h;\n  \
    \  auto add = [&](IntPoint x, std::size_t start) {\n        while (h.size() >=\
    \ start + 2) {\n            auto z = cross(h[h.size() - 2], h.back(), x);\n  \
    \          if (z > 0 || (keep_collinear && z == 0)) break;\n            h.pop_back();\n\
    \        }\n        h.push_back(x);\n    };\n    for (auto x : p) add(x, 0);\n\
    \    const auto start = h.size() - 1;\n    for (std::size_t i = p.size() - 1;\
    \ i > 0; --i) add(p[i - 1], start);\n    h.pop_back();\n    return h;\n}\n\n}\
    \ // namespace eez::daily\n#line 3 \"tests/daily_convex_area_chord.cpp\"\n#include\
    \ <cassert>\n#include <limits>\n#include <random>\n\nusing namespace eez::daily;\n\
    using P = std::vector<IntPoint>;\nusing U = std::uint64_t;\n\nstatic U arc_area(const\
    \ P& p, std::size_t begin,std::size_t end) {\n    std::int64_t s=0;\n    for (auto\
    \ i=begin;i!=end;) {\n        const auto j=(i+1)%p.size();\n        s+=p[i].x*p[j].y-p[i].y*p[j].x;\n\
    \        i=j;\n    }\n    s+=p[end].x*p[begin].y-p[end].y*p[begin].x;\n    return\
    \ s<0 ? -s : s;\n}\n\nstatic void verify(const P& p,std::uint32_t a,std::uint32_t\
    \ b) {\n    const auto got=closest_convex_area_chord(p,a,b);\n    if (p.size()<4)\
    \ { assert(!got); return; }\n    const U total=arc_area(p,0,p.size()-1);\n   \
    \ U best=std::numeric_limits<U>::max();\n    for (std::size_t i=0;i<p.size();++i)\
    \ {\n        for (std::size_t d=2;d+1<p.size();++d) {\n            const U part=arc_area(p,i,(i+d)%p.size());\n\
    \            if (!part || part==total) continue;\n            const U x=part*b,y=total*a;\n\
    \            best=std::min(best,x<y ? y-x : x-y);\n        }\n    }\n    if (best==std::numeric_limits<U>::max())\
    \ { assert(!got); return; }\n    assert(got && got->polygon_area_twice==total\
    \ && got->error_denominator==b);\n    assert(got->first<p.size() && got->last<p.size());\n\
    \    assert(got->last!=got->first && (got->last+1)%p.size()!=got->first &&\n \
    \       (got->first+1)%p.size()!=got->last);\n    assert(got->area_twice==arc_area(p,got->first,got->last));\n\
    \    assert(0<got->area_twice && got->area_twice<total);\n    assert(got->error_numerator<b\
    \ && best==got->error_whole*b+got->error_numerator);\n}\n\nint main() {\n    const\
    \ P samples[]{\n        { {3,0}, {2,3}, {-1,3}, {-3,1}, {-1,-1} },\n        {\
    \ {400000000,400000000}, {-400000000,400000000}, {-400000000,-400000000}, {400000000,-400000000}\
    \ },\n        { {-816,222}, {-801,-757}, {-165,-411}, {733,131}, {835,711}, {-374,979}\
    \ }\n    };\n    const U expected[]{1,1280000000000000000ULL,157889};\n    for\
    \ (int i=0;i<3;++i) {\n        const auto a=closest_convex_area_chord(samples[i],1,4);\n\
    \        assert(a && 4*a->error_whole+a->error_numerator==expected[i]);\n    \
    \    verify(samples[i],1,4);\n    }\n    const P square{ {-1000000000,-1000000000},\
    \ {1000000000,-1000000000},\n                    {1000000000,1000000000}, {-1000000000,1000000000}\
    \ };\n    constexpr auto q=std::numeric_limits<std::uint32_t>::max();\n    const\
    \ auto full=closest_convex_area_chord(square,1,q);\n    assert(full && full->area_twice==4000000000000000000ULL\
    \ &&\n           full->polygon_area_twice==8000000000000000000ULL);\n    assert(full->error_whole==3999999998137354850ULL\
    \ && full->error_numerator==1440369250U);\n    const auto above=closest_convex_area_chord(square,q-1,q);\n\
    \    assert(above && above->error_whole==full->error_whole && above->error_numerator==full->error_numerator);\n\
    \    verify({ {0,0}, {1,0}, {2,0}, {3,0} },1,3);\n\n    std::mt19937 rng(56250);\n\
    \    for (int t=0;t<12100;++t) {\n        P p(rng()%55);\n        for (auto& v:p)\
    \ v={int(rng()%17)-8,int(rng()%17)-8};\n        p=convex_hull(p,t%2==0);\n   \
    \     if (!p.empty()) std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());\n\
    \        if (t%3==0) std::reverse(p.begin(),p.end());\n        const auto d=1U+rng()%1000;\n\
    \        verify(p,rng()%(d+1),d);\n        if (t%7==0) { verify(p,0,1); verify(p,1,1);\
    \ }\n    }\n    bool caught=false;\n    try { (void) closest_convex_area_chord({},1,0);\
    \ } catch (const std::invalid_argument&) { caught=true; }\n    assert(caught);\n\
    \    caught=false;\n    try { (void) closest_convex_area_chord(P{ {0,1000000001}\
    \ },1,2); }\n    catch (const std::invalid_argument&) { caught=true; }\n    assert(caught);\n\
    \n    P weak_square;\n    for (std::int64_t i=0;i<40000;++i) weak_square.push_back({i,0});\n\
    \    for (std::int64_t i=0;i<40000;++i) weak_square.push_back({40000,i});\n  \
    \  for (std::int64_t i=40000;i>0;--i) weak_square.push_back({i,40000});\n    for\
    \ (std::int64_t i=40000;i>0;--i) weak_square.push_back({0,i});\n    const auto\
    \ stress=closest_convex_area_chord(weak_square,1,2);\n    assert(stress && stress->error_whole==0\
    \ && stress->error_numerator==0);\n}\n"
  code: "#include \"../daily/geometry/ConvexAreaChord.hpp\"\n#include \"../daily/geometry/ConvexHull.hpp\"\
    \n#include <cassert>\n#include <limits>\n#include <random>\n\nusing namespace\
    \ eez::daily;\nusing P = std::vector<IntPoint>;\nusing U = std::uint64_t;\n\n\
    static U arc_area(const P& p, std::size_t begin,std::size_t end) {\n    std::int64_t\
    \ s=0;\n    for (auto i=begin;i!=end;) {\n        const auto j=(i+1)%p.size();\n\
    \        s+=p[i].x*p[j].y-p[i].y*p[j].x;\n        i=j;\n    }\n    s+=p[end].x*p[begin].y-p[end].y*p[begin].x;\n\
    \    return s<0 ? -s : s;\n}\n\nstatic void verify(const P& p,std::uint32_t a,std::uint32_t\
    \ b) {\n    const auto got=closest_convex_area_chord(p,a,b);\n    if (p.size()<4)\
    \ { assert(!got); return; }\n    const U total=arc_area(p,0,p.size()-1);\n   \
    \ U best=std::numeric_limits<U>::max();\n    for (std::size_t i=0;i<p.size();++i)\
    \ {\n        for (std::size_t d=2;d+1<p.size();++d) {\n            const U part=arc_area(p,i,(i+d)%p.size());\n\
    \            if (!part || part==total) continue;\n            const U x=part*b,y=total*a;\n\
    \            best=std::min(best,x<y ? y-x : x-y);\n        }\n    }\n    if (best==std::numeric_limits<U>::max())\
    \ { assert(!got); return; }\n    assert(got && got->polygon_area_twice==total\
    \ && got->error_denominator==b);\n    assert(got->first<p.size() && got->last<p.size());\n\
    \    assert(got->last!=got->first && (got->last+1)%p.size()!=got->first &&\n \
    \       (got->first+1)%p.size()!=got->last);\n    assert(got->area_twice==arc_area(p,got->first,got->last));\n\
    \    assert(0<got->area_twice && got->area_twice<total);\n    assert(got->error_numerator<b\
    \ && best==got->error_whole*b+got->error_numerator);\n}\n\nint main() {\n    const\
    \ P samples[]{\n        { {3,0}, {2,3}, {-1,3}, {-3,1}, {-1,-1} },\n        {\
    \ {400000000,400000000}, {-400000000,400000000}, {-400000000,-400000000}, {400000000,-400000000}\
    \ },\n        { {-816,222}, {-801,-757}, {-165,-411}, {733,131}, {835,711}, {-374,979}\
    \ }\n    };\n    const U expected[]{1,1280000000000000000ULL,157889};\n    for\
    \ (int i=0;i<3;++i) {\n        const auto a=closest_convex_area_chord(samples[i],1,4);\n\
    \        assert(a && 4*a->error_whole+a->error_numerator==expected[i]);\n    \
    \    verify(samples[i],1,4);\n    }\n    const P square{ {-1000000000,-1000000000},\
    \ {1000000000,-1000000000},\n                    {1000000000,1000000000}, {-1000000000,1000000000}\
    \ };\n    constexpr auto q=std::numeric_limits<std::uint32_t>::max();\n    const\
    \ auto full=closest_convex_area_chord(square,1,q);\n    assert(full && full->area_twice==4000000000000000000ULL\
    \ &&\n           full->polygon_area_twice==8000000000000000000ULL);\n    assert(full->error_whole==3999999998137354850ULL\
    \ && full->error_numerator==1440369250U);\n    const auto above=closest_convex_area_chord(square,q-1,q);\n\
    \    assert(above && above->error_whole==full->error_whole && above->error_numerator==full->error_numerator);\n\
    \    verify({ {0,0}, {1,0}, {2,0}, {3,0} },1,3);\n\n    std::mt19937 rng(56250);\n\
    \    for (int t=0;t<12100;++t) {\n        P p(rng()%55);\n        for (auto& v:p)\
    \ v={int(rng()%17)-8,int(rng()%17)-8};\n        p=convex_hull(p,t%2==0);\n   \
    \     if (!p.empty()) std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());\n\
    \        if (t%3==0) std::reverse(p.begin(),p.end());\n        const auto d=1U+rng()%1000;\n\
    \        verify(p,rng()%(d+1),d);\n        if (t%7==0) { verify(p,0,1); verify(p,1,1);\
    \ }\n    }\n    bool caught=false;\n    try { (void) closest_convex_area_chord({},1,0);\
    \ } catch (const std::invalid_argument&) { caught=true; }\n    assert(caught);\n\
    \    caught=false;\n    try { (void) closest_convex_area_chord(P{ {0,1000000001}\
    \ },1,2); }\n    catch (const std::invalid_argument&) { caught=true; }\n    assert(caught);\n\
    \n    P weak_square;\n    for (std::int64_t i=0;i<40000;++i) weak_square.push_back({i,0});\n\
    \    for (std::int64_t i=0;i<40000;++i) weak_square.push_back({40000,i});\n  \
    \  for (std::int64_t i=40000;i>0;--i) weak_square.push_back({i,40000});\n    for\
    \ (std::int64_t i=40000;i>0;--i) weak_square.push_back({0,i});\n    const auto\
    \ stress=closest_convex_area_chord(weak_square,1,2);\n    assert(stress && stress->error_whole==0\
    \ && stress->error_numerator==0);\n}\n"
  dependsOn:
  - daily/geometry/ConvexAreaChord.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/ConvexHull.hpp
  isVerificationFile: false
  path: tests/daily_convex_area_chord.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_convex_area_chord.cpp
layout: document
redirect_from:
- /library/tests/daily_convex_area_chord.cpp
- /library/tests/daily_convex_area_chord.cpp.html
title: tests/daily_convex_area_chord.cpp
---
