---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/MaximumCocircularPoints.hpp
    title: "\u540C\u3058\u5186\u5468\u4E0A\u306B\u4E57\u308B\u70B9\u306E\u6700\u5927\
      \u6570\u3068\u5186\u306E\u5FA9\u5143"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/MaximumCocircularPoints.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/MaximumCocircularPoints.hpp.html\n\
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
    #line 5 \"daily/geometry/MaximumCocircularPoints.hpp\"\n#include <cstddef>\n#line\
    \ 7 \"daily/geometry/MaximumCocircularPoints.hpp\"\n#include <numeric>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <tuple>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct CocircularWitness\
    \ {\n    std::size_t first,second;\n    std::int64_t offset_numerator,offset_denominator;\n\
    };\nstruct MaximumCocircularPoints {\n    std::vector<std::size_t> indices;\n\
    \    std::optional<CocircularWitness> circle;\n};\n\ninline MaximumCocircularPoints\
    \ maximum_cocircular_points(std::span<const IntPoint> points) {\n    using Id=std::size_t;\n\
    \    using I=std::int64_t;\n    using Fraction=std::pair<I,I>;\n    constexpr\
    \ I bound=1000000000;\n    for (const auto p:points)\n        if (p.x < -bound\
    \ || p.x > bound || p.y < -bound || p.y > bound)\n            throw std::invalid_argument(\"\
    maximum cocircular points coordinate outside [-1e9,1e9]\");\n    const Id n=points.size();\n\
    \    if (!n) return {};\n    std::vector<Id> order(n);\n    std::iota(order.begin(),order.end(),Id(0));\n\
    \    std::sort(order.begin(),order.end(),[&](Id a,Id b) {\n        return points[a]!=points[b]\
    \ ? points[a]<points[b] : a<b;\n    });\n    std::vector<Id> first{0};\n    for\
    \ (Id i=1;i<n;++i) if (points[order[i]]!=points[order[i-1]]) first.push_back(i);\n\
    \    first.push_back(n);\n    const auto u=first.size()-1;\n    if (u==1) return\
    \ {std::move(order),CocircularWitness{0,0,0,1}};\n    const auto point=[&](Id\
    \ i) {return points[order[first[i]]];};\n    const auto multiplicity=[&](Id i)\
    \ {return first[i+1]-first[i];};\n\n    // The center is a + (v + t * rot90(v))\
    \ / 2, with v=b-a.\n    const auto offset=[](IntPoint a,IntPoint b,IntPoint c)->std::optional<Fraction>\
    \ {\n        const auto den=cross(a,b,c);\n        if (!den) return std::nullopt;\n\
    \        const auto num=(c.x-a.x)*(c.x-b.x)+(c.y-a.y)*(c.y-b.y);\n        auto\
    \ g=std::gcd(num,den);\n        if (den<0) g=-g;\n        return Fraction{num/g,den/g};\n\
    \    };\n    Id ai=0,bi=1,best=0;\n    Fraction fraction{0,1};\n    std::vector<std::tuple<I,I,Id>>\
    \ shifts;\n    shifts.reserve(u-2);\n    for (Id i=0;i<u;++i) for (Id j=i+1;j<u;++j)\
    \ {\n        const Id seed=multiplicity(i)+multiplicity(j);\n        if (seed>best)\
    \ { best=seed; ai=i; bi=j; fraction={0,1}; }\n        shifts.clear();\n      \
    \  // Every circle is found from its first two distinct coordinate groups.\n \
    \       for (Id k=j+1;k<u;++k)\n            if (const auto t=offset(point(i),point(j),point(k)))\n\
    \                shifts.emplace_back(t->first,t->second,multiplicity(k));\n  \
    \      std::sort(shifts.begin(),shifts.end());\n        for (Id k=0;k<shifts.size();)\
    \ {\n            const auto [num,den,weight]=shifts[k++];\n            Id count=seed+weight;\n\
    \            while (k<shifts.size() && std::get<0>(shifts[k])==num && std::get<1>(shifts[k])==den)\n\
    \                count+=std::get<2>(shifts[k++]);\n            if (count>best)\
    \ {best=count;ai=i;bi=j;fraction={num,den};}\n        }\n    }\n\n    const auto\
    \ a=point(ai),b=point(bi);\n    MaximumCocircularPoints out;\n    out.circle=CocircularWitness{order[first[ai]],order[first[bi]],fraction.first,fraction.second};\n\
    \    out.indices.reserve(best);\n    for (Id i=0;i<n;++i)\n        if (points[i]==a\
    \ || points[i]==b || offset(a,b,points[i])==fraction)\n            out.indices.push_back(i);\n\
    \    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_maximum_cocircular_points.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\n\
    using I=std::int64_t;\nusing Id=std::size_t;\nusing Points=std::vector<IntPoint>;\n\
    \nstatic std::array<I,3> lifted(IntPoint a,IntPoint p) {\n    const auto x=p.x-a.x,y=p.y-a.y;\n\
    \    return {x,y,x*x+y*y};\n}\nstatic bool in_circle(IntPoint a,IntPoint b,IntPoint\
    \ c,IntPoint q) {\n    const auto u=lifted(a,b),v=lifted(a,c),w=lifted(a,q);\n\
    \    const auto s=u[0]*v[1]*w[2]+v[0]*w[1]*u[2]+w[0]*u[1]*v[2];\n    const auto\
    \ t=u[0]*w[1]*v[2]+v[0]*u[1]*w[2]+w[0]*v[1]*u[2];\n    return s==t;\n}\nstatic\
    \ Id brute(const Points& p) {\n    Id best=0;\n    for (const auto a:p) for (const\
    \ auto b:p) {\n        Id two=0;\n        for (const auto r:p) two+=r==a||r==b;\n\
    \        best=std::max(best,two);\n    }\n    for (Id i=0;i<p.size();++i)\n  \
    \      for (Id j=i+1;j<p.size();++j)\n            for (Id k=j+1;k<p.size();++k)\
    \ {\n                const auto a=p[i],b=p[j],c=p[k];\n                if (cross(a,b,c)==0)\
    \ continue;\n                Id total=0;\n                for (const auto z:p)\
    \ total+=in_circle(a,b,c,z);\n                best=std::max(best,total);\n   \
    \         }\n    return best;\n}\nstatic void verify(const Points& p) {\n    const\
    \ auto got=maximum_cocircular_points(p);\n    assert(got.indices.size()==brute(p));\n\
    \    if (p.empty()) { assert(!got.circle); return; }\n    assert(got.circle);\n\
    \    const auto [i,j,u,v]=*got.circle;\n    assert(i<p.size() && j<p.size() &&\
    \ v>0 && std::gcd(u,v)==1);\n    const auto a=p[i],b=p[j];\n    const auto D=2*v;\n\
    \    const auto x=i==j ? (a.x+1)*D : (a.x+b.x)*v-(b.y-a.y)*u;\n    const auto\
    \ y=i==j ? a.y*D : (a.y+b.y)*v+(b.x-a.x)*u;\n    const auto sq=[&](IntPoint q)\
    \ { const auto dx=q.x*D-x,dy=q.y*D-y; return dx*dx+dy*dy; };\n    std::vector<Id>\
    \ want;\n    for (Id k=0;k<p.size();++k) if (sq(p[k])==sq(a)) want.push_back(k);\n\
    \    assert(got.indices==want);\n}\n\nint main() {\n    verify({});\n    verify({\
    \ {1,2} });\n    verify({ {1,2},{1,2} });\n    verify({ {1,2},{2,2},{1,2},{3,2},{3,2}\
    \ });\n    verify({ {1,0},{0,1},{-1,0},{0,-1},{0,0},{1,0} });\n    for (unsigned\
    \ mask=0;mask<(1U<<9);++mask) {\n        Points p;\n        for (int i=0;i<9;++i)\
    \ if ((mask>>i)&1) p.push_back({i/3,i%3});\n        verify(p);\n    }\n    std::mt19937\
    \ rng(64272);\n    for (int t=0;t<7800;++t) {\n        Points p(rng()%15);\n \
    \       if (t%4==0) {\n            const IntPoint ring[]{ {0,5},{0,-5},{5,0},{-5,0},{3,4},{3,-4},\n\
    \                    {-3,4},{-3,-4},{4,3},{4,-3},{-4,3},{-4,-3} };\n         \
    \   for (auto& a:p) a=ring[rng()%12];\n            if (!p.empty() && t%8==0) p[0]={1,1};\n\
    \        } else for (auto& a:p) a={int(rng()%13)-6,int(rng()%13)-6};\n       \
    \ verify(p);\n    }\n    const Points wide{ {1000000000,-200000000}, {-400000000,-200000000},\n\
    \        {300000000,500000000}, {300000000,-900000000}, {720000000,360000000},\n\
    \        {-260000000,-620000000}, {300000000,-200000000}, {1000000000,-200000000}\
    \ };\n    const auto r=maximum_cocircular_points(wide);\n    const std::vector<Id>\
    \ circle{0,1,2,3,4,5,7};\n    assert(r.indices==circle);\n    const auto [i,j,u,v]=*r.circle;\n\
    \    const auto a=wide[i],b=wide[j];\n    assert((a.x+b.x-600000000)*v==(b.y-a.y)*u);\n\
    \    assert((a.y+b.y+400000000)*v==-(b.x-a.x)*u);\n    Points parabola;\n    for\
    \ (I i=1;i<=180;++i) parabola.push_back({i,i*i});\n    assert(maximum_cocircular_points(parabola).indices.size()==3);\n\
    \    Points same(125000,{-1000000000,1000000000});\n    same.back()={1000000000,-1000000000};\n\
    \    assert(maximum_cocircular_points(same).indices.size()==same.size());\n}\n"
  code: "#include \"../daily/geometry/MaximumCocircularPoints.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    using Id=std::size_t;\nusing Points=std::vector<IntPoint>;\n\nstatic std::array<I,3>\
    \ lifted(IntPoint a,IntPoint p) {\n    const auto x=p.x-a.x,y=p.y-a.y;\n    return\
    \ {x,y,x*x+y*y};\n}\nstatic bool in_circle(IntPoint a,IntPoint b,IntPoint c,IntPoint\
    \ q) {\n    const auto u=lifted(a,b),v=lifted(a,c),w=lifted(a,q);\n    const auto\
    \ s=u[0]*v[1]*w[2]+v[0]*w[1]*u[2]+w[0]*u[1]*v[2];\n    const auto t=u[0]*w[1]*v[2]+v[0]*u[1]*w[2]+w[0]*v[1]*u[2];\n\
    \    return s==t;\n}\nstatic Id brute(const Points& p) {\n    Id best=0;\n   \
    \ for (const auto a:p) for (const auto b:p) {\n        Id two=0;\n        for\
    \ (const auto r:p) two+=r==a||r==b;\n        best=std::max(best,two);\n    }\n\
    \    for (Id i=0;i<p.size();++i)\n        for (Id j=i+1;j<p.size();++j)\n    \
    \        for (Id k=j+1;k<p.size();++k) {\n                const auto a=p[i],b=p[j],c=p[k];\n\
    \                if (cross(a,b,c)==0) continue;\n                Id total=0;\n\
    \                for (const auto z:p) total+=in_circle(a,b,c,z);\n           \
    \     best=std::max(best,total);\n            }\n    return best;\n}\nstatic void\
    \ verify(const Points& p) {\n    const auto got=maximum_cocircular_points(p);\n\
    \    assert(got.indices.size()==brute(p));\n    if (p.empty()) { assert(!got.circle);\
    \ return; }\n    assert(got.circle);\n    const auto [i,j,u,v]=*got.circle;\n\
    \    assert(i<p.size() && j<p.size() && v>0 && std::gcd(u,v)==1);\n    const auto\
    \ a=p[i],b=p[j];\n    const auto D=2*v;\n    const auto x=i==j ? (a.x+1)*D : (a.x+b.x)*v-(b.y-a.y)*u;\n\
    \    const auto y=i==j ? a.y*D : (a.y+b.y)*v+(b.x-a.x)*u;\n    const auto sq=[&](IntPoint\
    \ q) { const auto dx=q.x*D-x,dy=q.y*D-y; return dx*dx+dy*dy; };\n    std::vector<Id>\
    \ want;\n    for (Id k=0;k<p.size();++k) if (sq(p[k])==sq(a)) want.push_back(k);\n\
    \    assert(got.indices==want);\n}\n\nint main() {\n    verify({});\n    verify({\
    \ {1,2} });\n    verify({ {1,2},{1,2} });\n    verify({ {1,2},{2,2},{1,2},{3,2},{3,2}\
    \ });\n    verify({ {1,0},{0,1},{-1,0},{0,-1},{0,0},{1,0} });\n    for (unsigned\
    \ mask=0;mask<(1U<<9);++mask) {\n        Points p;\n        for (int i=0;i<9;++i)\
    \ if ((mask>>i)&1) p.push_back({i/3,i%3});\n        verify(p);\n    }\n    std::mt19937\
    \ rng(64272);\n    for (int t=0;t<7800;++t) {\n        Points p(rng()%15);\n \
    \       if (t%4==0) {\n            const IntPoint ring[]{ {0,5},{0,-5},{5,0},{-5,0},{3,4},{3,-4},\n\
    \                    {-3,4},{-3,-4},{4,3},{4,-3},{-4,3},{-4,-3} };\n         \
    \   for (auto& a:p) a=ring[rng()%12];\n            if (!p.empty() && t%8==0) p[0]={1,1};\n\
    \        } else for (auto& a:p) a={int(rng()%13)-6,int(rng()%13)-6};\n       \
    \ verify(p);\n    }\n    const Points wide{ {1000000000,-200000000}, {-400000000,-200000000},\n\
    \        {300000000,500000000}, {300000000,-900000000}, {720000000,360000000},\n\
    \        {-260000000,-620000000}, {300000000,-200000000}, {1000000000,-200000000}\
    \ };\n    const auto r=maximum_cocircular_points(wide);\n    const std::vector<Id>\
    \ circle{0,1,2,3,4,5,7};\n    assert(r.indices==circle);\n    const auto [i,j,u,v]=*r.circle;\n\
    \    const auto a=wide[i],b=wide[j];\n    assert((a.x+b.x-600000000)*v==(b.y-a.y)*u);\n\
    \    assert((a.y+b.y+400000000)*v==-(b.x-a.x)*u);\n    Points parabola;\n    for\
    \ (I i=1;i<=180;++i) parabola.push_back({i,i*i});\n    assert(maximum_cocircular_points(parabola).indices.size()==3);\n\
    \    Points same(125000,{-1000000000,1000000000});\n    same.back()={1000000000,-1000000000};\n\
    \    assert(maximum_cocircular_points(same).indices.size()==same.size());\n}\n"
  dependsOn:
  - daily/geometry/MaximumCocircularPoints.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_maximum_cocircular_points.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_maximum_cocircular_points.cpp
layout: document
redirect_from:
- /library/tests/daily_maximum_cocircular_points.cpp
- /library/tests/daily_maximum_cocircular_points.cpp.html
title: tests/daily_maximum_cocircular_points.cpp
---
