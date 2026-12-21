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
    path: daily/geometry/PolygonCycleIsometries.hpp
    title: "\u591A\u89D2\u5F62\u306E\u9802\u70B9\u5217\u3092\u4FDD\u3064\u56DE\u8EE2\
      \u3068\u93E1\u6620"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/PolygonCycleIsometries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonCycleIsometries.hpp.html\n\
    #line 2 \"daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const Seq&\
    \ s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> pi(n);\n\
    \    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n    \
    \    while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k]) ++k;\n\
    \        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class Pattern>\n\
    std::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern& pattern)\
    \ {\n    const std::size_t n = text.size(), m = pattern.size();\n    if (!m) {\n\
    \        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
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
    #line 6 \"daily/geometry/PolygonCycleIsometries.hpp\"\n#include <array>\n#line\
    \ 9 \"daily/geometry/PolygonCycleIsometries.hpp\"\n#include <limits>\n#include\
    \ <span>\n#include <stdexcept>\n#line 13 \"daily/geometry/PolygonCycleIsometries.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct PolygonCycleReflection {\n    std::size_t\
    \ vertex0_image;\n    std::size_t axis_source,axis_image; // perpendicular bisector\
    \ of these two vertices\n};\nstruct PolygonCycleIsometries {\n    std::vector<std::size_t>\
    \ rotations;\n    std::vector<PolygonCycleReflection> reflections;\n};\n\n// All\
    \ plane isometries preserving the marked vertices of a simple polygon.\ninline\
    \ PolygonCycleIsometries polygon_cycle_isometries(std::span<const IntPoint> polygon)\
    \ {\n    using Id=std::size_t;\n    using I=std::int64_t;\n    using Signature=std::array<I,3>;\n\
    \    const Id n=polygon.size();\n    if (n<3) throw std::invalid_argument(\"polygon\
    \ cycle isometries need at least three vertices\");\n    if (n>std::numeric_limits<Id>::max()/2)\
    \ throw std::length_error(\"polygon cycle too large\");\n    for (const auto p:polygon)\n\
    \        if (p.x < -1000000000LL || p.x > 1000000000LL ||\n            p.y < -1000000000LL\
    \ || p.y > 1000000000LL)\n            throw std::invalid_argument(\"polygon cycle\
    \ coordinate outside [-1e9,1e9]\");\n    std::vector<IntPoint> edges;\n    edges.reserve(n);\n\
    \    for (Id i=0;i<n;++i) {\n        const auto a=polygon[i],b=polygon[(i+1)%n];\n\
    \        if (a==b) throw std::invalid_argument(\"polygon cycle has a zero edge\"\
    );\n        edges.push_back({b.x-a.x,b.y-a.y});\n    }\n    std::vector<Signature>\
    \ forward;\n    forward.reserve(n);\n    for (Id i=0;i<n;++i) {\n        const\
    \ auto a=edges[i],b=edges[(i+1)%n];\n        forward.push_back({a.x*a.x+a.y*a.y,a.x*b.x+a.y*b.y,a.x*b.y-a.y*b.x});\n\
    \    }\n\n    struct CycleView {\n        const std::vector<Signature>& sig;\n\
    \        std::size_t size() const {return 2*sig.size()-1;}\n        const Signature&\
    \ operator[](Id i) const {return sig[i%sig.size()];}\n    };\n    PolygonCycleIsometries\
    \ out;\n    out.rotations=kmp_occurrences(CycleView{forward},forward);\n    //\
    \ Reverse the vertex cycle and mirror it. The two reversals of the\n    // determinant\
    \ sign cancel; the length still belongs to the first edge.\n    std::vector<Signature>\
    \ mirrored;\n    mirrored.reserve(n);\n    for (Id i=0;i<n;++i) {\n        const\
    \ Id j=n-1-i,k=j ? j-1 : n-1;\n        mirrored.push_back({forward[j][0],forward[k][1],forward[k][2]});\n\
    \    }\n    for (const auto k:kmp_occurrences(CycleView{mirrored},forward)) {\n\
    \        const Id image=k ? n-k : 0;\n        out.reflections.push_back(image\
    \ ? PolygonCycleReflection{image,0,image}\n                                  \
    \      : PolygonCycleReflection{0,1,n-1});\n    }\n    const auto first=out.reflections.begin()+\n\
    \        (!out.reflections.empty() && out.reflections.front().vertex0_image==0);\n\
    \    std::reverse(first,out.reflections.end());\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/geometry/ConvexHull.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html\n\
    #line 7 \"daily/geometry/ConvexHull.hpp\"\n\nnamespace eez::daily {\n\n// Counterclockwise\
    \ from the lexicographic minimum, without a repeated endpoint.\ninline std::vector<IntPoint>\
    \ convex_hull(std::vector<IntPoint> p, bool keep_collinear = false) {\n    std::sort(p.begin(),\
    \ p.end());\n    p.erase(std::unique(p.begin(), p.end()), p.end());\n    if (p.size()\
    \ < 3) return p;\n    if (keep_collinear &&\n        std::all_of(p.begin(), p.end(),\
    \ [&](IntPoint x) { return cross(p.front(), p.back(), x) == 0; }))\n        return\
    \ p;\n    std::vector<IntPoint> h;\n    auto add = [&](IntPoint x, std::size_t\
    \ start) {\n        while (h.size() >= start + 2) {\n            auto z = cross(h[h.size()\
    \ - 2], h.back(), x);\n            if (z > 0 || (keep_collinear && z == 0)) break;\n\
    \            h.pop_back();\n        }\n        h.push_back(x);\n    };\n    for\
    \ (auto x : p) add(x, 0);\n    const auto start = h.size() - 1;\n    for (std::size_t\
    \ i = p.size() - 1; i > 0; --i) add(p[i - 1], start);\n    h.pop_back();\n   \
    \ return h;\n}\n\n} // namespace eez::daily\n#line 3 \"tests/daily_polygon_cycle_isometries.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ Poly=std::vector<IntPoint>;\nusing I=std::int64_t;\nusing Id=std::size_t;\n\n\
    static void verify(const Poly& p) {\n    const auto n=p.size();\n    const auto\
    \ got=polygon_cycle_isometries(p);\n    std::vector<Id> rotations,reflections;\n\
    \    for (bool reverse:{false,true})\n        for (Id k=0;k<n;++k) {\n       \
    \     const auto f=[&](Id x){return (k+(reverse ? n-x : x))%n;};\n           \
    \ bool ok=true;\n            for (Id i=0;i<n && ok;++i)\n                for (Id\
    \ j=i+1;j<n;++j)\n                    if (squared_distance(p[i],p[j])!=squared_distance(p[f(i)],p[f(j)]))\
    \ {\n                        ok=false;break;\n                    }\n        \
    \    if (ok) (reverse ? reflections : rotations).push_back(k);\n        }\n  \
    \  assert(got.rotations==rotations && got.reflections.size()==reflections.size());\n\
    \    for (Id t=0;t<reflections.size();++t) {\n        const auto [k,u,v]=got.reflections[t];\n\
    \        assert(k==reflections[t] && u<n && v<n && u!=v && v==(k+n-u)%n);\n  \
    \      const auto a=p[u],b=p[v];\n        const auto dx=b.x-a.x,dy=b.y-a.y;\n\
    \        for (Id i=0;i<n;++i) {\n            const auto x=p[i],y=p[(k+n-i)%n];\n\
    \            assert(dx*(x.x+y.x-a.x-b.x)==-dy*(x.y+y.y-a.y-b.y));\n          \
    \  assert(dx*(y.y-x.y)==dy*(y.x-x.x));\n        }\n    }\n}\n\nint main() {\n\
    \    verify({ {0,0},{4,0},{4,4},{0,4} });\n    verify({ {0,0},{7,0},{7,4},{0,4}\
    \ });\n    verify({ {0,0},{4,0},{0,4} });\n    verify({ {0,0},{3,0},{0,5} });\n\
    \    verify({ {0,0},{2,0},{4,0},{4,4},{0,4} }); // asymmetric marking of symmetric\
    \ region\n    verify({ {0,0},{4,0},{4,4},{3,4},{3,1},{1,1},{1,4},{0,4} });\n \
    \   constexpr I b=1000000000;\n    verify({ {-b,-b},{b,-b},{b,b},{-b,b} });\n\
    \    bool caught=false;\n    try { (void)polygon_cycle_isometries(Poly{{0,0},{0,0},{1,1}});\
    \ }\n    catch (const std::invalid_argument&) {caught=true;}\n    assert(caught);\n\
    \n    std::mt19937 rng(73277);\n    for (int t=0;t<13600;++t) {\n        Poly\
    \ p;\n        if (t%3) {\n            p.resize(3+rng()%27);\n            for (auto&\
    \ z:p) z={int(rng()%31)-15,int(rng()%31)-15};\n            p=convex_hull(p,t%7==0);\n\
    \            if (p.size()<3 || !cross(p[0],p[1],p.back())) {\n               \
    \ p=convex_hull(p);\n                if (p.size()<3) continue;\n            }\n\
    \        } else {\n            const auto w=2+I(rng()%13);\n            for (I\
    \ i=0;i<w;++i) p.push_back({i,-1-I(rng()%8)});\n            for (I i=w;i-- >0;)\
    \ p.push_back({i,1+I(rng()%8)});\n        }\n        if (t%2) std::reverse(p.begin(),p.end());\n\
    \        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());\n        if\
    \ (t%4==0) for (auto& z:p) z={z.x-z.y+100,z.x+z.y+29};\n        verify(p);\n \
    \   }\n    Poly many;\n    constexpr I w=30000;\n    for (I i=0;i<w;++i) many.push_back({i,0});\n\
    \    for (I i=0;i<w;++i) many.push_back({w,i});\n    for (I i=w;i>0;--i) many.push_back({i,w});\n\
    \    for (I i=w;i>0;--i) many.push_back({0,i});\n    const auto large=polygon_cycle_isometries(many);\n\
    \    assert(large.rotations.size()==4 && large.reflections.size()==4);\n}\n"
  code: "#include \"../daily/geometry/PolygonCycleIsometries.hpp\"\n#include \"../daily/geometry/ConvexHull.hpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ Poly=std::vector<IntPoint>;\nusing I=std::int64_t;\nusing Id=std::size_t;\n\n\
    static void verify(const Poly& p) {\n    const auto n=p.size();\n    const auto\
    \ got=polygon_cycle_isometries(p);\n    std::vector<Id> rotations,reflections;\n\
    \    for (bool reverse:{false,true})\n        for (Id k=0;k<n;++k) {\n       \
    \     const auto f=[&](Id x){return (k+(reverse ? n-x : x))%n;};\n           \
    \ bool ok=true;\n            for (Id i=0;i<n && ok;++i)\n                for (Id\
    \ j=i+1;j<n;++j)\n                    if (squared_distance(p[i],p[j])!=squared_distance(p[f(i)],p[f(j)]))\
    \ {\n                        ok=false;break;\n                    }\n        \
    \    if (ok) (reverse ? reflections : rotations).push_back(k);\n        }\n  \
    \  assert(got.rotations==rotations && got.reflections.size()==reflections.size());\n\
    \    for (Id t=0;t<reflections.size();++t) {\n        const auto [k,u,v]=got.reflections[t];\n\
    \        assert(k==reflections[t] && u<n && v<n && u!=v && v==(k+n-u)%n);\n  \
    \      const auto a=p[u],b=p[v];\n        const auto dx=b.x-a.x,dy=b.y-a.y;\n\
    \        for (Id i=0;i<n;++i) {\n            const auto x=p[i],y=p[(k+n-i)%n];\n\
    \            assert(dx*(x.x+y.x-a.x-b.x)==-dy*(x.y+y.y-a.y-b.y));\n          \
    \  assert(dx*(y.y-x.y)==dy*(y.x-x.x));\n        }\n    }\n}\n\nint main() {\n\
    \    verify({ {0,0},{4,0},{4,4},{0,4} });\n    verify({ {0,0},{7,0},{7,4},{0,4}\
    \ });\n    verify({ {0,0},{4,0},{0,4} });\n    verify({ {0,0},{3,0},{0,5} });\n\
    \    verify({ {0,0},{2,0},{4,0},{4,4},{0,4} }); // asymmetric marking of symmetric\
    \ region\n    verify({ {0,0},{4,0},{4,4},{3,4},{3,1},{1,1},{1,4},{0,4} });\n \
    \   constexpr I b=1000000000;\n    verify({ {-b,-b},{b,-b},{b,b},{-b,b} });\n\
    \    bool caught=false;\n    try { (void)polygon_cycle_isometries(Poly{{0,0},{0,0},{1,1}});\
    \ }\n    catch (const std::invalid_argument&) {caught=true;}\n    assert(caught);\n\
    \n    std::mt19937 rng(73277);\n    for (int t=0;t<13600;++t) {\n        Poly\
    \ p;\n        if (t%3) {\n            p.resize(3+rng()%27);\n            for (auto&\
    \ z:p) z={int(rng()%31)-15,int(rng()%31)-15};\n            p=convex_hull(p,t%7==0);\n\
    \            if (p.size()<3 || !cross(p[0],p[1],p.back())) {\n               \
    \ p=convex_hull(p);\n                if (p.size()<3) continue;\n            }\n\
    \        } else {\n            const auto w=2+I(rng()%13);\n            for (I\
    \ i=0;i<w;++i) p.push_back({i,-1-I(rng()%8)});\n            for (I i=w;i-- >0;)\
    \ p.push_back({i,1+I(rng()%8)});\n        }\n        if (t%2) std::reverse(p.begin(),p.end());\n\
    \        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());\n        if\
    \ (t%4==0) for (auto& z:p) z={z.x-z.y+100,z.x+z.y+29};\n        verify(p);\n \
    \   }\n    Poly many;\n    constexpr I w=30000;\n    for (I i=0;i<w;++i) many.push_back({i,0});\n\
    \    for (I i=0;i<w;++i) many.push_back({w,i});\n    for (I i=w;i>0;--i) many.push_back({i,w});\n\
    \    for (I i=w;i>0;--i) many.push_back({0,i});\n    const auto large=polygon_cycle_isometries(many);\n\
    \    assert(large.rotations.size()==4 && large.reflections.size()==4);\n}\n"
  dependsOn:
  - daily/geometry/PolygonCycleIsometries.hpp
  - daily/string/PrefixFunction.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/ConvexHull.hpp
  isVerificationFile: false
  path: tests/daily_polygon_cycle_isometries.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_polygon_cycle_isometries.cpp
layout: document
redirect_from:
- /library/tests/daily_polygon_cycle_isometries.cpp
- /library/tests/daily_polygon_cycle_isometries.cpp.html
title: tests/daily_polygon_cycle_isometries.cpp
---
