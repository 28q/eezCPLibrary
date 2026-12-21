---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_regions_and_alignment.cpp
    title: tests/daily_regions_and_alignment.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/LargestInscribedDisk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LargestInscribedDisk.hpp
  bundledCode: "#line 2 \"daily/geometry/LargestInscribedDisk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/LargestInscribedDisk.hpp.html\n\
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
    }\n\n} // namespace eez::daily::planar\n#line 5 \"daily/geometry/LargestInscribedDisk.hpp\"\
    \n#include <cmath>\n#include <cstddef>\n#include <numeric>\n#include <queue>\n\
    #include <span>\n#line 11 \"daily/geometry/LargestInscribedDisk.hpp\"\n\nnamespace\
    \ eez::daily::planar {\n\nstruct InscribedDiskEstimate {\n    Point center;\n\
    \    long double radius,upper_estimate;\n    std::size_t evaluated_cells;\n  \
    \  bool converged;\n};\n\ninline InscribedDiskEstimate largest_inscribed_disk(std::span<const\
    \ Point> polygon,\n    long double radius_gap,std::size_t max_cells=100'000){\n\
    \    if(polygon.size()<3||!std::isfinite(radius_gap)||radius_gap<=0||!max_cells)\n\
    \        throw std::invalid_argument(\"invalid inscribed disk arguments\");\n\
    \    long double minx=1e12L,miny=1e12L,maxx=-1e12L,maxy=-1e12L;\n    for(auto\
    \ p:polygon){\n        auto x=p.real(),y=p.imag();\n        if(!(std::abs(x)<=1e12L&&std::abs(y)<=1e12L))throw\
    \ std::invalid_argument(\"invalid polygon vertex\");\n        minx=std::min(minx,x);maxx=std::max(maxx,x);\n\
    \        miny=std::min(miny,y);maxy=std::max(maxy,y);\n    }\n    if(minx==maxx||miny==maxy)throw\
    \ std::invalid_argument(\"degenerate inscribed polygon\");\n    const auto signed_distance=[&](Point\
    \ p){\n        long double d=4e12L;bool inside=false;\n        auto a=polygon.back();\n\
    \        for(auto b:polygon){\n            d=std::min(d,distance_segment(p,a,b));\n\
    \            auto u=a,v=b;\n            if(u.imag()>v.imag())std::swap(u,v);\n\
    \            if(u.imag()<=p.imag()&&p.imag()<v.imag()&&cross(v-u,p-u)>0)inside=!inside;\n\
    \            a=b;\n        }\n        return inside?d:-d;\n    };\n    struct\
    \ Cell{long double l,r,b,t,upper;};\n    std::priority_queue<Cell,std::vector<Cell>,decltype([](Cell\
    \ a,Cell b){return a.upper<b.upper;})> q;\n    InscribedDiskEstimate out{polygon.front(),0,0,0,false};\n\
    \    const auto eval=[&](long double l,long double r,long double b,long double\
    \ t){\n        auto x=std::midpoint(l,r),y=std::midpoint(b,t);\n        const\
    \ Point p(x,y);\n        const auto d=signed_distance(p);\n        if(d>out.radius){out.radius=d;out.center=p;}\n\
    \        // Distances to both edges protect the bound if midpoint rounds to one\
    \ side.\n        const auto dx=std::max(x-l,r-x),dy=std::max(y-b,t-y);\n     \
    \   ++out.evaluated_cells;\n        q.push({l,r,b,t,d+std::hypot(dx,dy)});\n \
    \   };\n    eval(minx,maxx,miny,maxy);\n    while(!q.empty()&&q.top().upper-out.radius>radius_gap&&max_cells-out.evaluated_cells>=2){\n\
    \        auto top=q.top();\n        auto [l,r,b,t,u]=top;\n        (void)u;\n\
    \        auto x=std::midpoint(l,r),y=std::midpoint(b,t);\n        const bool can_x=l<x&&x<r,can_y=b<y&&y<t;\n\
    \        if(!can_x&&!can_y)break;\n        q.pop();\n        if(can_x&&(!can_y||r-l>=t-b)){eval(l,x,b,t);eval(x,r,b,t);}\n\
    \        else{eval(l,r,b,y);eval(l,r,y,t);}\n    }\n    out.upper_estimate=q.empty()?out.radius:std::max(out.radius,q.top().upper);\n\
    \    out.converged=out.upper_estimate-out.radius<=radius_gap;\n    return out;\n\
    }\n\n} // namespace eez::daily::planar\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LargestInscribedDisk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/LargestInscribedDisk.hpp.html\n\
    #include \"PlanarProjection.hpp\"\n#include <algorithm>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <numeric>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    \nnamespace eez::daily::planar {\n\nstruct InscribedDiskEstimate {\n    Point\
    \ center;\n    long double radius,upper_estimate;\n    std::size_t evaluated_cells;\n\
    \    bool converged;\n};\n\ninline InscribedDiskEstimate largest_inscribed_disk(std::span<const\
    \ Point> polygon,\n    long double radius_gap,std::size_t max_cells=100'000){\n\
    \    if(polygon.size()<3||!std::isfinite(radius_gap)||radius_gap<=0||!max_cells)\n\
    \        throw std::invalid_argument(\"invalid inscribed disk arguments\");\n\
    \    long double minx=1e12L,miny=1e12L,maxx=-1e12L,maxy=-1e12L;\n    for(auto\
    \ p:polygon){\n        auto x=p.real(),y=p.imag();\n        if(!(std::abs(x)<=1e12L&&std::abs(y)<=1e12L))throw\
    \ std::invalid_argument(\"invalid polygon vertex\");\n        minx=std::min(minx,x);maxx=std::max(maxx,x);\n\
    \        miny=std::min(miny,y);maxy=std::max(maxy,y);\n    }\n    if(minx==maxx||miny==maxy)throw\
    \ std::invalid_argument(\"degenerate inscribed polygon\");\n    const auto signed_distance=[&](Point\
    \ p){\n        long double d=4e12L;bool inside=false;\n        auto a=polygon.back();\n\
    \        for(auto b:polygon){\n            d=std::min(d,distance_segment(p,a,b));\n\
    \            auto u=a,v=b;\n            if(u.imag()>v.imag())std::swap(u,v);\n\
    \            if(u.imag()<=p.imag()&&p.imag()<v.imag()&&cross(v-u,p-u)>0)inside=!inside;\n\
    \            a=b;\n        }\n        return inside?d:-d;\n    };\n    struct\
    \ Cell{long double l,r,b,t,upper;};\n    std::priority_queue<Cell,std::vector<Cell>,decltype([](Cell\
    \ a,Cell b){return a.upper<b.upper;})> q;\n    InscribedDiskEstimate out{polygon.front(),0,0,0,false};\n\
    \    const auto eval=[&](long double l,long double r,long double b,long double\
    \ t){\n        auto x=std::midpoint(l,r),y=std::midpoint(b,t);\n        const\
    \ Point p(x,y);\n        const auto d=signed_distance(p);\n        if(d>out.radius){out.radius=d;out.center=p;}\n\
    \        // Distances to both edges protect the bound if midpoint rounds to one\
    \ side.\n        const auto dx=std::max(x-l,r-x),dy=std::max(y-b,t-y);\n     \
    \   ++out.evaluated_cells;\n        q.push({l,r,b,t,d+std::hypot(dx,dy)});\n \
    \   };\n    eval(minx,maxx,miny,maxy);\n    while(!q.empty()&&q.top().upper-out.radius>radius_gap&&max_cells-out.evaluated_cells>=2){\n\
    \        auto top=q.top();\n        auto [l,r,b,t,u]=top;\n        (void)u;\n\
    \        auto x=std::midpoint(l,r),y=std::midpoint(b,t);\n        const bool can_x=l<x&&x<r,can_y=b<y&&y<t;\n\
    \        if(!can_x&&!can_y)break;\n        q.pop();\n        if(can_x&&(!can_y||r-l>=t-b)){eval(l,x,b,t);eval(x,r,b,t);}\n\
    \        else{eval(l,r,b,y);eval(l,r,y,t);}\n    }\n    out.upper_estimate=q.empty()?out.radius:std::max(out.radius,q.top().upper);\n\
    \    out.converged=out.upper_estimate-out.radius<=radius_gap;\n    return out;\n\
    }\n\n} // namespace eez::daily::planar\n"
  dependsOn:
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: daily/geometry/LargestInscribedDisk.hpp
  requiredBy:
  - tests/daily_regions_and_alignment.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/LargestInscribedDisk.hpp
layout: document
title: "\u5358\u7D14\u591A\u89D2\u5F62\u5185\u306B\u53CE\u307E\u308B\u6700\u5927\u5186\
  \u677F\u306E\u8FD1\u4F3C"
---

単純多角形に対して、その内部・境界に収まる円板の最大半径と中心を近似する。

## API

- `eez::daily::planar::largest_inscribed_disk(polygon,radius_gap,max_cells=100000)`：`center,radius` は現在の候補、`upper_estimate` は最大半径の上限の数値推定。
- `converged` は推定上限と候補の差が正の許容値 `radius_gap` 以下になったことを表す。2個の子セルを評価する余裕がない場合や、丸めのため分割できない場合にも終了する。その時点で許容差を超えていれば `converged=false`。
- `evaluated_cells` は実際に評価した長方形の数。最初の1セルの後は常に2個ずつ追加するので、予算を使い切るとは限らない。多角形は穴なし・非退化・周回順、各座標は有限で絶対値 $10^{12}$ 以下。頂点数3未満、範囲外の座標、有限で正でない許容差、または予算0は `std::invalid_argument`。
  軸平行の外接矩形がつぶれている場合も例外。多角形の単純性や退化の一般的な検査を行うわけではない。

符号付き境界距離が1-Lipschitzであることを使い、上限の大きい長方形を二分する。
頂点数 $N$、評価したセル数 $K$ に対し時間 $O(K(N+\log(K+1)))$、追加領域 $O(K)$。
丸め誤差のため厳密な内接判定や厳密上界を保証するものではない。

## 適用例

「凹形の敷地内で境界から最も遠い場所を、指定半径精度または探索予算で求める」。
