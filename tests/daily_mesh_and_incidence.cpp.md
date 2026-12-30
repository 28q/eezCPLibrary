---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/GridIslandStats.hpp
    title: "\u4E8C\u5024\u683C\u5B50\u306E4\u8FD1\u508D\u9023\u7D50\u6210\u5206\u30FB\
      \u9762\u7A4D\u30FB\u5468\u9577\u30FB\u5916\u63A5\u77E9\u5F62"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/LineArrangementRegions.hpp
    title: "\u76F4\u7DDA\u914D\u7F6E\u3067\u5E73\u9762\u304C\u5206\u5272\u3055\u308C\
      \u308B\u9818\u57DF\u6570"
  - icon: ':warning:'
    path: daily/geometry/MaximumCollinearPoints.hpp
    title: "\u6700\u591A\u306E\u70B9\u304C\u4E57\u308B\u76F4\u7DDA\u3068\u5165\u529B\
      \u756A\u53F7"
  - icon: ':warning:'
    path: daily/geometry/TriangleMeshTopology.hpp
    title: "\u4E09\u89D2\u5F62\u30E1\u30C3\u30B7\u30E5\u306E\u8FBA\u30FB\u9762\u96A3\
      \u63A5\u3068\u5883\u754C\u8F2A\u90ED"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/GridIslandStats.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/GridIslandStats.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct GridIsland {\n    std::uint64_t area,perimeter;\n    std::size_t\
    \ top,bottom,left,right;\n};\nstruct GridIslandStats {\n    static constexpr auto\
    \ none=std::numeric_limits<std::size_t>::max();\n    std::vector<std::vector<std::size_t>>\
    \ labels;\n    std::vector<GridIsland> islands;\n};\n\n// Four-neighbor islands\
    \ of true cells; perimeter includes sides bordering holes.\ninline GridIslandStats\
    \ grid_island_stats(const std::vector<std::vector<bool>>& occupied){\n    const\
    \ auto h=occupied.size(),w=occupied.empty()?0:occupied.front().size();\n    constexpr\
    \ std::uint64_t lim=std::numeric_limits<std::uint64_t>::max()/4;\n    if(w&&h>lim/w)throw\
    \ std::length_error(\"island grid too large\");\n    GridIslandStats out;\n  \
    \  out.labels.reserve(h);\n    for(const auto& row:occupied){\n        if(row.size()!=w)throw\
    \ std::invalid_argument(\"ragged island grid\");\n        out.labels.emplace_back(w,GridIslandStats::none);\n\
    \    }\n    std::vector<std::pair<std::size_t,std::size_t>> q;\n    for(std::size_t\
    \ i=0;i<h;++i)for(std::size_t j=0;j<w;++j){\n        if(!occupied[i][j]||out.labels[i][j]!=GridIslandStats::none)continue;\n\
    \        const auto id=out.islands.size();\n        GridIsland shape{0,0,i,i+1,j,j+1};\n\
    \        out.labels[i][j]=id;\n        q.clear();q.emplace_back(i,j);\n      \
    \  const auto enqueue=[&](auto r,auto c){\n            if(!occupied[r][c]){++shape.perimeter;return;}\n\
    \            if(out.labels[r][c]==GridIslandStats::none){\n                out.labels[r][c]=id;q.emplace_back(r,c);\n\
    \            }\n        };\n        for(std::size_t k=0;k<q.size();++k){\n   \
    \         auto [r,c]=q[k];\n            ++shape.area;\n            shape.top=std::min(shape.top,r);shape.bottom=std::max(shape.bottom,r+1);\n\
    \            shape.left=std::min(shape.left,c);shape.right=std::max(shape.right,c+1);\n\
    \            if(r==0)++shape.perimeter;else enqueue(r-1,c);\n            if(r+1==h)++shape.perimeter;else\
    \ enqueue(r+1,c);\n            if(c==0)++shape.perimeter;else enqueue(r,c-1);\n\
    \            if(c+1==w)++shape.perimeter;else enqueue(r,c+1);\n        }\n   \
    \     out.islands.push_back(shape);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/geometry/LineArrangementRegions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/LineArrangementRegions.hpp.html\n\
    #line 5 \"daily/geometry/LineArrangementRegions.hpp\"\n#include <numeric>\n#include\
    \ <set>\n#include <span>\n#line 9 \"daily/geometry/LineArrangementRegions.hpp\"\
    \n#include <tuple>\n#line 11 \"daily/geometry/LineArrangementRegions.hpp\"\n\n\
    namespace eez::daily {\n\nstruct IntegerPlaneLine {std::int64_t a,b,c;}; // ax+by+c\
    \ = 0\nstruct LineArrangementRegionCounts {\n    std::uint64_t total;\n    std::vector<std::uint64_t>\
    \ added;\n};\n\ninline LineArrangementRegionCounts line_arrangement_regions(std::span<const\
    \ IntegerPlaneLine> lines){\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    using Key=std::tuple<I,I,I>;\n    std::set<Key> unique;\n    LineArrangementRegionCounts\
    \ out{1,{}};\n    out.added.reserve(lines.size());\n    for(auto [a,b,c]:lines){\n\
    \        constexpr I lim=1'000'000'000;\n        if(a<-lim||a>lim||b<-lim||b>lim||c<-lim||c>lim||(!a&&!b))\n\
    \            throw std::invalid_argument(\"invalid integer plane line\");\n  \
    \      const auto g=std::gcd(std::gcd(a,b),c);\n        a/=g;b/=g;c/=g;\n    \
    \    if(a<0||(!a&&b<0)){a=-a;b=-b;c=-c;}\n        auto [it,inserted]=unique.emplace(a,b,c);\n\
    \        if(!inserted){out.added.push_back(0);continue;}\n        std::set<Key>\
    \ points;\n        for(auto jt=unique.begin();jt!=unique.end();++jt){\n      \
    \      if(jt==it)continue;\n            auto [p,q,r]=*jt;\n            auto d=a*q-b*p;\n\
    \            if(!d)continue;\n            auto x=b*r-c*q,y=c*p-a*r;\n        \
    \    auto gcd=std::gcd(std::gcd(x,y),d);\n            if(d<0)gcd=-gcd;\n     \
    \       points.emplace(x/gcd,y/gcd,d/gcd);\n        }\n        if(points.size()>=std::numeric_limits<U>::max()-out.total)\n\
    \            throw std::overflow_error(\"line arrangement region count\");\n \
    \       const U n=U(points.size())+1;\n        out.total+=n;\n        out.added.push_back(n);\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/MaximumCollinearPoints.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/MaximumCollinearPoints.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #line 4 \"daily/geometry/IntegerGeometry.hpp\"\n#include <compare>\n#line 6 \"\
    daily/geometry/IntegerGeometry.hpp\"\n\nnamespace eez::daily {\n\n// Each coordinate\
    \ must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t x, y;\n    friend\
    \ auto operator<=>(const IntPoint&, const IntPoint&) = default;\n};\n\nconstexpr\
    \ std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n    return (b.x -\
    \ a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr int orientation(IntPoint\
    \ a, IntPoint b, IntPoint c) {\n    auto v = cross(a, b, c);\n    return (v >\
    \ 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint a, IntPoint b, IntPoint\
    \ p) {\n    return cross(a, b, p) == 0 && std::min(a, b) <= p && p <= std::max(a,\
    \ b);\n}\nconstexpr std::int64_t squared_distance(IntPoint a, IntPoint b) {\n\
    \    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x + y * y;\n}\n\nenum\
    \ class SegmentRelation { disjoint, touch, proper_cross, overlap };\nconstexpr\
    \ SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint c, IntPoint\
    \ d) {\n    using R = SegmentRelation;\n    int x = orientation(a, b, c), y =\
    \ orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
    #line 8 \"daily/geometry/MaximumCollinearPoints.hpp\"\n#include <optional>\n#line\
    \ 13 \"daily/geometry/MaximumCollinearPoints.hpp\"\n\nnamespace eez::daily {\n\
    \nstruct CollinearPointChoice {\n    std::vector<std::size_t> indices;\n    std::optional<std::pair<std::size_t,std::size_t>>\
    \ line;\n};\n\n// Multiplicity counts; line is empty when the result has at most\
    \ one distinct coordinate.\ninline CollinearPointChoice maximum_collinear_points(std::span<const\
    \ IntPoint> p){\n    using Id=std::size_t;\n    const Id n=p.size();\n    if(!n)return\
    \ {};\n    Id best=0,best_a=0,best_b=n;\n    using Entry=std::tuple<std::int64_t,std::int64_t,Id>;\n\
    \    std::vector<Entry> direction;\n    direction.reserve(n-1);\n    for(Id i=0;i<n;++i){\n\
    \        direction.clear();\n        Id repeated=0;\n        for(Id j=0;j<n;++j){\n\
    \            auto dx=p[j].x-p[i].x,dy=p[j].y-p[i].y;\n            if(!dx&&!dy){++repeated;continue;}\n\
    \            auto g=std::gcd(dx,dy);\n            if(dx<0||(!dx&&dy<0))g=-g;\n\
    \            direction.emplace_back(dx/g,dy/g,j);\n        }\n        if(repeated>best){best=repeated;best_a=i;best_b=n;}\n\
    \        std::sort(direction.begin(),direction.end());\n        for(Id j=0;j<direction.size();){\n\
    \            auto [dx,dy,k]=direction[j];\n            Id b=j++;\n           \
    \ while(j<direction.size()&&std::get<0>(direction[j])==dx&&std::get<1>(direction[j])==dy)++j;\n\
    \            if(j-b+repeated>best){best=j-b+repeated;best_a=i;best_b=k;}\n   \
    \     }\n    }\n    CollinearPointChoice out;\n    if(best_b!=n)out.line={best_a,best_b};\n\
    \    out.indices.reserve(best);\n    for(Id i=0;i<n;++i){\n        if(best_b==n?p[i]==p[best_a]:cross(p[best_a],p[best_b],p[i])==0)out.indices.push_back(i);\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/TriangleMeshTopology.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/TriangleMeshTopology.hpp.html\n\
    #line 4 \"daily/geometry/TriangleMeshTopology.hpp\"\n#include <array>\n#line 12\
    \ \"daily/geometry/TriangleMeshTopology.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ TriangleMeshTopology {\n    static constexpr std::size_t none=std::numeric_limits<std::size_t>::max();\n\
    \    struct Edge {std::size_t first,second,face0,face1;};\n    std::vector<Edge>\
    \ edges;\n    std::vector<std::array<std::size_t,3>> face_neighbors;\n    std::vector<std::vector<std::size_t>>\
    \ boundary_loops;\n};\n\n// Connectivity of a consistently oriented triangular\
    \ 2-manifold (coordinates not used).\ninline TriangleMeshTopology triangle_mesh_topology(\n\
    \    std::size_t vertices,std::span<const std::array<std::size_t,3>> faces) {\n\
    \    using Id=std::size_t;\n    constexpr Id none=TriangleMeshTopology::none;\n\
    \    if(faces.size()>none/3)throw std::length_error(\"triangle mesh too large\"\
    );\n    const Id corners=3*faces.size();\n    struct Side{Id u,v,f,k;};\n    std::vector<Side>\
    \ sides;\n    sides.reserve(corners);\n    std::vector<std::array<Id,3>> sorted_faces;\n\
    \    sorted_faces.reserve(faces.size());\n    for(Id i=0;i<faces.size();++i){\n\
    \        auto p=faces[i];\n        std::sort(p.begin(),p.end());\n        if(p[2]>=vertices||p[0]==p[1]||p[1]==p[2])throw\
    \ std::invalid_argument(\"invalid triangle\");\n        sorted_faces.push_back(p);\n\
    \        for(Id k=0;k<3;++k){\n            const auto u=faces[i][k],v=faces[i][(k+1)%3];\n\
    \            sides.push_back({std::min(u,v),std::max(u,v),i,k});\n        }\n\
    \    }\n    std::sort(sorted_faces.begin(),sorted_faces.end());\n    if(std::adjacent_find(sorted_faces.begin(),sorted_faces.end())!=sorted_faces.end())\n\
    \        throw std::invalid_argument(\"duplicate triangle\");\n    std::sort(sides.begin(),sides.end(),[](auto\
    \ a,auto b){\n        return std::tie(a.u,a.v,a.f,a.k)<std::tie(b.u,b.v,b.f,b.k);\n\
    \    });\n    std::vector<Id> parent(corners),rank(corners);\n    std::iota(parent.begin(),parent.end(),Id(0));\n\
    \    const auto find=[&](Id x){\n        while(parent[x]!=x){parent[x]=parent[parent[x]];x=parent[x];}\n\
    \        return x;\n    };\n    const auto join=[&](Id a,Id b){\n        a=find(a);b=find(b);\n\
    \        if(a==b)return;\n        if(rank[a]<rank[b])std::swap(a,b);\n       \
    \ parent[b]=a;\n        if(rank[a]==rank[b])++rank[a];\n    };\n    TriangleMeshTopology\
    \ out;\n    out.face_neighbors.assign(faces.size(),{none,none,none});\n    std::vector<Id>\
    \ next(vertices,none);\n    for(Id i=0;i<sides.size();){\n        Id j=i+1;\n\
    \        while(j<sides.size()&&sides[j].u==sides[i].u&&sides[j].v==sides[i].v)++j;\n\
    \        auto a=sides[i];\n        if(j-i>2)throw std::invalid_argument(\"nonmanifold\
    \ edge\");\n        if(j-i==2){\n            auto b=sides[i+1];\n            if(faces[a.f][a.k]==faces[b.f][b.k])throw\
    \ std::invalid_argument(\"inconsistent face orientation\");\n            out.edges.push_back({a.u,a.v,a.f,b.f});\n\
    \            out.face_neighbors[a.f][a.k]=b.f;out.face_neighbors[b.f][b.k]=a.f;\n\
    \            join(3*a.f+a.k,3*b.f+(b.k+1)%3);\n            join(3*a.f+(a.k+1)%3,3*b.f+b.k);\n\
    \        }else{\n            auto v=faces[a.f][a.k],w=faces[a.f][(a.k+1)%3];\n\
    \            if(next[v]!=none)throw std::invalid_argument(\"nonmanifold boundary\
    \ vertex\");\n            next[v]=w;\n            out.edges.push_back({a.u,a.v,a.f,none});\n\
    \        }\n        i=j;\n    }\n    std::vector<Id> first(vertices,none);\n \
    \   for(Id f=0;f<faces.size();++f)for(Id k=0;k<3;++k){\n        auto v=faces[f][k],\
    \ component=find(3*f+k);\n        if(first[v]==none)first[v]=component;\n    \
    \    else if(first[v]!=component)throw std::invalid_argument(\"disconnected vertex\
    \ fan\");\n    }\n    for(Id i=0;i<vertices;++i)if(next[i]!=none){\n        auto&\
    \ ring=out.boundary_loops.emplace_back();\n        auto j=i;\n        do{\n  \
    \          auto k=next[j];\n            if(k==none)throw std::invalid_argument(\"\
    open mesh boundary\");\n            ring.push_back(j);\n            next[j]=none;\n\
    \            j=k;\n        }while(j!=i);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n#line 5 \"tests/daily_mesh_and_incidence.cpp\"\n\n#line 8 \"tests/daily_mesh_and_incidence.cpp\"\
    \n#include <cassert>\n#include <cmath>\n#line 11 \"tests/daily_mesh_and_incidence.cpp\"\
    \n#include <map>\n#include <random>\n#line 17 \"tests/daily_mesh_and_incidence.cpp\"\
    \n\nusing namespace eez::daily;\nusing Id=std::size_t;\n\nstatic void mesh(std::mt19937&\
    \ rng){\n    for(int z=0;z<1800;++z){\n        const Id h=5+rng()%9,w=5+rng()%12;\n\
    \        const Id stride=w+1;\n        std::vector<std::array<Id,3>> p;\n    \
    \    auto id=[&](Id r,Id c){return r*stride+c;};\n        Id holes=0;\n      \
    \  for(Id i=0;i<h;++i)for(Id j=0;j<w;++j){\n            if(i!=0&&j!=0&&i+1!=h&&j+1!=w&&i%2==1&&j%2==1&&rng()%3==0){++holes;continue;}\n\
    \            auto a=id(i,j),b=id(i,j+1),c=id(i+1,j+1),d=id(i+1,j);\n         \
    \   if(rng()%2){p.push_back({a,b,c});p.push_back({a,c,d});}\n            else{p.push_back({a,b,d});p.push_back({b,c,d});}\n\
    \        }\n        std::shuffle(p.begin(),p.end(),rng);\n        for(auto& f:p)std::rotate(f.begin(),f.begin()+rng()%3,f.end());\n\
    \        bool flip=rng()%2;\n        if(flip)for(auto& f:p)std::swap(f[0],f[1]);\n\
    \        auto q=triangle_mesh_topology((h+1)*stride,p);\n        std::map<std::pair<Id,Id>,std::vector<std::pair<Id,Id>>>\
    \ incidence;\n        for(Id f=0;f<p.size();++f)for(Id k=0;k<3;++k){\n       \
    \     auto a=p[f][k],b=p[f][(k+1)%3];\n            incidence[std::minmax(a,b)].emplace_back(f,k);\n\
    \        }\n        assert(q.edges.size()==incidence.size());\n        Id edge=0;\n\
    \        std::set<std::pair<Id,Id>> expected;\n        for(const auto& [ab,sides]:incidence){\n\
    \            auto e=q.edges[edge++];\n            assert(e.first==ab.first&&e.second==ab.second);\n\
    \            auto [f,k]=sides[0];\n            assert(e.face0==f);\n         \
    \   if(sides.size()==2){\n                auto [g,l]=sides[1];\n             \
    \   assert(e.face1==g&&q.face_neighbors[f][k]==g&&q.face_neighbors[g][l]==f);\n\
    \            }else{\n                assert(e.face1==TriangleMeshTopology::none&&q.face_neighbors[f][k]==e.face1);\n\
    \                expected.emplace(p[f][k],p[f][(k+1)%3]);\n            }\n   \
    \     }\n        assert(q.boundary_loops.size()==holes+1);\n        std::set<std::pair<Id,Id>>\
    \ actual;\n        std::int64_t area=0;\n        for(const auto& r:q.boundary_loops)for(Id\
    \ i=0;i<r.size();++i){\n            auto u=r[i],v=r[(i+1)%r.size()];\n       \
    \     assert(actual.emplace(u,v).second);\n            area+=std::int64_t(u%stride)*std::int64_t(v/stride)-std::int64_t(u/stride)*std::int64_t(v%stride);\n\
    \        }\n        assert(actual==expected&&area==std::int64_t(2*(h*w-holes))*(flip?-1:1));\n\
    \    }\n    const std::vector<std::array<Id,3>> tetra{{0,2,1},{0,1,3},{0,3,2},{1,2,3}};\n\
    \    auto q=triangle_mesh_topology(4,tetra);\n    assert(q.edges.size()==6&&q.boundary_loops.empty());\n\
    \    // Two consistently oriented closed tetrahedra touch at vertex 0: bad vertex\
    \ link.\n    auto pinched=tetra;\n    for(auto f:tetra){\n        for(auto& v:f)if(v)v+=3;\n\
    \        pinched.push_back(f);\n    }\n    auto rejected=[](Id n,const std::vector<std::array<Id,3>>&\
    \ f){\n        try{(void)triangle_mesh_topology(n,f);return false;}\n        catch(const\
    \ std::invalid_argument&){return true;}\n    };\n    assert(rejected(7,pinched));\n\
    \    assert(rejected(4,{{0,1,2},{1,2,3}}));\n    assert(rejected(4,{{0,1,2},{2,1,0}}));\n\
    }\n\nstatic std::uint64_t arrangement_oracle(const std::vector<IntegerPlaneLine>&\
    \ raw){\n    std::vector<IntegerPlaneLine> p;\n    for(auto x:raw){\n        bool\
    \ same=false;\n        for(auto y:p) same|=x.a*y.b==x.b*y.a&&x.a*y.c==x.c*y.a&&x.b*y.c==x.c*y.b;\n\
    \        if(!same)p.push_back(x);\n    }\n    std::set<std::pair<long double,long\
    \ double>> points;\n    for(Id i=0;i<p.size();++i)for(Id j=0;j<i;++j){\n     \
    \   auto [a,b,c]=p[i];auto [r,s,t]=p[j];\n        auto d=a*s-b*r;\n        if(d)points.emplace(static_cast<long\
    \ double>(b*t-c*s)/d,\n                            static_cast<long double>(c*r-a*t)/d);\n\
    \    }\n    std::uint64_t n=1+p.size();\n    for(auto [x,y]:points){\n       \
    \ std::uint64_t k=0;\n        for(auto f:p)k+=std::abs(f.a*x+f.b*y+f.c)<=1e-12L;\n\
    \        assert(k>=2);n+=k-1;\n    }\n    return n;\n}\nstatic void arrangement(std::mt19937&\
    \ rng){\n    for(int z=0;z<4300;++z){\n        std::vector<IntegerPlaneLine> p;\n\
    \        std::size_t n=rng()%19;\n        while(p.size()<n){\n            int\
    \ a=int(rng()%13)-6,b=int(rng()%13)-6,c=int(rng()%13)-6;\n            if(a||b)p.push_back({a,b,c});\n\
    \        }\n        auto q=line_arrangement_regions(p);\n        assert(q.total==arrangement_oracle(p));\n\
    \        for(std::size_t i=n;i>0;--i){\n            auto before=q.total-q.added[i-1];\n\
    \            p.pop_back();\n            assert(before==arrangement_oracle(p));\n\
    \            q.total=before;\n        }\n    }\n    constexpr auto z=1'000'000'000;\n\
    \    const std::vector<IntegerPlaneLine> tall{{z,-z+1,-z},{z,-z+2,z},{-z,z-1,z},{0,1,-z}};\n\
    \    auto q=line_arrangement_regions(tall);\n    assert(q.total==7&&q.added[2]==0);\n\
    }\n\nstatic void islands(std::mt19937& rng){\n    for(int z=0;z<3400;++z){\n \
    \       int n=rng()%14,m=rng()%14;\n        std::vector<std::vector<bool>> a(n,std::vector<bool>(m));\n\
    \        int density=rng()%10;\n        for(auto& row:a)for(int j=0;j<m;++j)row[j]=int(rng()%10)<density;\n\
    \        auto r=grid_island_stats(a);\n        // Brute fixed-point reachability\
    \ on each cell's component.\n        std::set<int> visited;\n        Id next=0;\n\
    \        for(int i=0;i<n;++i)for(int j=0;j<m;++j){\n            if(!a[i][j]){assert(r.labels[i][j]==GridIslandStats::none);continue;}\n\
    \            if(visited.count(i*m+j))continue;\n            std::set<int> c{i*m+j};\n\
    \            while(true){\n                auto s=c;\n                for(auto\
    \ v:s){\n                    int x=v/m,y=v%m;\n                    for(auto [dx,dy]:{std::pair{-1,0},std::pair{1,0},std::pair{0,-1},std::pair{0,1}}){\n\
    \                        auto p=x+dx,q=y+dy;\n                        if(0<=p&&p<n&&0<=q&&q<m&&a[p][q])c.insert(p*m+q);\n\
    \                    }\n                }\n                if(s==c)break;\n  \
    \          }\n            Id top=n,left=m,bottom=0,right=0;\n            std::uint64_t\
    \ inner=0;\n            for(auto v:c){\n                Id x=v/m,y=v%m;\n    \
    \            assert(r.labels[x][y]==next);\n                top=std::min(top,x);left=std::min(left,y);\n\
    \                bottom=std::max(bottom,x+1);right=std::max(right,y+1);\n    \
    \            if(y+1<Id(m))inner+=c.count(v+1);\n                inner+=c.count(v+m);\n\
    \            }\n            assert(next<r.islands.size());\n            auto got=r.islands[next++];\n\
    \            assert(got.area==c.size()&&got.perimeter==4*c.size()-2*inner);\n\
    \            assert(got.top==top&&got.left==left&&got.bottom==bottom&&got.right==right);\n\
    \            visited.insert(c.begin(),c.end());\n        }\n        assert(r.islands.size()==next);\n\
    \    }\n}\nstatic void collinear(std::mt19937& rng){\n    for(int z=0;z<6000;++z){\n\
    \        std::vector<IntPoint> p(rng()%23);\n        for(auto& q:p)q={int(rng()%13)-6,z%7==0?0:int(rng()%13)-6};\n\
    \        Id best=0;\n        for(Id i=0;i<p.size();++i)for(Id j=0;j<p.size();++j){\n\
    \            Id n=0;\n            for(auto x:p)n+=p[i]==p[j]?x==p[i]:cross(p[i],p[j],x)==0;\n\
    \            best=std::max(best,n);\n        }\n        auto q=maximum_collinear_points(p);\n\
    \        assert(q.indices.size()==best&&std::is_sorted(q.indices.begin(),q.indices.end()));\n\
    \        if(q.line){\n            auto [i,j]=*q.line;\n            assert(p[i]!=p[j]);\n\
    \            for(auto k:q.indices)assert(cross(p[i],p[j],p[k])==0);\n        }else\
    \ if(!q.indices.empty())for(auto k:q.indices)assert(p[k]==p[q.indices.front()]);\n\
    \    }\n    constexpr std::int64_t l=1'000'000'000;\n    const std::vector<IntPoint>\
    \ p{{-l,l},{0,0},{l,-l},{l,l},{0,0}};\n    assert(maximum_collinear_points(p).indices.size()==4);\n\
    }\nint main(){\n    std::mt19937 rng(125295);\n    mesh(rng);arrangement(rng);islands(rng);collinear(rng);\n\
    }\n"
  code: "#include \"../daily/geometry/GridIslandStats.hpp\"\n#include \"../daily/geometry/LineArrangementRegions.hpp\"\
    \n#include \"../daily/geometry/MaximumCollinearPoints.hpp\"\n#include \"../daily/geometry/TriangleMeshTopology.hpp\"\
    \n\n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <cmath>\n\
    #include <cstdint>\n#include <map>\n#include <random>\n#include <set>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using Id=std::size_t;\n\nstatic void mesh(std::mt19937& rng){\n    for(int z=0;z<1800;++z){\n\
    \        const Id h=5+rng()%9,w=5+rng()%12;\n        const Id stride=w+1;\n  \
    \      std::vector<std::array<Id,3>> p;\n        auto id=[&](Id r,Id c){return\
    \ r*stride+c;};\n        Id holes=0;\n        for(Id i=0;i<h;++i)for(Id j=0;j<w;++j){\n\
    \            if(i!=0&&j!=0&&i+1!=h&&j+1!=w&&i%2==1&&j%2==1&&rng()%3==0){++holes;continue;}\n\
    \            auto a=id(i,j),b=id(i,j+1),c=id(i+1,j+1),d=id(i+1,j);\n         \
    \   if(rng()%2){p.push_back({a,b,c});p.push_back({a,c,d});}\n            else{p.push_back({a,b,d});p.push_back({b,c,d});}\n\
    \        }\n        std::shuffle(p.begin(),p.end(),rng);\n        for(auto& f:p)std::rotate(f.begin(),f.begin()+rng()%3,f.end());\n\
    \        bool flip=rng()%2;\n        if(flip)for(auto& f:p)std::swap(f[0],f[1]);\n\
    \        auto q=triangle_mesh_topology((h+1)*stride,p);\n        std::map<std::pair<Id,Id>,std::vector<std::pair<Id,Id>>>\
    \ incidence;\n        for(Id f=0;f<p.size();++f)for(Id k=0;k<3;++k){\n       \
    \     auto a=p[f][k],b=p[f][(k+1)%3];\n            incidence[std::minmax(a,b)].emplace_back(f,k);\n\
    \        }\n        assert(q.edges.size()==incidence.size());\n        Id edge=0;\n\
    \        std::set<std::pair<Id,Id>> expected;\n        for(const auto& [ab,sides]:incidence){\n\
    \            auto e=q.edges[edge++];\n            assert(e.first==ab.first&&e.second==ab.second);\n\
    \            auto [f,k]=sides[0];\n            assert(e.face0==f);\n         \
    \   if(sides.size()==2){\n                auto [g,l]=sides[1];\n             \
    \   assert(e.face1==g&&q.face_neighbors[f][k]==g&&q.face_neighbors[g][l]==f);\n\
    \            }else{\n                assert(e.face1==TriangleMeshTopology::none&&q.face_neighbors[f][k]==e.face1);\n\
    \                expected.emplace(p[f][k],p[f][(k+1)%3]);\n            }\n   \
    \     }\n        assert(q.boundary_loops.size()==holes+1);\n        std::set<std::pair<Id,Id>>\
    \ actual;\n        std::int64_t area=0;\n        for(const auto& r:q.boundary_loops)for(Id\
    \ i=0;i<r.size();++i){\n            auto u=r[i],v=r[(i+1)%r.size()];\n       \
    \     assert(actual.emplace(u,v).second);\n            area+=std::int64_t(u%stride)*std::int64_t(v/stride)-std::int64_t(u/stride)*std::int64_t(v%stride);\n\
    \        }\n        assert(actual==expected&&area==std::int64_t(2*(h*w-holes))*(flip?-1:1));\n\
    \    }\n    const std::vector<std::array<Id,3>> tetra{{0,2,1},{0,1,3},{0,3,2},{1,2,3}};\n\
    \    auto q=triangle_mesh_topology(4,tetra);\n    assert(q.edges.size()==6&&q.boundary_loops.empty());\n\
    \    // Two consistently oriented closed tetrahedra touch at vertex 0: bad vertex\
    \ link.\n    auto pinched=tetra;\n    for(auto f:tetra){\n        for(auto& v:f)if(v)v+=3;\n\
    \        pinched.push_back(f);\n    }\n    auto rejected=[](Id n,const std::vector<std::array<Id,3>>&\
    \ f){\n        try{(void)triangle_mesh_topology(n,f);return false;}\n        catch(const\
    \ std::invalid_argument&){return true;}\n    };\n    assert(rejected(7,pinched));\n\
    \    assert(rejected(4,{{0,1,2},{1,2,3}}));\n    assert(rejected(4,{{0,1,2},{2,1,0}}));\n\
    }\n\nstatic std::uint64_t arrangement_oracle(const std::vector<IntegerPlaneLine>&\
    \ raw){\n    std::vector<IntegerPlaneLine> p;\n    for(auto x:raw){\n        bool\
    \ same=false;\n        for(auto y:p) same|=x.a*y.b==x.b*y.a&&x.a*y.c==x.c*y.a&&x.b*y.c==x.c*y.b;\n\
    \        if(!same)p.push_back(x);\n    }\n    std::set<std::pair<long double,long\
    \ double>> points;\n    for(Id i=0;i<p.size();++i)for(Id j=0;j<i;++j){\n     \
    \   auto [a,b,c]=p[i];auto [r,s,t]=p[j];\n        auto d=a*s-b*r;\n        if(d)points.emplace(static_cast<long\
    \ double>(b*t-c*s)/d,\n                            static_cast<long double>(c*r-a*t)/d);\n\
    \    }\n    std::uint64_t n=1+p.size();\n    for(auto [x,y]:points){\n       \
    \ std::uint64_t k=0;\n        for(auto f:p)k+=std::abs(f.a*x+f.b*y+f.c)<=1e-12L;\n\
    \        assert(k>=2);n+=k-1;\n    }\n    return n;\n}\nstatic void arrangement(std::mt19937&\
    \ rng){\n    for(int z=0;z<4300;++z){\n        std::vector<IntegerPlaneLine> p;\n\
    \        std::size_t n=rng()%19;\n        while(p.size()<n){\n            int\
    \ a=int(rng()%13)-6,b=int(rng()%13)-6,c=int(rng()%13)-6;\n            if(a||b)p.push_back({a,b,c});\n\
    \        }\n        auto q=line_arrangement_regions(p);\n        assert(q.total==arrangement_oracle(p));\n\
    \        for(std::size_t i=n;i>0;--i){\n            auto before=q.total-q.added[i-1];\n\
    \            p.pop_back();\n            assert(before==arrangement_oracle(p));\n\
    \            q.total=before;\n        }\n    }\n    constexpr auto z=1'000'000'000;\n\
    \    const std::vector<IntegerPlaneLine> tall{{z,-z+1,-z},{z,-z+2,z},{-z,z-1,z},{0,1,-z}};\n\
    \    auto q=line_arrangement_regions(tall);\n    assert(q.total==7&&q.added[2]==0);\n\
    }\n\nstatic void islands(std::mt19937& rng){\n    for(int z=0;z<3400;++z){\n \
    \       int n=rng()%14,m=rng()%14;\n        std::vector<std::vector<bool>> a(n,std::vector<bool>(m));\n\
    \        int density=rng()%10;\n        for(auto& row:a)for(int j=0;j<m;++j)row[j]=int(rng()%10)<density;\n\
    \        auto r=grid_island_stats(a);\n        // Brute fixed-point reachability\
    \ on each cell's component.\n        std::set<int> visited;\n        Id next=0;\n\
    \        for(int i=0;i<n;++i)for(int j=0;j<m;++j){\n            if(!a[i][j]){assert(r.labels[i][j]==GridIslandStats::none);continue;}\n\
    \            if(visited.count(i*m+j))continue;\n            std::set<int> c{i*m+j};\n\
    \            while(true){\n                auto s=c;\n                for(auto\
    \ v:s){\n                    int x=v/m,y=v%m;\n                    for(auto [dx,dy]:{std::pair{-1,0},std::pair{1,0},std::pair{0,-1},std::pair{0,1}}){\n\
    \                        auto p=x+dx,q=y+dy;\n                        if(0<=p&&p<n&&0<=q&&q<m&&a[p][q])c.insert(p*m+q);\n\
    \                    }\n                }\n                if(s==c)break;\n  \
    \          }\n            Id top=n,left=m,bottom=0,right=0;\n            std::uint64_t\
    \ inner=0;\n            for(auto v:c){\n                Id x=v/m,y=v%m;\n    \
    \            assert(r.labels[x][y]==next);\n                top=std::min(top,x);left=std::min(left,y);\n\
    \                bottom=std::max(bottom,x+1);right=std::max(right,y+1);\n    \
    \            if(y+1<Id(m))inner+=c.count(v+1);\n                inner+=c.count(v+m);\n\
    \            }\n            assert(next<r.islands.size());\n            auto got=r.islands[next++];\n\
    \            assert(got.area==c.size()&&got.perimeter==4*c.size()-2*inner);\n\
    \            assert(got.top==top&&got.left==left&&got.bottom==bottom&&got.right==right);\n\
    \            visited.insert(c.begin(),c.end());\n        }\n        assert(r.islands.size()==next);\n\
    \    }\n}\nstatic void collinear(std::mt19937& rng){\n    for(int z=0;z<6000;++z){\n\
    \        std::vector<IntPoint> p(rng()%23);\n        for(auto& q:p)q={int(rng()%13)-6,z%7==0?0:int(rng()%13)-6};\n\
    \        Id best=0;\n        for(Id i=0;i<p.size();++i)for(Id j=0;j<p.size();++j){\n\
    \            Id n=0;\n            for(auto x:p)n+=p[i]==p[j]?x==p[i]:cross(p[i],p[j],x)==0;\n\
    \            best=std::max(best,n);\n        }\n        auto q=maximum_collinear_points(p);\n\
    \        assert(q.indices.size()==best&&std::is_sorted(q.indices.begin(),q.indices.end()));\n\
    \        if(q.line){\n            auto [i,j]=*q.line;\n            assert(p[i]!=p[j]);\n\
    \            for(auto k:q.indices)assert(cross(p[i],p[j],p[k])==0);\n        }else\
    \ if(!q.indices.empty())for(auto k:q.indices)assert(p[k]==p[q.indices.front()]);\n\
    \    }\n    constexpr std::int64_t l=1'000'000'000;\n    const std::vector<IntPoint>\
    \ p{{-l,l},{0,0},{l,-l},{l,l},{0,0}};\n    assert(maximum_collinear_points(p).indices.size()==4);\n\
    }\nint main(){\n    std::mt19937 rng(125295);\n    mesh(rng);arrangement(rng);islands(rng);collinear(rng);\n\
    }\n"
  dependsOn:
  - daily/geometry/GridIslandStats.hpp
  - daily/geometry/LineArrangementRegions.hpp
  - daily/geometry/MaximumCollinearPoints.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/TriangleMeshTopology.hpp
  isVerificationFile: false
  path: tests/daily_mesh_and_incidence.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_mesh_and_incidence.cpp
layout: document
redirect_from:
- /library/tests/daily_mesh_and_incidence.cpp
- /library/tests/daily_mesh_and_incidence.cpp.html
title: tests/daily_mesh_and_incidence.cpp
---
