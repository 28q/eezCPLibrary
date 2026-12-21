---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sweep_and_contours.cpp
    title: tests/daily_sweep_and_contours.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PolygonLineSection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonLineSection.hpp
  bundledCode: "#line 2 \"daily/geometry/PolygonLineSection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonLineSection.hpp.html\n\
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
    }\n\n} // namespace eez::daily::planar\n#line 5 \"daily/geometry/PolygonLineSection.hpp\"\
    \n#include <cmath>\n#include <span>\n#line 8 \"daily/geometry/PolygonLineSection.hpp\"\
    \n#include <utility>\n#include <vector>\n\nnamespace eez::daily::planar {\n\n\
    // Sorted closed intervals along line(t)=origin + t*unit(direction).\ninline std::vector<std::pair<long\
    \ double,long double>> polygon_line_section(\n    std::span<const Point> polygon,\
    \ Point origin, Point direction, long double eps=0) {\n    if(!std::isfinite(eps)||eps<0)throw\
    \ std::invalid_argument(\"invalid line section tolerance\");\n    const auto u=unit_vector(direction);\n\
    \    if(polygon.empty())return {};\n    std::vector<long double> crossings;\n\
    \    std::vector<std::pair<long double,long double>> pieces;\n    const auto position=[&](Point\
    \ p){\n        p-=origin;\n        auto sd=cross(u,p);\n        return std::pair{dot(u,p),std::abs(sd)<=eps?0.L:sd};\n\
    \    };\n    if(polygon.size()==2){\n        auto [a,x]=position(polygon[0]);auto\
    \ [b,y]=position(polygon[1]);\n        if(x==0&&y==0)return {{std::min(a,b),std::max(a,b)}};\n\
    \        if(x==0)return {{a,a}};\n        if(y==0)return {{b,b}};\n        if((x>0)==(y>0))return\
    \ {};\n        auto t=a+(b-a)*(x/(x-y));\n        return {{t,t}};\n    }\n   \
    \ for(std::size_t i=0;i<polygon.size();++i){\n        auto [a,x]=position(polygon[i]);\n\
    \        auto [b,y]=position(polygon[(i+1)%polygon.size()]);\n        if(x==0&&y==0)\
    \ pieces.emplace_back(std::min(a,b),std::max(a,b));\n        else{\n         \
    \   if(x==0)pieces.emplace_back(a,a);\n            if(y==0)pieces.emplace_back(b,b);\n\
    \        }\n        if((x>0)!=(y>0)){\n            auto t=x==0?a:y==0?b:a+(b-a)*(x/(x-y));\n\
    \            crossings.push_back(t);\n        }\n    }\n    std::sort(crossings.begin(),crossings.end());\n\
    \    for(std::size_t i=1;i<crossings.size();i+=2)pieces.emplace_back(crossings[i-1],crossings[i]);\n\
    \    std::sort(pieces.begin(),pieces.end());\n    std::size_t n=0;\n    for(auto\
    \ p:pieces){\n        if(n!=0&&pieces[n-1].second>=p.first)pieces[n-1].second=std::max(pieces[n-1].second,p.second);\n\
    \        else pieces[n++]=p;\n    }\n    pieces.resize(n);\n    return pieces;\n\
    }\n\n} // namespace eez::daily::planar\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonLineSection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PolygonLineSection.hpp.html\n\
    #include \"PlanarProjection.hpp\"\n#include <algorithm>\n#include <cmath>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily::planar {\n\n// Sorted closed intervals along line(t)=origin + t*unit(direction).\n\
    inline std::vector<std::pair<long double,long double>> polygon_line_section(\n\
    \    std::span<const Point> polygon, Point origin, Point direction, long double\
    \ eps=0) {\n    if(!std::isfinite(eps)||eps<0)throw std::invalid_argument(\"invalid\
    \ line section tolerance\");\n    const auto u=unit_vector(direction);\n    if(polygon.empty())return\
    \ {};\n    std::vector<long double> crossings;\n    std::vector<std::pair<long\
    \ double,long double>> pieces;\n    const auto position=[&](Point p){\n      \
    \  p-=origin;\n        auto sd=cross(u,p);\n        return std::pair{dot(u,p),std::abs(sd)<=eps?0.L:sd};\n\
    \    };\n    if(polygon.size()==2){\n        auto [a,x]=position(polygon[0]);auto\
    \ [b,y]=position(polygon[1]);\n        if(x==0&&y==0)return {{std::min(a,b),std::max(a,b)}};\n\
    \        if(x==0)return {{a,a}};\n        if(y==0)return {{b,b}};\n        if((x>0)==(y>0))return\
    \ {};\n        auto t=a+(b-a)*(x/(x-y));\n        return {{t,t}};\n    }\n   \
    \ for(std::size_t i=0;i<polygon.size();++i){\n        auto [a,x]=position(polygon[i]);\n\
    \        auto [b,y]=position(polygon[(i+1)%polygon.size()]);\n        if(x==0&&y==0)\
    \ pieces.emplace_back(std::min(a,b),std::max(a,b));\n        else{\n         \
    \   if(x==0)pieces.emplace_back(a,a);\n            if(y==0)pieces.emplace_back(b,b);\n\
    \        }\n        if((x>0)!=(y>0)){\n            auto t=x==0?a:y==0?b:a+(b-a)*(x/(x-y));\n\
    \            crossings.push_back(t);\n        }\n    }\n    std::sort(crossings.begin(),crossings.end());\n\
    \    for(std::size_t i=1;i<crossings.size();i+=2)pieces.emplace_back(crossings[i-1],crossings[i]);\n\
    \    std::sort(pieces.begin(),pieces.end());\n    std::size_t n=0;\n    for(auto\
    \ p:pieces){\n        if(n!=0&&pieces[n-1].second>=p.first)pieces[n-1].second=std::max(pieces[n-1].second,p.second);\n\
    \        else pieces[n++]=p;\n    }\n    pieces.resize(n);\n    return pieces;\n\
    }\n\n} // namespace eez::daily::planar\n"
  dependsOn:
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: daily/geometry/PolygonLineSection.hpp
  requiredBy:
  - tests/daily_sweep_and_contours.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PolygonLineSection.hpp
layout: document
title: "\u5358\u7D14\u591A\u89D2\u5F62\u3092\u76F4\u7DDA\u3067\u5207\u3063\u305F\u533A\
  \u9593\u5217"
---

凹凸を問わない単純多角形と直線に対して、両方に含まれる部分を、直線上の閉区間の列として求める。

## API

- `eez::daily::planar::polygon_line_section(polygon,origin,direction,eps)`：昇順の閉区間 `{lo,hi}`。点は長さ0の区間で、境界に重なる部分も含む。
- 直線上での座標は `origin + t * unit(direction)`。方向は非零、`eps` は直線に垂直な距離の許容値（有限非負、既定0）。
- 頂点は周回順で開始点を末尾に繰り返さない。穴なし。点・線分に退化した入力も可。

`Point` の有限な値を用いる。丸め誤差を含み、近接した交点の順序やほぼ接する配置の分類には注意する。
交差位置を整列し、偶奇で内部区間を作る。時間 $O(N\log N)$、領域 $O(N)$。

入力サイズが $1$ 以下なら定数時間・領域。

## 適用例

「指定した切断線が敷地内を通る各区間と、通過長の合計を求める」。
