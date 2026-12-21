---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/MinimumPositiveTriangle.hpp
    title: "\u6B63\u306E\u9762\u7A4D\u304C\u6700\u5C0F\u3068\u306A\u308B\u4E09\u89D2\
      \u5F62"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/MinimumPositiveTriangle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/MinimumPositiveTriangle.hpp.html\n\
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
    #line 5 \"daily/geometry/MinimumPositiveTriangle.hpp\"\n#include <array>\n#include\
    \ <cstddef>\n#line 8 \"daily/geometry/MinimumPositiveTriangle.hpp\"\n#include\
    \ <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct MinimumPositiveTriangle\
    \ {\n    std::int64_t twice_area;\n    std::array<std::size_t,3> vertices;\n};\n\
    \ninline std::optional<MinimumPositiveTriangle> minimum_positive_triangle(\n \
    \   std::span<const IntPoint> points) {\n    using Z=std::size_t;\n    using I=std::int64_t;\n\
    \    std::vector<std::pair<IntPoint,Z>> p;\n    p.reserve(points.size());\n  \
    \  for (Z i=0;i<points.size();++i) {\n        const auto a=points[i];\n      \
    \  constexpr I bound=1000000000;\n        if (a.x < -bound || a.x > bound || a.y\
    \ < -bound || a.y > bound)\n            throw std::out_of_range(\"minimum triangle\
    \ coordinate out of range\");\n        p.emplace_back(a,i);\n    }\n    std::sort(p.begin(),p.end());\n\
    \    p.erase(std::unique(p.begin(),p.end(),[](const auto& a,const auto& b){return\
    \ a.first==b.first;}),p.end());\n    const auto n=p.size();\n    if (n<3) return\
    \ std::nullopt;\n\n    struct Event { IntPoint d; Z a,b; };\n    std::vector<Event>\
    \ events;\n    const auto a=n%2?n:n/2,b=n%2?(n-1)/2:n-1;\n    if (a>events.max_size()/b)\
    \ throw std::length_error(\"too many minimum triangle events\");\n    events.reserve(a*b);\n\
    \    for (Z i=0;i<n;++i) for (auto j=i+1;j<n;++j) {\n        const auto x=p[i].first,y=p[j].first;\n\
    \        events.push_back({{y.x-x.x,y.y-x.y},i,j});\n    }\n    auto turn=[](IntPoint\
    \ a,IntPoint b){return a.x*b.y-a.y*b.x;};\n    // All event angles lie in (-pi/2,\
    \ pi/2]. Initially the projections\n    // just after -pi/2 are ordered by (x,y);\
    \ equal blocks reverse at each event.\n    std::sort(events.begin(),events.end(),[&](const\
    \ Event& a,const Event& b){return turn(a.d,b.d)>0;});\n    std::vector<Z> order(n),position(n);\n\
    \    std::iota(order.begin(),order.end(),Z{0});\n    std::iota(position.begin(),position.end(),Z{0});\n\
    \    std::vector<std::pair<Z,Z>> blocks;\n    std::optional<MinimumPositiveTriangle>\
    \ best;\n    auto evaluate=[&](Z l,Z r) {\n        auto d=squared_distance(p[order[l]].first,p[order[l+1]].first);\n\
    \        auto x=l;\n        for (Z i=l+1;i<r;++i) {\n            const auto alt=squared_distance(p[order[i]].first,p[order[i+1]].first);\n\
    \            if (alt<d) {d=alt;x=i;}\n        }\n        auto consider=[&](Z i)\
    \ {\n            const auto a=order[x],b=order[x+1],c=order[i];\n            const\
    \ auto value=cross(p[a].first,p[b].first,p[c].first);\n            const auto\
    \ area=value<0?-value:value;\n            if (area && (!best || area<best->twice_area))\n\
    \                best=MinimumPositiveTriangle{area,{p[a].second,p[b].second,p[c].second}};\n\
    \        };\n        if (l) consider(l-1);\n        if (r+1<n) consider(r+1);\n\
    \        std::reverse(order.begin()+l,order.begin()+r+1);\n        for (Z i=l;i<=r;++i)\
    \ position[order[i]]=i;\n    };\n    for (Z i=0;i<events.size();) {\n        const\
    \ auto d=events[i].d;\n        blocks.clear();\n        do {\n            const\
    \ auto& q=events[i++];\n            const auto a=position[q.a],b=position[q.b];\n\
    \            blocks.emplace_back(std::min(a,b),std::max(a,b));\n        } while\
    \ (i<events.size() && turn(d,events[i].d)==0);\n        std::sort(blocks.begin(),blocks.end());\n\
    \        auto [l,r]=blocks[0];\n        for (Z j=1;j<blocks.size();++j) {\n  \
    \          const auto [a,b]=blocks[j];\n            if (a<=r) r=std::max(r,b);\n\
    \            else {evaluate(l,r);l=a;r=b;}\n        }\n        evaluate(l,r);\n\
    \    }\n    return best;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_minimum_positive_triangle.cpp\"\
    \n#include <cassert>\n#include <random>\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    using Z=std::size_t;\nI area(IntPoint a,IntPoint b,IntPoint c) {\n    const auto\
    \ d=(b.x-a.x)*(c.y-a.y)-(c.x-a.x)*(b.y-a.y);\n    return d<0?-d:d;\n}\nvoid check(const\
    \ std::vector<IntPoint>& p) {\n    I result=0;\n    for (Z i=0;i<p.size();++i)\
    \ for (auto j=i+1;j<p.size();++j) for (auto k=j+1;k<p.size();++k) {\n        const\
    \ auto a=area(p[i],p[j],p[k]);\n        if (a && (!result || a<result)) result=a;\n\
    \    }\n    const auto got=minimum_positive_triangle(p);\n    assert(bool(got)==bool(result));\n\
    \    if (got) {\n        const auto [a,b,c]=got->vertices;\n        assert(a<p.size()\
    \ && b<p.size() && c<p.size());\n        assert(got->twice_area==result && area(p[a],p[b],p[c])==result);\n\
    \    }\n}\nint main() {\n    std::mt19937 rng(61493);\n    for (int i=0;i<8300;++i)\
    \ {\n        std::vector<IntPoint> p(rng()%22);\n        for (auto& pt:p) pt={int(rng()%15)-7,int(rng()%15)-7};\n\
    \        check(p);\n    }\n    for (unsigned mask=0;mask<(1U<<12);++mask) {\n\
    \        std::vector<IntPoint> p;\n        for (int i=0;i<12;++i) if ((mask>>i)&1U)\
    \ p.push_back({i%3,i/3});\n        check(p);\n    }\n    constexpr I c=1000000000;\n\
    \    check({{-c,c},{-c,-c},{c,c},{c,-c},{0,0},{-c,0},{c,0},{0,-c},{0,c}});\n \
    \   check({{0,0},{3,0},{1,0},{0,0},{5,0}});\n    check({{0,0},{0,3},{0,1},{0,0},{0,5}});\n\
    \    const std::vector<IntPoint> invalid={{c+1,0}};\n    try { minimum_positive_triangle(invalid);\
    \ assert(false); } catch (const std::out_of_range&) {}\n    std::vector<IntPoint>\
    \ parabola;\n    for (I i=0;i<1000;++i) parabola.push_back({i,i*i});\n    const\
    \ auto r=minimum_positive_triangle(parabola);\n    assert(r && r->twice_area==2);\n\
    }\n"
  code: "#include \"../daily/geometry/MinimumPositiveTriangle.hpp\"\n#include <cassert>\n\
    #include <random>\nusing namespace eez::daily;\nusing I=std::int64_t;\nusing Z=std::size_t;\n\
    I area(IntPoint a,IntPoint b,IntPoint c) {\n    const auto d=(b.x-a.x)*(c.y-a.y)-(c.x-a.x)*(b.y-a.y);\n\
    \    return d<0?-d:d;\n}\nvoid check(const std::vector<IntPoint>& p) {\n    I\
    \ result=0;\n    for (Z i=0;i<p.size();++i) for (auto j=i+1;j<p.size();++j) for\
    \ (auto k=j+1;k<p.size();++k) {\n        const auto a=area(p[i],p[j],p[k]);\n\
    \        if (a && (!result || a<result)) result=a;\n    }\n    const auto got=minimum_positive_triangle(p);\n\
    \    assert(bool(got)==bool(result));\n    if (got) {\n        const auto [a,b,c]=got->vertices;\n\
    \        assert(a<p.size() && b<p.size() && c<p.size());\n        assert(got->twice_area==result\
    \ && area(p[a],p[b],p[c])==result);\n    }\n}\nint main() {\n    std::mt19937\
    \ rng(61493);\n    for (int i=0;i<8300;++i) {\n        std::vector<IntPoint> p(rng()%22);\n\
    \        for (auto& pt:p) pt={int(rng()%15)-7,int(rng()%15)-7};\n        check(p);\n\
    \    }\n    for (unsigned mask=0;mask<(1U<<12);++mask) {\n        std::vector<IntPoint>\
    \ p;\n        for (int i=0;i<12;++i) if ((mask>>i)&1U) p.push_back({i%3,i/3});\n\
    \        check(p);\n    }\n    constexpr I c=1000000000;\n    check({{-c,c},{-c,-c},{c,c},{c,-c},{0,0},{-c,0},{c,0},{0,-c},{0,c}});\n\
    \    check({{0,0},{3,0},{1,0},{0,0},{5,0}});\n    check({{0,0},{0,3},{0,1},{0,0},{0,5}});\n\
    \    const std::vector<IntPoint> invalid={{c+1,0}};\n    try { minimum_positive_triangle(invalid);\
    \ assert(false); } catch (const std::out_of_range&) {}\n    std::vector<IntPoint>\
    \ parabola;\n    for (I i=0;i<1000;++i) parabola.push_back({i,i*i});\n    const\
    \ auto r=minimum_positive_triangle(parabola);\n    assert(r && r->twice_area==2);\n\
    }\n"
  dependsOn:
  - daily/geometry/MinimumPositiveTriangle.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_minimum_positive_triangle.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_minimum_positive_triangle.cpp
layout: document
redirect_from:
- /library/tests/daily_minimum_positive_triangle.cpp
- /library/tests/daily_minimum_positive_triangle.cpp.html
title: tests/daily_minimum_positive_triangle.cpp
---
