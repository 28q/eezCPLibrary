---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PolygonTriangulation.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u4E09\u89D2\u5F62\u5206\u5272"
  - icon: ':warning:'
    path: daily/geometry/PolygonVisibilityPath.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u5185\u90E8\u3092\u901A\u308B2\u70B9\
      \u9593\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/geometry/SimplePolygon.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u3068\u5185\u5916\u5224\
      \u5B9A"
  - icon: ':warning:'
    path: fast/geometry/TriangulatedPolygonPath.hpp
    title: "\u4E09\u89D2\u5F62\u5206\u5272\u3092\u4F7F\u3046\u5358\u7D14\u591A\u89D2\
      \u5F62\u5185\u306E\u6700\u77ED\u7D4C\u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ namespace eez::fast\n#line 2 \"daily/geometry/PolygonTriangulation.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/geometry/PolygonTriangulation.hpp.html\n\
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
    \ out;\n}\n\n} // namespace eez::daily\n#line 4 \"tests/triangulated_polygon_path.cpp\"\
    \n#include <cassert>\n#line 7 \"tests/triangulated_polygon_path.cpp\"\n#include\
    \ <random>\n#line 11 \"tests/triangulated_polygon_path.cpp\"\n\nusing Index=eez::fast::TriangulatedPolygonPath;\n\
    using P=Index::Point;\nusing T=Index::Triangle;\nusing Poly=std::vector<P>;\n\
    using Tri=std::vector<T>;\n\nstruct Rat {\n    std::uint64_t x,y;\n    // Compare\
    \ exactly by Euclidean division; no product of two denominators.\n    bool operator<(Rat\
    \ b) const {\n        Rat a=*this;\n        bool flip=false;\n        for (;;)\
    \ {\n            if(a.x/a.y!=b.x/b.y) return flip ? a.x/a.y>b.x/b.y : a.x/a.y<b.x/b.y;\n\
    \            a.x%=a.y;b.x%=b.y;\n            if(!a.x || !b.x) return flip?bool(a.x)&&!b.x:!a.x&&bool(b.x);\n\
    \            std::swap(a.x,a.y);std::swap(b.x,b.y);flip=!flip;\n        }\n  \
    \  }\n};\nstatic std::int64_t wedge(P a,P b,P x) {\n    return (a.x-x.x)*(b.y-x.y)-(a.y-x.y)*(b.x-x.x);\n\
    }\nstatic bool covered(const Poly& p,const Tri& tr,P a,P b) {\n    std::vector<std::pair<Rat,Rat>>\
    \ pieces;\n    for(auto face:tr) {\n        if(wedge(p[face[0]],p[face[1]],p[face[2]])<0)\
    \ std::swap(face[1],face[2]);\n        Rat l{0,1},r{1,1};\n        for(int i=0;i<3;++i)\
    \ {\n            const P u=p[face[i]],v=p[face[(i+1)%3]];\n            const auto\
    \ x=wedge(u,v,a),y=wedge(u,v,b);\n            if(x<0 && y<0) {l={1,1};r={0,1};break;}\n\
    \            if(x<0) {\n                const auto neg=static_cast<std::uint64_t>(-x);\n\
    \                l=std::max(l,Rat{neg,neg+static_cast<std::uint64_t>(y)});\n \
    \           } else if(y<0) {\n                const auto pos=static_cast<std::uint64_t>(x);\n\
    \                r=std::min(r,Rat{pos,pos+static_cast<std::uint64_t>(-y)});\n\
    \            }\n        }\n        if(!(r<l)) pieces.emplace_back(l,r);\n    }\n\
    \    std::sort(pieces.begin(),pieces.end(),[](const auto& x,const auto& y){return\
    \ x.first<y.first;});\n    Rat at{0,1};\n    for(auto [l,r]:pieces) {\n      \
    \  if(at<l) return false;\n        at=std::max(at,r);if(!(at<Rat{1,1})) return\
    \ true;\n    }\n    return false;\n}\nstatic bool in_face(const Poly& p,T f,P\
    \ x) {\n    const auto z=wedge(p[f[0]],p[f[1]],p[f[2]]);\n    for(int i=0;i<3;++i)\
    \ {\n        const auto w=wedge(p[f[i]],p[f[(i+1)%3]],x);\n        if(z>0?w<0:w>0)\
    \ return false;\n    }\n    return true;\n}\nstatic void validate(const Poly&\
    \ p,const Tri& tr,const Index::Path& got,P a,P b,long double shortest) {\n   \
    \ assert(!got.points.empty() && got.points.front()==a && got.points.back()==b);\n\
    \    assert(std::abs(got.length-shortest)<1e-12L*(shortest+1));\n    long double\
    \ measured=0;\n    for(std::size_t i=1;i<got.points.size();++i) {\n        const\
    \ P u=got.points[i-1],v=got.points[i];\n        assert(u!=v && covered(p,tr,u,v));\
    \ // independent exact clipping of every witness segment\n        measured+=std::hypot(static_cast<long\
    \ double>(u.x-v.x),static_cast<long double>(u.y-v.y));\n    }\n    assert(std::abs(measured-got.length)<1e-12L*(measured+1));\n\
    }\ntemplate<class E,class F> static void rejects(F check) {\n    bool yes=false;try{check();}catch(const\
    \ E&){yes=true;}assert(yes);\n}\nint main() {\n    const Poly box{{0,0},{4,0},{4,4},{0,4}};const\
    \ Tri pair{{0,1,2},{0,3,2}};\n    const Index rect(box,pair);\n    assert(!rect.locate_triangle({9,9})\
    \ && !rect.shortest_path({0,0},{9,9}));\n    for(std::size_t a=0;a<2;++a) for(std::size_t\
    \ b=0;b<2;++b)\n        validate(box,pair,rect.shortest_path({0,0},{2,2},a,b),{0,0},{2,2},std::sqrt(8.L));\n\
    \    rejects<std::invalid_argument>([&]{rect.shortest_path({1,3},{2,2},0,1);});\n\
    \    rejects<std::out_of_range>([&]{rect.shortest_path({0,0},{2,2},2,0);});\n\
    \    rejects<std::out_of_range>([&]{rect.locate_triangle({1000000001,0});});\n\
    \    rejects<std::out_of_range>([&]{rect.shortest_path({0,0},{0,-1000000001});});\n\
    \    rejects<std::invalid_argument>([&]{Index x(box,Tri{{0,1,2}});});\n    rejects<std::out_of_range>([&]{Index\
    \ x(box,Tri{{0,1,4},{0,2,3}});});\n    rejects<std::invalid_argument>([&]{Index\
    \ x(box,Tri{{1,1,2},{0,2,3}});});\n    rejects<std::invalid_argument>([&]{Index\
    \ x(box,Tri{{0,1,2},{0,1,2}});});\n    rejects<std::invalid_argument>([&]{Index\
    \ x(box,Tri{{0,1,2},{1,3,2}});});\n    rejects<std::invalid_argument>([&]{Index\
    \ x(Poly{{0,0},{4,0},{4,4},{0,0}},pair);});\n    rejects<std::out_of_range>([&]{Index\
    \ x(Poly{{0,0},{1000000001,0},{4,4},{0,4}},pair);});\n    const auto lo=-1000000000,hi=1000000000;\n\
    \    const Poly huge{{lo,lo},{hi,lo},{hi,hi},{lo,hi}};\n    const Index big(huge,pair);\n\
    \    validate(huge,pair,big.shortest_path({lo,0},{hi,0}).value(),{lo,0},{hi,0},2000000000.L);\n\
    \    const Poly collinear{{0,0},{5,0},{10,0},{10,10},{0,10}};\n    const Tri refined{{0,1,4},{1,2,3},{1,3,4}};\n\
    \    const Index line(collinear,refined);\n    for(auto a:collinear) for(auto\
    \ b:collinear) {\n        const auto expected=std::hypot(static_cast<long double>(a.x-b.x),static_cast<long\
    \ double>(a.y-b.y));\n        validate(collinear,refined,line.shortest_path(a,b).value(),a,b,expected);\n\
    \    }\n\n    std::mt19937 rng(8711249);\n    for(int rep=0;rep<180;++rep) {\n\
    \        Poly p;\n        const int n=3+static_cast<int>(rng()%19);\n        if(rep%4==0)\
    \ {\n            for(int i=0;i<n;++i) {\n                const auto th=2*std::acos(-1.L)*i/n;\n\
    \                const int r=50+static_cast<int>(rng()%200);\n               \
    \ p.push_back({std::llround(r*std::cos(th))*6,std::llround(r*std::sin(th))*6});\n\
    \            }\n        } else {\n            std::vector<int> h(n);\n       \
    \     for(auto& x:h)x=static_cast<int>(rng()%30);\n            for(int i=0;i<n;++i)\
    \ p.push_back({6*i,6*h[i]});\n            for(int i=n;i--;) p.push_back({6*i,6*(h[i]+1+static_cast<int>(rng()%5))});\n\
    \        }\n        if(rep%2) std::reverse(p.begin(),p.end());\n        auto tr=eez::daily::triangulate_simple_polygon(p);std::shuffle(tr.begin(),tr.end(),rng);\n\
    \        for(auto& f:tr) if(rng()%2) std::swap(f[0],f[1]);\n        const Index\
    \ g(p,tr);\n        Poly cand=p;\n        for(auto f:tr) {\n            for(int\
    \ j=0;j<3;++j) {\n                const auto a=p[f[j]],b=p[f[(j+1)%3]];cand.push_back({(a.x+b.x)/2,(a.y+b.y)/2});\n\
    \            }\n            const auto a=p[f[0]],b=p[f[1]],c=p[f[2]];\n      \
    \      cand.push_back({(a.x+b.x+c.x)/3,(a.y+b.y+c.y)/3});\n        }\n       \
    \ for(int i=0;i<14;++i) {\n            const P a=cand[rng()%cand.size()],b=cand[rng()%cand.size()];\n\
    \            const auto want=eez::daily::shortest_path_in_simple_polygon(p,a,b);\n\
    \            const auto got=g.shortest_path(a,b);\n            assert(want &&\
    \ got);\n            validate(p,tr,*got,a,b,want->length);\n            for(std::size_t\
    \ j=0;j<tr.size();++j) if(in_face(p,tr[j],a))\n                for(std::size_t\
    \ k=0;k<tr.size();++k) if(in_face(p,tr[k],b))\n                    validate(p,tr,g.shortest_path(a,b,j,k),a,b,want->length);\n\
    \        }\n    }\n    // Long strip with all boundary vertices, linear storage\
    \ and no recursive traversal.\n    const int n=15000;\n    Poly strip;Tri tr;\n\
    \    for(int i=0;i<n;++i) strip.push_back({i*4,i%2?0:10});\n    for(int i=n;i--;)\
    \ strip.push_back({i*4,(i%2?0:10)+3});\n    for(int i=0;i<n-1;++i) {\n       \
    \ const auto a=static_cast<std::size_t>(i),b=static_cast<std::size_t>(2*n-1-i);\n\
    \        tr.push_back({a,a+1,b});tr.push_back({a+1,b,b-1});\n    }\n    const\
    \ Index many(strip,tr);\n    const P s=strip.front(),t=strip[n-1];\n    const\
    \ auto ans=many.shortest_path(s,t,0,tr.size()-1);\n    assert(ans.points.front()==s\
    \ && ans.points.back()==t && ans.points.size()>=static_cast<std::size_t>(n-1));\n\
    }\n"
  code: "#include \"../fast/geometry/TriangulatedPolygonPath.hpp\"\n#include \"../daily/geometry/PolygonTriangulation.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <cstdint>\n\
    #include <random>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nusing Index=eez::fast::TriangulatedPolygonPath;\nusing P=Index::Point;\nusing\
    \ T=Index::Triangle;\nusing Poly=std::vector<P>;\nusing Tri=std::vector<T>;\n\n\
    struct Rat {\n    std::uint64_t x,y;\n    // Compare exactly by Euclidean division;\
    \ no product of two denominators.\n    bool operator<(Rat b) const {\n       \
    \ Rat a=*this;\n        bool flip=false;\n        for (;;) {\n            if(a.x/a.y!=b.x/b.y)\
    \ return flip ? a.x/a.y>b.x/b.y : a.x/a.y<b.x/b.y;\n            a.x%=a.y;b.x%=b.y;\n\
    \            if(!a.x || !b.x) return flip?bool(a.x)&&!b.x:!a.x&&bool(b.x);\n \
    \           std::swap(a.x,a.y);std::swap(b.x,b.y);flip=!flip;\n        }\n   \
    \ }\n};\nstatic std::int64_t wedge(P a,P b,P x) {\n    return (a.x-x.x)*(b.y-x.y)-(a.y-x.y)*(b.x-x.x);\n\
    }\nstatic bool covered(const Poly& p,const Tri& tr,P a,P b) {\n    std::vector<std::pair<Rat,Rat>>\
    \ pieces;\n    for(auto face:tr) {\n        if(wedge(p[face[0]],p[face[1]],p[face[2]])<0)\
    \ std::swap(face[1],face[2]);\n        Rat l{0,1},r{1,1};\n        for(int i=0;i<3;++i)\
    \ {\n            const P u=p[face[i]],v=p[face[(i+1)%3]];\n            const auto\
    \ x=wedge(u,v,a),y=wedge(u,v,b);\n            if(x<0 && y<0) {l={1,1};r={0,1};break;}\n\
    \            if(x<0) {\n                const auto neg=static_cast<std::uint64_t>(-x);\n\
    \                l=std::max(l,Rat{neg,neg+static_cast<std::uint64_t>(y)});\n \
    \           } else if(y<0) {\n                const auto pos=static_cast<std::uint64_t>(x);\n\
    \                r=std::min(r,Rat{pos,pos+static_cast<std::uint64_t>(-y)});\n\
    \            }\n        }\n        if(!(r<l)) pieces.emplace_back(l,r);\n    }\n\
    \    std::sort(pieces.begin(),pieces.end(),[](const auto& x,const auto& y){return\
    \ x.first<y.first;});\n    Rat at{0,1};\n    for(auto [l,r]:pieces) {\n      \
    \  if(at<l) return false;\n        at=std::max(at,r);if(!(at<Rat{1,1})) return\
    \ true;\n    }\n    return false;\n}\nstatic bool in_face(const Poly& p,T f,P\
    \ x) {\n    const auto z=wedge(p[f[0]],p[f[1]],p[f[2]]);\n    for(int i=0;i<3;++i)\
    \ {\n        const auto w=wedge(p[f[i]],p[f[(i+1)%3]],x);\n        if(z>0?w<0:w>0)\
    \ return false;\n    }\n    return true;\n}\nstatic void validate(const Poly&\
    \ p,const Tri& tr,const Index::Path& got,P a,P b,long double shortest) {\n   \
    \ assert(!got.points.empty() && got.points.front()==a && got.points.back()==b);\n\
    \    assert(std::abs(got.length-shortest)<1e-12L*(shortest+1));\n    long double\
    \ measured=0;\n    for(std::size_t i=1;i<got.points.size();++i) {\n        const\
    \ P u=got.points[i-1],v=got.points[i];\n        assert(u!=v && covered(p,tr,u,v));\
    \ // independent exact clipping of every witness segment\n        measured+=std::hypot(static_cast<long\
    \ double>(u.x-v.x),static_cast<long double>(u.y-v.y));\n    }\n    assert(std::abs(measured-got.length)<1e-12L*(measured+1));\n\
    }\ntemplate<class E,class F> static void rejects(F check) {\n    bool yes=false;try{check();}catch(const\
    \ E&){yes=true;}assert(yes);\n}\nint main() {\n    const Poly box{{0,0},{4,0},{4,4},{0,4}};const\
    \ Tri pair{{0,1,2},{0,3,2}};\n    const Index rect(box,pair);\n    assert(!rect.locate_triangle({9,9})\
    \ && !rect.shortest_path({0,0},{9,9}));\n    for(std::size_t a=0;a<2;++a) for(std::size_t\
    \ b=0;b<2;++b)\n        validate(box,pair,rect.shortest_path({0,0},{2,2},a,b),{0,0},{2,2},std::sqrt(8.L));\n\
    \    rejects<std::invalid_argument>([&]{rect.shortest_path({1,3},{2,2},0,1);});\n\
    \    rejects<std::out_of_range>([&]{rect.shortest_path({0,0},{2,2},2,0);});\n\
    \    rejects<std::out_of_range>([&]{rect.locate_triangle({1000000001,0});});\n\
    \    rejects<std::out_of_range>([&]{rect.shortest_path({0,0},{0,-1000000001});});\n\
    \    rejects<std::invalid_argument>([&]{Index x(box,Tri{{0,1,2}});});\n    rejects<std::out_of_range>([&]{Index\
    \ x(box,Tri{{0,1,4},{0,2,3}});});\n    rejects<std::invalid_argument>([&]{Index\
    \ x(box,Tri{{1,1,2},{0,2,3}});});\n    rejects<std::invalid_argument>([&]{Index\
    \ x(box,Tri{{0,1,2},{0,1,2}});});\n    rejects<std::invalid_argument>([&]{Index\
    \ x(box,Tri{{0,1,2},{1,3,2}});});\n    rejects<std::invalid_argument>([&]{Index\
    \ x(Poly{{0,0},{4,0},{4,4},{0,0}},pair);});\n    rejects<std::out_of_range>([&]{Index\
    \ x(Poly{{0,0},{1000000001,0},{4,4},{0,4}},pair);});\n    const auto lo=-1000000000,hi=1000000000;\n\
    \    const Poly huge{{lo,lo},{hi,lo},{hi,hi},{lo,hi}};\n    const Index big(huge,pair);\n\
    \    validate(huge,pair,big.shortest_path({lo,0},{hi,0}).value(),{lo,0},{hi,0},2000000000.L);\n\
    \    const Poly collinear{{0,0},{5,0},{10,0},{10,10},{0,10}};\n    const Tri refined{{0,1,4},{1,2,3},{1,3,4}};\n\
    \    const Index line(collinear,refined);\n    for(auto a:collinear) for(auto\
    \ b:collinear) {\n        const auto expected=std::hypot(static_cast<long double>(a.x-b.x),static_cast<long\
    \ double>(a.y-b.y));\n        validate(collinear,refined,line.shortest_path(a,b).value(),a,b,expected);\n\
    \    }\n\n    std::mt19937 rng(8711249);\n    for(int rep=0;rep<180;++rep) {\n\
    \        Poly p;\n        const int n=3+static_cast<int>(rng()%19);\n        if(rep%4==0)\
    \ {\n            for(int i=0;i<n;++i) {\n                const auto th=2*std::acos(-1.L)*i/n;\n\
    \                const int r=50+static_cast<int>(rng()%200);\n               \
    \ p.push_back({std::llround(r*std::cos(th))*6,std::llround(r*std::sin(th))*6});\n\
    \            }\n        } else {\n            std::vector<int> h(n);\n       \
    \     for(auto& x:h)x=static_cast<int>(rng()%30);\n            for(int i=0;i<n;++i)\
    \ p.push_back({6*i,6*h[i]});\n            for(int i=n;i--;) p.push_back({6*i,6*(h[i]+1+static_cast<int>(rng()%5))});\n\
    \        }\n        if(rep%2) std::reverse(p.begin(),p.end());\n        auto tr=eez::daily::triangulate_simple_polygon(p);std::shuffle(tr.begin(),tr.end(),rng);\n\
    \        for(auto& f:tr) if(rng()%2) std::swap(f[0],f[1]);\n        const Index\
    \ g(p,tr);\n        Poly cand=p;\n        for(auto f:tr) {\n            for(int\
    \ j=0;j<3;++j) {\n                const auto a=p[f[j]],b=p[f[(j+1)%3]];cand.push_back({(a.x+b.x)/2,(a.y+b.y)/2});\n\
    \            }\n            const auto a=p[f[0]],b=p[f[1]],c=p[f[2]];\n      \
    \      cand.push_back({(a.x+b.x+c.x)/3,(a.y+b.y+c.y)/3});\n        }\n       \
    \ for(int i=0;i<14;++i) {\n            const P a=cand[rng()%cand.size()],b=cand[rng()%cand.size()];\n\
    \            const auto want=eez::daily::shortest_path_in_simple_polygon(p,a,b);\n\
    \            const auto got=g.shortest_path(a,b);\n            assert(want &&\
    \ got);\n            validate(p,tr,*got,a,b,want->length);\n            for(std::size_t\
    \ j=0;j<tr.size();++j) if(in_face(p,tr[j],a))\n                for(std::size_t\
    \ k=0;k<tr.size();++k) if(in_face(p,tr[k],b))\n                    validate(p,tr,g.shortest_path(a,b,j,k),a,b,want->length);\n\
    \        }\n    }\n    // Long strip with all boundary vertices, linear storage\
    \ and no recursive traversal.\n    const int n=15000;\n    Poly strip;Tri tr;\n\
    \    for(int i=0;i<n;++i) strip.push_back({i*4,i%2?0:10});\n    for(int i=n;i--;)\
    \ strip.push_back({i*4,(i%2?0:10)+3});\n    for(int i=0;i<n-1;++i) {\n       \
    \ const auto a=static_cast<std::size_t>(i),b=static_cast<std::size_t>(2*n-1-i);\n\
    \        tr.push_back({a,a+1,b});tr.push_back({a+1,b,b-1});\n    }\n    const\
    \ Index many(strip,tr);\n    const P s=strip.front(),t=strip[n-1];\n    const\
    \ auto ans=many.shortest_path(s,t,0,tr.size()-1);\n    assert(ans.points.front()==s\
    \ && ans.points.back()==t && ans.points.size()>=static_cast<std::size_t>(n-1));\n\
    }\n"
  dependsOn:
  - fast/geometry/TriangulatedPolygonPath.hpp
  - daily/geometry/PolygonVisibilityPath.hpp
  - daily/geometry/SimplePolygon.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/PolygonTriangulation.hpp
  isVerificationFile: false
  path: tests/triangulated_polygon_path.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:26:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/triangulated_polygon_path.cpp
layout: document
redirect_from:
- /library/tests/triangulated_polygon_path.cpp
- /library/tests/triangulated_polygon_path.cpp.html
title: tests/triangulated_polygon_path.cpp
---
