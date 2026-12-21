---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexHull.hpp
    title: "\u70B9\u96C6\u5408\u306E\u51F8\u5305"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/MaximumAreaQuadrilateral.hpp
    title: "\u70B9\u96C6\u5408\u304B\u3089\u4F5C\u308B\u6700\u5927\u9762\u7A4D\u306E\
      \u56DB\u89D2\u5F62"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/MaximumAreaQuadrilateral.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/MaximumAreaQuadrilateral.hpp.html\n\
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
    #line 5 \"daily/geometry/MaximumAreaQuadrilateral.hpp\"\n#include <array>\n#include\
    \ <cstddef>\n#line 8 \"daily/geometry/MaximumAreaQuadrilateral.hpp\"\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\n\
    \nstruct AreaQuadrilateral {\n    std::array<std::size_t,4> indices;\n    std::int64_t\
    \ area_twice;\n};\n\nnamespace quadrilateral_detail {\ninline void validate(std::span<const\
    \ IntPoint> p) {\n    constexpr auto b = 1000000000LL;\n    for (const auto v\
    \ : p)\n        if (v.x < -b || v.x > b || v.y < -b || v.y > b)\n            throw\
    \ std::invalid_argument(\"maximum area quadrilateral coordinate outside [-1e9,1e9]\"\
    );\n}\n} // namespace quadrilateral_detail\n\ninline std::optional<AreaQuadrilateral>\n\
    maximum_area_quadrilateral(std::span<const IntPoint> p) {\n    quadrilateral_detail::validate(p);\n\
    \    const auto n = p.size();\n    std::optional<AreaQuadrilateral> best;\n  \
    \  for (std::size_t i=0; i<n; ++i) {\n        for (std::size_t j=i+1; j<n; ++j)\
    \ {\n            std::int64_t mn = 0, mx = 0;\n            std::size_t lo = 0,\
    \ hi = 0;\n            for (std::size_t k=0; k<n; ++k) {\n                const\
    \ auto a = cross(p[i],p[j],p[k]);\n                if (a < mn) { mn = a; lo =\
    \ k; }\n                if (a > mx) { mx = a; hi = k; }\n            }\n     \
    \       if (mn && mx && (!best || mx-mn > best->area_twice))\n               \
    \ best = AreaQuadrilateral{ {i,lo,j,hi}, mx-mn };\n        }\n    }\n    return\
    \ best;\n}\n\n// Requires the vertices of a strictly convex polygon in consecutive\
    \ cyclic order.\ninline std::optional<AreaQuadrilateral>\nmaximum_area_convex_quadrilateral(std::span<const\
    \ IntPoint> p) {\n    quadrilateral_detail::validate(p);\n    const auto n = p.size();\n\
    \    if (n < 4) return std::nullopt;\n    const bool reverse = cross(p[0],p[1],p[2])\
    \ < 0;\n    const auto index = [&](std::size_t i) {\n        if (i >= n) i -=\
    \ n;\n        return reverse ? n - 1 - i : i;\n    };\n    const auto at = [&](std::size_t\
    \ i) { return p[index(i)]; };\n    AreaQuadrilateral best{{0,0,0,0},0};\n    for\
    \ (std::size_t i=0; i<n; ++i) {\n        std::size_t a = i+1, b = i+3;\n     \
    \   for (std::size_t j=i+2; j+1<i+n; ++j) {\n            b = std::max(b,j+1);\n\
    \            auto lo = cross(at(i),at(a),at(j));\n            while (a+1 < j)\
    \ {\n                const auto v = cross(at(i),at(a+1),at(j));\n            \
    \    if (v < lo) break;\n                lo = v;\n                ++a;\n     \
    \       }\n            auto hi = cross(at(i),at(j),at(b));\n            while\
    \ (b+1 < i+n) {\n                const auto v = cross(at(i),at(j),at(b+1));\n\
    \                if (v < hi) break;\n                hi = v;\n               \
    \ ++b;\n            }\n            if (lo+hi > best.area_twice)\n            \
    \    best = AreaQuadrilateral{ {index(i),index(a),index(j),index(b)}, lo+hi };\n\
    \        }\n    }\n    return best;\n}\n\n} // namespace eez::daily\n#line 2 \"\
    daily/geometry/ConvexHull.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html\n\
    #line 6 \"daily/geometry/ConvexHull.hpp\"\n#include <vector>\n\nnamespace eez::daily\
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
    \ // namespace eez::daily\n#line 3 \"tests/daily_maximum_area_quadrilateral.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ Points = std::vector<IntPoint>;\nusing Quad = std::array<std::size_t,4>;\n\n\
    static std::int64_t area(const Points& p,const Quad& q) {\n    std::int64_t pos=0,\
    \ neg=0;\n    for (unsigned i=0; i<4; ++i) {\n        const auto a = p[q[i]],\
    \ b = p[q[(i+1)%4]];\n        pos += a.x*b.y;\n        neg += b.x*a.y;\n    }\n\
    \    return pos-neg;\n}\n\nstatic bool simple(const Points& p,const Quad& q) {\n\
    \    for (unsigned i=0; i<4; ++i)\n        for (unsigned j=i+1; j<4; ++j)\n  \
    \          if (p[q[i]] == p[q[j]]) return false;\n    return segment_relation(p[q[0]],p[q[1]],p[q[2]],p[q[3]])\
    \ == SegmentRelation::disjoint\n        && segment_relation(p[q[1]],p[q[2]],p[q[3]],p[q[0]])\
    \ == SegmentRelation::disjoint;\n}\n\nstatic std::int64_t brute(const Points&\
    \ p) {\n    const auto n=p.size();\n    std::int64_t best=0;\n    for (std::size_t\
    \ i=0; i<n; ++i)\n        for (std::size_t j=i+1; j<n; ++j)\n            for (std::size_t\
    \ k=j+1; k<n; ++k)\n                for (std::size_t l=k+1; l<n; ++l) {\n    \
    \                Quad q{i,j,k,l};\n                    do {\n                \
    \        if (simple(p,q)) best=std::max(best,area(p,q));\n                   \
    \ } while (std::next_permutation(q.begin()+1,q.end()));\n                }\n \
    \   return best;\n}\n\nstatic void verify(const Points& p, bool convex=false)\
    \ {\n    const auto best=brute(p);\n    const auto got=convex ? maximum_area_convex_quadrilateral(p)\
    \ : maximum_area_quadrilateral(p);\n    assert(got.has_value() == (best != 0));\n\
    \    if (!got) return;\n    for (const auto i : got->indices) assert(i < p.size());\n\
    \    assert(simple(p,got->indices));\n    assert(got->area_twice == best && area(p,got->indices)\
    \ == best);\n}\n\nint main() {\n    const Points sample{ {0,0}, {0,4}, {4,0},\
    \ {4,4}, {2,3} };\n    assert(maximum_area_quadrilateral(sample)->area_twice ==\
    \ 32);\n    verify({ {0,0}, {6,0}, {0,6}, {1,1} }); // only concave quadrilaterals\n\
    \    verify({ {0,0}, {1,0}, {2,0}, {0,1} }); // straight turn permitted\n    verify({\
    \ {0,0}, {1,0}, {2,0}, {3,0}, {3,0} });\n    const Points wide{ {-1000000000,-1000000000},\
    \ {1000000000,-1000000000},\n                       {1000000000,1000000000}, {-1000000000,1000000000}\
    \ };\n    verify(wide);\n    verify(wide,true);\n    assert(maximum_area_convex_quadrilateral(wide)->area_twice\
    \ == 8000000000000000000LL);\n    bool threw=false;\n    try { (void)maximum_area_quadrilateral(Points{\
    \ {1000000001,0} }); }\n    catch (const std::invalid_argument&) { threw=true;\
    \ }\n    assert(threw);\n    for (unsigned mask=0; mask<(1U<<9); ++mask) {\n \
    \       Points p;\n        for (int i=0; i<9; ++i) if ((mask>>i)&1) p.push_back({i/3,i%3});\n\
    \        verify(p);\n        verify(convex_hull(p),true);\n    }\n\n    std::mt19937\
    \ rng(52340);\n    for (int t=0; t<8200; ++t) {\n        Points p(rng()%14);\n\
    \        const int s=t%4==0 ? 250000000 : 1;\n        for (auto& z : p) z={std::int64_t(int(rng()%9)-4)*s,std::int64_t(int(rng()%9)-4)*s};\n\
    \        verify(p);\n        auto hull=convex_hull(p);\n        if (!hull.empty())\
    \ std::rotate(hull.begin(),hull.begin()+rng()%hull.size(),hull.end());\n     \
    \   if (t%2) std::reverse(hull.begin(),hull.end());\n        verify(hull,true);\n\
    \    }\n    for (int t=4; t<70; ++t) {\n        Points parabola;\n        for\
    \ (int i=0; i<t; ++i) parabola.push_back({i,i*i});\n        const auto a=maximum_area_quadrilateral(parabola),\
    \ b=maximum_area_convex_quadrilateral(parabola);\n        assert(a && b && a->area_twice\
    \ == b->area_twice);\n    }\n    Points stress;\n    for (int i=0; i<1800; ++i)\
    \ stress.push_back({i,i*i});\n    const auto a=maximum_area_convex_quadrilateral(stress);\n\
    \    assert(a && simple(stress,a->indices) && area(stress,a->indices) == a->area_twice);\n\
    }\n"
  code: "#include \"../daily/geometry/MaximumAreaQuadrilateral.hpp\"\n#include \"\
    ../daily/geometry/ConvexHull.hpp\"\n#include <cassert>\n#include <random>\n\n\
    using namespace eez::daily;\nusing Points = std::vector<IntPoint>;\nusing Quad\
    \ = std::array<std::size_t,4>;\n\nstatic std::int64_t area(const Points& p,const\
    \ Quad& q) {\n    std::int64_t pos=0, neg=0;\n    for (unsigned i=0; i<4; ++i)\
    \ {\n        const auto a = p[q[i]], b = p[q[(i+1)%4]];\n        pos += a.x*b.y;\n\
    \        neg += b.x*a.y;\n    }\n    return pos-neg;\n}\n\nstatic bool simple(const\
    \ Points& p,const Quad& q) {\n    for (unsigned i=0; i<4; ++i)\n        for (unsigned\
    \ j=i+1; j<4; ++j)\n            if (p[q[i]] == p[q[j]]) return false;\n    return\
    \ segment_relation(p[q[0]],p[q[1]],p[q[2]],p[q[3]]) == SegmentRelation::disjoint\n\
    \        && segment_relation(p[q[1]],p[q[2]],p[q[3]],p[q[0]]) == SegmentRelation::disjoint;\n\
    }\n\nstatic std::int64_t brute(const Points& p) {\n    const auto n=p.size();\n\
    \    std::int64_t best=0;\n    for (std::size_t i=0; i<n; ++i)\n        for (std::size_t\
    \ j=i+1; j<n; ++j)\n            for (std::size_t k=j+1; k<n; ++k)\n          \
    \      for (std::size_t l=k+1; l<n; ++l) {\n                    Quad q{i,j,k,l};\n\
    \                    do {\n                        if (simple(p,q)) best=std::max(best,area(p,q));\n\
    \                    } while (std::next_permutation(q.begin()+1,q.end()));\n \
    \               }\n    return best;\n}\n\nstatic void verify(const Points& p,\
    \ bool convex=false) {\n    const auto best=brute(p);\n    const auto got=convex\
    \ ? maximum_area_convex_quadrilateral(p) : maximum_area_quadrilateral(p);\n  \
    \  assert(got.has_value() == (best != 0));\n    if (!got) return;\n    for (const\
    \ auto i : got->indices) assert(i < p.size());\n    assert(simple(p,got->indices));\n\
    \    assert(got->area_twice == best && area(p,got->indices) == best);\n}\n\nint\
    \ main() {\n    const Points sample{ {0,0}, {0,4}, {4,0}, {4,4}, {2,3} };\n  \
    \  assert(maximum_area_quadrilateral(sample)->area_twice == 32);\n    verify({\
    \ {0,0}, {6,0}, {0,6}, {1,1} }); // only concave quadrilaterals\n    verify({\
    \ {0,0}, {1,0}, {2,0}, {0,1} }); // straight turn permitted\n    verify({ {0,0},\
    \ {1,0}, {2,0}, {3,0}, {3,0} });\n    const Points wide{ {-1000000000,-1000000000},\
    \ {1000000000,-1000000000},\n                       {1000000000,1000000000}, {-1000000000,1000000000}\
    \ };\n    verify(wide);\n    verify(wide,true);\n    assert(maximum_area_convex_quadrilateral(wide)->area_twice\
    \ == 8000000000000000000LL);\n    bool threw=false;\n    try { (void)maximum_area_quadrilateral(Points{\
    \ {1000000001,0} }); }\n    catch (const std::invalid_argument&) { threw=true;\
    \ }\n    assert(threw);\n    for (unsigned mask=0; mask<(1U<<9); ++mask) {\n \
    \       Points p;\n        for (int i=0; i<9; ++i) if ((mask>>i)&1) p.push_back({i/3,i%3});\n\
    \        verify(p);\n        verify(convex_hull(p),true);\n    }\n\n    std::mt19937\
    \ rng(52340);\n    for (int t=0; t<8200; ++t) {\n        Points p(rng()%14);\n\
    \        const int s=t%4==0 ? 250000000 : 1;\n        for (auto& z : p) z={std::int64_t(int(rng()%9)-4)*s,std::int64_t(int(rng()%9)-4)*s};\n\
    \        verify(p);\n        auto hull=convex_hull(p);\n        if (!hull.empty())\
    \ std::rotate(hull.begin(),hull.begin()+rng()%hull.size(),hull.end());\n     \
    \   if (t%2) std::reverse(hull.begin(),hull.end());\n        verify(hull,true);\n\
    \    }\n    for (int t=4; t<70; ++t) {\n        Points parabola;\n        for\
    \ (int i=0; i<t; ++i) parabola.push_back({i,i*i});\n        const auto a=maximum_area_quadrilateral(parabola),\
    \ b=maximum_area_convex_quadrilateral(parabola);\n        assert(a && b && a->area_twice\
    \ == b->area_twice);\n    }\n    Points stress;\n    for (int i=0; i<1800; ++i)\
    \ stress.push_back({i,i*i});\n    const auto a=maximum_area_convex_quadrilateral(stress);\n\
    \    assert(a && simple(stress,a->indices) && area(stress,a->indices) == a->area_twice);\n\
    }\n"
  dependsOn:
  - daily/geometry/MaximumAreaQuadrilateral.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/ConvexHull.hpp
  isVerificationFile: false
  path: tests/daily_maximum_area_quadrilateral.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_maximum_area_quadrilateral.cpp
layout: document
redirect_from:
- /library/tests/daily_maximum_area_quadrilateral.cpp
- /library/tests/daily_maximum_area_quadrilateral.cpp.html
title: tests/daily_maximum_area_quadrilateral.cpp
---
