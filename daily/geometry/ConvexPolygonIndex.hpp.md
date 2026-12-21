---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/convex_polygon_index.cpp
    title: tests/convex_polygon_index.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-static-convex-hull.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-static-convex-hull.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ConvexPolygonIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexPolygonIndex.hpp
  bundledCode: "#line 2 \"daily/geometry/ConvexPolygonIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexPolygonIndex.hpp.html\n\
    \n#include <algorithm>\n#include <compare>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass ConvexPolygonIndex {\npublic:\n\
    \    using Coord=std::int64_t;\n    static constexpr Coord coordinate_limit=Coord(1)<<60;\n\
    \    struct Point { Coord x,y; auto operator<=>(const Point&) const=default; };\n\
    \    struct Face { int first,last; }; // equal IDs indicate a single vertex\n\
    \    enum class Location { outside,boundary,inside };\n\nprivate:\n    using Wide=__int128_t;\n\
    \    struct Vector { Wide x,y; };\n    std::vector<Point> hull;\n    int rotation=0;\n\
    \n    static Vector diff(Point a,Point b) {\n        return {Wide(a.x)-b.x,Wide(a.y)-b.y};\n\
    \    }\n    static Wide cross(Vector a,Vector b) { return a.x*b.y-a.y*b.x; }\n\
    \    static Wide turn(Point a,Point b,Point p) { return cross(diff(b,a),diff(p,a));\
    \ }\n    static Wide dot(Point a,Point d) { return Wide(a.x)*d.x+Wide(a.y)*d.y;\
    \ }\n    static bool on_segment(Point a,Point b,Point p) {\n        return !turn(a,b,p)\
    \ && std::min(a.x,b.x)<=p.x && p.x<=std::max(a.x,b.x)\n                      \
    \      && std::min(a.y,b.y)<=p.y && p.y<=std::max(a.y,b.y);\n    }\n    static\
    \ bool half(Vector a) { return a.y<0 || (a.y==0 && a.x<0); }\n    static bool\
    \ angle_less(Vector a,Vector b) {\n        if(half(a)!=half(b)) return half(a)<half(b);\n\
    \        return cross(a,b)>0;\n    }\n    int next(int i) const { return i+1==int(hull.size())?0:i+1;\
    \ }\n    Vector normal(int i) const {\n        auto d=diff(hull[next(i)],hull[i]);\n\
    \        return {d.y,-d.x};\n    }\n    int edge_at(int i) const {\n        int\
    \ tail=int(hull.size())-rotation;\n        return i<tail?rotation+i:i-tail;\n\
    \    }\n\npublic:\n    explicit ConvexPolygonIndex(std::vector<Point> points)\
    \ {\n        if(points.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many hull points\");\n        for(auto\
    \ [x,y]:points)\n            if(x < -coordinate_limit || x > coordinate_limit\
    \ ||\n               y < -coordinate_limit || y > coordinate_limit)\n        \
    \        throw std::out_of_range(\"hull coordinate\");\n        std::sort(points.begin(),points.end());\n\
    \        points.erase(std::unique(points.begin(),points.end()),points.end());\n\
    \        if(points.size()<=1) { hull.assign(points.begin(),points.end()); return;\
    \ }\n        auto append=[&](Point p,std::size_t floor) {\n            while(hull.size()>floor\
    \ && turn(hull[hull.size()-2],hull.back(),p)<=0)\n                hull.pop_back();\n\
    \            hull.push_back(p);\n        };\n        for(Point p:points) append(p,1);\n\
    \        auto split=hull.size();\n        for(std::size_t i=points.size()-1;i--\
    \ > 0;) append(points[i],split);\n        hull.pop_back();\n        std::vector<Point>(hull).swap(hull);\n\
    \        if(hull.size()>=3)\n            for(int i=1;i<int(hull.size());++i)\n\
    \                if(angle_less(normal(i),normal(rotation))) rotation=i;\n    }\n\
    \n    std::span<const Point> vertices() const { return hull; }\n\n    Location\
    \ locate(Point p) const {\n        const int n=int(hull.size());\n        if(!n)\
    \ return Location::outside;\n        if(n==1) return p==hull[0]?Location::boundary:Location::outside;\n\
    \        if(n==2) return on_segment(hull[0],hull[1],p)?Location::boundary:Location::outside;\n\
    \        const Point o=hull[0];\n        const Wide a=turn(o,hull[1],p),b=turn(o,hull[n-1],p);\n\
    \        if(a<0 || b>0) return Location::outside;\n        if(!a) return on_segment(o,hull[1],p)?Location::boundary:Location::outside;\n\
    \        if(!b) return on_segment(o,hull[n-1],p)?Location::boundary:Location::outside;\n\
    \        int l=1,r=n-1;\n        while(r-l>1) {\n            int m=l+(r-l)/2;\n\
    \            if(turn(o,hull[m],p)>=0) l=m;\n            else r=m;\n        }\n\
    \        auto w=turn(hull[l],hull[r],p);\n        return w<0?Location::outside:w==0?Location::boundary:Location::inside;\n\
    \    }\n\n    std::optional<Face> support(Point direction) const {\n        const\
    \ int n=int(hull.size());\n        if(!n) return std::nullopt;\n        if(n==1\
    \ || (!direction.x && !direction.y)) return Face{0,0};\n        if(n==2) {\n \
    \           auto a=dot(hull[0],direction),b=dot(hull[1],direction);\n        \
    \    return a>b?Face{0,0}:a<b?Face{1,1}:Face{0,1};\n        }\n        Vector\
    \ d{direction.x,direction.y};\n        int l=0,r=n;\n        while(l<r) {\n  \
    \          int m=l+(r-l)/2;\n            if(angle_less(normal(edge_at(m)),d))\
    \ l=m+1;\n            else r=m;\n        }\n        int i=edge_at(l==n?0:l);\n\
    \        if(l!=n && !angle_less(d,normal(i))) return Face{i,next(i)};\n      \
    \  return Face{i,i};\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexPolygonIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ConvexPolygonIndex.hpp.html\n\
    \n#include <algorithm>\n#include <compare>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass ConvexPolygonIndex {\npublic:\n\
    \    using Coord=std::int64_t;\n    static constexpr Coord coordinate_limit=Coord(1)<<60;\n\
    \    struct Point { Coord x,y; auto operator<=>(const Point&) const=default; };\n\
    \    struct Face { int first,last; }; // equal IDs indicate a single vertex\n\
    \    enum class Location { outside,boundary,inside };\n\nprivate:\n    using Wide=__int128_t;\n\
    \    struct Vector { Wide x,y; };\n    std::vector<Point> hull;\n    int rotation=0;\n\
    \n    static Vector diff(Point a,Point b) {\n        return {Wide(a.x)-b.x,Wide(a.y)-b.y};\n\
    \    }\n    static Wide cross(Vector a,Vector b) { return a.x*b.y-a.y*b.x; }\n\
    \    static Wide turn(Point a,Point b,Point p) { return cross(diff(b,a),diff(p,a));\
    \ }\n    static Wide dot(Point a,Point d) { return Wide(a.x)*d.x+Wide(a.y)*d.y;\
    \ }\n    static bool on_segment(Point a,Point b,Point p) {\n        return !turn(a,b,p)\
    \ && std::min(a.x,b.x)<=p.x && p.x<=std::max(a.x,b.x)\n                      \
    \      && std::min(a.y,b.y)<=p.y && p.y<=std::max(a.y,b.y);\n    }\n    static\
    \ bool half(Vector a) { return a.y<0 || (a.y==0 && a.x<0); }\n    static bool\
    \ angle_less(Vector a,Vector b) {\n        if(half(a)!=half(b)) return half(a)<half(b);\n\
    \        return cross(a,b)>0;\n    }\n    int next(int i) const { return i+1==int(hull.size())?0:i+1;\
    \ }\n    Vector normal(int i) const {\n        auto d=diff(hull[next(i)],hull[i]);\n\
    \        return {d.y,-d.x};\n    }\n    int edge_at(int i) const {\n        int\
    \ tail=int(hull.size())-rotation;\n        return i<tail?rotation+i:i-tail;\n\
    \    }\n\npublic:\n    explicit ConvexPolygonIndex(std::vector<Point> points)\
    \ {\n        if(points.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many hull points\");\n        for(auto\
    \ [x,y]:points)\n            if(x < -coordinate_limit || x > coordinate_limit\
    \ ||\n               y < -coordinate_limit || y > coordinate_limit)\n        \
    \        throw std::out_of_range(\"hull coordinate\");\n        std::sort(points.begin(),points.end());\n\
    \        points.erase(std::unique(points.begin(),points.end()),points.end());\n\
    \        if(points.size()<=1) { hull.assign(points.begin(),points.end()); return;\
    \ }\n        auto append=[&](Point p,std::size_t floor) {\n            while(hull.size()>floor\
    \ && turn(hull[hull.size()-2],hull.back(),p)<=0)\n                hull.pop_back();\n\
    \            hull.push_back(p);\n        };\n        for(Point p:points) append(p,1);\n\
    \        auto split=hull.size();\n        for(std::size_t i=points.size()-1;i--\
    \ > 0;) append(points[i],split);\n        hull.pop_back();\n        std::vector<Point>(hull).swap(hull);\n\
    \        if(hull.size()>=3)\n            for(int i=1;i<int(hull.size());++i)\n\
    \                if(angle_less(normal(i),normal(rotation))) rotation=i;\n    }\n\
    \n    std::span<const Point> vertices() const { return hull; }\n\n    Location\
    \ locate(Point p) const {\n        const int n=int(hull.size());\n        if(!n)\
    \ return Location::outside;\n        if(n==1) return p==hull[0]?Location::boundary:Location::outside;\n\
    \        if(n==2) return on_segment(hull[0],hull[1],p)?Location::boundary:Location::outside;\n\
    \        const Point o=hull[0];\n        const Wide a=turn(o,hull[1],p),b=turn(o,hull[n-1],p);\n\
    \        if(a<0 || b>0) return Location::outside;\n        if(!a) return on_segment(o,hull[1],p)?Location::boundary:Location::outside;\n\
    \        if(!b) return on_segment(o,hull[n-1],p)?Location::boundary:Location::outside;\n\
    \        int l=1,r=n-1;\n        while(r-l>1) {\n            int m=l+(r-l)/2;\n\
    \            if(turn(o,hull[m],p)>=0) l=m;\n            else r=m;\n        }\n\
    \        auto w=turn(hull[l],hull[r],p);\n        return w<0?Location::outside:w==0?Location::boundary:Location::inside;\n\
    \    }\n\n    std::optional<Face> support(Point direction) const {\n        const\
    \ int n=int(hull.size());\n        if(!n) return std::nullopt;\n        if(n==1\
    \ || (!direction.x && !direction.y)) return Face{0,0};\n        if(n==2) {\n \
    \           auto a=dot(hull[0],direction),b=dot(hull[1],direction);\n        \
    \    return a>b?Face{0,0}:a<b?Face{1,1}:Face{0,1};\n        }\n        Vector\
    \ d{direction.x,direction.y};\n        int l=0,r=n;\n        while(l<r) {\n  \
    \          int m=l+(r-l)/2;\n            if(angle_less(normal(edge_at(m)),d))\
    \ l=m+1;\n            else r=m;\n        }\n        int i=edge_at(l==n?0:l);\n\
    \        if(l!=n && !angle_less(d,normal(i))) return Face{i,next(i)};\n      \
    \  return Face{i,i};\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/ConvexPolygonIndex.hpp
  requiredBy:
  - tests/convex_polygon_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-geometry/yosupo-static-convex-hull.test.cpp
documentation_of: daily/geometry/ConvexPolygonIndex.hpp
layout: document
title: "\u51F8\u5305\u3068\u70B9\u306E\u5305\u542B\u30FB\u652F\u6301\u8FBA\u306E\u554F\
  \u3044\u5408\u308F\u305B (ConvexPolygonIndex)"
---

整数座標の点集合に対して、照会点の凸包における位置、または指定方向との内積が最大となる頂点・辺を求める。
点の入力順は任意で、索引を照会間で使い回せる。

```cpp
#include "daily/geometry/ConvexPolygonIndex.hpp"

int main() {
    using eez::daily::ConvexPolygonIndex;
    std::vector<ConvexPolygonIndex::Point> points{ {0, 0}, {2, 0}, {2, 2}, {0, 2} };
    ConvexPolygonIndex hull(std::move(points));
    auto edge = hull.support({1, 0});
    if (!edge || edge->first == edge->last) return 1;
    return hull.locate({1, 1}) != ConvexPolygonIndex::Location::inside
        || hull.vertices()[edge->first].x != 2 || hull.vertices()[edge->last].x != 2;
}
```

## API

`eez::daily::ConvexPolygonIndex(std::vector<Point> points)`。
`Point` は符号付き 64 bit の `x,y` を持ちます。
凸包を構築する点の座標は `[-2^60,2^60]` 内で指定し、
超える場合は `std::out_of_range`。入力点数が `INT_MAX` 以上なら `std::length_error`。
問い合わせの座標・方向は符号付き 64 bit 全域を使えます。

- `vertices() const`: 凸包の頂点列。辞書順で最小の頂点から反時計回りに並びます。
  重複・途中の共線点・末尾の始点の繰り返しは含めない。
- `locate(p) const`: `Location::inside`（内部）、
  `Location::boundary`（境界）、`Location::outside`（外部）のいずれかです。
  空の凸包は外部。一点・線分には内部がなく、上にある点は境界と分類する。
- `support(d) const`: 内積が最大となる凸包上の面を
  `std::optional<Face>` で返します。`first == last` は一点、
  異なる場合は反時計回りで隣接する辺の両端。最後の頂点から最初の頂点にまたがるため、`first > last` もあり得る。
  ID は `vertices()` の添字です。空の凸包は `std::nullopt`、
  ゼロ方向では代表として頂点 0 を返します。

例えば正方形に対して方向 `(1,0)` を問い合わせると右辺が、
`(1,1)` では右上の一頂点が返ります。
[Andrew の単調鎖法](https://doi.org/10.1016/0020-0190(79)90072-3)で
凸包を構築し、点の包含は頂点 0 からの扇形、
支持面は辺の外向き法線の角度順を二分探索します。
浮動小数点演算は行いません。

## 計算量

入力点数 $N\ge2$ で構築時間 $O(N\log N)$、一時領域 $O(N)$。
凸包の頂点数を $H$ とすると、保持領域は $O(H)$。$H\ge3$ の照会は $O(\log H)$ 時間、$H\le2$ の照会は定数時間。
GCC / Clang で使える符号付き 128 bit 整数を内部で使い、SIMD は不要です。
