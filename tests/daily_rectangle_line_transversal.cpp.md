---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/RectangleLineTransversal.hpp
    title: "\u3059\u3079\u3066\u306E\u8EF8\u5E73\u884C\u77E9\u5F62\u3068\u4EA4\u308F\
      \u308B\u76F4\u7DDA"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/RectangleLineTransversal.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/RectangleLineTransversal.hpp.html\n\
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
    #line 5 \"daily/geometry/RectangleLineTransversal.hpp\"\n#include <cstddef>\n\
    #line 7 \"daily/geometry/RectangleLineTransversal.hpp\"\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct TransversalRectangle { IntPoint\
    \ low, high; };\nstruct RectangleTransversalLine { std::int64_t a,b,c; }; // a*x+b*y+c=0\n\
    \ninline std::optional<RectangleTransversalLine>\nrectangle_line_transversal(std::span<const\
    \ TransversalRectangle> boxes) {\n    using I=std::int64_t;\n    using Id=std::size_t;\n\
    \    constexpr I lim=1000000000;\n    I xl=-lim,xr=lim;\n    const auto valid=[](IntPoint\
    \ p) {\n        return p.x>=-lim && p.x<=lim && p.y>=-lim && p.y<=lim;\n    };\n\
    \    for (const auto r:boxes) {\n        if (!valid(r.low) || !valid(r.high) ||\
    \ r.low.x>r.high.x || r.low.y>r.high.y)\n            throw std::invalid_argument(\"\
    invalid rectangle line transversal bounds\");\n        xl=std::max(xl,r.low.x);\n\
    \        xr=std::min(xr,r.high.x);\n    }\n    if (boxes.empty()) return RectangleTransversalLine{0,1,0};\n\
    \    if (xl<=xr) return RectangleTransversalLine{1,0,-xl};\n\n    struct Frac\
    \ { I num,den; }; // positive denominator\n    struct Line { I slope,intercept;\
    \ };\n    struct Piece { Line line; Frac start; };\n    const auto less=[](Frac\
    \ a,Frac b) {return a.num*b.den<b.num*a.den;};\n    const auto envelope=[&](std::vector<Line>&\
    \ lines) {\n        std::sort(lines.begin(),lines.end(),[](Line a,Line b) {\n\
    \            return std::tie(a.slope,a.intercept)<std::tie(b.slope,b.intercept);\n\
    \        });\n        std::vector<Piece> h;\n        h.reserve(lines.size());\n\
    \        for (Id i=0;i<lines.size();++i) {\n            const auto f=lines[i];\n\
    \            if (i+1<lines.size() && lines[i+1].slope==f.slope) continue;\n  \
    \          const auto intersect=[&]() {\n                const auto g=h.back().line;\n\
    \                return Frac{g.intercept-f.intercept,f.slope-g.slope};\n     \
    \       };\n            while (h.size()>1 && !less(h.back().start,intersect()))\
    \ h.pop_back();\n            h.push_back({f,h.empty() ? Frac{0,1} : intersect()});\n\
    \        }\n        return h;\n    };\n\n    const auto search=[&](I sign)->std::optional<RectangleTransversalLine>\
    \ {\n        std::vector<Line> lower,negative_upper;\n        lower.reserve(boxes.size());\n\
    \        negative_upper.reserve(boxes.size());\n        for (const auto r:boxes)\
    \ {\n            const I left=sign>0 ? r.low.x : -r.high.x;\n            const\
    \ I right=sign>0 ? r.high.x : -r.low.x;\n            lower.push_back({-right,r.low.y});\n\
    \            negative_upper.push_back({left,-r.high.y});\n        }\n        const\
    \ auto x=envelope(lower), y=envelope(negative_upper);\n        const auto witness=[&](Frac\
    \ s,Line low) {\n            I a=-sign*s.num,b=s.den,c=-(low.slope*s.num+low.intercept*s.den);\n\
    \            const auto g=std::gcd(std::gcd(a,b),c);\n            return RectangleTransversalLine{a/g,b/g,c/g};\n\
    \        };\n        Id i=0,j=0;\n        Frac current{0,1};\n        while (i+1<x.size()\
    \ && !less(current,x[i+1].start)) ++i;\n        while (j+1<y.size() && !less(current,y[j+1].start))\
    \ ++j;\n        while (true) {\n            const auto f=x[i].line,g=y[j].line;\n\
    \            const I slope=f.slope+g.slope, constant=f.intercept+g.intercept;\n\
    \            if (slope*current.num<=-constant*current.den) return witness(current,f);\n\
    \            std::optional<Frac> end;\n            if (i+1<x.size()) end=x[i+1].start;\n\
    \            if (j+1<y.size() && (!end || less(y[j+1].start,*end))) end=y[j+1].start;\n\
    \            if (slope<0) {\n                const Frac zero{constant,-slope};\n\
    \                if (!end || !less(*end,zero)) return witness(zero,f);\n     \
    \       }\n            if (!end) return std::nullopt;\n            current=*end;\n\
    \            if (i+1<x.size() && !less(current,x[i+1].start)) ++i;\n         \
    \   if (j+1<y.size() && !less(current,y[j+1].start)) ++j;\n        }\n    };\n\
    \n    if (auto line=search(1)) return line;\n    return search(-1);\n}\n\n} //\
    \ namespace eez::daily\n#line 2 \"tests/daily_rectangle_line_transversal.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\n\
    using Boxes=std::vector<TransversalRectangle>;\nusing I=std::int64_t;\n\nstatic\
    \ std::array<IntPoint,4> corners(TransversalRectangle r) {\n    return {r.low,IntPoint{r.low.x,r.high.y},r.high,IntPoint{r.high.x,r.low.y}};\n\
    }\n\nstatic bool brute(const Boxes& box) {\n    if (box.empty()) return true;\n\
    \    std::vector<std::array<IntPoint,4>> points;\n    std::vector<IntPoint> all;\n\
    \    for (const auto r:box) {\n        points.push_back(corners(r));\n       \
    \ all.insert(all.end(),points.back().begin(),points.back().end());\n    }\n  \
    \  const auto works=[&](IntPoint a,IntPoint b) {\n        if (a==b) return false;\n\
    \        for (const auto& c:points) {\n            bool below=false,above=false;\n\
    \            for (const auto p:c) {\n                const auto d=cross(a,b,p);\n\
    \                below|=d<=0;\n                above|=d>=0;\n            }\n \
    \           if (!below || !above) return false;\n        }\n        return true;\n\
    \    };\n    for (std::size_t i=0;i<all.size();++i) {\n        const auto a=all[i];\n\
    \        if (works(a,{a.x+1,a.y}) || works(a,{a.x,a.y+1})) return true;\n    \
    \    for (auto j=i+1;j<all.size();++j) if (works(a,all[j])) return true;\n   \
    \ }\n    return false;\n}\n\nstatic void witness(const RectangleTransversalLine&\
    \ line,const Boxes& boxes) {\n    const auto [a,b,c]=line;\n    assert(b>0 ||\
    \ (b==0 && a==1));\n    assert(std::gcd(std::gcd(a,b),c)==1);\n    for (const\
    \ auto r:boxes) {\n        auto v=corners(r);\n        bool lo=false,hi=false;\n\
    \        for (const auto p:v) {\n            const I d=a*p.x+b*p.y+c;\n      \
    \      lo|=d<=0;\n            hi|=d>=0;\n        }\n        assert(lo && hi);\n\
    \    }\n}\n\nstatic void verify(const Boxes& box) {\n    const auto got=rectangle_line_transversal(box);\n\
    \    assert(got.has_value()==brute(box));\n    if (got) witness(*got,box);\n}\n\
    \nint main() {\n    verify({});\n    verify({ { {0,0},{0,0} }, { {2,1},{2,1} },\
    \ { {4,2},{4,2} } });\n    verify({ { {0,0},{0,0} }, { {2,1},{2,1} }, { {4,1},{4,1}\
    \ } });\n    verify({ { {0,0},{0,0} }, { {0,3},{0,3} }, { {0,-2},{0,3} } });\n\
    \    verify({ { {0,0},{1,1} }, { {2,0},{3,1} }, { {4,1},{5,4} } });\n    constexpr\
    \ auto b=1000000000LL;\n    for (const I sign:{-1,1}) {\n        const Boxes near{\
    \ { {b-1,-sign*b},{b-1,-sign*b} }, { {b,sign*b},{b,sign*b} } };\n        const\
    \ auto got=rectangle_line_transversal(near);\n        assert(got && got->a==-sign*2*b\
    \ && got->b==1);\n        witness(*got,near);\n        verify(near);\n       \
    \ verify({ { {-b,-sign},{-b,-sign} }, { {b,sign},{b,sign} }, { {0,0},{0,0} } });\n\
    \    }\n    bool threw=false;\n    try { (void)rectangle_line_transversal(Boxes{\
    \ { {1,0},{0,0} } }); }\n    catch (const std::invalid_argument&) { threw=true;\
    \ }\n    assert(threw);\n\n    std::mt19937 rng(60751);\n    for (int i=0;i<13400;++i)\
    \ {\n        Boxes q(rng()%12);\n        const auto rand=[&](){ return I(int(rng()%17)-8)*(i%3==0\
    \ ? 125000000 : 1); };\n        for (auto& z:q) {\n            const auto a=rand(),b=rand(),c=rand(),d=rand();\n\
    \            if (i%5==0) z={ {a,b},{a,b} };\n            else if (i%5==1) z={\
    \ {a,std::min(b,d)},{a,std::max(b,d)} };\n            else z={ {std::min(a,c),std::min(b,d)},{std::max(a,c),std::max(b,d)}\
    \ };\n        }\n        verify(q);\n    }\n    Boxes many;\n    for (I x=-90000;x<90000;++x)\
    \ {\n        const I y=-3*x+7;\n        many.push_back({ {x,y},{x+2,y+1+x*x%11}\
    \ });\n    }\n    const auto a=rectangle_line_transversal(many);\n    assert(a);\n\
    \    witness(*a,many);\n}\n"
  code: "#include \"../daily/geometry/RectangleLineTransversal.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing Boxes=std::vector<TransversalRectangle>;\n\
    using I=std::int64_t;\n\nstatic std::array<IntPoint,4> corners(TransversalRectangle\
    \ r) {\n    return {r.low,IntPoint{r.low.x,r.high.y},r.high,IntPoint{r.high.x,r.low.y}};\n\
    }\n\nstatic bool brute(const Boxes& box) {\n    if (box.empty()) return true;\n\
    \    std::vector<std::array<IntPoint,4>> points;\n    std::vector<IntPoint> all;\n\
    \    for (const auto r:box) {\n        points.push_back(corners(r));\n       \
    \ all.insert(all.end(),points.back().begin(),points.back().end());\n    }\n  \
    \  const auto works=[&](IntPoint a,IntPoint b) {\n        if (a==b) return false;\n\
    \        for (const auto& c:points) {\n            bool below=false,above=false;\n\
    \            for (const auto p:c) {\n                const auto d=cross(a,b,p);\n\
    \                below|=d<=0;\n                above|=d>=0;\n            }\n \
    \           if (!below || !above) return false;\n        }\n        return true;\n\
    \    };\n    for (std::size_t i=0;i<all.size();++i) {\n        const auto a=all[i];\n\
    \        if (works(a,{a.x+1,a.y}) || works(a,{a.x,a.y+1})) return true;\n    \
    \    for (auto j=i+1;j<all.size();++j) if (works(a,all[j])) return true;\n   \
    \ }\n    return false;\n}\n\nstatic void witness(const RectangleTransversalLine&\
    \ line,const Boxes& boxes) {\n    const auto [a,b,c]=line;\n    assert(b>0 ||\
    \ (b==0 && a==1));\n    assert(std::gcd(std::gcd(a,b),c)==1);\n    for (const\
    \ auto r:boxes) {\n        auto v=corners(r);\n        bool lo=false,hi=false;\n\
    \        for (const auto p:v) {\n            const I d=a*p.x+b*p.y+c;\n      \
    \      lo|=d<=0;\n            hi|=d>=0;\n        }\n        assert(lo && hi);\n\
    \    }\n}\n\nstatic void verify(const Boxes& box) {\n    const auto got=rectangle_line_transversal(box);\n\
    \    assert(got.has_value()==brute(box));\n    if (got) witness(*got,box);\n}\n\
    \nint main() {\n    verify({});\n    verify({ { {0,0},{0,0} }, { {2,1},{2,1} },\
    \ { {4,2},{4,2} } });\n    verify({ { {0,0},{0,0} }, { {2,1},{2,1} }, { {4,1},{4,1}\
    \ } });\n    verify({ { {0,0},{0,0} }, { {0,3},{0,3} }, { {0,-2},{0,3} } });\n\
    \    verify({ { {0,0},{1,1} }, { {2,0},{3,1} }, { {4,1},{5,4} } });\n    constexpr\
    \ auto b=1000000000LL;\n    for (const I sign:{-1,1}) {\n        const Boxes near{\
    \ { {b-1,-sign*b},{b-1,-sign*b} }, { {b,sign*b},{b,sign*b} } };\n        const\
    \ auto got=rectangle_line_transversal(near);\n        assert(got && got->a==-sign*2*b\
    \ && got->b==1);\n        witness(*got,near);\n        verify(near);\n       \
    \ verify({ { {-b,-sign},{-b,-sign} }, { {b,sign},{b,sign} }, { {0,0},{0,0} } });\n\
    \    }\n    bool threw=false;\n    try { (void)rectangle_line_transversal(Boxes{\
    \ { {1,0},{0,0} } }); }\n    catch (const std::invalid_argument&) { threw=true;\
    \ }\n    assert(threw);\n\n    std::mt19937 rng(60751);\n    for (int i=0;i<13400;++i)\
    \ {\n        Boxes q(rng()%12);\n        const auto rand=[&](){ return I(int(rng()%17)-8)*(i%3==0\
    \ ? 125000000 : 1); };\n        for (auto& z:q) {\n            const auto a=rand(),b=rand(),c=rand(),d=rand();\n\
    \            if (i%5==0) z={ {a,b},{a,b} };\n            else if (i%5==1) z={\
    \ {a,std::min(b,d)},{a,std::max(b,d)} };\n            else z={ {std::min(a,c),std::min(b,d)},{std::max(a,c),std::max(b,d)}\
    \ };\n        }\n        verify(q);\n    }\n    Boxes many;\n    for (I x=-90000;x<90000;++x)\
    \ {\n        const I y=-3*x+7;\n        many.push_back({ {x,y},{x+2,y+1+x*x%11}\
    \ });\n    }\n    const auto a=rectangle_line_transversal(many);\n    assert(a);\n\
    \    witness(*a,many);\n}\n"
  dependsOn:
  - daily/geometry/RectangleLineTransversal.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_rectangle_line_transversal.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_rectangle_line_transversal.cpp
layout: document
redirect_from:
- /library/tests/daily_rectangle_line_transversal.cpp
- /library/tests/daily_rectangle_line_transversal.cpp.html
title: tests/daily_rectangle_line_transversal.cpp
---
