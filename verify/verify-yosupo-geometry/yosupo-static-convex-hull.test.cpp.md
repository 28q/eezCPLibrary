---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexPolygonIndex.hpp
    title: "\u51F8\u5305\u3068\u70B9\u306E\u5305\u542B\u30FB\u652F\u6301\u8FBA\u306E\
      \u554F\u3044\u5408\u308F\u305B (ConvexPolygonIndex)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/static_convex_hull
    links:
    - https://judge.yosupo.jp/problem/static_convex_hull
  bundledCode: "#line 1 \"verify/verify-yosupo-geometry/yosupo-static-convex-hull.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/static_convex_hull\"\n#line\
    \ 2 \"daily/geometry/ConvexPolygonIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexPolygonIndex.hpp.html\n\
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
    \  return Face{i,i};\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-geometry/yosupo-static-convex-hull.test.cpp\"\
    \n\n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int t;\n    if (!(std::cin>>t)) return 0;\n \
    \   using Index=eez::daily::ConvexPolygonIndex;\n    while(t--) {\n        int\
    \ n;\n        std::cin>>n;\n        std::vector<Index::Point> p(n);\n        for(auto&\
    \ a:p) std::cin>>a.x>>a.y;\n        Index index(std::move(p));\n        auto hull=index.vertices();\n\
    \        std::cout<<hull.size()<<'\\n';\n        for(auto [x,y]:hull) std::cout<<x<<'\
    \ '<<y<<'\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/static_convex_hull\"\n\
    #include \"../../daily/geometry/ConvexPolygonIndex.hpp\"\n\n#include <iostream>\n\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int t;\n    if (!(std::cin>>t)) return 0;\n    using Index=eez::daily::ConvexPolygonIndex;\n\
    \    while(t--) {\n        int n;\n        std::cin>>n;\n        std::vector<Index::Point>\
    \ p(n);\n        for(auto& a:p) std::cin>>a.x>>a.y;\n        Index index(std::move(p));\n\
    \        auto hull=index.vertices();\n        std::cout<<hull.size()<<'\\n';\n\
    \        for(auto [x,y]:hull) std::cout<<x<<' '<<y<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/geometry/ConvexPolygonIndex.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-geometry/yosupo-static-convex-hull.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-geometry/yosupo-static-convex-hull.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-geometry/yosupo-static-convex-hull.test.cpp
- /verify/verify/verify-yosupo-geometry/yosupo-static-convex-hull.test.cpp.html
title: verify/verify-yosupo-geometry/yosupo-static-convex-hull.test.cpp
---
