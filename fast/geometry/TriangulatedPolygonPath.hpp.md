---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PolygonVisibilityPath.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u5185\u90E8\u3092\u901A\u308B2\u70B9\
      \u9593\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/geometry/SimplePolygon.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u3068\u5185\u5916\u5224\
      \u5B9A"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/triangulated_polygon_path.cpp
    title: benchmarks/triangulated_polygon_path.cpp
  - icon: ':warning:'
    path: tests/triangulated_polygon_path.cpp
    title: tests/triangulated_polygon_path.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/TriangulatedPolygonPath.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/TriangulatedPolygonPath.hpp
  bundledCode: "#line 2 \"fast/geometry/TriangulatedPolygonPath.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/TriangulatedPolygonPath.hpp.html\n\
    #line 2 \"daily/geometry/PolygonVisibilityPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonVisibilityPath.hpp.html\n\
    #line 2 \"daily/geometry/SimplePolygon.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html\n\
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
    #line 4 \"daily/geometry/SimplePolygon.hpp\"\n#include <cstddef>\n#line 6 \"daily/geometry/SimplePolygon.hpp\"\
    \n#include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\n\ninline std::int64_t signed_area_twice(std::span<const\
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
    }\n\n} // namespace eez::daily\n#line 5 \"daily/geometry/PolygonVisibilityPath.hpp\"\
    \n#include <cmath>\n#line 8 \"daily/geometry/PolygonVisibilityPath.hpp\"\n#include\
    \ <optional>\n#line 11 \"daily/geometry/PolygonVisibilityPath.hpp\"\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct PolygonVisibilityPath {\n    long\
    \ double length;\n    std::vector<IntPoint> points;\n};\n\n// Closed simple polygon,\
    \ including travel along its boundary.\ninline std::optional<PolygonVisibilityPath>\
    \ shortest_path_in_simple_polygon(\n    std::span<const IntPoint> polygon,IntPoint\
    \ start,IntPoint goal){\n    auto n=polygon.size();\n    if(n<3)throw std::invalid_argument(\"\
    fewer than three polygon vertices\");\n    auto area=signed_area_twice(polygon);\n\
    \    if(area==0)throw std::invalid_argument(\"zero visibility polygon area\");\n\
    \    if(polygon_location(polygon,start)==PolygonLocation::outside||\n       polygon_location(polygon,goal)==PolygonLocation::outside)return\
    \ std::nullopt;\n    if(start==goal)return PolygonVisibilityPath{0,{start}};\n\
    \    std::vector<IntPoint> p(polygon.begin(),polygon.end());\n    if(area<0)std::reverse(p.begin(),p.end());\n\
    \    for(std::size_t i=0;i<n;++i)\n        if(p[i]==p[(i+1)%n])throw std::invalid_argument(\"\
    zero visibility polygon edge\");\n    const auto insert=[&](IntPoint x){\n   \
    \     auto it=std::find(p.begin(),p.end(),x);\n        if(it!=p.end())return static_cast<std::size_t>(it-p.begin());\n\
    \        p.push_back(x);return p.size()-1;\n    };\n    const auto src=insert(start),dst=insert(goal);\n\
    \    const auto wedge=[&](IntPoint prev,IntPoint v,IntPoint next,IntPoint x){\n\
    \        const bool l=cross(prev,v,x)>=0,r=cross(v,next,x)>=0;\n        return\
    \ cross(prev,v,next)<0 ? (l||r) : (l&&r);\n    };\n    const auto visible=[&](IntPoint\
    \ a,IntPoint b){\n        for(std::size_t i=0;i<n;++i){\n            auto u=p[i],v=p[(i+1)%n],w=p[(i+n-1)%n];\n\
    \            if(segment_relation(a,b,u,v)==SegmentRelation::proper_cross)return\
    \ false;\n            if(on_segment(a,b,u)&&(!wedge(w,u,v,a)||!wedge(w,u,v,b)))return\
    \ false;\n            if(a!=u&&a!=v&&on_segment(u,v,a)&&cross(u,v,b)<0)return\
    \ false;\n            if(b!=u&&b!=v&&on_segment(u,v,b)&&cross(u,v,a)<0)return\
    \ false;\n        }\n        return true;\n    };\n    const auto total=p.size();\n\
    \    const auto infinity=std::numeric_limits<long double>::infinity();\n    std::vector<long\
    \ double> d(total,infinity);\n    std::vector<std::size_t> prev(total,total);\n\
    \    std::vector<bool> done(total);\n    d[src]=0;\n    for(std::size_t it=0;it<total;++it){\n\
    \        auto u=total;\n        for(std::size_t j=0;j<total;++j)if(!done[j]&&(u==total||d[j]<d[u]))u=j;\n\
    \        if(u==total||d[u]==infinity||u==dst)break;\n        done[u]=true;\n \
    \       for(std::size_t v=0;v<total;++v)if(!done[v]){\n            auto value=d[u]+std::hypot(static_cast<long\
    \ double>(p[u].x-p[v].x),\n                                      static_cast<long\
    \ double>(p[u].y-p[v].y));\n            if(value<d[v]&&visible(p[u],p[v])){d[v]=value;prev[v]=u;}\n\
    \        }\n    }\n    if(d[dst]==infinity)return std::nullopt;\n    PolygonVisibilityPath\
    \ out{d[dst],{}};\n    for(auto v=dst;v!=total;v=prev[v])out.points.push_back(p[v]);\n\
    \    std::reverse(out.points.begin(),out.points.end());\n    return out;\n}\n\n\
    } // namespace eez::daily\n#line 5 \"fast/geometry/TriangulatedPolygonPath.hpp\"\
    \n#include <array>\n#line 9 \"fast/geometry/TriangulatedPolygonPath.hpp\"\n#include\
    \ <deque>\n#line 16 \"fast/geometry/TriangulatedPolygonPath.hpp\"\n\nnamespace\
    \ eez::fast {\n\n// Requires a non-overlapping triangulation of a simple hole-free\
    \ polygon,\n// using only its boundary vertices in cyclic order (no added vertices).\n\
    class TriangulatedPolygonPath {\npublic:\n    using Point=eez::daily::IntPoint;\n\
    \    using Triangle=std::array<std::size_t,3>;\n    using Path=eez::daily::PolygonVisibilityPath;\n\
    private:\n    using Id=std::size_t;\n    static constexpr Id none=std::numeric_limits<Id>::max();\n\
    \    struct Portal { Id left=0,right=0; };\n    struct Neighbor { Id id=none;\
    \ Portal gate; };\n    struct Face { Id parent=none,depth=0; Portal upward; };\n\
    \    struct Side { Id lo,hi,face; int slot; };\n    std::vector<Point> polygon_;\n\
    \    std::vector<Triangle> triangles_; // normalized CCW\n    std::vector<Face>\
    \ dual_;\n\n    static void check_point(Point x) {\n        constexpr std::int64_t\
    \ cap=1000000000;\n        if (x.x<-cap || x.x>cap || x.y<-cap || x.y>cap)\n \
    \           throw std::out_of_range(\"funnel coordinate exceeds absolute 10^9\"\
    );\n    }\n    bool contains(Id f,Point x) const {\n        const auto& t=triangles_[f];\n\
    \        for (int j=0;j<3;++j)\n            if(eez::daily::cross(polygon_[t[j]],polygon_[t[(j+1)%3]],x)<0)\
    \ return false;\n        return true;\n    }\n    std::vector<Portal> route(Id\
    \ a,Id b) const {\n        std::vector<Portal> p,q;\n        while(a!=b) {\n \
    \           if(dual_[a].depth>=dual_[b].depth) {\n                p.push_back(dual_[a].upward);a=dual_[a].parent;\n\
    \            } else {\n                const auto edge=dual_[b].upward;\n    \
    \            q.push_back({edge.right,edge.left});b=dual_[b].parent;\n        \
    \    }\n        }\n        p.insert(p.end(),q.rbegin(),q.rend());return p;\n \
    \   }\n    static Path result(std::vector<Point> points) {\n        long double\
    \ length=0;\n        for(Id i=1;i<points.size();++i)\n            length+=std::hypot(static_cast<long\
    \ double>(points[i].x-points[i-1].x),\n                               static_cast<long\
    \ double>(points[i].y-points[i-1].y));\n        return {length,std::move(points)};\n\
    \    }\n    Path solve(Point s,Point t,Id a,Id b) const {\n        if(s==t) return\
    \ {0,{s}};\n        const auto portals=route(a,b);\n        auto first=portals.begin();\n\
    \        while(first!=portals.end() &&\n              eez::daily::on_segment(polygon_[first->left],polygon_[first->right],s))\
    \ ++first;\n        if(first==portals.end()) return result({s,t});\n\n       \
    \ // The deque is both convex walls, sharing a single apex. Every portal\n   \
    \     // after the first changes only one wall, since the two portals bound a\
    \ triangle.\n        std::deque<Point> walls{s};\n        Id apex=0;\n       \
    \ std::vector<Point> points;\n        const auto append=[&](Point x) {\n     \
    \       if(points.empty() || points.back()!=x) points.push_back(x);\n        };\n\
    \        const auto extend=[&](bool left,Point x) {\n            const auto at=[&](Id\
    \ i){return walls[left?i:walls.size()-1-i];};\n            const auto end_is_apex=[&](){return\
    \ apex==(left?0:walls.size()-1);};\n            if(at(0)==x) return;\n       \
    \     while(walls.size()>=2) {\n                const int turn=eez::daily::orientation(at(0),at(1),x)*(left?1:-1);\n\
    \                if(end_is_apex()) {\n                    if(turn>=0) break;\n\
    \                    append(at(0)); // apex moves across onto the opposite wall\n\
    \                    apex=left?1:walls.size()-2;\n                } else if(turn<0)\
    \ break;\n                if(left) {walls.pop_front();--apex;}\n             \
    \   else walls.pop_back();\n            }\n            if(left) {walls.push_front(x);++apex;}\n\
    \            else walls.push_back(x);\n        };\n        extend(true,polygon_[first->left]);extend(false,polygon_[first->right]);\n\
    \        for(auto it=first+1;it!=portals.end();++it) {\n            if(it->left==(it-1)->left)\
    \ extend(false,polygon_[it->right]);\n            else extend(true,polygon_[it->left]);\n\
    \        }\n        extend(true,t);\n        for(Id i=apex+1;i>0;) append(walls[--i]);\n\
    \        return result(std::move(points));\n    }\n\npublic:\n    TriangulatedPolygonPath(std::span<const\
    \ Point> polygon,std::span<const Triangle> triangles) {\n        const Id n=polygon.size(),m=triangles.size();\n\
    \        if(n<3 || m!=n-2) throw std::invalid_argument(\"expected N-2 triangulation\
    \ faces\");\n        for(Point p:polygon) check_point(p);\n        {\n       \
    \     auto points=std::vector<Point>(polygon.begin(),polygon.end());\n       \
    \     std::sort(points.begin(),points.end());\n            if(std::adjacent_find(points.begin(),points.end())!=points.end())\n\
    \                throw std::invalid_argument(\"repeated polygon vertex\");\n \
    \       }\n        polygon_.assign(polygon.begin(),polygon.end());\n        triangles_.assign(triangles.begin(),triangles.end());dual_.resize(m);\n\
    \        std::vector<Side> sides;\n        if(m>sides.max_size()/3) throw std::length_error(\"\
    too many triangulation faces\");\n        sides.reserve(3*m);\n        for(Id\
    \ i=0;i<m;++i) {\n            auto& t=triangles_[i];\n            for(Id v:t)\
    \ if(v>=n) throw std::out_of_range(\"triangle vertex id\");\n            int sign=eez::daily::orientation(polygon_[t[0]],polygon_[t[1]],polygon_[t[2]]);\n\
    \            if(!sign) throw std::invalid_argument(\"degenerate triangle\");\n\
    \            if(sign<0) std::swap(t[1],t[2]);\n            for(int j=0;j<3;++j)\
    \ {\n                const Id a=t[j],b=t[(j+1)%3];\n                sides.push_back({std::min(a,b),std::max(a,b),i,j});\n\
    \            }\n        }\n        std::sort(sides.begin(),sides.end(),[](const\
    \ Side& a,const Side& b) {\n            return a.lo!=b.lo?a.lo<b.lo:a.hi<b.hi;\n\
    \        });\n        std::vector<std::array<Neighbor,3>> adj(m);\n        Id\
    \ boundary_count=0;\n        for(Id i=0,j;i<sides.size();i=j) {\n            const\
    \ auto [lo,hi,a,k]=sides[i];\n            for(j=i+1;j<sides.size() && sides[j].lo==lo\
    \ && sides[j].hi==hi;++j) {}\n            if(hi-lo==1 || (lo==0 && hi==n-1)) {\n\
    \                if(j-i!=1) throw std::invalid_argument(\"invalid triangulation\
    \ boundary incidence\");\n                ++boundary_count;continue;\n       \
    \     }\n            if(j-i!=2) throw std::invalid_argument(\"invalid triangulation\
    \ diagonal incidence\");\n            const Id b=sides[i+1].face;const int l=sides[i+1].slot;\n\
    \            const Id u=triangles_[a][k],v=triangles_[a][(k+1)%3];\n         \
    \   if(triangles_[b][l]!=v) throw std::invalid_argument(\"triangles share the\
    \ same edge direction\");\n            adj[a][k]={b,{v,u}};adj[b][l]={a,{u,v}};\n\
    \        }\n        if(boundary_count!=n) throw std::invalid_argument(\"missing\
    \ polygon boundary edges\");\n        dual_[0].parent=0;\n        std::vector<Id>\
    \ queue{0};\n        for(Id i=0;i<queue.size();++i) {\n            const Id a=queue[i];\n\
    \            for(auto [b,gate]:adj[a]) if(b!=none && dual_[b].parent==none) {\n\
    \                dual_[b]={a,dual_[a].depth+1,{gate.right,gate.left}};queue.push_back(b);\n\
    \            }\n        }\n        // Given N-2 faces and N singly used edges,\
    \ there are exactly N-3\n        // diagonals. With connectivity this also certifies\
    \ the dual is a tree.\n        if(queue.size()!=m) throw std::invalid_argument(\"\
    disconnected triangulation dual\");\n    }\n\n    std::optional<Id> locate_triangle(Point\
    \ p) const {\n        check_point(p);\n        for(Id f=0;f<triangles_.size();++f)\
    \ if(contains(f,p)) return f;\n        return std::nullopt;\n    }\n    std::optional<Path>\
    \ shortest_path(Point s,Point t) const {\n        const auto a=locate_triangle(s),b=locate_triangle(t);\n\
    \        if(!a || !b) return std::nullopt;\n        return solve(s,t,*a,*b);\n\
    \    }\n    Path shortest_path(Point s,Point t,Id source_triangle,Id target_triangle)\
    \ const {\n        check_point(s);check_point(t);\n        if(source_triangle>=triangles_.size()\
    \ || target_triangle>=triangles_.size())\n            throw std::out_of_range(\"\
    funnel query triangle id\");\n        if(!contains(source_triangle,s) || !contains(target_triangle,t))\n\
    \            throw std::invalid_argument(\"point outside supplied triangle\");\n\
    \        return solve(s,t,source_triangle,target_triangle);\n    }\n};\n\n} //\
    \ namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/TriangulatedPolygonPath.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/TriangulatedPolygonPath.hpp.html\n\
    #include \"../../daily/geometry/PolygonVisibilityPath.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <deque>\n#include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Requires\
    \ a non-overlapping triangulation of a simple hole-free polygon,\n// using only\
    \ its boundary vertices in cyclic order (no added vertices).\nclass TriangulatedPolygonPath\
    \ {\npublic:\n    using Point=eez::daily::IntPoint;\n    using Triangle=std::array<std::size_t,3>;\n\
    \    using Path=eez::daily::PolygonVisibilityPath;\nprivate:\n    using Id=std::size_t;\n\
    \    static constexpr Id none=std::numeric_limits<Id>::max();\n    struct Portal\
    \ { Id left=0,right=0; };\n    struct Neighbor { Id id=none; Portal gate; };\n\
    \    struct Face { Id parent=none,depth=0; Portal upward; };\n    struct Side\
    \ { Id lo,hi,face; int slot; };\n    std::vector<Point> polygon_;\n    std::vector<Triangle>\
    \ triangles_; // normalized CCW\n    std::vector<Face> dual_;\n\n    static void\
    \ check_point(Point x) {\n        constexpr std::int64_t cap=1000000000;\n   \
    \     if (x.x<-cap || x.x>cap || x.y<-cap || x.y>cap)\n            throw std::out_of_range(\"\
    funnel coordinate exceeds absolute 10^9\");\n    }\n    bool contains(Id f,Point\
    \ x) const {\n        const auto& t=triangles_[f];\n        for (int j=0;j<3;++j)\n\
    \            if(eez::daily::cross(polygon_[t[j]],polygon_[t[(j+1)%3]],x)<0) return\
    \ false;\n        return true;\n    }\n    std::vector<Portal> route(Id a,Id b)\
    \ const {\n        std::vector<Portal> p,q;\n        while(a!=b) {\n         \
    \   if(dual_[a].depth>=dual_[b].depth) {\n                p.push_back(dual_[a].upward);a=dual_[a].parent;\n\
    \            } else {\n                const auto edge=dual_[b].upward;\n    \
    \            q.push_back({edge.right,edge.left});b=dual_[b].parent;\n        \
    \    }\n        }\n        p.insert(p.end(),q.rbegin(),q.rend());return p;\n \
    \   }\n    static Path result(std::vector<Point> points) {\n        long double\
    \ length=0;\n        for(Id i=1;i<points.size();++i)\n            length+=std::hypot(static_cast<long\
    \ double>(points[i].x-points[i-1].x),\n                               static_cast<long\
    \ double>(points[i].y-points[i-1].y));\n        return {length,std::move(points)};\n\
    \    }\n    Path solve(Point s,Point t,Id a,Id b) const {\n        if(s==t) return\
    \ {0,{s}};\n        const auto portals=route(a,b);\n        auto first=portals.begin();\n\
    \        while(first!=portals.end() &&\n              eez::daily::on_segment(polygon_[first->left],polygon_[first->right],s))\
    \ ++first;\n        if(first==portals.end()) return result({s,t});\n\n       \
    \ // The deque is both convex walls, sharing a single apex. Every portal\n   \
    \     // after the first changes only one wall, since the two portals bound a\
    \ triangle.\n        std::deque<Point> walls{s};\n        Id apex=0;\n       \
    \ std::vector<Point> points;\n        const auto append=[&](Point x) {\n     \
    \       if(points.empty() || points.back()!=x) points.push_back(x);\n        };\n\
    \        const auto extend=[&](bool left,Point x) {\n            const auto at=[&](Id\
    \ i){return walls[left?i:walls.size()-1-i];};\n            const auto end_is_apex=[&](){return\
    \ apex==(left?0:walls.size()-1);};\n            if(at(0)==x) return;\n       \
    \     while(walls.size()>=2) {\n                const int turn=eez::daily::orientation(at(0),at(1),x)*(left?1:-1);\n\
    \                if(end_is_apex()) {\n                    if(turn>=0) break;\n\
    \                    append(at(0)); // apex moves across onto the opposite wall\n\
    \                    apex=left?1:walls.size()-2;\n                } else if(turn<0)\
    \ break;\n                if(left) {walls.pop_front();--apex;}\n             \
    \   else walls.pop_back();\n            }\n            if(left) {walls.push_front(x);++apex;}\n\
    \            else walls.push_back(x);\n        };\n        extend(true,polygon_[first->left]);extend(false,polygon_[first->right]);\n\
    \        for(auto it=first+1;it!=portals.end();++it) {\n            if(it->left==(it-1)->left)\
    \ extend(false,polygon_[it->right]);\n            else extend(true,polygon_[it->left]);\n\
    \        }\n        extend(true,t);\n        for(Id i=apex+1;i>0;) append(walls[--i]);\n\
    \        return result(std::move(points));\n    }\n\npublic:\n    TriangulatedPolygonPath(std::span<const\
    \ Point> polygon,std::span<const Triangle> triangles) {\n        const Id n=polygon.size(),m=triangles.size();\n\
    \        if(n<3 || m!=n-2) throw std::invalid_argument(\"expected N-2 triangulation\
    \ faces\");\n        for(Point p:polygon) check_point(p);\n        {\n       \
    \     auto points=std::vector<Point>(polygon.begin(),polygon.end());\n       \
    \     std::sort(points.begin(),points.end());\n            if(std::adjacent_find(points.begin(),points.end())!=points.end())\n\
    \                throw std::invalid_argument(\"repeated polygon vertex\");\n \
    \       }\n        polygon_.assign(polygon.begin(),polygon.end());\n        triangles_.assign(triangles.begin(),triangles.end());dual_.resize(m);\n\
    \        std::vector<Side> sides;\n        if(m>sides.max_size()/3) throw std::length_error(\"\
    too many triangulation faces\");\n        sides.reserve(3*m);\n        for(Id\
    \ i=0;i<m;++i) {\n            auto& t=triangles_[i];\n            for(Id v:t)\
    \ if(v>=n) throw std::out_of_range(\"triangle vertex id\");\n            int sign=eez::daily::orientation(polygon_[t[0]],polygon_[t[1]],polygon_[t[2]]);\n\
    \            if(!sign) throw std::invalid_argument(\"degenerate triangle\");\n\
    \            if(sign<0) std::swap(t[1],t[2]);\n            for(int j=0;j<3;++j)\
    \ {\n                const Id a=t[j],b=t[(j+1)%3];\n                sides.push_back({std::min(a,b),std::max(a,b),i,j});\n\
    \            }\n        }\n        std::sort(sides.begin(),sides.end(),[](const\
    \ Side& a,const Side& b) {\n            return a.lo!=b.lo?a.lo<b.lo:a.hi<b.hi;\n\
    \        });\n        std::vector<std::array<Neighbor,3>> adj(m);\n        Id\
    \ boundary_count=0;\n        for(Id i=0,j;i<sides.size();i=j) {\n            const\
    \ auto [lo,hi,a,k]=sides[i];\n            for(j=i+1;j<sides.size() && sides[j].lo==lo\
    \ && sides[j].hi==hi;++j) {}\n            if(hi-lo==1 || (lo==0 && hi==n-1)) {\n\
    \                if(j-i!=1) throw std::invalid_argument(\"invalid triangulation\
    \ boundary incidence\");\n                ++boundary_count;continue;\n       \
    \     }\n            if(j-i!=2) throw std::invalid_argument(\"invalid triangulation\
    \ diagonal incidence\");\n            const Id b=sides[i+1].face;const int l=sides[i+1].slot;\n\
    \            const Id u=triangles_[a][k],v=triangles_[a][(k+1)%3];\n         \
    \   if(triangles_[b][l]!=v) throw std::invalid_argument(\"triangles share the\
    \ same edge direction\");\n            adj[a][k]={b,{v,u}};adj[b][l]={a,{u,v}};\n\
    \        }\n        if(boundary_count!=n) throw std::invalid_argument(\"missing\
    \ polygon boundary edges\");\n        dual_[0].parent=0;\n        std::vector<Id>\
    \ queue{0};\n        for(Id i=0;i<queue.size();++i) {\n            const Id a=queue[i];\n\
    \            for(auto [b,gate]:adj[a]) if(b!=none && dual_[b].parent==none) {\n\
    \                dual_[b]={a,dual_[a].depth+1,{gate.right,gate.left}};queue.push_back(b);\n\
    \            }\n        }\n        // Given N-2 faces and N singly used edges,\
    \ there are exactly N-3\n        // diagonals. With connectivity this also certifies\
    \ the dual is a tree.\n        if(queue.size()!=m) throw std::invalid_argument(\"\
    disconnected triangulation dual\");\n    }\n\n    std::optional<Id> locate_triangle(Point\
    \ p) const {\n        check_point(p);\n        for(Id f=0;f<triangles_.size();++f)\
    \ if(contains(f,p)) return f;\n        return std::nullopt;\n    }\n    std::optional<Path>\
    \ shortest_path(Point s,Point t) const {\n        const auto a=locate_triangle(s),b=locate_triangle(t);\n\
    \        if(!a || !b) return std::nullopt;\n        return solve(s,t,*a,*b);\n\
    \    }\n    Path shortest_path(Point s,Point t,Id source_triangle,Id target_triangle)\
    \ const {\n        check_point(s);check_point(t);\n        if(source_triangle>=triangles_.size()\
    \ || target_triangle>=triangles_.size())\n            throw std::out_of_range(\"\
    funnel query triangle id\");\n        if(!contains(source_triangle,s) || !contains(target_triangle,t))\n\
    \            throw std::invalid_argument(\"point outside supplied triangle\");\n\
    \        return solve(s,t,source_triangle,target_triangle);\n    }\n};\n\n} //\
    \ namespace eez::fast\n"
  dependsOn:
  - daily/geometry/PolygonVisibilityPath.hpp
  - daily/geometry/SimplePolygon.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: fast/geometry/TriangulatedPolygonPath.hpp
  requiredBy:
  - benchmarks/triangulated_polygon_path.cpp
  - tests/triangulated_polygon_path.cpp
  timestamp: '2026-12-22 12:26:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/TriangulatedPolygonPath.hpp
layout: document
title: "\u4E09\u89D2\u5F62\u5206\u5272\u3092\u4F7F\u3046\u5358\u7D14\u591A\u89D2\u5F62\
  \u5185\u306E\u6700\u77ED\u7D4C\u8DEF"
---

## 問題

穴のない単純多角形、その三角形分割、始点 $s$ と終点 $t$ が与えられる。多角形の内部または境界だけを通る最短経路を求める。たとえば折れ曲がった通路では、壁を突っ切らずに各曲がり角を回り込む最短経路が得られる。

## 入力の条件

- 多角形は**単純・穴なし**。頂点を境界順（時計回り・反時計回りどちらでも可）に渡す。終端に始点を重ねない。隣接 3 頂点が一直線でも、分割内の各三角形の面積が正ならよい。
- 辺や頂点を共有してよいが、内部が重ならない正しい三角形分割を**呼び出し側が用意する**。各三角形は境界頂点 3 個の 0 始まり番号。三角形の順番や向きは任意。補助頂点・穴・自己交差は非対応。
- 頂点と問い合わせ点は `eez::daily::IntPoint`。座標の絶対値は $10^9$ 以下。この範囲では向きと線分上の判定に整数演算を使う。経路の頂点は整数だが、ユークリッド長は `long double` の近似値。
- 入力時に点の重複、退化した三角形、辺の共有数、向き、双対木の接続性などを検査する。**辺の交差や三角形の幾何学的な重なりをすべて検査する機能ではない。**

## API

- `eez::fast::TriangulatedPolygonPath g(vertices, triangles)`：分割から索引を構築。
- `locate_triangle(p)`：点を含む三角形の入力番号（`optional<size_t>`）。共有辺や頂点上なら、含む三角形のうち最初のもの。外部の点なら `nullopt`。
- `shortest_path(s,t)`：`optional<eez::daily::PolygonVisibilityPath>`。始点か終点が外部なら `nullopt`。`points` は両端を含む経路、`length` はその長さ。
- `shortest_path(s,t,source_triangle,target_triangle)`：含まれる三角形が既知なら、点位置探索を省いて `PolygonVisibilityPath` を返す。共有辺・頂点上では、その点を実際に含む三角形ならどれでも指定できる。
- 範囲外の番号・座標は `out_of_range`。検出できた分割の不整合や「点が指定三角形に含まれない」は `invalid_argument`。

~~~cpp
#include "fast/geometry/TriangulatedPolygonPath.hpp"
#include "daily/geometry/PolygonTriangulation.hpp"
#include <cassert>
int main() {
    using eez::daily::IntPoint;
    using eez::fast::TriangulatedPolygonPath;
    const IntPoint p[]{ {0,0}, {6,0}, {6,2}, {2,2}, {2,6}, {0,6} };
    auto tri=eez::daily::triangulate_simple_polygon(p);
    TriangulatedPolygonPath g(p,tri);
    const auto route=g.shortest_path({5,1},{1,5});
    assert(route && route->points.size()==3);
    assert((route->points[1]==IntPoint{2,2}));
    assert(!g.shortest_path({5,1},{5,5}));
}
~~~

## 計算量

頂点数 $N$、始終点を含む三角形間の双対木上の辺数 $K$ とする。

| 操作 | 計算量 |
|---|---|
| 渡された分割から構築 | $O(N\log N)$ 時間、$O(N)$ 空間 |
| 点の位置探索・番号なしの問い合わせ | $O(N)$ 時間 |
| 三角形番号付きの問い合わせ | $O(K+1)$ 時間・作業領域（経路の出力を含む） |

例の耳切り法は別途 $O(N^2)$ 時間。分割がなく 1 回しか問い合わせない場合は、この費用も比較に含める。穴のある多角形や一般の可視グラフを置き換える実装ではない。

## 仕組み

各三角形を頂点、共有対角線を辺とすると、単純多角形の双対グラフは木になる。始点から終点に向かう経路は、この木の 1 本の道に並ぶ共有辺を順に通れる。途中で道から外れた枝に寄っても、同じ共有辺に戻る必要がある。その寄り道は共有辺上の線分に置き換えて短くできる。

共有辺を順に処理し、現在の先端から次に通れる範囲を左右の凸な鎖として両端キューに保つ。次の共有辺の端点を加えるとき、不要になった折れ点を取り除く。鎖を締める操作が先端を越えたら、その曲がり角は最短経路に確定する。キューを先頭まで巻き戻して再計算せず、各端点を挿入・削除する回数が定数なので、共有辺数に比例する。

参考：[Hershberger–Snoeyink, Computing Minimum Length Paths of a Given Homotopy Class](https://ics-archive.science.uu.nl/research/techreps/repo/CS-1990/1990-37.pdf#page=11)、[Lee–Preparata, Euclidean Shortest Paths in the Presence of Rectilinear Barriers](https://doi.org/10.1002/net.3230140304)。

## 実測例

GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定、5 回交互の中央値。[既存の可視グラフ版](https://28q.github.io/eezCPLibrary/daily/geometry/PolygonVisibilityPath.hpp.html) と、1 組の経路を求める合計時間を比較した。右の 2 列はいずれも索引構築を含み、最後の列は耳切り法の時間も含む。

| 入力 | 可視グラフ版 | 分割を提供 | 耳切り法込み |
|---|---:|---:|---:|
| 320 頂点、ジグザグの通路 | 57.0 ms | 0.067 ms | 1.04 ms |
| 320 頂点、高さが不均一なジグザグ | 36.4 ms | 0.077 ms | 0.978 ms |
| 320 頂点、直線で通れる通路 | 3.30 ms | 0.060 ms | 0.825 ms |

最後の通路では、その形状に特化して直線が通れるかだけを調べると約 0.25 µs だった。直線で届くと事前に分かっていれば索引は不要。[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/triangulated_polygon_path.cpp)。
