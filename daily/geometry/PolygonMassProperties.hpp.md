---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_disk_polygon_moments.cpp
    title: tests/daily_disk_polygon_moments.cpp
  - icon: ':warning:'
    path: tests/daily_polygon_mass_properties.cpp
    title: tests/daily_polygon_mass_properties.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PolygonMassProperties.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonMassProperties.hpp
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
    }\n\n} // namespace eez::daily::planar\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonMassProperties.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PolygonMassProperties.hpp.html\n\
    #include \"PlanarProjection.hpp\"\n#include <array>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily::planar\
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
    }\n\n} // namespace eez::daily::planar\n"
  dependsOn:
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: daily/geometry/PolygonMassProperties.hpp
  requiredBy:
  - tests/daily_polygon_mass_properties.cpp
  - tests/daily_disk_polygon_moments.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PolygonMassProperties.hpp
layout: document
title: "\u7A74\u306E\u3042\u308B\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u30FB\u91CD\u5FC3\
  \u30FB\u4E8C\u6B21\u30E2\u30FC\u30E1\u30F3\u30C8"
---

## 問題

単純多角形の外周と穴に対して、面積、面積重心、重心を原点とする二次の面積モーメントを求める。

## API

- `eez::daily::planar::polygon_mass_properties(outer, holes={})`：各輪郭は `planar::Point` の列で、向きは任意。穴は外周の内部にあり、互いに交差や包含をしないものとする。幾何的な妥当性は検査しない。
- `area,centroid` は面積と重心。重心を $(c_x,c_y)$ として `xx,xy,yy` はそれぞれ $(x-c_x)^2$、$(x-c_x)(y-c_y)$、$(y-c_y)^2$ の面積積分。共分散が必要なら面積で割る。
- 座標は有限かつ絶対値 $10^{12}$ 以下。頂点数3未満、計算上の面積が0の輪郭、正の面積にならない領域は例外。
- `long double` による近似。外周と穴の面積がほぼ打ち消し合う場合や、ほぼ退化した輪郭の高い相対精度は保証しない。

~~~cpp
#include "daily/geometry/PolygonMassProperties.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::planar;
    const Point outer[] = { {0,0}, {4,0}, {4,2}, {0,2} };
    const auto r=polygon_mass_properties(outer);
    assert(r.area==8 && r.centroid==Point(2,1) && r.xy==0);
}
~~~

## 計算量

外周と穴の総頂点数 $N$ に対し時間 $O(N)$、追加領域 $O(1)$。

各辺と共通の原点が作る符号付き三角形の積分を合計する。第1走査で重心を求め、第2走査では重心を原点として二次モーメントを計算する。
