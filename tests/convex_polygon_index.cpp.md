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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \  return Face{i,i};\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/convex_polygon_index.cpp\"\
    \n\n#include <cassert>\n#include <climits>\n#include <random>\n\nusing Index=eez::daily::ConvexPolygonIndex;\n\
    using Point=Index::Point;\nusing Loc=Index::Location;\nusing W=__int128_t;\n\n\
    static W turn(Point a,Point b,Point c) {\n    return (W(b.x)-a.x)*(W(c.y)-a.y)-(W(b.y)-a.y)*(W(c.x)-a.x);\n\
    }\nstatic W dist2(Point a,Point b) {\n    W x=W(a.x)-b.x,y=W(a.y)-b.y;\n    return\
    \ x*x+y*y;\n}\nstatic std::vector<Point> jarvis(std::vector<Point> a) {\n    std::sort(a.begin(),a.end());\n\
    \    a.erase(std::unique(a.begin(),a.end()),a.end());\n    if(a.size()<2) return\
    \ a;\n    std::vector<Point> h;\n    int i=0;\n    do {\n        h.push_back(a[i]);\n\
    \        int j=(i+1)%int(a.size());\n        for(int k=0;k<int(a.size());++k)\
    \ {\n            W cross=turn(a[i],a[j],a[k]);\n            if(cross<0 || (cross==0\
    \ && dist2(a[i],a[j])<dist2(a[i],a[k]))) j=k;\n        }\n        i=j;\n    }\
    \ while(i!=0);\n    return h;\n}\nstatic Loc linear(std::span<const Point> h,Point\
    \ p) {\n    if(h.empty())return Loc::outside;\n    if(h.size()==1)return h[0]==p?Loc::boundary:Loc::outside;\n\
    \    if(h.size()==2) {\n        bool in=!turn(h[0],h[1],p) && std::min(h[0].x,h[1].x)<=p.x\
    \ &&\n            p.x<=std::max(h[0].x,h[1].x) && std::min(h[0].y,h[1].y)<=p.y\
    \ &&\n            p.y<=std::max(h[0].y,h[1].y);\n        return in?Loc::boundary:Loc::outside;\n\
    \    }\n    bool boundary=false;\n    for(std::size_t i=0;i<h.size();++i) {\n\
    \        auto v=turn(h[i],h[(i+1)%h.size()],p);\n        if(v<0)return Loc::outside;\n\
    \        if(v==0)boundary=true;\n    }\n    return boundary?Loc::boundary:Loc::inside;\n\
    }\nstatic void support(const Index& g,Point d) {\n    auto a=g.vertices();\n \
    \   auto face=g.support(d);\n    if(a.empty()) {assert(!face);return;}\n    assert(face);\n\
    \    auto [i,j]=*face;\n    const int n=int(a.size());\n    assert(0<=i && i<n\
    \ && 0<=j && j<n);\n    if(!d.x && !d.y) { assert(i==0 && j==0);return; }\n  \
    \  if(i!=j) assert(j==(i+1)%n);\n    auto val=[&](int k){return W(a[k].x)*d.x+W(a[k].y)*d.y;};\n\
    \    auto best=val(i);\n    for(int k=0;k<n;++k) {\n        assert(val(k)<=best);\n\
    \        assert((val(k)==best)==(k==i || k==j));\n    }\n}\nint main() {\n   \
    \ std::mt19937 rng(82053);\n    for(int t=0;t<5500;++t) {\n        std::vector<Point>\
    \ p;\n        for(unsigned n=rng()%45;n--;) {\n            long long x=int(rng()%25)-12,y=int(rng()%25)-12;\n\
    \            p.push_back({x,t%5==0?2*x:y});\n        }\n        Index g(p);\n\
    \        auto h=jarvis(p);\n        assert(std::equal(h.begin(),h.end(),g.vertices().begin(),g.vertices().end()));\n\
    \        for(int i=0;i<28;++i) {\n            Point q{int(rng()%51)-25,int(rng()%51)-25};\n\
    \            assert(g.locate(q)==linear(h,q));\n            support(g,{int(rng()%31)-15,int(rng()%31)-15});\n\
    \        }\n        for(std::size_t i=0;i<h.size();++i) {\n            auto a=h[i],b=h[(i+1)%h.size()];\n\
    \            assert(g.locate(a)==Loc::boundary);\n            support(g,{b.y-a.y,a.x-b.x});\n\
    \            Point mid{(a.x+b.x)/2,(a.y+b.y)/2};\n            assert(g.locate(mid)==linear(h,mid));\n\
    \        }\n    }\n    const auto max=Index::coordinate_limit;\n    std::vector<Point>\
    \ wide{{-max,-max},{max,-max},{max,max},{-max,max}};\n    Index g(wide);\n   \
    \ for(auto x:{LLONG_MIN,-(1LL<<60),0LL,1LL<<60,LLONG_MAX})\n        for(auto y:{LLONG_MIN,-(1LL<<60),0LL,1LL<<60,LLONG_MAX})\
    \ {\n            Point p{x,y};\n            assert(g.locate(p)==linear(wide,p));\n\
    \            support(g,p);\n        }\n    {\n        // Every parabola point\
    \ is a hull vertex. The support identity\n        // 2*k*x-x*x=k*k-(x-k)^2 gives\
    \ a large independent query oracle.\n        constexpr long long R=50000;\n  \
    \      std::vector<Point> a;\n        for(long long x=-R;x<=R;++x) a.push_back({x,x*x});\n\
    \        Index curve(std::move(a));\n        assert(curve.vertices().size()==2*R+1);\n\
    \        for(long long k=-R+1;k<R;++k) {\n            auto v=curve.support({2*k,-1});\n\
    \            auto e=curve.support({2*k+1,-1});\n            assert(v && v->first==k+R\
    \ && v->last==k+R);\n            assert(e && e->first==k+R && e->last==k+R+1);\n\
    \            assert(curve.locate({k,k*k})==Loc::boundary);\n            assert(curve.locate({k,k*k+1})==Loc::inside);\n\
    \            assert(curve.locate({k,k*k-1})==Loc::outside);\n        }\n    }\n\
    \    bool rejected=false;\n    try{Index bad({{LLONG_MIN,0}});}catch(const std::out_of_range&){rejected=true;}\n\
    \    assert(rejected);\n}\n"
  code: "#include \"../daily/geometry/ConvexPolygonIndex.hpp\"\n\n#include <cassert>\n\
    #include <climits>\n#include <random>\n\nusing Index=eez::daily::ConvexPolygonIndex;\n\
    using Point=Index::Point;\nusing Loc=Index::Location;\nusing W=__int128_t;\n\n\
    static W turn(Point a,Point b,Point c) {\n    return (W(b.x)-a.x)*(W(c.y)-a.y)-(W(b.y)-a.y)*(W(c.x)-a.x);\n\
    }\nstatic W dist2(Point a,Point b) {\n    W x=W(a.x)-b.x,y=W(a.y)-b.y;\n    return\
    \ x*x+y*y;\n}\nstatic std::vector<Point> jarvis(std::vector<Point> a) {\n    std::sort(a.begin(),a.end());\n\
    \    a.erase(std::unique(a.begin(),a.end()),a.end());\n    if(a.size()<2) return\
    \ a;\n    std::vector<Point> h;\n    int i=0;\n    do {\n        h.push_back(a[i]);\n\
    \        int j=(i+1)%int(a.size());\n        for(int k=0;k<int(a.size());++k)\
    \ {\n            W cross=turn(a[i],a[j],a[k]);\n            if(cross<0 || (cross==0\
    \ && dist2(a[i],a[j])<dist2(a[i],a[k]))) j=k;\n        }\n        i=j;\n    }\
    \ while(i!=0);\n    return h;\n}\nstatic Loc linear(std::span<const Point> h,Point\
    \ p) {\n    if(h.empty())return Loc::outside;\n    if(h.size()==1)return h[0]==p?Loc::boundary:Loc::outside;\n\
    \    if(h.size()==2) {\n        bool in=!turn(h[0],h[1],p) && std::min(h[0].x,h[1].x)<=p.x\
    \ &&\n            p.x<=std::max(h[0].x,h[1].x) && std::min(h[0].y,h[1].y)<=p.y\
    \ &&\n            p.y<=std::max(h[0].y,h[1].y);\n        return in?Loc::boundary:Loc::outside;\n\
    \    }\n    bool boundary=false;\n    for(std::size_t i=0;i<h.size();++i) {\n\
    \        auto v=turn(h[i],h[(i+1)%h.size()],p);\n        if(v<0)return Loc::outside;\n\
    \        if(v==0)boundary=true;\n    }\n    return boundary?Loc::boundary:Loc::inside;\n\
    }\nstatic void support(const Index& g,Point d) {\n    auto a=g.vertices();\n \
    \   auto face=g.support(d);\n    if(a.empty()) {assert(!face);return;}\n    assert(face);\n\
    \    auto [i,j]=*face;\n    const int n=int(a.size());\n    assert(0<=i && i<n\
    \ && 0<=j && j<n);\n    if(!d.x && !d.y) { assert(i==0 && j==0);return; }\n  \
    \  if(i!=j) assert(j==(i+1)%n);\n    auto val=[&](int k){return W(a[k].x)*d.x+W(a[k].y)*d.y;};\n\
    \    auto best=val(i);\n    for(int k=0;k<n;++k) {\n        assert(val(k)<=best);\n\
    \        assert((val(k)==best)==(k==i || k==j));\n    }\n}\nint main() {\n   \
    \ std::mt19937 rng(82053);\n    for(int t=0;t<5500;++t) {\n        std::vector<Point>\
    \ p;\n        for(unsigned n=rng()%45;n--;) {\n            long long x=int(rng()%25)-12,y=int(rng()%25)-12;\n\
    \            p.push_back({x,t%5==0?2*x:y});\n        }\n        Index g(p);\n\
    \        auto h=jarvis(p);\n        assert(std::equal(h.begin(),h.end(),g.vertices().begin(),g.vertices().end()));\n\
    \        for(int i=0;i<28;++i) {\n            Point q{int(rng()%51)-25,int(rng()%51)-25};\n\
    \            assert(g.locate(q)==linear(h,q));\n            support(g,{int(rng()%31)-15,int(rng()%31)-15});\n\
    \        }\n        for(std::size_t i=0;i<h.size();++i) {\n            auto a=h[i],b=h[(i+1)%h.size()];\n\
    \            assert(g.locate(a)==Loc::boundary);\n            support(g,{b.y-a.y,a.x-b.x});\n\
    \            Point mid{(a.x+b.x)/2,(a.y+b.y)/2};\n            assert(g.locate(mid)==linear(h,mid));\n\
    \        }\n    }\n    const auto max=Index::coordinate_limit;\n    std::vector<Point>\
    \ wide{{-max,-max},{max,-max},{max,max},{-max,max}};\n    Index g(wide);\n   \
    \ for(auto x:{LLONG_MIN,-(1LL<<60),0LL,1LL<<60,LLONG_MAX})\n        for(auto y:{LLONG_MIN,-(1LL<<60),0LL,1LL<<60,LLONG_MAX})\
    \ {\n            Point p{x,y};\n            assert(g.locate(p)==linear(wide,p));\n\
    \            support(g,p);\n        }\n    {\n        // Every parabola point\
    \ is a hull vertex. The support identity\n        // 2*k*x-x*x=k*k-(x-k)^2 gives\
    \ a large independent query oracle.\n        constexpr long long R=50000;\n  \
    \      std::vector<Point> a;\n        for(long long x=-R;x<=R;++x) a.push_back({x,x*x});\n\
    \        Index curve(std::move(a));\n        assert(curve.vertices().size()==2*R+1);\n\
    \        for(long long k=-R+1;k<R;++k) {\n            auto v=curve.support({2*k,-1});\n\
    \            auto e=curve.support({2*k+1,-1});\n            assert(v && v->first==k+R\
    \ && v->last==k+R);\n            assert(e && e->first==k+R && e->last==k+R+1);\n\
    \            assert(curve.locate({k,k*k})==Loc::boundary);\n            assert(curve.locate({k,k*k+1})==Loc::inside);\n\
    \            assert(curve.locate({k,k*k-1})==Loc::outside);\n        }\n    }\n\
    \    bool rejected=false;\n    try{Index bad({{LLONG_MIN,0}});}catch(const std::out_of_range&){rejected=true;}\n\
    \    assert(rejected);\n}\n"
  dependsOn:
  - daily/geometry/ConvexPolygonIndex.hpp
  isVerificationFile: false
  path: tests/convex_polygon_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/convex_polygon_index.cpp
layout: document
redirect_from:
- /library/tests/convex_polygon_index.cpp
- /library/tests/convex_polygon_index.cpp.html
title: tests/convex_polygon_index.cpp
---
