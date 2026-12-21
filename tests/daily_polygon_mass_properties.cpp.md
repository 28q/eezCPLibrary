---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/geometry/PolygonMassProperties.hpp
    title: "\u7A74\u306E\u3042\u308B\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u30FB\u91CD\
      \u5FC3\u30FB\u4E8C\u6B21\u30E2\u30FC\u30E1\u30F3\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/PolygonMassProperties.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonMassProperties.hpp.html\n\
    #line 2 \"daily/geometry/PlanarProjection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarProjection.hpp.html\n\
    #include <algorithm>\n#include <complex>\n#include <stdexcept>\n\nnamespace eez::daily::planar\
    \ {\n\nusing Point = std::complex<long double>;\ninline long double dot(Point\
    \ a, Point b) {\n    return a.real() * b.real() + a.imag() * b.imag();\n}\ninline\
    \ long double cross(Point a, Point b) {\n    return a.real() * b.imag() - a.imag()\
    \ * b.real();\n}\ninline Point unit_vector(Point a) {\n    auto len = std::abs(a);\n\
    \    if (len == 0) throw std::invalid_argument(\"zero planar direction\");\n \
    \   return a / len;\n}\ninline Point project_line(Point p, Point a, Point b) {\n\
    \    const auto u = unit_vector(b - a);\n    return a + dot(p - a, u) * u;\n}\n\
    inline Point project_segment(Point p, Point a, Point b) {\n    const auto d =\
    \ b - a;\n    const auto len = std::abs(d);\n    if (len == 0) return a;\n   \
    \ const auto u = d / len;\n    const auto t = dot(p - a, u);\n    return t <=\
    \ 0 ? a : t >= len ? b : a + t * u;\n}\ninline Point reflect_line(Point p, Point\
    \ a, Point b) {\n    auto foot = project_line(p, a, b);\n    return foot + (foot\
    \ - p);\n}\ninline long double distance_line(Point p, Point a, Point b) {\n  \
    \  return std::abs(cross(unit_vector(b - a), p - a));\n}\ninline long double distance_segment(Point\
    \ p, Point a, Point b) {\n    return std::abs(p - project_segment(p, a, b));\n\
    }\n\n} // namespace eez::daily::planar\n#line 4 \"daily/geometry/PolygonMassProperties.hpp\"\
    \n#include <array>\n#include <cmath>\n#include <cstddef>\n#include <span>\n#line\
    \ 9 \"daily/geometry/PolygonMassProperties.hpp\"\n\nnamespace eez::daily::planar\
    \ {\n\nstruct PolygonMassProperties {\n    long double area;\n    Point centroid;\n\
    \    long double xx,xy,yy; // centered area integrals of x*x, x*y, y*y\n};\n\n\
    inline PolygonMassProperties polygon_mass_properties(std::span<const Point> outer,\n\
    \    std::span<const std::span<const Point>> holes={}) {\n    auto validate=[](std::span<const\
    \ Point> ring) {\n        if (ring.size()<3) throw std::invalid_argument(\"polygon\
    \ mass ring has fewer than three vertices\");\n        for (auto p:ring)\n   \
    \         if (!std::isfinite(p.real()) || !std::isfinite(p.imag()) ||\n      \
    \          std::abs(p.real())>1e12L || std::abs(p.imag())>1e12L)\n           \
    \     throw std::out_of_range(\"polygon mass coordinate outside range\");\n  \
    \  };\n    validate(outer);\n    for (auto h:holes) validate(h);\n    const Point\
    \ origin=outer.front();\n    struct Sum {\n        long double value=0,error=0;\n\
    \        void add(long double x) {\n            const auto y=value+x;\n      \
    \      error+=std::abs(value)>=std::abs(x)?(value-y)+x:(x-y)+value;\n        \
    \    value=y;\n        }\n        long double total() const { return value+error;\
    \ }\n    };\n    auto integrate=[&](Point shift,bool centered) {\n        std::array<Sum,3>\
    \ total{};\n        Sum area;\n        auto add_ring=[&](std::span<const Point>\
    \ ring,bool hole) {\n            std::array<Sum,3> sums{};\n            Sum a2;\n\
    \            auto a=(ring.back()-origin)-shift;\n            for (auto point:ring)\
    \ {\n                const auto b=(point-origin)-shift;\n                const\
    \ auto x=a.real(),y=a.imag(),u=b.real(),v=b.imag();\n                const auto\
    \ s=cross(a,b);\n                a2.add(s);\n                if (!centered) {\n\
    \                    sums[0].add(s*(x+u));\n                    sums[1].add(s*(y+v));\n\
    \                } else {\n                    sums[0].add(s*(x*x+x*u+u*u));\n\
    \                    sums[1].add(s*(2*x*y+x*v+u*y+2*u*v));\n                 \
    \   sums[2].add(s*(y*y+y*v+v*v));\n                }\n                a=b;\n \
    \           }\n            const auto signed_area=a2.total();\n            if\
    \ (signed_area==0) throw std::invalid_argument(\"polygon mass ring has zero computed\
    \ area\");\n            const int sign=(signed_area>0)!=hole?1:-1;\n         \
    \   area.add(sign*signed_area);\n            for (std::size_t j=0;j<sums.size();++j)\
    \ total[j].add(sign*sums[j].total());\n        };\n        add_ring(outer,false);\n\
    \        for (auto h:holes) add_ring(h,true);\n        return std::array<long\
    \ double,4>{area.total(),total[0].total(),total[1].total(),total[2].total()};\n\
    \    };\n    const auto [a2,mx6,my6,_]=integrate({},false);\n    if (a2<=0) throw\
    \ std::invalid_argument(\"polygon mass has nonpositive computed area\");\n   \
    \ const Point center{mx6/(3*a2),my6/(3*a2)};\n    const auto centered=integrate(center,true);\n\
    \    return {a2/2,origin+center,centered[1]/12,centered[2]/24,centered[3]/12};\n\
    }\n\n} // namespace eez::daily::planar\n#line 3 \"tests/daily_polygon_mass_properties.cpp\"\
    \n#include <cassert>\n#include <limits>\n#include <random>\n#include <vector>\n\
    using namespace eez::daily::planar;\nusing F=long double;\nstruct Rect { F x0,y0,x1,y1;\
    \ };\nstd::array<Point,4> vertices(Rect a,Point shift,bool reverse) {\n    std::array<Point,4>\
    \ r={Point{a.x0,a.y0}+shift,Point{a.x1,a.y0}+shift,\n                        \
    \   Point{a.x1,a.y1}+shift,Point{a.x0,a.y1}+shift};\n    if (reverse) std::reverse(r.begin(),r.end());\n\
    \    return r;\n}\nstd::array<F,6> integrate(Rect p) {\n    F x=p.x1-p.x0,y=p.y1-p.y0,u=(p.x0+p.x1)*0.5L,v=(p.y0+p.y1)*0.5L;\n\
    \    const F area=x*y;\n    return {area,area*u,area*v,area*(u*u+x*x/12),area*u*v,area*(v*v+y*y/12)};\n\
    }\nvoid near(F a,F b,F lim=1e-11L) {\n    assert(std::abs(a-b)<=lim*(1+std::abs(b)));\n\
    }\nvoid check(PolygonMassProperties r,std::array<F,6> expected,Point shift={})\
    \ {\n    auto [a,mx,my,xx,xy,yy]=expected;\n    near(r.area,a);\n    const auto\
    \ u=mx/a,v=my/a;\n    const auto delta=std::numeric_limits<F>::epsilon()*(1+std::abs(shift))*8;\n\
    \    assert(std::abs((r.centroid-shift)-Point(u,v))<=delta+1e-11L);\n    near(r.xx,xx-u*mx);\
    \ near(r.xy,xy-u*my); near(r.yy,yy-v*my);\n}\nint main() {\n    std::mt19937 rng(682);\n\
    \    for (int t=0;t<2900;++t) {\n        const Rect a{-20,-20,20,20};\n      \
    \  std::vector<Rect> b;\n        for (int i=0;i<3;++i) if (rng()%2) {\n      \
    \      const F x=-16+11*i+int(rng()%4),y=int(rng()%15)-10;\n            b.push_back({x,y,x+1+rng()%5,y+1+rng()%7});\n\
    \        }\n        const Point shift(t%3==0?1e12L-100:0,t%2==0?-1e12L+100:0);\n\
    \        const auto outer=vertices(a,shift,rng()&1U);\n        std::vector<std::array<Point,4>>\
    \ rings;\n        for (auto p:b) rings.push_back(vertices(p,shift,rng()&1U));\n\
    \        std::vector<std::span<const Point>> holes;\n        auto expected=integrate(a);\n\
    \        for (std::size_t i=0;i<b.size();++i) {\n            holes.push_back(rings[i]);\n\
    \            const auto m=integrate(b[i]);\n            for (std::size_t k=0;k<m.size();++k)\
    \ expected[k]-=m[k];\n        }\n        check(polygon_mass_properties(outer,holes),expected,shift);\n\
    \    }\n    const Point triangle[]={{0,0},{3,0},{0,6}};\n    const auto m=polygon_mass_properties(triangle);\n\
    \    near(m.area,9); near(m.centroid.real(),1); near(m.centroid.imag(),2);\n \
    \   near(m.xx,4.5L); near(m.xy,-4.5L); near(m.yy,18);\n    const Point concave[]={{0,0},{4,0},{4,1},{1,1},{1,4},{0,4}};\n\
    \    auto expected=integrate({0,0,4,1});\n    const auto e=integrate({0,1,1,4});\n\
    \    for (std::size_t i=0;i<e.size();++i) expected[i]+=e[i];\n    check(polygon_mass_properties(concave),expected);\n\
    \    const Point straight[]={{0,0},{3,0},{9,0}};\n    try { polygon_mass_properties(straight);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n    std::vector<Point>\
    \ big;\n    for (int i=0;i<40000;++i) big.emplace_back(i,0);\n    big.push_back({40000,0});\
    \ big.push_back({40000,2});\n    for (int i=39999;i>=0;--i) big.emplace_back(i,2);\n\
    \    check(polygon_mass_properties(big),integrate({0,0,40000,2}));\n}\n"
  code: "#include \"../daily/geometry/PolygonMassProperties.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <limits>\n#include <random>\n#include <vector>\n\
    using namespace eez::daily::planar;\nusing F=long double;\nstruct Rect { F x0,y0,x1,y1;\
    \ };\nstd::array<Point,4> vertices(Rect a,Point shift,bool reverse) {\n    std::array<Point,4>\
    \ r={Point{a.x0,a.y0}+shift,Point{a.x1,a.y0}+shift,\n                        \
    \   Point{a.x1,a.y1}+shift,Point{a.x0,a.y1}+shift};\n    if (reverse) std::reverse(r.begin(),r.end());\n\
    \    return r;\n}\nstd::array<F,6> integrate(Rect p) {\n    F x=p.x1-p.x0,y=p.y1-p.y0,u=(p.x0+p.x1)*0.5L,v=(p.y0+p.y1)*0.5L;\n\
    \    const F area=x*y;\n    return {area,area*u,area*v,area*(u*u+x*x/12),area*u*v,area*(v*v+y*y/12)};\n\
    }\nvoid near(F a,F b,F lim=1e-11L) {\n    assert(std::abs(a-b)<=lim*(1+std::abs(b)));\n\
    }\nvoid check(PolygonMassProperties r,std::array<F,6> expected,Point shift={})\
    \ {\n    auto [a,mx,my,xx,xy,yy]=expected;\n    near(r.area,a);\n    const auto\
    \ u=mx/a,v=my/a;\n    const auto delta=std::numeric_limits<F>::epsilon()*(1+std::abs(shift))*8;\n\
    \    assert(std::abs((r.centroid-shift)-Point(u,v))<=delta+1e-11L);\n    near(r.xx,xx-u*mx);\
    \ near(r.xy,xy-u*my); near(r.yy,yy-v*my);\n}\nint main() {\n    std::mt19937 rng(682);\n\
    \    for (int t=0;t<2900;++t) {\n        const Rect a{-20,-20,20,20};\n      \
    \  std::vector<Rect> b;\n        for (int i=0;i<3;++i) if (rng()%2) {\n      \
    \      const F x=-16+11*i+int(rng()%4),y=int(rng()%15)-10;\n            b.push_back({x,y,x+1+rng()%5,y+1+rng()%7});\n\
    \        }\n        const Point shift(t%3==0?1e12L-100:0,t%2==0?-1e12L+100:0);\n\
    \        const auto outer=vertices(a,shift,rng()&1U);\n        std::vector<std::array<Point,4>>\
    \ rings;\n        for (auto p:b) rings.push_back(vertices(p,shift,rng()&1U));\n\
    \        std::vector<std::span<const Point>> holes;\n        auto expected=integrate(a);\n\
    \        for (std::size_t i=0;i<b.size();++i) {\n            holes.push_back(rings[i]);\n\
    \            const auto m=integrate(b[i]);\n            for (std::size_t k=0;k<m.size();++k)\
    \ expected[k]-=m[k];\n        }\n        check(polygon_mass_properties(outer,holes),expected,shift);\n\
    \    }\n    const Point triangle[]={{0,0},{3,0},{0,6}};\n    const auto m=polygon_mass_properties(triangle);\n\
    \    near(m.area,9); near(m.centroid.real(),1); near(m.centroid.imag(),2);\n \
    \   near(m.xx,4.5L); near(m.xy,-4.5L); near(m.yy,18);\n    const Point concave[]={{0,0},{4,0},{4,1},{1,1},{1,4},{0,4}};\n\
    \    auto expected=integrate({0,0,4,1});\n    const auto e=integrate({0,1,1,4});\n\
    \    for (std::size_t i=0;i<e.size();++i) expected[i]+=e[i];\n    check(polygon_mass_properties(concave),expected);\n\
    \    const Point straight[]={{0,0},{3,0},{9,0}};\n    try { polygon_mass_properties(straight);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n    std::vector<Point>\
    \ big;\n    for (int i=0;i<40000;++i) big.emplace_back(i,0);\n    big.push_back({40000,0});\
    \ big.push_back({40000,2});\n    for (int i=39999;i>=0;--i) big.emplace_back(i,2);\n\
    \    check(polygon_mass_properties(big),integrate({0,0,40000,2}));\n}\n"
  dependsOn:
  - daily/geometry/PolygonMassProperties.hpp
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: tests/daily_polygon_mass_properties.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_polygon_mass_properties.cpp
layout: document
redirect_from:
- /library/tests/daily_polygon_mass_properties.cpp
- /library/tests/daily_polygon_mass_properties.cpp.html
title: tests/daily_polygon_mass_properties.cpp
---
