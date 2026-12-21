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
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/DiskPolygonMoments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/DiskPolygonMoments.hpp
  bundledCode: "#line 2 \"daily/geometry/DiskPolygonMoments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/DiskPolygonMoments.hpp.html\n\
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
    }\n\n} // namespace eez::daily::planar\n#line 5 \"daily/geometry/DiskPolygonMoments.hpp\"\
    \n#include <array>\n#include <cmath>\n#include <cstddef>\n#include <numbers>\n\
    #include <optional>\n#include <span>\n#line 12 \"daily/geometry/DiskPolygonMoments.hpp\"\
    \n\nnamespace eez::daily::planar {\n\nstruct DiskPolygonMoments {\n    long double\
    \ area = 0;\n    std::optional<Point> centroid;\n    long double xx = 0, xy =\
    \ 0, yy = 0; // raw area moments about the disk center\n};\n\ninline DiskPolygonMoments\n\
    disk_polygon_moments(std::span<const Point> polygon,Point center,long double radius)\
    \ {\n    const auto valid=[](Point p) {\n        return std::isfinite(p.real())\
    \ && std::isfinite(p.imag()) &&\n               std::abs(p.real())<=1e12L && std::abs(p.imag())<=1e12L;\n\
    \    };\n    if (!valid(center) || !std::isfinite(radius) || radius<0 ||\n   \
    \     (radius>0 && radius<1e-12L) || radius>1e12L)\n        throw std::invalid_argument(\"\
    disk polygon moments: center or radius outside domain\");\n    for (const auto\
    \ p:polygon)\n        if (!valid(p)) throw std::invalid_argument(\"disk polygon\
    \ moments: vertex outside domain\");\n    if (polygon.size()<3 || radius==0) return\
    \ {};\n\n    struct Sum {\n        long double value=0,error=0;\n        void\
    \ add(long double x) {\n            const auto y=value+x;\n            error+=std::abs(value)>=std::abs(x)\
    \ ? (value-y)+x : (x-y)+value;\n            value=y;\n        }\n        long\
    \ double get() const { return value+error; }\n    };\n    std::array<Sum,6> s{};\n\
    \    const auto triangle=[&](Point a,Point b) {\n        const auto x=a.real(),y=a.imag(),u=b.real(),v=b.imag(),w=cross(a,b)/2;\n\
    \        s[0].add(w);\n        s[1].add(w*(x+u)/3);\n        s[2].add(w*(y+v)/3);\n\
    \        s[3].add(w*(x*x+x*u+u*u)/6);\n        s[4].add(w*(2*x*y+x*v+u*y+2*u*v)/12);\n\
    \        s[5].add(w*(y*y+y*v+v*v)/6);\n    };\n    const auto sector=[&](Point\
    \ a,Point b) {\n        a/=std::abs(a); b/=std::abs(b);\n        const auto x=a.real(),y=a.imag(),u=b.real(),v=b.imag();\n\
    \        const auto angle=std::atan2(cross(a,b),dot(a,b)), t=u*v-x*y;\n      \
    \  s[0].add(angle/2);\n        s[1].add((v-y)/3);\n        s[2].add((x-u)/3);\n\
    \        s[3].add((angle+t)/8);\n        s[4].add((v*v-y*y)/8);\n        s[5].add((angle-t)/8);\n\
    \    };\n\n    bool center_inside=false, boundary_inside=false;\n    auto a=(polygon.back()-center)/radius;\n\
    \    for (auto p:polygon) {\n        const auto b=(p-center)/radius;\n       \
    \ const auto ca=cross(a,b);\n        if ((a.imag()>0)!=(b.imag()>0) &&\n     \
    \       (b.imag()>a.imag() ? ca>0 : ca<0)) center_inside=!center_inside;\n   \
    \     const auto delta=b-a;\n        const auto len=std::abs(delta);\n       \
    \ if (len!=0) {\n            const auto u=delta/len;\n            const auto side=cross(u,a);\n\
    \            const auto d=std::abs(side);\n            if (d>=1) sector(a,b);\n\
    \            else {\n                const auto h=std::sqrt((1-d)*(1+d));\n  \
    \              const auto l=dot(a,u),r=dot(b,u);\n                const auto inside_l=std::max(l,-h),inside_r=std::min(r,h);\n\
    \                if (inside_l<inside_r) {\n                    const Point foot{-side*u.imag(),side*u.real()};\n\
    \                    const auto left=l>=-h ? a : foot-h*u;\n                 \
    \   const auto right=r<=h ? b : foot+h*u;\n                    if (l < -h) sector(a,left);\n\
    \                    triangle(left,right);\n                    if (r > h) sector(right,b);\n\
    \                    boundary_inside=true;\n                } else if (std::abs(a)<1\
    \ && std::abs(b)<1) {\n                    triangle(a,b);\n                  \
    \  boundary_inside=true;\n                } else sector(a,b);\n            }\n\
    \        }\n        a=b;\n    }\n\n    constexpr auto pi=std::numbers::pi_v<long\
    \ double>;\n    const auto r2=radius*radius,r4=r2*r2;\n    if (!boundary_inside)\
    \ {\n        if (!center_inside) return {};\n        const auto m=pi*r4/4;\n \
    \       return {pi*r2,center,m,0,m};\n    }\n    const auto oriented_area=s[0].get(),\
    \ area=std::abs(oriented_area);\n    if (area==0) return {};\n    const auto sign=oriented_area>0\
    \ ? 1 : -1;\n    return {area*r2,center+radius*Point{s[1].get()/oriented_area,s[2].get()/oriented_area},\n\
    \            std::max(0.0L,sign*s[3].get()*r4),sign*s[4].get()*r4,\n         \
    \   std::max(0.0L,sign*s[5].get()*r4)};\n}\n\n} // namespace eez::daily::planar\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/DiskPolygonMoments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/DiskPolygonMoments.hpp.html\n\
    #include \"PlanarProjection.hpp\"\n#include <algorithm>\n#include <array>\n#include\
    \ <cmath>\n#include <cstddef>\n#include <numbers>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n\nnamespace eez::daily::planar {\n\nstruct DiskPolygonMoments\
    \ {\n    long double area = 0;\n    std::optional<Point> centroid;\n    long double\
    \ xx = 0, xy = 0, yy = 0; // raw area moments about the disk center\n};\n\ninline\
    \ DiskPolygonMoments\ndisk_polygon_moments(std::span<const Point> polygon,Point\
    \ center,long double radius) {\n    const auto valid=[](Point p) {\n        return\
    \ std::isfinite(p.real()) && std::isfinite(p.imag()) &&\n               std::abs(p.real())<=1e12L\
    \ && std::abs(p.imag())<=1e12L;\n    };\n    if (!valid(center) || !std::isfinite(radius)\
    \ || radius<0 ||\n        (radius>0 && radius<1e-12L) || radius>1e12L)\n     \
    \   throw std::invalid_argument(\"disk polygon moments: center or radius outside\
    \ domain\");\n    for (const auto p:polygon)\n        if (!valid(p)) throw std::invalid_argument(\"\
    disk polygon moments: vertex outside domain\");\n    if (polygon.size()<3 || radius==0)\
    \ return {};\n\n    struct Sum {\n        long double value=0,error=0;\n     \
    \   void add(long double x) {\n            const auto y=value+x;\n           \
    \ error+=std::abs(value)>=std::abs(x) ? (value-y)+x : (x-y)+value;\n         \
    \   value=y;\n        }\n        long double get() const { return value+error;\
    \ }\n    };\n    std::array<Sum,6> s{};\n    const auto triangle=[&](Point a,Point\
    \ b) {\n        const auto x=a.real(),y=a.imag(),u=b.real(),v=b.imag(),w=cross(a,b)/2;\n\
    \        s[0].add(w);\n        s[1].add(w*(x+u)/3);\n        s[2].add(w*(y+v)/3);\n\
    \        s[3].add(w*(x*x+x*u+u*u)/6);\n        s[4].add(w*(2*x*y+x*v+u*y+2*u*v)/12);\n\
    \        s[5].add(w*(y*y+y*v+v*v)/6);\n    };\n    const auto sector=[&](Point\
    \ a,Point b) {\n        a/=std::abs(a); b/=std::abs(b);\n        const auto x=a.real(),y=a.imag(),u=b.real(),v=b.imag();\n\
    \        const auto angle=std::atan2(cross(a,b),dot(a,b)), t=u*v-x*y;\n      \
    \  s[0].add(angle/2);\n        s[1].add((v-y)/3);\n        s[2].add((x-u)/3);\n\
    \        s[3].add((angle+t)/8);\n        s[4].add((v*v-y*y)/8);\n        s[5].add((angle-t)/8);\n\
    \    };\n\n    bool center_inside=false, boundary_inside=false;\n    auto a=(polygon.back()-center)/radius;\n\
    \    for (auto p:polygon) {\n        const auto b=(p-center)/radius;\n       \
    \ const auto ca=cross(a,b);\n        if ((a.imag()>0)!=(b.imag()>0) &&\n     \
    \       (b.imag()>a.imag() ? ca>0 : ca<0)) center_inside=!center_inside;\n   \
    \     const auto delta=b-a;\n        const auto len=std::abs(delta);\n       \
    \ if (len!=0) {\n            const auto u=delta/len;\n            const auto side=cross(u,a);\n\
    \            const auto d=std::abs(side);\n            if (d>=1) sector(a,b);\n\
    \            else {\n                const auto h=std::sqrt((1-d)*(1+d));\n  \
    \              const auto l=dot(a,u),r=dot(b,u);\n                const auto inside_l=std::max(l,-h),inside_r=std::min(r,h);\n\
    \                if (inside_l<inside_r) {\n                    const Point foot{-side*u.imag(),side*u.real()};\n\
    \                    const auto left=l>=-h ? a : foot-h*u;\n                 \
    \   const auto right=r<=h ? b : foot+h*u;\n                    if (l < -h) sector(a,left);\n\
    \                    triangle(left,right);\n                    if (r > h) sector(right,b);\n\
    \                    boundary_inside=true;\n                } else if (std::abs(a)<1\
    \ && std::abs(b)<1) {\n                    triangle(a,b);\n                  \
    \  boundary_inside=true;\n                } else sector(a,b);\n            }\n\
    \        }\n        a=b;\n    }\n\n    constexpr auto pi=std::numbers::pi_v<long\
    \ double>;\n    const auto r2=radius*radius,r4=r2*r2;\n    if (!boundary_inside)\
    \ {\n        if (!center_inside) return {};\n        const auto m=pi*r4/4;\n \
    \       return {pi*r2,center,m,0,m};\n    }\n    const auto oriented_area=s[0].get(),\
    \ area=std::abs(oriented_area);\n    if (area==0) return {};\n    const auto sign=oriented_area>0\
    \ ? 1 : -1;\n    return {area*r2,center+radius*Point{s[1].get()/oriented_area,s[2].get()/oriented_area},\n\
    \            std::max(0.0L,sign*s[3].get()*r4),sign*s[4].get()*r4,\n         \
    \   std::max(0.0L,sign*s[5].get()*r4)};\n}\n\n} // namespace eez::daily::planar\n"
  dependsOn:
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: daily/geometry/DiskPolygonMoments.hpp
  requiredBy:
  - tests/daily_disk_polygon_moments.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/DiskPolygonMoments.hpp
layout: document
title: "\u5186\u76E4\u3068\u591A\u89D2\u5F62\u306E\u5171\u901A\u90E8\u5206\u306E\u9762\
  \u7A4D\u30FB\u91CD\u5FC3\u30FB\u4E8C\u6B21\u30E2\u30FC\u30E1\u30F3\u30C8"
---

## 問題

円盤と単純多角形に対して、共通部分の面積、面積重心、円盤の中心を原点とする二次の面積モーメントを求める。

## API

- `eez::daily::planar::disk_polygon_moments(polygon,center,radius)`：周回順の頂点列と円盤を渡す。時計回り・反時計回りは問わない。穴なしの単純多角形が前提。
- `area` は面積、`centroid` は元の座標系での面積重心（円盤中心からの差ではない）。面積0を返す場合は `centroid=nullopt`、各モーメントも0。
- `xx,xy,yy` は円盤中心を $(c_x,c_y)$ とした $(x-c_x)^2$、$(x-c_x)(y-c_y)$、$(y-c_y)^2$ の面積積分。
- 各座標は有限で絶対値 $10^{12}$ 以下。半径は0または $[10^{-12},10^{12}]$。範囲外は `invalid_argument`。頂点3個未満または半径0なら面積0。ただし先に中心・全頂点・半径の範囲を検査する。
- `long double` による近似。`xx` と `yy` は丸めで負になった場合に0へ補正し、`xy` は負にもなり得る。ほぼ接する場合、極小の共通部分、座標と半径の桁が大きく異なる場合には、高い相対精度を保証しない。

~~~cpp
#include "daily/geometry/DiskPolygonMoments.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::planar;
    const Point left[]{ {-2,-2}, {0,-2}, {0,2}, {-2,2} };
    const auto r=disk_polygon_moments(left,{0,0},1);
    assert(r.centroid && std::abs(r.area-std::numbers::pi_v<long double>/2)<1e-12L);
    assert(r.centroid->real()<0);
}
~~~

## 計算量

各辺を円周との交点で分け、円盤中心との符号付き三角形または扇形の積分を足す。
頂点数 $N$ に対して時間 $O(N)$、追加領域 $O(1)$。
