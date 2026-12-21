---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/RectilinearObstaclePath.hpp
    title: "\u77E9\u5F62\u969C\u5BB3\u7269\u3092\u907F\u3051\u308B\u76F4\u4EA4\u6700\
      \u77ED\u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/RectilinearObstaclePath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/RectilinearObstaclePath.hpp.html\n\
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
    #line 5 \"daily/geometry/RectilinearObstaclePath.hpp\"\n#include <cstddef>\n#line\
    \ 7 \"daily/geometry/RectilinearObstaclePath.hpp\"\n#include <functional>\n#include\
    \ <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct RectilinearObstacle\
    \ { IntPoint low, high; };\nstruct RectilinearObstaclePath {\n    std::uint64_t\
    \ length;\n    std::vector<IntPoint> points;\n};\n\n// The interior of each rectangle\
    \ is forbidden; its boundary is not.\ninline std::optional<RectilinearObstaclePath>\n\
    shortest_rectilinear_obstacle_path(IntPoint start, IntPoint goal,\n          \
    \                        std::span<const RectilinearObstacle> obstacles,\n   \
    \                               std::size_t cell_budget=2000000) {\n    using\
    \ Id=std::size_t;\n    using U=std::uint64_t;\n    using I=std::int64_t;\n   \
    \ using Parent=std::int32_t;\n    constexpr auto parent_max=std::numeric_limits<Parent>::max();\n\
    \    const auto validate=[](IntPoint p) {\n        constexpr I limit=1000000000;\n\
    \        if (p.x < -limit || p.x > limit || p.y < -limit || p.y > limit)\n   \
    \         throw std::invalid_argument(\"rectilinear obstacle path coordinate outside\
    \ [-1e9,1e9]\");\n    };\n    validate(start);\n    validate(goal);\n    if (obstacles.size()>Id(parent_max))\
    \ throw std::length_error(\"too many rectilinear obstacles\");\n    const auto\
    \ real=[](RectilinearObstacle r) {return r.low.x<r.high.x && r.low.y<r.high.y;};\n\
    \    std::vector<I> xs{start.x,goal.x}, ys{start.y,goal.y};\n    for (const auto\
    \ r : obstacles) {\n        validate(r.low);\n        validate(r.high);\n    \
    \    if (r.low.x>r.high.x || r.low.y>r.high.y)\n            throw std::invalid_argument(\"\
    reversed rectilinear obstacle bounds\");\n        if (!real(r)) continue;\n  \
    \      xs.push_back(r.low.x); xs.push_back(r.high.x);\n        ys.push_back(r.low.y);\
    \ ys.push_back(r.high.y);\n    }\n    const auto unique=[](auto& a) {\n      \
    \  std::sort(a.begin(),a.end());\n        a.erase(std::unique(a.begin(),a.end()),a.end());\n\
    \    };\n    unique(xs); unique(ys);\n    const Id w=xs.size(), h=ys.size();\n\
    \    constexpr Id cap=Id(parent_max);\n    if (w>cap/2+1 || h>cap/2+1)\n     \
    \   throw std::length_error(\"rectilinear obstacle compressed dimensions\");\n\
    \    const Id width=2*w-1,height=2*h-1;\n    if (width>std::min(cell_budget,cap)/height)\n\
    \        throw std::length_error(\"rectilinear obstacle cell budget exceeded\"\
    );\n    std::vector<Parent> blocked(width*height);\n    const auto x_id=[&](I\
    \ x) {return Id(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin());};\n    const\
    \ auto y_id=[&](I y) {return Id(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());};\n\
    \    const auto cell=[&](Id x,Id y)->Parent& {return blocked[x*height+y];};\n\n\
    \    for (const auto r : obstacles) if (real(r)) {\n        const Id a=2*x_id(r.low.x)+1,\
    \ b=2*x_id(r.high.x);\n        const Id c=2*y_id(r.low.y)+1, d=2*y_id(r.high.y);\n\
    \        ++cell(a,c); --cell(a,d); --cell(b,c); ++cell(b,d);\n    }\n    for (Id\
    \ x=0;x<width;++x)\n        for (Id y=0;y<height;++y)\n            cell(x,y)=static_cast<Parent>(I(cell(x,y))+(x\
    \ ? cell(x-1,y) : 0)\n                +(y ? cell(x,y-1) : 0)-(x && y ? cell(x-1,y-1)\
    \ : 0));\n\n    const Id sx=x_id(start.x), sy=y_id(start.y), gx=x_id(goal.x),\
    \ gy=y_id(goal.y);\n    if (cell(2*sx,2*sy) || cell(2*gx,2*gy)) return std::nullopt;\n\
    \    const Id source=sx*h+sy, target=gx*h+gy;\n    constexpr auto inf=std::numeric_limits<U>::max();\n\
    \    std::vector<U> dist(w*h,inf);\n    std::vector<Parent> parent(w*h,-1);\n\
    \    using Entry=std::pair<U,Id>;\n    std::priority_queue<Entry,std::vector<Entry>,std::greater<>>\
    \ queue;\n    dist[source]=0;\n    queue.emplace(0,source);\n    while (!queue.empty())\
    \ {\n        const auto [d,v]=queue.top();\n        queue.pop();\n        if (d!=dist[v])\
    \ continue;\n        if (v==target) break;\n        const Id x=v/h,y=v%h;\n  \
    \      const auto relax=[&](Id nx,Id ny,U len) {\n            if (cell(nx+x,ny+y)\
    \ || cell(2*nx,2*ny)) return;\n            const Id u=nx*h+ny;\n            if\
    \ (d+len<dist[u]) {\n                dist[u]=d+len;\n                parent[u]=static_cast<Parent>(v);\n\
    \                queue.emplace(dist[u],u);\n            }\n        };\n      \
    \  if (x) relax(x-1,y,xs[x]-xs[x-1]);\n        if (x+1<w) relax(x+1,y,xs[x+1]-xs[x]);\n\
    \        if (y) relax(x,y-1,ys[y]-ys[y-1]);\n        if (y+1<h) relax(x,y+1,ys[y+1]-ys[y]);\n\
    \    }\n    if (dist[target]==inf) return std::nullopt;\n    RectilinearObstaclePath\
    \ out{dist[target],{}};\n    for (Id v=target;;v=static_cast<Id>(parent[v])) {\n\
    \        const IntPoint p{xs[v/h],ys[v%h]};\n        auto& path=out.points;\n\
    \        const auto n=path.size();\n        if (n>=2 && ((path[n-2].x==path.back().x\
    \ && path.back().x==p.x) ||\n                     (path[n-2].y==path.back().y\
    \ && path.back().y==p.y)))\n            path.back()=p;\n        else path.push_back(p);\n\
    \        if (v==source) break;\n    }\n    std::reverse(out.points.begin(),out.points.end());\n\
    \    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_rectilinear_obstacle_path.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\n\
    using Walls=std::vector<RectilinearObstacle>;\nusing U=std::uint64_t;\n\nstatic\
    \ bool blocked(const Walls& walls,IntPoint doubled) {\n    for (const auto a:walls)\n\
    \        if (2*a.low.x<doubled.x && doubled.x<2*a.high.x &&\n            2*a.low.y<doubled.y\
    \ && doubled.y<2*a.high.y) return true;\n    return false;\n}\n\nstatic std::optional<U>\
    \ oracle(IntPoint start,IntPoint goal,const Walls& walls) {\n    constexpr int\
    \ k=9,n=2*k+1;\n    const auto id=[](IntPoint p){return (p.x+k)*n+p.y+k;};\n \
    \   if (blocked(walls,{2*start.x,2*start.y}) || blocked(walls,{2*goal.x,2*goal.y}))\
    \ return std::nullopt;\n    std::array<int,n*n> d;\n    d.fill(-1);\n    d[id(start)]=0;\n\
    \    std::vector<IntPoint> queue{start};\n    constexpr IntPoint offs[]{ {1,0},{-1,0},{0,1},{0,-1}\
    \ };\n    for (std::size_t i=0;i<queue.size();++i) {\n        const auto v=queue[i];\n\
    \        if (v==goal) return d[id(v)];\n        for (const auto a:offs) {\n  \
    \          const IntPoint p{v.x+a.x,v.y+a.y};\n            if (p.x < -k || p.x\
    \ > k || p.y < -k || p.y > k) continue;\n            if (d[id(p)]>=0 || blocked(walls,{p.x+v.x,p.y+v.y})\
    \ ||\n                blocked(walls,{2*p.x,2*p.y})) continue;\n            d[id(p)]=d[id(v)]+1;\n\
    \            queue.push_back(p);\n        }\n    }\n    return std::nullopt;\n\
    }\n\nstatic void verify(IntPoint a,IntPoint b,const Walls& w,std::optional<U>\
    \ expected) {\n    const auto v=shortest_rectilinear_obstacle_path(a,b,w);\n \
    \   assert(v.has_value()==expected.has_value());\n    if (!v) return;\n    const\
    \ auto& p=v->points;\n    assert(!p.empty() && p.front()==a && p.back()==b &&\
    \ v->length==expected);\n    U sum=0;\n    for (const auto c:p) assert(!blocked(w,{2*c.x,2*c.y}));\n\
    \    for (std::size_t i=1;i<p.size();++i) {\n        const auto l=p[i-1],r=p[i];\n\
    \        assert((l.x==r.x)!=(l.y==r.y));\n        sum+=std::max(l.x,r.x)-std::min(l.x,r.x)+std::max(l.y,r.y)-std::min(l.y,r.y);\n\
    \        for (const auto box:w) {\n            if (l.y==r.y && box.low.y<l.y &&\
    \ l.y<box.high.y)\n                assert(std::max(std::min(l.x,r.x),box.low.x)>=std::min(std::max(l.x,r.x),box.high.x));\n\
    \            if (l.x==r.x && box.low.x<l.x && l.x<box.high.x)\n              \
    \  assert(std::max(std::min(l.y,r.y),box.low.y)>=std::min(std::max(l.y,r.y),box.high.y));\n\
    \        }\n        if (i>=2) assert((p[i-2].x==l.x)!=(l.x==r.x));\n    }\n  \
    \  assert(sum==v->length);\n}\n\nint main() {\n    verify({0,0},{0,0},{},0);\n\
    \    verify({0,0},{5,6},{},11);\n    verify({0,0},{4,0},{ { {1,-1},{3,1} } },6);\n\
    \    verify({0,0},{4,0},{ { {1,-1},{3,0} }, { {1,0},{3,1} } },4);\n    verify({2,0},{2,0},{\
    \ { {1,-1},{3,1} } },std::nullopt);\n    const Walls closed{ { {-3,-3},{3,-1}\
    \ }, { {-3,1},{3,3} },\n                        { {-3,-2},{-1,2} }, { {1,-2},{3,2}\
    \ } };\n    verify({0,0},{4,0},closed,std::nullopt);\n    verify({-1000000000,0},{1000000000,0},\n\
    \        { { {-1000000000,-1000000000},{1000000000,1000000000} } },4000000000ULL);\n\
    \n    std::mt19937 rng(58042);\n    for (int t=0;t<15700;++t) {\n        const\
    \ auto rand=[](auto& g) -> IntPoint {return {int(g()%13)-6,int(g()%13)-6};};\n\
    \        Walls w(rng()%14);\n        for (auto& r:w) {\n            const auto\
    \ p=rand(rng),q=rand(rng);\n            r={ {std::min(p.x,q.x),std::min(p.y,q.y)},\
    \ {std::max(p.x,q.x),std::max(p.y,q.y)} };\n        }\n        const auto a=rand(rng),b=rand(rng);\n\
    \        verify(a,b,w,oracle(a,b,w));\n    }\n    bool caught=false;\n    try\
    \ { (void)shortest_rectilinear_obstacle_path({0,0},{3,4},{},8); }\n    catch (const\
    \ std::length_error&) { caught=true; }\n    assert(caught);\n    caught=false;\n\
    \    try { (void)shortest_rectilinear_obstacle_path({0,0},{3,4},Walls{ { {1,1},{0,2}\
    \ } }); }\n    catch (const std::invalid_argument&) { caught=true; }\n    assert(caught);\n\
    \    Walls copies(125000, { {1,-1},{3,1} });\n    verify({0,0},{4,0},copies,6);\n\
    }\n"
  code: "#include \"../daily/geometry/RectilinearObstaclePath.hpp\"\n#include <array>\n\
    #include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing Walls=std::vector<RectilinearObstacle>;\n\
    using U=std::uint64_t;\n\nstatic bool blocked(const Walls& walls,IntPoint doubled)\
    \ {\n    for (const auto a:walls)\n        if (2*a.low.x<doubled.x && doubled.x<2*a.high.x\
    \ &&\n            2*a.low.y<doubled.y && doubled.y<2*a.high.y) return true;\n\
    \    return false;\n}\n\nstatic std::optional<U> oracle(IntPoint start,IntPoint\
    \ goal,const Walls& walls) {\n    constexpr int k=9,n=2*k+1;\n    const auto id=[](IntPoint\
    \ p){return (p.x+k)*n+p.y+k;};\n    if (blocked(walls,{2*start.x,2*start.y}) ||\
    \ blocked(walls,{2*goal.x,2*goal.y})) return std::nullopt;\n    std::array<int,n*n>\
    \ d;\n    d.fill(-1);\n    d[id(start)]=0;\n    std::vector<IntPoint> queue{start};\n\
    \    constexpr IntPoint offs[]{ {1,0},{-1,0},{0,1},{0,-1} };\n    for (std::size_t\
    \ i=0;i<queue.size();++i) {\n        const auto v=queue[i];\n        if (v==goal)\
    \ return d[id(v)];\n        for (const auto a:offs) {\n            const IntPoint\
    \ p{v.x+a.x,v.y+a.y};\n            if (p.x < -k || p.x > k || p.y < -k || p.y\
    \ > k) continue;\n            if (d[id(p)]>=0 || blocked(walls,{p.x+v.x,p.y+v.y})\
    \ ||\n                blocked(walls,{2*p.x,2*p.y})) continue;\n            d[id(p)]=d[id(v)]+1;\n\
    \            queue.push_back(p);\n        }\n    }\n    return std::nullopt;\n\
    }\n\nstatic void verify(IntPoint a,IntPoint b,const Walls& w,std::optional<U>\
    \ expected) {\n    const auto v=shortest_rectilinear_obstacle_path(a,b,w);\n \
    \   assert(v.has_value()==expected.has_value());\n    if (!v) return;\n    const\
    \ auto& p=v->points;\n    assert(!p.empty() && p.front()==a && p.back()==b &&\
    \ v->length==expected);\n    U sum=0;\n    for (const auto c:p) assert(!blocked(w,{2*c.x,2*c.y}));\n\
    \    for (std::size_t i=1;i<p.size();++i) {\n        const auto l=p[i-1],r=p[i];\n\
    \        assert((l.x==r.x)!=(l.y==r.y));\n        sum+=std::max(l.x,r.x)-std::min(l.x,r.x)+std::max(l.y,r.y)-std::min(l.y,r.y);\n\
    \        for (const auto box:w) {\n            if (l.y==r.y && box.low.y<l.y &&\
    \ l.y<box.high.y)\n                assert(std::max(std::min(l.x,r.x),box.low.x)>=std::min(std::max(l.x,r.x),box.high.x));\n\
    \            if (l.x==r.x && box.low.x<l.x && l.x<box.high.x)\n              \
    \  assert(std::max(std::min(l.y,r.y),box.low.y)>=std::min(std::max(l.y,r.y),box.high.y));\n\
    \        }\n        if (i>=2) assert((p[i-2].x==l.x)!=(l.x==r.x));\n    }\n  \
    \  assert(sum==v->length);\n}\n\nint main() {\n    verify({0,0},{0,0},{},0);\n\
    \    verify({0,0},{5,6},{},11);\n    verify({0,0},{4,0},{ { {1,-1},{3,1} } },6);\n\
    \    verify({0,0},{4,0},{ { {1,-1},{3,0} }, { {1,0},{3,1} } },4);\n    verify({2,0},{2,0},{\
    \ { {1,-1},{3,1} } },std::nullopt);\n    const Walls closed{ { {-3,-3},{3,-1}\
    \ }, { {-3,1},{3,3} },\n                        { {-3,-2},{-1,2} }, { {1,-2},{3,2}\
    \ } };\n    verify({0,0},{4,0},closed,std::nullopt);\n    verify({-1000000000,0},{1000000000,0},\n\
    \        { { {-1000000000,-1000000000},{1000000000,1000000000} } },4000000000ULL);\n\
    \n    std::mt19937 rng(58042);\n    for (int t=0;t<15700;++t) {\n        const\
    \ auto rand=[](auto& g) -> IntPoint {return {int(g()%13)-6,int(g()%13)-6};};\n\
    \        Walls w(rng()%14);\n        for (auto& r:w) {\n            const auto\
    \ p=rand(rng),q=rand(rng);\n            r={ {std::min(p.x,q.x),std::min(p.y,q.y)},\
    \ {std::max(p.x,q.x),std::max(p.y,q.y)} };\n        }\n        const auto a=rand(rng),b=rand(rng);\n\
    \        verify(a,b,w,oracle(a,b,w));\n    }\n    bool caught=false;\n    try\
    \ { (void)shortest_rectilinear_obstacle_path({0,0},{3,4},{},8); }\n    catch (const\
    \ std::length_error&) { caught=true; }\n    assert(caught);\n    caught=false;\n\
    \    try { (void)shortest_rectilinear_obstacle_path({0,0},{3,4},Walls{ { {1,1},{0,2}\
    \ } }); }\n    catch (const std::invalid_argument&) { caught=true; }\n    assert(caught);\n\
    \    Walls copies(125000, { {1,-1},{3,1} });\n    verify({0,0},{4,0},copies,6);\n\
    }\n"
  dependsOn:
  - daily/geometry/RectilinearObstaclePath.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_rectilinear_obstacle_path.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_rectilinear_obstacle_path.cpp
layout: document
redirect_from:
- /library/tests/daily_rectilinear_obstacle_path.cpp
- /library/tests/daily_rectilinear_obstacle_path.cpp.html
title: tests/daily_rectilinear_obstacle_path.cpp
---
