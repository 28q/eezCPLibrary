---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/geometry/HalfPlanePolygon.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/HalfPlanePolygon.hpp
  bundledCode: "#line 2 \"daily/geometry/HalfPlanePolygon.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/HalfPlanePolygon.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <deque>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct HalfPlaneBound {std::int64_t a,b,c;}; // ax+by <= c\nstruct HalfPlaneBox\
    \ {std::int64_t xl,xr,yl,yr;};\nstruct HalfPlaneVertex {\n    std::int64_t x,y,denominator;\n\
    \    friend bool operator==(const HalfPlaneVertex&,const HalfPlaneVertex&)=default;\n\
    };\n\n// Exact intersection of closed half-planes clipped to a box. Lower dimensions\
    \ return empty.\ninline std::vector<HalfPlaneVertex> half_plane_polygon(\n   \
    \ HalfPlaneBox box,std::span<const HalfPlaneBound> inequalities){\n    using I=std::int64_t;\n\
    \    const auto valid=[](I x){return -1'000'000<=x&&x<=1'000'000;};\n    if(!valid(box.xl)||!valid(box.xr)||!valid(box.yl)||!valid(box.yr)||\n\
    \       box.xl>=box.xr||box.yl>=box.yr)throw std::invalid_argument(\"invalid half-plane\
    \ box\");\n    std::vector<HalfPlaneBound> h{{1,0,box.xr},{-1,0,-box.xl},{0,1,box.yr},{0,-1,-box.yl}};\n\
    \    for(auto v:inequalities){\n        if(!valid(v.a)||!valid(v.b)||!valid(v.c)||(!v.a&&!v.b))\n\
    \            throw std::invalid_argument(\"invalid half-plane\");\n        h.push_back(v);\n\
    \    }\n    const auto half=[](HalfPlaneBound v){return v.b<0||(!v.b&&v.a<0);};\n\
    \    const auto det=[](HalfPlaneBound x,HalfPlaneBound y){return x.a*y.b-x.b*y.a;};\n\
    \    std::sort(h.begin(),h.end(),[&](auto x,auto y){\n        if(half(x)!=half(y))return\
    \ half(x)<half(y);\n        auto d=det(x,y);\n        if(d)return d>0;\n     \
    \   return x.c*std::gcd(y.a,y.b)<y.c*std::gcd(x.a,x.b);\n    });\n    const auto\
    \ intersection=[&](HalfPlaneBound x,HalfPlaneBound y){\n        auto d=det(x,y),a=x.c*y.b-x.b*y.c,b=x.a*y.c-x.c*y.a;\n\
    \        if(d<0){d=-d;a=-a;b=-b;}\n        return HalfPlaneVertex{a,b,d};\n  \
    \  };\n    const auto outside=[&](HalfPlaneBound a,HalfPlaneBound b,HalfPlaneBound\
    \ c){\n        auto p=intersection(a,b);\n        return c.a*p.x+c.b*p.y>c.c*p.denominator;\n\
    \    };\n    std::deque<HalfPlaneBound> q;\n    bool have_prev=false;\n    HalfPlaneBound\
    \ prev{};\n    for(auto a:h){\n        if(have_prev&&half(prev)==half(a)&&det(prev,a)==0)continue;\n\
    \        prev=a;have_prev=true;\n        while(q.size()>1&&outside(q[q.size()-2],q.back(),a))q.pop_back();\n\
    \        while(q.size()>1&&outside(q[0],q[1],a))q.pop_front();\n        if(!q.empty()&&det(q.back(),a)==0)return\
    \ {};\n        q.push_back(a);\n    }\n    while(q.size()>2&&outside(q[q.size()-2],q.back(),q.front()))q.pop_back();\n\
    \    while(q.size()>2&&outside(q[0],q[1],q.back()))q.pop_front();\n    if(q.size()<3||det(q.back(),q.front())==0)return\
    \ {};\n    std::vector<HalfPlaneVertex> p;\n    for(std::size_t i=0;i<q.size();++i){\n\
    \        auto a=intersection(q[i],q[(i+1)%q.size()]);\n        auto g=std::gcd(std::gcd(a.x,a.y),a.denominator);\n\
    \        a.x/=g;a.y/=g;a.denominator/=g;\n        if(p.empty()||p.back()!=a)p.push_back(a);\n\
    \    }\n    if(p.size()>1&&p.front()==p.back())p.pop_back();\n    if(p.size()<3)return\
    \ {};\n    return p;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/HalfPlanePolygon.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/HalfPlanePolygon.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <deque>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct HalfPlaneBound {std::int64_t a,b,c;}; // ax+by <= c\nstruct HalfPlaneBox\
    \ {std::int64_t xl,xr,yl,yr;};\nstruct HalfPlaneVertex {\n    std::int64_t x,y,denominator;\n\
    \    friend bool operator==(const HalfPlaneVertex&,const HalfPlaneVertex&)=default;\n\
    };\n\n// Exact intersection of closed half-planes clipped to a box. Lower dimensions\
    \ return empty.\ninline std::vector<HalfPlaneVertex> half_plane_polygon(\n   \
    \ HalfPlaneBox box,std::span<const HalfPlaneBound> inequalities){\n    using I=std::int64_t;\n\
    \    const auto valid=[](I x){return -1'000'000<=x&&x<=1'000'000;};\n    if(!valid(box.xl)||!valid(box.xr)||!valid(box.yl)||!valid(box.yr)||\n\
    \       box.xl>=box.xr||box.yl>=box.yr)throw std::invalid_argument(\"invalid half-plane\
    \ box\");\n    std::vector<HalfPlaneBound> h{{1,0,box.xr},{-1,0,-box.xl},{0,1,box.yr},{0,-1,-box.yl}};\n\
    \    for(auto v:inequalities){\n        if(!valid(v.a)||!valid(v.b)||!valid(v.c)||(!v.a&&!v.b))\n\
    \            throw std::invalid_argument(\"invalid half-plane\");\n        h.push_back(v);\n\
    \    }\n    const auto half=[](HalfPlaneBound v){return v.b<0||(!v.b&&v.a<0);};\n\
    \    const auto det=[](HalfPlaneBound x,HalfPlaneBound y){return x.a*y.b-x.b*y.a;};\n\
    \    std::sort(h.begin(),h.end(),[&](auto x,auto y){\n        if(half(x)!=half(y))return\
    \ half(x)<half(y);\n        auto d=det(x,y);\n        if(d)return d>0;\n     \
    \   return x.c*std::gcd(y.a,y.b)<y.c*std::gcd(x.a,x.b);\n    });\n    const auto\
    \ intersection=[&](HalfPlaneBound x,HalfPlaneBound y){\n        auto d=det(x,y),a=x.c*y.b-x.b*y.c,b=x.a*y.c-x.c*y.a;\n\
    \        if(d<0){d=-d;a=-a;b=-b;}\n        return HalfPlaneVertex{a,b,d};\n  \
    \  };\n    const auto outside=[&](HalfPlaneBound a,HalfPlaneBound b,HalfPlaneBound\
    \ c){\n        auto p=intersection(a,b);\n        return c.a*p.x+c.b*p.y>c.c*p.denominator;\n\
    \    };\n    std::deque<HalfPlaneBound> q;\n    bool have_prev=false;\n    HalfPlaneBound\
    \ prev{};\n    for(auto a:h){\n        if(have_prev&&half(prev)==half(a)&&det(prev,a)==0)continue;\n\
    \        prev=a;have_prev=true;\n        while(q.size()>1&&outside(q[q.size()-2],q.back(),a))q.pop_back();\n\
    \        while(q.size()>1&&outside(q[0],q[1],a))q.pop_front();\n        if(!q.empty()&&det(q.back(),a)==0)return\
    \ {};\n        q.push_back(a);\n    }\n    while(q.size()>2&&outside(q[q.size()-2],q.back(),q.front()))q.pop_back();\n\
    \    while(q.size()>2&&outside(q[0],q[1],q.back()))q.pop_front();\n    if(q.size()<3||det(q.back(),q.front())==0)return\
    \ {};\n    std::vector<HalfPlaneVertex> p;\n    for(std::size_t i=0;i<q.size();++i){\n\
    \        auto a=intersection(q[i],q[(i+1)%q.size()]);\n        auto g=std::gcd(std::gcd(a.x,a.y),a.denominator);\n\
    \        a.x/=g;a.y/=g;a.denominator/=g;\n        if(p.empty()||p.back()!=a)p.push_back(a);\n\
    \    }\n    if(p.size()>1&&p.front()==p.back())p.pop_back();\n    if(p.size()<3)return\
    \ {};\n    return p;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/HalfPlanePolygon.hpp
  requiredBy:
  - tests/daily_regions_and_alignment.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/HalfPlanePolygon.hpp
layout: document
title: "\u6574\u6570\u534A\u5E73\u9762\u3068\u7BB1\u306E\u5171\u901A\u90E8\u5206\u306E\
  \u9802\u70B9\u5217"
---

整数係数の閉半平面の列と軸平行長方形に対して、共通部分が正の面積を持つなら、その凸多角形の頂点列を厳密な有理数で求める。

## API

- `eez::daily::half_plane_polygon(HalfPlaneBox{xl,xr,yl,yr}, bounds)`：
  反時計回りの頂点列。始点を末尾には繰り返さない。空集合・点・線分は、いずれも空の頂点列として返す。
- `HalfPlaneBound{a,b,c}` は $ax+by\le c$。等号を許す。`bounds` が空なら箱そのものを返す。
- `HalfPlaneVertex{x,y,denominator}` の座標は $(x/d,y/d)$。ここで $d$ は正の `denominator` で、3整数の共通因子は約分済み。

箱の境界・全係数の絶対値は $10^6$ 以下。箱には $x_l<x_r$ と $y_l<y_r$ が必要で、法線 $(a,b)$ は非零。
いずれかの条件を破ると `invalid_argument`。

## 計算量

半平面の数を $N$ とすると、時間 $O(N\log N)$、追加領域 $O(N)$。半平面の指定がなければ定数時間・空間。
方向順に並べた半平面から有効な辺を両端キューで選ぶ。

## 使用例

箱 $[0,2]\times[0,2]$ を $x+y\le 1$ で切ると、3頂点の三角形になる。

~~~cpp
#include "daily/geometry/HalfPlanePolygon.hpp"
#include <array>
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::array<HalfPlaneBound, 1> half_planes{HalfPlaneBound{1, 1, 1}};
    const auto triangle = half_plane_polygon({0, 2, 0, 2}, half_planes);
    assert(triangle.size() == 3);
}
~~~
