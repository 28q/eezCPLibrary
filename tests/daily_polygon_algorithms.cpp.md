---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexHull.hpp
    title: "\u70B9\u96C6\u5408\u306E\u51F8\u5305"
  - icon: ':warning:'
    path: daily/geometry/ConvexMaxTriangle.hpp
    title: "\u51F8\u591A\u89D2\u5F62\u306E\u9802\u70B9\u304B\u3089\u6700\u5927\u9762\
      \u7A4D\u306E\u4E09\u89D2\u5F62"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/geometry/PolygonClosestPair.hpp
    title: "2\u3064\u306E\u591A\u89D2\u5F62\u306E\u6700\u77ED\u8DDD\u96E2\u3068\u6700\
      \u8FD1\u70B9\u5BFE"
  - icon: ':warning:'
    path: daily/geometry/PolygonTriangulation.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u4E09\u89D2\u5F62\u5206\u5272"
  - icon: ':warning:'
    path: daily/geometry/SimplePolygon.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u3068\u5185\u5916\u5224\
      \u5B9A"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/ConvexHull.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html\n\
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
    #line 5 \"daily/geometry/ConvexHull.hpp\"\n#include <cstddef>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Counterclockwise from the lexicographic minimum,\
    \ without a repeated endpoint.\ninline std::vector<IntPoint> convex_hull(std::vector<IntPoint>\
    \ p, bool keep_collinear = false) {\n    std::sort(p.begin(), p.end());\n    p.erase(std::unique(p.begin(),\
    \ p.end()), p.end());\n    if (p.size() < 3) return p;\n    if (keep_collinear\
    \ &&\n        std::all_of(p.begin(), p.end(), [&](IntPoint x) { return cross(p.front(),\
    \ p.back(), x) == 0; }))\n        return p;\n    std::vector<IntPoint> h;\n  \
    \  auto add = [&](IntPoint x, std::size_t start) {\n        while (h.size() >=\
    \ start + 2) {\n            auto z = cross(h[h.size() - 2], h.back(), x);\n  \
    \          if (z > 0 || (keep_collinear && z == 0)) break;\n            h.pop_back();\n\
    \        }\n        h.push_back(x);\n    };\n    for (auto x : p) add(x, 0);\n\
    \    const auto start = h.size() - 1;\n    for (std::size_t i = p.size() - 1;\
    \ i > 0; --i) add(p[i - 1], start);\n    h.pop_back();\n    return h;\n}\n\n}\
    \ // namespace eez::daily\n#line 2 \"daily/geometry/ConvexMaxTriangle.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ConvexMaxTriangle.hpp.html\n\
    #line 4 \"daily/geometry/ConvexMaxTriangle.hpp\"\n#include <array>\n#line 7 \"\
    daily/geometry/ConvexMaxTriangle.hpp\"\n#include <optional>\n#include <span>\n\
    \nnamespace eez::daily {\n\nstruct ConvexTriangle {\n    std::array<std::size_t,3>\
    \ indices;\n    std::int64_t area_twice;\n};\n\n// Strictly convex CCW polygon,\
    \ each coordinate in [-10^9, 10^9].\ninline std::optional<ConvexTriangle> convex_max_triangle(std::span<const\
    \ IntPoint> p) {\n    const auto n=p.size();\n    if (n<3) return std::nullopt;\n\
    \    ConvexTriangle ans{{0,1,2},cross(p[0],p[1],p[2])};\n    for (std::size_t\
    \ i=0;i+2<n;++i) {\n        std::size_t k=i+2;\n        for (auto j=i+1;j+1<n;++j)\
    \ {\n            if(k<=j) k=j+1;\n            auto area=cross(p[i],p[j],p[k]);\n\
    \            while (k+1<n) {\n                auto next=cross(p[i],p[j],p[k+1]);\n\
    \                if (next<area) break;\n                ++k;\n               \
    \ area=next;\n            }\n            if (area>ans.area_twice) ans={{i,j,k},area};\n\
    \        }\n    }\n    return ans;\n}\n\n} // namespace eez::daily\n#line 2 \"\
    daily/geometry/PolygonClosestPair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonClosestPair.hpp.html\n\
    #line 2 \"daily/geometry/PlanarProjection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarProjection.hpp.html\n\
    #line 4 \"daily/geometry/PlanarProjection.hpp\"\n#include <complex>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily::planar {\n\nusing Point = std::complex<long\
    \ double>;\ninline long double dot(Point a, Point b) {\n    return a.real() *\
    \ b.real() + a.imag() * b.imag();\n}\ninline long double cross(Point a, Point\
    \ b) {\n    return a.real() * b.imag() - a.imag() * b.real();\n}\ninline Point\
    \ unit_vector(Point a) {\n    auto len = std::abs(a);\n    if (len == 0) throw\
    \ std::invalid_argument(\"zero planar direction\");\n    return a / len;\n}\n\
    inline Point project_line(Point p, Point a, Point b) {\n    const auto u = unit_vector(b\
    \ - a);\n    return a + dot(p - a, u) * u;\n}\ninline Point project_segment(Point\
    \ p, Point a, Point b) {\n    const auto d = b - a;\n    const auto len = std::abs(d);\n\
    \    if (len == 0) return a;\n    const auto u = d / len;\n    const auto t =\
    \ dot(p - a, u);\n    return t <= 0 ? a : t >= len ? b : a + t * u;\n}\ninline\
    \ Point reflect_line(Point p, Point a, Point b) {\n    auto foot = project_line(p,\
    \ a, b);\n    return foot + (foot - p);\n}\ninline long double distance_line(Point\
    \ p, Point a, Point b) {\n    return std::abs(cross(unit_vector(b - a), p - a));\n\
    }\ninline long double distance_segment(Point p, Point a, Point b) {\n    return\
    \ std::abs(p - project_segment(p, a, b));\n}\n\n} // namespace eez::daily::planar\n\
    #line 2 \"daily/geometry/SimplePolygon.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html\n\
    #line 6 \"daily/geometry/SimplePolygon.hpp\"\n#include <limits>\n#line 9 \"daily/geometry/SimplePolygon.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\n\ninline std::int64_t signed_area_twice(std::span<const\
    \ IntPoint> p) {\n    std::int64_t sum = 0;\n    for (std::size_t i = 0, j = p.empty()\
    \ ? 0 : p.size() - 1; i < p.size(); j = i++) {\n        const auto a = p[j], b\
    \ = p[i];\n        const auto v = a.x * b.y - a.y * b.x;\n        if ((v > 0 &&\
    \ sum > std::numeric_limits<std::int64_t>::max() - v) ||\n            (v < 0 &&\
    \ sum < std::numeric_limits<std::int64_t>::min() - v))\n            throw std::overflow_error(\"\
    polygon signed area prefix overflows\");\n        sum += v;\n    }\n    return\
    \ sum;\n}\n\nenum class PolygonLocation { outside, boundary, inside };\ninline\
    \ PolygonLocation polygon_location(std::span<const IntPoint> p, IntPoint q) {\n\
    \    bool inside = false;\n    for (std::size_t i = 0, j = p.empty() ? 0 : p.size()\
    \ - 1; i < p.size(); j = i++) {\n        auto a = p[j], b = p[i];\n        if\
    \ (on_segment(a, b, q)) return PolygonLocation::boundary;\n        if (a.y > b.y)\
    \ std::swap(a, b);\n        if (a.y <= q.y && q.y < b.y && cross(a, b, q) > 0)\
    \ inside = !inside;\n    }\n    return inside ? PolygonLocation::inside : PolygonLocation::outside;\n\
    }\n\n} // namespace eez::daily\n#line 5 \"daily/geometry/PolygonClosestPair.hpp\"\
    \n#include <cmath>\n#line 10 \"daily/geometry/PolygonClosestPair.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct PolygonClosestResult {\n    bool intersects;\n    planar::Point\
    \ first, second;\n    long double distance_squared;\n};\n\n// Each filled set\
    \ is a point, segment, or simple polygon in either cyclic orientation.\ninline\
    \ std::optional<PolygonClosestResult> polygon_closest_pair(\n    std::span<const\
    \ IntPoint> a, std::span<const IntPoint> b) {\n    using planar::Point;\n    if\
    \ (a.empty() || b.empty()) return std::nullopt;\n    const auto to_point=[](IntPoint\
    \ p) { return Point(p.x,p.y); };\n    const auto contact=[](Point p) { return\
    \ PolygonClosestResult{true,p,p,0}; };\n    PolygonClosestResult best{false,{},{},std::numeric_limits<long\
    \ double>::infinity()};\n    const auto consider=[&](Point p,Point q) {\n    \
    \    const auto d=std::norm(p-q);\n        if (d<best.distance_squared) best={false,p,q,d};\n\
    \    };\n    for (std::size_t i=0;i<a.size();++i) {\n        auto u=a[i], v=a[(i+1)%a.size()];\n\
    \        auto up=to_point(u), vp=to_point(v);\n        for (std::size_t j=0;j<b.size();++j)\
    \ {\n            auto x=b[j], y=b[(j+1)%b.size()];\n            auto xp=to_point(x),\
    \ yp=to_point(y);\n            const auto f=segment_relation(u,v,x,y);\n     \
    \       if (f==SegmentRelation::proper_cross) {\n                auto c0=static_cast<long\
    \ double>(cross(x,y,u));\n                auto c1=static_cast<long double>(cross(x,y,v));\n\
    \                return contact(up+(vp-up)*(c0/(c0-c1)));\n            }\n   \
    \         if (f!=SegmentRelation::disjoint) {\n                if (on_segment(x,y,u))\
    \ return contact(up);\n                if (on_segment(x,y,v)) return contact(vp);\n\
    \                if (on_segment(u,v,x)) return contact(xp);\n                return\
    \ contact(yp);\n            }\n            consider(up,planar::project_segment(up,xp,yp));\n\
    \            consider(vp,planar::project_segment(vp,xp,yp));\n            consider(planar::project_segment(xp,up,vp),xp);\n\
    \            consider(planar::project_segment(yp,up,vp),yp);\n        }\n    }\n\
    \    if (b.size()>=3 && polygon_location(b,a.front())!=PolygonLocation::outside)\n\
    \        return contact(to_point(a.front()));\n    if (a.size()>=3 && polygon_location(a,b.front())!=PolygonLocation::outside)\n\
    \        return contact(to_point(b.front()));\n    return best;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/geometry/PolygonTriangulation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonTriangulation.hpp.html\n\
    #line 10 \"daily/geometry/PolygonTriangulation.hpp\"\n\nnamespace eez::daily {\n\
    \n// Simple polygon, cyclic vertices without repeated closing vertex.\ninline\
    \ std::vector<std::array<std::size_t,3>> triangulate_simple_polygon(\n    std::span<const\
    \ IntPoint> p) {\n    using Index=std::size_t;\n    const auto n=p.size();\n \
    \   if (n<3) return {};\n    const auto area=signed_area_twice(p);\n    if (area==0)\
    \ throw std::invalid_argument(\"zero triangulation area\");\n\n    std::vector<Index>\
    \ next(n), prev(n), blockers(n);\n    std::vector<bool> live(n,true), strict(n);\n\
    \    for (Index i=0;i<n;++i) {\n        auto j=(i+1)%n, k=i?i-1:n-1;\n       \
    \ if (p[i]==p[j]) throw std::invalid_argument(\"zero triangulation edge\");\n\
    \        if (area<0) std::swap(j,k);\n        next[i]=j;prev[i]=k;\n    }\n  \
    \  const auto inside=[&](Index ear, Index j) {\n        const auto a=prev[ear],\
    \ c=next[ear];\n        return j!=a && j!=ear && j!=c &&\n            cross(p[a],p[ear],p[j])>=0\
    \ && cross(p[ear],p[c],p[j])>=0 &&\n            cross(p[c],p[a],p[j])>=0;\n  \
    \  };\n    const auto update=[&](Index i) {\n        strict[i]=cross(p[prev[i]],p[i],p[next[i]])>0;\n\
    \        blockers[i]=0;\n        if (strict[i])\n            for (Index j=0;j<n;++j)\
    \ if (live[j] && inside(i,j)) ++blockers[i];\n    };\n    for (Index i=0;i<n;++i)\
    \ update(i);\n    std::vector<std::array<Index,3>> out;\n    out.reserve(n-2);\n\
    \    while (out.size()<n-2) {\n        Index ear=0;\n        while (ear<n && (!live[ear]\
    \ || !strict[ear] || blockers[ear])) ++ear;\n        if (ear==n) throw std::invalid_argument(\"\
    no triangulation ear\");\n        auto a=prev[ear], c=next[ear];\n        out.push_back({a,ear,c});\n\
    \        live[ear]=false;\n        if (out.size()==n-2) break;\n        next[a]=c;prev[c]=a;\n\
    \        for (Index i=0;i<n;++i)\n            if (live[i] && i!=a && i!=c && strict[i]\
    \ && inside(i,ear)) --blockers[i];\n        update(a);update(c);\n    }\n    return\
    \ out;\n}\n\n} // namespace eez::daily\n#line 5 \"tests/daily_polygon_algorithms.cpp\"\
    \n\n#line 8 \"tests/daily_polygon_algorithms.cpp\"\n#include <cassert>\n#line\
    \ 10 \"tests/daily_polygon_algorithms.cpp\"\n#include <cstdlib>\n#line 12 \"tests/daily_polygon_algorithms.cpp\"\
    \n#include <random>\n#line 14 \"tests/daily_polygon_algorithms.cpp\"\n\nusing\
    \ namespace eez::daily;\n\nstatic void triangulation(std::mt19937& rng) {\n  \
    \  for (int rep=0;rep<1600;++rep) {\n        int n=2+rng()%14;\n        std::vector<IntPoint>\
    \ p;\n        for (int i=0;i<n;++i) p.push_back({3*i,-1-static_cast<int>(rng()%25)});\n\
    \        for (int i=n;i--;) p.push_back({3*i,1+static_cast<int>(rng()%25)});\n\
    \        if (rng()%2) std::reverse(p.begin(),p.end());\n        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());\n\
    \        auto t=triangulate_simple_polygon(p);\n        assert(t.size()==p.size()-2);\n\
    \        std::int64_t area=0;\n        std::vector<std::vector<int>> edge_count(p.size(),std::vector<int>(p.size()));\n\
    \        std::vector<std::pair<std::size_t,std::size_t>> edges;\n        for(auto\
    \ tr:t) {\n            auto [a,b,c]=tr;\n            auto z=cross(p[a],p[b],p[c]);\n\
    \            assert(z>0);\n            area+=z;\n            // Use scaled integer\
    \ coordinates for an exact triangle-centroid check.\n            std::vector<IntPoint>\
    \ scaled;\n            for(auto q:p) scaled.push_back({3*q.x,3*q.y});\n      \
    \      assert(polygon_location(scaled,{p[a].x+p[b].x+p[c].x,p[a].y+p[b].y+p[c].y})\n\
    \                 == PolygonLocation::inside);\n            for(auto [u,v]:{std::pair{a,b},std::pair{b,c},std::pair{c,a}})\
    \ {\n                if(u>v)std::swap(u,v);\n                if(!edge_count[u][v]++)\
    \ edges.emplace_back(u,v);\n            }\n        }\n        assert(area==std::llabs(signed_area_twice(p)));\n\
    \        for(auto [a,b]:edges)\n            assert(edge_count[a][b]==((b==a+1||(a==0&&b+1==p.size()))?1:2));\n\
    \        for(std::size_t i=0;i<p.size();++i){\n            auto j=(i+1)%p.size();\n\
    \            assert(edge_count[std::min(i,j)][std::max(i,j)]==1);\n        }\n\
    \        for(std::size_t i=0;i<edges.size();++i) for(std::size_t j=i+1;j<edges.size();++j){\n\
    \            auto [a,b]=edges[i];auto [c,d]=edges[j];\n            const bool\
    \ share=a==c||a==d||b==c||b==d;\n            auto what=segment_relation(p[a],p[b],p[c],p[d]);\n\
    \            assert(share?what==SegmentRelation::touch:what==SegmentRelation::disjoint);\n\
    \        }\n    }\n    std::vector<IntPoint> square{{0,0},{1,0},{2,0},{2,2},{1,2},{0,2},{0,1}};\n\
    \    assert(triangulate_simple_polygon(square).size()==square.size()-2);\n}\n\n\
    static void triangle(std::mt19937& rng) {\n    for(int z=0;z<6200;++z){\n    \
    \    std::vector<IntPoint> p(rng()%75);\n        for(auto& v:p)v={int(rng()%201)-100,int(rng()%201)-100};\n\
    \        auto q=convex_hull(p);\n        if(!q.empty())std::rotate(q.begin(),q.begin()+rng()%q.size(),q.end());\n\
    \        auto r=convex_max_triangle(q);\n        if(q.size()<3){assert(!r);continue;}\n\
    \        std::int64_t ref=0;\n        for(std::size_t i=0;i<q.size();++i)\n  \
    \          for(std::size_t j=i+1;j<q.size();++j)\n                for(std::size_t\
    \ k=j+1;k<q.size();++k)\n                    ref=std::max(ref,cross(q[i],q[j],q[k]));\n\
    \        assert(r && r->area_twice==ref);\n        auto [a,b,c]=r->indices;\n\
    \        assert(a<b&&b<c&&c<q.size()&&cross(q[a],q[b],q[c])==ref);\n    }\n  \
    \  // Large strict hull from a sampled parabola, with one closing edge.\n    std::vector<IntPoint>\
    \ p;\n    for(std::int64_t x=-1000;x<=1000;++x)p.push_back({x,x*x});\n    auto\
    \ q=convex_max_triangle(p);\n    assert(q&&q->area_twice==2'000'000'000LL);\n\
    }\n\nstatic std::vector<IntPoint> rectangle(int l,int r,int b,int t) {\n    if(l==r\
    \ && b==t) return {{l,b}};\n    if(l==r || b==t) return {{l,b},{r,t}};\n    return\
    \ {{l,b},{r,b},{r,t},{l,t}};\n}\n\nstatic bool strictly_separated(const std::vector<IntPoint>&\
    \ a,const std::vector<IntPoint>& b){\n    for(std::size_t i=0;i<a.size();++i)\
    \ {\n        bool out=true;\n        for(auto p:b) out&=cross(a[i],a[(i+1)%a.size()],p)<0;\n\
    \        if(out)return true;\n    }\n    return false;\n}\n\nstatic void closest(std::mt19937&\
    \ rng) {\n    const auto close=[](long double x,long double y){\n        return\
    \ std::abs(x-y)<1e-10L*std::max(1.L,std::abs(y));\n    };\n    for(int z=0;z<5800;++z){\n\
    \        int l=int(rng()%121)-60,b=int(rng()%121)-60;\n        int l2=int(rng()%121)-60,b2=int(rng()%121)-60;\n\
    \        int r=l+rng()%26,t=b+rng()%26,r2=l2+rng()%26,t2=b2+rng()%26;\n      \
    \  auto a=rectangle(l,r,b,t),c=rectangle(l2,r2,b2,t2);\n        if(rng()%2)std::reverse(a.begin(),a.end());\n\
    \        if(rng()%2)std::reverse(c.begin(),c.end());\n        const auto dx=std::max({l-r2,l2-r,0}),dy=std::max({b-t2,b2-t,0});\n\
    \        auto check=[&](int mult) {\n            auto q=polygon_closest_pair(a,c);\n\
    \            long double ref=(dx*dx+dy*dy)*mult;\n            assert(q && q->intersects==(ref==0)\
    \ && close(q->distance_squared,ref));\n            assert(close(std::norm(q->second-q->first),ref));\n\
    \        };\n        check(1);\n        for(auto* p:{&a,&c})for(auto& q:*p)q={q.x-q.y,q.x+q.y};\n\
    \        check(2);\n    }\n    for(int z=0;z<2200;++z) {\n        auto hull=[&](int\
    \ shift) {\n            std::vector<IntPoint> p(12);\n            for(auto& x:p)x={int(rng()%41)-20+shift,int(rng()%41)-20};\n\
    \            return convex_hull(p);\n        };\n        auto a=hull(0),b=hull(int(rng()%81)-40);\n\
    \        if(a.size()<3||b.size()<3)continue;\n        bool hit=!strictly_separated(a,b)&&!strictly_separated(b,a);\n\
    \        auto q=polygon_closest_pair(a,b),r=polygon_closest_pair(b,a);\n     \
    \   assert(q&&r&&q->intersects==hit&&r->intersects==hit);\n        assert(close(q->distance_squared,r->distance_squared));\n\
    \    }\n    const std::vector<IntPoint> comb{{0,0},{8,0},{8,2},{2,2},{2,8},{0,8}};\n\
    \    auto point=rectangle(1,1,3,3),gap=rectangle(4,5,4,5);\n    assert(polygon_closest_pair(comb,point)->intersects);\n\
    \    assert(!polygon_closest_pair(comb,gap)->intersects);\n    const std::vector<IntPoint>\
    \ u{{-1'000'000'000,-1'000'000'000},{1'000'000'000,1'000'000'000}};\n    const\
    \ std::vector<IntPoint> v{{-1'000'000'000,1'000'000'000},{1'000'000'000,-1'000'000'000}};\n\
    \    const auto p=polygon_closest_pair(u,v);\n    assert(p->intersects && std::abs(p->first)==0);\n\
    }\n\nint main() {\n    std::mt19937 rng(647924);\n    triangulation(rng);triangle(rng);closest(rng);\n\
    }\n"
  code: "#include \"../daily/geometry/ConvexHull.hpp\"\n#include \"../daily/geometry/ConvexMaxTriangle.hpp\"\
    \n#include \"../daily/geometry/PolygonClosestPair.hpp\"\n#include \"../daily/geometry/PolygonTriangulation.hpp\"\
    \n\n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <cmath>\n\
    #include <cstdlib>\n#include <cstdint>\n#include <random>\n#include <vector>\n\
    \nusing namespace eez::daily;\n\nstatic void triangulation(std::mt19937& rng)\
    \ {\n    for (int rep=0;rep<1600;++rep) {\n        int n=2+rng()%14;\n       \
    \ std::vector<IntPoint> p;\n        for (int i=0;i<n;++i) p.push_back({3*i,-1-static_cast<int>(rng()%25)});\n\
    \        for (int i=n;i--;) p.push_back({3*i,1+static_cast<int>(rng()%25)});\n\
    \        if (rng()%2) std::reverse(p.begin(),p.end());\n        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());\n\
    \        auto t=triangulate_simple_polygon(p);\n        assert(t.size()==p.size()-2);\n\
    \        std::int64_t area=0;\n        std::vector<std::vector<int>> edge_count(p.size(),std::vector<int>(p.size()));\n\
    \        std::vector<std::pair<std::size_t,std::size_t>> edges;\n        for(auto\
    \ tr:t) {\n            auto [a,b,c]=tr;\n            auto z=cross(p[a],p[b],p[c]);\n\
    \            assert(z>0);\n            area+=z;\n            // Use scaled integer\
    \ coordinates for an exact triangle-centroid check.\n            std::vector<IntPoint>\
    \ scaled;\n            for(auto q:p) scaled.push_back({3*q.x,3*q.y});\n      \
    \      assert(polygon_location(scaled,{p[a].x+p[b].x+p[c].x,p[a].y+p[b].y+p[c].y})\n\
    \                 == PolygonLocation::inside);\n            for(auto [u,v]:{std::pair{a,b},std::pair{b,c},std::pair{c,a}})\
    \ {\n                if(u>v)std::swap(u,v);\n                if(!edge_count[u][v]++)\
    \ edges.emplace_back(u,v);\n            }\n        }\n        assert(area==std::llabs(signed_area_twice(p)));\n\
    \        for(auto [a,b]:edges)\n            assert(edge_count[a][b]==((b==a+1||(a==0&&b+1==p.size()))?1:2));\n\
    \        for(std::size_t i=0;i<p.size();++i){\n            auto j=(i+1)%p.size();\n\
    \            assert(edge_count[std::min(i,j)][std::max(i,j)]==1);\n        }\n\
    \        for(std::size_t i=0;i<edges.size();++i) for(std::size_t j=i+1;j<edges.size();++j){\n\
    \            auto [a,b]=edges[i];auto [c,d]=edges[j];\n            const bool\
    \ share=a==c||a==d||b==c||b==d;\n            auto what=segment_relation(p[a],p[b],p[c],p[d]);\n\
    \            assert(share?what==SegmentRelation::touch:what==SegmentRelation::disjoint);\n\
    \        }\n    }\n    std::vector<IntPoint> square{{0,0},{1,0},{2,0},{2,2},{1,2},{0,2},{0,1}};\n\
    \    assert(triangulate_simple_polygon(square).size()==square.size()-2);\n}\n\n\
    static void triangle(std::mt19937& rng) {\n    for(int z=0;z<6200;++z){\n    \
    \    std::vector<IntPoint> p(rng()%75);\n        for(auto& v:p)v={int(rng()%201)-100,int(rng()%201)-100};\n\
    \        auto q=convex_hull(p);\n        if(!q.empty())std::rotate(q.begin(),q.begin()+rng()%q.size(),q.end());\n\
    \        auto r=convex_max_triangle(q);\n        if(q.size()<3){assert(!r);continue;}\n\
    \        std::int64_t ref=0;\n        for(std::size_t i=0;i<q.size();++i)\n  \
    \          for(std::size_t j=i+1;j<q.size();++j)\n                for(std::size_t\
    \ k=j+1;k<q.size();++k)\n                    ref=std::max(ref,cross(q[i],q[j],q[k]));\n\
    \        assert(r && r->area_twice==ref);\n        auto [a,b,c]=r->indices;\n\
    \        assert(a<b&&b<c&&c<q.size()&&cross(q[a],q[b],q[c])==ref);\n    }\n  \
    \  // Large strict hull from a sampled parabola, with one closing edge.\n    std::vector<IntPoint>\
    \ p;\n    for(std::int64_t x=-1000;x<=1000;++x)p.push_back({x,x*x});\n    auto\
    \ q=convex_max_triangle(p);\n    assert(q&&q->area_twice==2'000'000'000LL);\n\
    }\n\nstatic std::vector<IntPoint> rectangle(int l,int r,int b,int t) {\n    if(l==r\
    \ && b==t) return {{l,b}};\n    if(l==r || b==t) return {{l,b},{r,t}};\n    return\
    \ {{l,b},{r,b},{r,t},{l,t}};\n}\n\nstatic bool strictly_separated(const std::vector<IntPoint>&\
    \ a,const std::vector<IntPoint>& b){\n    for(std::size_t i=0;i<a.size();++i)\
    \ {\n        bool out=true;\n        for(auto p:b) out&=cross(a[i],a[(i+1)%a.size()],p)<0;\n\
    \        if(out)return true;\n    }\n    return false;\n}\n\nstatic void closest(std::mt19937&\
    \ rng) {\n    const auto close=[](long double x,long double y){\n        return\
    \ std::abs(x-y)<1e-10L*std::max(1.L,std::abs(y));\n    };\n    for(int z=0;z<5800;++z){\n\
    \        int l=int(rng()%121)-60,b=int(rng()%121)-60;\n        int l2=int(rng()%121)-60,b2=int(rng()%121)-60;\n\
    \        int r=l+rng()%26,t=b+rng()%26,r2=l2+rng()%26,t2=b2+rng()%26;\n      \
    \  auto a=rectangle(l,r,b,t),c=rectangle(l2,r2,b2,t2);\n        if(rng()%2)std::reverse(a.begin(),a.end());\n\
    \        if(rng()%2)std::reverse(c.begin(),c.end());\n        const auto dx=std::max({l-r2,l2-r,0}),dy=std::max({b-t2,b2-t,0});\n\
    \        auto check=[&](int mult) {\n            auto q=polygon_closest_pair(a,c);\n\
    \            long double ref=(dx*dx+dy*dy)*mult;\n            assert(q && q->intersects==(ref==0)\
    \ && close(q->distance_squared,ref));\n            assert(close(std::norm(q->second-q->first),ref));\n\
    \        };\n        check(1);\n        for(auto* p:{&a,&c})for(auto& q:*p)q={q.x-q.y,q.x+q.y};\n\
    \        check(2);\n    }\n    for(int z=0;z<2200;++z) {\n        auto hull=[&](int\
    \ shift) {\n            std::vector<IntPoint> p(12);\n            for(auto& x:p)x={int(rng()%41)-20+shift,int(rng()%41)-20};\n\
    \            return convex_hull(p);\n        };\n        auto a=hull(0),b=hull(int(rng()%81)-40);\n\
    \        if(a.size()<3||b.size()<3)continue;\n        bool hit=!strictly_separated(a,b)&&!strictly_separated(b,a);\n\
    \        auto q=polygon_closest_pair(a,b),r=polygon_closest_pair(b,a);\n     \
    \   assert(q&&r&&q->intersects==hit&&r->intersects==hit);\n        assert(close(q->distance_squared,r->distance_squared));\n\
    \    }\n    const std::vector<IntPoint> comb{{0,0},{8,0},{8,2},{2,2},{2,8},{0,8}};\n\
    \    auto point=rectangle(1,1,3,3),gap=rectangle(4,5,4,5);\n    assert(polygon_closest_pair(comb,point)->intersects);\n\
    \    assert(!polygon_closest_pair(comb,gap)->intersects);\n    const std::vector<IntPoint>\
    \ u{{-1'000'000'000,-1'000'000'000},{1'000'000'000,1'000'000'000}};\n    const\
    \ std::vector<IntPoint> v{{-1'000'000'000,1'000'000'000},{1'000'000'000,-1'000'000'000}};\n\
    \    const auto p=polygon_closest_pair(u,v);\n    assert(p->intersects && std::abs(p->first)==0);\n\
    }\n\nint main() {\n    std::mt19937 rng(647924);\n    triangulation(rng);triangle(rng);closest(rng);\n\
    }\n"
  dependsOn:
  - daily/geometry/ConvexHull.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/ConvexMaxTriangle.hpp
  - daily/geometry/PolygonClosestPair.hpp
  - daily/geometry/PlanarProjection.hpp
  - daily/geometry/SimplePolygon.hpp
  - daily/geometry/PolygonTriangulation.hpp
  isVerificationFile: false
  path: tests/daily_polygon_algorithms.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_polygon_algorithms.cpp
layout: document
redirect_from:
- /library/tests/daily_polygon_algorithms.cpp
- /library/tests/daily_polygon_algorithms.cpp.html
title: tests/daily_polygon_algorithms.cpp
---
