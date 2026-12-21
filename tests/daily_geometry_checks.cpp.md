---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexHull.hpp
    title: "\u70B9\u96C6\u5408\u306E\u51F8\u5305"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/MinimumAreaEnclosingRectangle.hpp
    title: "\u51F8\u591A\u89D2\u5F62\u3092\u8986\u3046\u6700\u5C0F\u9762\u7A4D\u9577\
      \u65B9\u5F62"
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/geometry/PolygonSimplicity.hpp
    title: "\u591A\u89D2\u5F62\u306E\u5358\u7D14\u6027\u5224\u5B9A\u3068\u4EA4\u5DEE\
      \u8FBA"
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
    \ // namespace eez::daily\n#line 2 \"daily/geometry/MinimumAreaEnclosingRectangle.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/MinimumAreaEnclosingRectangle.hpp.html\n\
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
    #line 5 \"daily/geometry/MinimumAreaEnclosingRectangle.hpp\"\n#include <array>\n\
    #include <cmath>\n#line 8 \"daily/geometry/MinimumAreaEnclosingRectangle.hpp\"\
    \n#include <limits>\n#include <optional>\n#include <span>\n\nnamespace eez::daily\
    \ {\n\nstruct EnclosingRectangle {\n    long double area;\n    std::array<planar::Point,4>\
    \ corners; // CCW, with repetitions for degenerate results\n    std::size_t edge;\n\
    };\n\n// Strict CCW convex polygon (or segment / point); IntPoint coordinate bounds\
    \ apply.\ninline std::optional<EnclosingRectangle> minimum_area_enclosing_rectangle(\n\
    \    std::span<const IntPoint> p) {\n    using planar::Point;\n    const auto\
    \ n=p.size();\n    const auto point=[](IntPoint q) {return Point(q.x,q.y);};\n\
    \    if(!n)return std::nullopt;\n    if(n<=2) {\n        auto a=point(p.front()),\
    \ b=point(p.back());\n        return EnclosingRectangle{0,{a,b,b,a},0};\n    }\n\
    \    auto score=[&](std::size_t i,std::size_t j,int kind) {\n        auto a=p[i],\
    \ b=p[(i+1)%n], c=p[j];\n        if(kind==2)return cross(a,b,c);\n        auto\
    \ d=(b.x-a.x)*(c.x-a.x)+(b.y-a.y)*(c.y-a.y);\n        return kind==0?d:-d;\n \
    \   };\n    std::array<std::size_t,3> support{};\n    for(int k=0;k<3;++k)\n \
    \       for(std::size_t j=0;j<n;++j)\n            if(score(0,j,k)>score(0,support[k],k))support[k]=j;\n\
    \    EnclosingRectangle best{std::numeric_limits<long double>::infinity(),{},0};\n\
    \    for(std::size_t i=0;i<n;++i){\n        for(int k=0;k<3;++k){\n          \
    \  auto& s=support[k];\n            for(std::size_t steps=0;steps<n;++steps){\n\
    \                const auto q=(s+1)%n;\n                if(score(i,q,k)<score(i,s,k))break;\n\
    \                s=q;\n            }\n        }\n        const auto a=point(p[i]),\
    \ d=point(p[(i+1)%n])-a;\n        const auto d2=std::norm(d);\n        const auto\
    \ right=static_cast<long double>(score(i,support[0],0));\n        const auto left=-static_cast<long\
    \ double>(score(i,support[1],1));\n        const auto top=static_cast<long double>(score(i,support[2],2));\n\
    \        const auto rect_area=(right-left)*top/d2;\n        if(rect_area<best.area){\n\
    \            auto u=a+d*(left/d2), v=a+d*(right/d2);\n            auto height=Point(-d.imag(),d.real())*(top/d2);\n\
    \            best={rect_area,{u,v,v+height,u+height},i};\n        }\n    }\n \
    \   return best;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/PolygonSimplicity.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonSimplicity.hpp.html\n\
    #line 6 \"daily/geometry/PolygonSimplicity.hpp\"\n\nnamespace eez::daily {\n\n\
    enum class PolygonSimplicityKind { simple, too_few_vertices, zero_edge, edge_conflict\
    \ };\nstruct PolygonSimplicityResult {\n    PolygonSimplicityKind kind;\n    std::size_t\
    \ first=0, second=0;\n};\n\n// No repeated closing vertex. Edge i runs from i\
    \ to (i+1) mod N.\ninline PolygonSimplicityResult polygon_simplicity(std::span<const\
    \ IntPoint> p) {\n    using K=PolygonSimplicityKind;\n    const auto n=p.size();\n\
    \    if(n<3)return {K::too_few_vertices};\n    for(std::size_t i=0;i<n;++i)\n\
    \        if(p[i]==p[(i+1)%n])return {K::zero_edge,i,i};\n    for(std::size_t i=0;i<n;++i)for(std::size_t\
    \ j=i+1;j<n;++j){\n        const bool adjacent=j==i+1 || (i==0 && j==n-1);\n \
    \       const auto hit=segment_relation(p[i],p[(i+1)%n],p[j],p[(j+1)%n]);\n  \
    \      if (adjacent ? hit!=SegmentRelation::touch : hit!=SegmentRelation::disjoint)\n\
    \            return {K::edge_conflict,i,j};\n    }\n    return {K::simple};\n\
    }\n\n} // namespace eez::daily\n#line 4 \"tests/daily_geometry_checks.cpp\"\n\n\
    #line 6 \"tests/daily_geometry_checks.cpp\"\n#include <cassert>\n#line 10 \"tests/daily_geometry_checks.cpp\"\
    \n#include <random>\n#line 12 \"tests/daily_geometry_checks.cpp\"\n\nusing namespace\
    \ eez::daily;\nusing namespace eez::daily::planar;\n\nstatic bool near(long double\
    \ x,long double y,long double eps=1e-10L) {\n    return std::abs(x-y)<=eps*std::max({1.L,std::abs(x),std::abs(y)});\n\
    }\n\nstatic bool box_hit(IntPoint a,IntPoint b,IntPoint c,IntPoint d){\n    for(int\
    \ axis: {0,1}) {\n        auto coord=[&](IntPoint q){return axis==0?q.x:q.y;};\n\
    \        if(std::max(std::min(coord(a),coord(b)),std::min(coord(c),coord(d)))>\n\
    \           std::min(std::max(coord(a),coord(b)),std::max(coord(c),coord(d))))return\
    \ false;\n    }\n    return true;\n}\nstatic bool touching(IntPoint a,IntPoint\
    \ b,IntPoint c,IntPoint d){\n    auto side=[](IntPoint p,IntPoint q,IntPoint t)\
    \ {\n        auto x=(p.x-t.x)*(q.y-t.y)-(p.y-t.y)*(q.x-t.x);\n        return (x>0)-(x<0);\n\
    \    };\n    return box_hit(a,b,c,d)&&side(a,b,c)*side(a,b,d)<=0&&side(c,d,a)*side(c,d,b)<=0;\n\
    }\nstatic void simplicity(std::mt19937& rng){\n    for(int z=0;z<5000;++z){\n\
    \        std::vector<IntPoint> p;\n        int n=2+rng()%9;\n        for(int i=0;i<n;++i)p.push_back({i,-1-static_cast<int>(rng()%10)});\n\
    \        for(int i=n;i--;)p.push_back({i,1+static_cast<int>(rng()%10)});\n   \
    \     bool ref=true;\n        if(z%3==0){\n            std::shuffle(p.begin(),p.end(),rng);\n\
    \            for(std::size_t i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j){\n\
    \                auto a=p[i],b=p[(i+1)%p.size()],c=p[j],d=p[(j+1)%p.size()];\n\
    \                if(j!=i+1 && !(i==0 && j==p.size()-1)) {if(touching(a,b,c,d))ref=false;}\n\
    \                else {\n                    auto shared=j==i+1?b:a;\n       \
    \             auto u=j==i+1?a:b, v=j==i+1?d:c;\n                    IntPoint x{u.x-shared.x,u.y-shared.y},\
    \ y{v.x-shared.x,v.y-shared.y};\n                    if(x.x*y.y==x.y*y.x && x.x*y.x+x.y*y.y>0)ref=false;\n\
    \                }\n            }\n        }\n        assert((polygon_simplicity(p).kind==PolygonSimplicityKind::simple)==ref);\n\
    \    }\n    const std::vector<IntPoint> cross_shape{{-1'000'000'000,-1'000'000'000},{1'000'000'000,1'000'000'000},\n\
    \        {-1'000'000'000,1'000'000'000},{1'000'000'000,-1'000'000'000}};\n   \
    \ auto hit=polygon_simplicity(cross_shape);\n    assert(hit.kind==PolygonSimplicityKind::edge_conflict\
    \ && hit.first==0 && hit.second==2);\n    const std::vector<IntPoint> flat{{0,0},{1,0},{2,0}};\n\
    \    assert(polygon_simplicity(flat).kind==PolygonSimplicityKind::edge_conflict);\n\
    \    const std::vector<IntPoint> dup{{0,0},{1,0},{1,0},{0,1}};\n    assert(polygon_simplicity(dup).kind==PolygonSimplicityKind::zero_edge);\n\
    }\n\nstatic void rectangle(std::mt19937& rng){\n    for(int z=0;z<6400;++z){\n\
    \        std::vector<IntPoint> x(rng()%105);\n        for(auto& p:x)p={static_cast<int>(rng()%4001)-2000,static_cast<int>(rng()%4001)-2000};\n\
    \        auto c=convex_hull(x);\n        if(!c.empty())std::rotate(c.begin(),c.begin()+rng()%c.size(),c.end());\n\
    \        auto got=minimum_area_enclosing_rectangle(c);\n        if(c.empty()){assert(!got);continue;}\n\
    \        if(c.size()<=2){assert(got&&got->area==0);continue;}\n        long double\
    \ best=std::numeric_limits<long double>::infinity();\n        for(std::size_t\
    \ k=0;k<c.size();++k){\n            const auto a=c[k],b=c[(k+1)%c.size()];\n \
    \           auto dx=b.x-a.x,dy=b.y-a.y;\n            std::int64_t down=0,up=0,across=0;\n\
    \            for(auto q:x){\n                auto v=dx*(q.x-a.x)+dy*(q.y-a.y),w=dx*(q.y-a.y)-dy*(q.x-a.x);\n\
    \                down=std::min(down,v);up=std::max(up,v);across=std::max(across,w);\n\
    \            }\n            best=std::min(best,static_cast<long double>(up-down)*across/(dx*dx+dy*dy));\n\
    \        }\n        assert(got && near(got->area,best));\n        auto p=got->corners;\n\
    \        for(int i=0;i<4;++i)for(auto q:x){\n            auto d=p[(i+1)%4]-p[i];\n\
    \            assert(cross(d,Point(q.x,q.y)-p[i])>=-1e-5L);\n        }\n    }\n\
    \    const std::vector<IntPoint> diamond{{0,-1'000'000'000},{1'000'000'000,0},{0,1'000'000'000},{-1'000'000'000,0}};\n\
    \    assert(near(minimum_area_enclosing_rectangle(diamond)->area,2e18L));\n}\n\
    \nint main(){\n    std::mt19937 rng(104551);\n    simplicity(rng);rectangle(rng);\n\
    }\n"
  code: "#include \"../daily/geometry/ConvexHull.hpp\"\n#include \"../daily/geometry/MinimumAreaEnclosingRectangle.hpp\"\
    \n#include \"../daily/geometry/PolygonSimplicity.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <cmath>\n#include <cstdint>\n#include <limits>\n\
    #include <random>\n#include <vector>\n\nusing namespace eez::daily;\nusing namespace\
    \ eez::daily::planar;\n\nstatic bool near(long double x,long double y,long double\
    \ eps=1e-10L) {\n    return std::abs(x-y)<=eps*std::max({1.L,std::abs(x),std::abs(y)});\n\
    }\n\nstatic bool box_hit(IntPoint a,IntPoint b,IntPoint c,IntPoint d){\n    for(int\
    \ axis: {0,1}) {\n        auto coord=[&](IntPoint q){return axis==0?q.x:q.y;};\n\
    \        if(std::max(std::min(coord(a),coord(b)),std::min(coord(c),coord(d)))>\n\
    \           std::min(std::max(coord(a),coord(b)),std::max(coord(c),coord(d))))return\
    \ false;\n    }\n    return true;\n}\nstatic bool touching(IntPoint a,IntPoint\
    \ b,IntPoint c,IntPoint d){\n    auto side=[](IntPoint p,IntPoint q,IntPoint t)\
    \ {\n        auto x=(p.x-t.x)*(q.y-t.y)-(p.y-t.y)*(q.x-t.x);\n        return (x>0)-(x<0);\n\
    \    };\n    return box_hit(a,b,c,d)&&side(a,b,c)*side(a,b,d)<=0&&side(c,d,a)*side(c,d,b)<=0;\n\
    }\nstatic void simplicity(std::mt19937& rng){\n    for(int z=0;z<5000;++z){\n\
    \        std::vector<IntPoint> p;\n        int n=2+rng()%9;\n        for(int i=0;i<n;++i)p.push_back({i,-1-static_cast<int>(rng()%10)});\n\
    \        for(int i=n;i--;)p.push_back({i,1+static_cast<int>(rng()%10)});\n   \
    \     bool ref=true;\n        if(z%3==0){\n            std::shuffle(p.begin(),p.end(),rng);\n\
    \            for(std::size_t i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j){\n\
    \                auto a=p[i],b=p[(i+1)%p.size()],c=p[j],d=p[(j+1)%p.size()];\n\
    \                if(j!=i+1 && !(i==0 && j==p.size()-1)) {if(touching(a,b,c,d))ref=false;}\n\
    \                else {\n                    auto shared=j==i+1?b:a;\n       \
    \             auto u=j==i+1?a:b, v=j==i+1?d:c;\n                    IntPoint x{u.x-shared.x,u.y-shared.y},\
    \ y{v.x-shared.x,v.y-shared.y};\n                    if(x.x*y.y==x.y*y.x && x.x*y.x+x.y*y.y>0)ref=false;\n\
    \                }\n            }\n        }\n        assert((polygon_simplicity(p).kind==PolygonSimplicityKind::simple)==ref);\n\
    \    }\n    const std::vector<IntPoint> cross_shape{{-1'000'000'000,-1'000'000'000},{1'000'000'000,1'000'000'000},\n\
    \        {-1'000'000'000,1'000'000'000},{1'000'000'000,-1'000'000'000}};\n   \
    \ auto hit=polygon_simplicity(cross_shape);\n    assert(hit.kind==PolygonSimplicityKind::edge_conflict\
    \ && hit.first==0 && hit.second==2);\n    const std::vector<IntPoint> flat{{0,0},{1,0},{2,0}};\n\
    \    assert(polygon_simplicity(flat).kind==PolygonSimplicityKind::edge_conflict);\n\
    \    const std::vector<IntPoint> dup{{0,0},{1,0},{1,0},{0,1}};\n    assert(polygon_simplicity(dup).kind==PolygonSimplicityKind::zero_edge);\n\
    }\n\nstatic void rectangle(std::mt19937& rng){\n    for(int z=0;z<6400;++z){\n\
    \        std::vector<IntPoint> x(rng()%105);\n        for(auto& p:x)p={static_cast<int>(rng()%4001)-2000,static_cast<int>(rng()%4001)-2000};\n\
    \        auto c=convex_hull(x);\n        if(!c.empty())std::rotate(c.begin(),c.begin()+rng()%c.size(),c.end());\n\
    \        auto got=minimum_area_enclosing_rectangle(c);\n        if(c.empty()){assert(!got);continue;}\n\
    \        if(c.size()<=2){assert(got&&got->area==0);continue;}\n        long double\
    \ best=std::numeric_limits<long double>::infinity();\n        for(std::size_t\
    \ k=0;k<c.size();++k){\n            const auto a=c[k],b=c[(k+1)%c.size()];\n \
    \           auto dx=b.x-a.x,dy=b.y-a.y;\n            std::int64_t down=0,up=0,across=0;\n\
    \            for(auto q:x){\n                auto v=dx*(q.x-a.x)+dy*(q.y-a.y),w=dx*(q.y-a.y)-dy*(q.x-a.x);\n\
    \                down=std::min(down,v);up=std::max(up,v);across=std::max(across,w);\n\
    \            }\n            best=std::min(best,static_cast<long double>(up-down)*across/(dx*dx+dy*dy));\n\
    \        }\n        assert(got && near(got->area,best));\n        auto p=got->corners;\n\
    \        for(int i=0;i<4;++i)for(auto q:x){\n            auto d=p[(i+1)%4]-p[i];\n\
    \            assert(cross(d,Point(q.x,q.y)-p[i])>=-1e-5L);\n        }\n    }\n\
    \    const std::vector<IntPoint> diamond{{0,-1'000'000'000},{1'000'000'000,0},{0,1'000'000'000},{-1'000'000'000,0}};\n\
    \    assert(near(minimum_area_enclosing_rectangle(diamond)->area,2e18L));\n}\n\
    \nint main(){\n    std::mt19937 rng(104551);\n    simplicity(rng);rectangle(rng);\n\
    }\n"
  dependsOn:
  - daily/geometry/ConvexHull.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/MinimumAreaEnclosingRectangle.hpp
  - daily/geometry/PlanarProjection.hpp
  - daily/geometry/PolygonSimplicity.hpp
  isVerificationFile: false
  path: tests/daily_geometry_checks.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_geometry_checks.cpp
layout: document
redirect_from:
- /library/tests/daily_geometry_checks.cpp
- /library/tests/daily_geometry_checks.cpp.html
title: tests/daily_geometry_checks.cpp
---
