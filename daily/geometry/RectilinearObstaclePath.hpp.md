---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rectilinear_obstacle_path.cpp
    title: tests/daily_rectilinear_obstacle_path.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/RectilinearObstaclePath.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectilinearObstaclePath.hpp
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
    \    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectilinearObstaclePath.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/RectilinearObstaclePath.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <functional>\n#include <limits>\n#include <optional>\n#include\
    \ <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct RectilinearObstacle { IntPoint\
    \ low, high; };\nstruct RectilinearObstaclePath {\n    std::uint64_t length;\n\
    \    std::vector<IntPoint> points;\n};\n\n// The interior of each rectangle is\
    \ forbidden; its boundary is not.\ninline std::optional<RectilinearObstaclePath>\n\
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
    \    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/RectilinearObstaclePath.hpp
  requiredBy:
  - tests/daily_rectilinear_obstacle_path.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/RectilinearObstaclePath.hpp
layout: document
title: "\u77E9\u5F62\u969C\u5BB3\u7269\u3092\u907F\u3051\u308B\u76F4\u4EA4\u6700\u77ED\
  \u8DEF"
---

## 問題

整数座標の始点・終点と軸平行な矩形障害物に対して、矩形の内部を通らない水平・垂直の最短折れ線を求める。
各矩形の境界は通れるが、ほかの矩形の内部に入る部分は通れない。

## API

- `eez::daily::shortest_rectilinear_obstacle_path(start,goal,obstacles,cell_budget=2000000)`。
- 障害物は `RectilinearObstacle{low,high}` の列で、各座標の下限・上限を渡す。重なりを許し、幅0または高さ0の矩形は無視する。
- 解があれば `RectilinearObstaclePath{length,points}` を返す。`length` は `uint64_t` の正確な長さ、`points` は始点から終点までの座標列で、一直線の途中の頂点は省く。
  有効な始点と終点が同じなら、長さ0でその点だけを返す。始点や終点が障害物内部、または到達不能なら `nullopt`。
- 各座標は $[-10^9,10^9]$。範囲外または上下限が逆なら `invalid_argument`。予算は圧縮後の格子点数 $XY$ ではなく、格子辺の中点などを含む $S=(2X-1)(2Y-1)$ に適用する。
  $S$ が予算を超えるか、圧縮格子の大きさ・障害物数のいずれかが `INT32_MAX` を超えると `length_error`。

~~~cpp
#include "daily/geometry/RectilinearObstaclePath.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const RectilinearObstacle walls[]{ { {1,-1}, {3,1} } };
    const auto path = shortest_rectilinear_obstacle_path({0,0},{4,0},walls);
    assert(path && path->length == 6);
}
~~~

## 計算量

障害物の辺と両端点の座標に経路の折れ点を寄せても、最短長は増えない。
圧縮した格子の点・辺の中央に対し、矩形の内部を2次元差分でまとめて禁止し、Dijkstra 法で最短路を求める。

障害物数 $R$、圧縮座標数 $X,Y$、$S=(2X-1)(2Y-1)$ として時間 $O((R+S)\log(R+S))$、領域 $O(R+S)$。

$R+S$ が $1$ 以下なら定数時間。
