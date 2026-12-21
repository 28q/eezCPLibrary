#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/RectilinearObstaclePath.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/RectilinearObstaclePath.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct RectilinearObstacle { IntPoint low, high; };
struct RectilinearObstaclePath {
    std::uint64_t length;
    std::vector<IntPoint> points;
};

// The interior of each rectangle is forbidden; its boundary is not.
inline std::optional<RectilinearObstaclePath>
shortest_rectilinear_obstacle_path(IntPoint start, IntPoint goal,
                                  std::span<const RectilinearObstacle> obstacles,
                                  std::size_t cell_budget=2000000) {
    using Id=std::size_t;
    using U=std::uint64_t;
    using I=std::int64_t;
    using Parent=std::int32_t;
    constexpr auto parent_max=std::numeric_limits<Parent>::max();
    const auto validate=[](IntPoint p) {
        constexpr I limit=1000000000;
        if (p.x < -limit || p.x > limit || p.y < -limit || p.y > limit)
            throw std::invalid_argument("rectilinear obstacle path coordinate outside [-1e9,1e9]");
    };
    validate(start);
    validate(goal);
    if (obstacles.size()>Id(parent_max)) throw std::length_error("too many rectilinear obstacles");
    const auto real=[](RectilinearObstacle r) {return r.low.x<r.high.x && r.low.y<r.high.y;};
    std::vector<I> xs{start.x,goal.x}, ys{start.y,goal.y};
    for (const auto r : obstacles) {
        validate(r.low);
        validate(r.high);
        if (r.low.x>r.high.x || r.low.y>r.high.y)
            throw std::invalid_argument("reversed rectilinear obstacle bounds");
        if (!real(r)) continue;
        xs.push_back(r.low.x); xs.push_back(r.high.x);
        ys.push_back(r.low.y); ys.push_back(r.high.y);
    }
    const auto unique=[](auto& a) {
        std::sort(a.begin(),a.end());
        a.erase(std::unique(a.begin(),a.end()),a.end());
    };
    unique(xs); unique(ys);
    const Id w=xs.size(), h=ys.size();
    constexpr Id cap=Id(parent_max);
    if (w>cap/2+1 || h>cap/2+1)
        throw std::length_error("rectilinear obstacle compressed dimensions");
    const Id width=2*w-1,height=2*h-1;
    if (width>std::min(cell_budget,cap)/height)
        throw std::length_error("rectilinear obstacle cell budget exceeded");
    std::vector<Parent> blocked(width*height);
    const auto x_id=[&](I x) {return Id(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin());};
    const auto y_id=[&](I y) {return Id(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());};
    const auto cell=[&](Id x,Id y)->Parent& {return blocked[x*height+y];};

    for (const auto r : obstacles) if (real(r)) {
        const Id a=2*x_id(r.low.x)+1, b=2*x_id(r.high.x);
        const Id c=2*y_id(r.low.y)+1, d=2*y_id(r.high.y);
        ++cell(a,c); --cell(a,d); --cell(b,c); ++cell(b,d);
    }
    for (Id x=0;x<width;++x)
        for (Id y=0;y<height;++y)
            cell(x,y)=static_cast<Parent>(I(cell(x,y))+(x ? cell(x-1,y) : 0)
                +(y ? cell(x,y-1) : 0)-(x && y ? cell(x-1,y-1) : 0));

    const Id sx=x_id(start.x), sy=y_id(start.y), gx=x_id(goal.x), gy=y_id(goal.y);
    if (cell(2*sx,2*sy) || cell(2*gx,2*gy)) return std::nullopt;
    const Id source=sx*h+sy, target=gx*h+gy;
    constexpr auto inf=std::numeric_limits<U>::max();
    std::vector<U> dist(w*h,inf);
    std::vector<Parent> parent(w*h,-1);
    using Entry=std::pair<U,Id>;
    std::priority_queue<Entry,std::vector<Entry>,std::greater<>> queue;
    dist[source]=0;
    queue.emplace(0,source);
    while (!queue.empty()) {
        const auto [d,v]=queue.top();
        queue.pop();
        if (d!=dist[v]) continue;
        if (v==target) break;
        const Id x=v/h,y=v%h;
        const auto relax=[&](Id nx,Id ny,U len) {
            if (cell(nx+x,ny+y) || cell(2*nx,2*ny)) return;
            const Id u=nx*h+ny;
            if (d+len<dist[u]) {
                dist[u]=d+len;
                parent[u]=static_cast<Parent>(v);
                queue.emplace(dist[u],u);
            }
        };
        if (x) relax(x-1,y,xs[x]-xs[x-1]);
        if (x+1<w) relax(x+1,y,xs[x+1]-xs[x]);
        if (y) relax(x,y-1,ys[y]-ys[y-1]);
        if (y+1<h) relax(x,y+1,ys[y+1]-ys[y]);
    }
    if (dist[target]==inf) return std::nullopt;
    RectilinearObstaclePath out{dist[target],{}};
    for (Id v=target;;v=static_cast<Id>(parent[v])) {
        const IntPoint p{xs[v/h],ys[v%h]};
        auto& path=out.points;
        const auto n=path.size();
        if (n>=2 && ((path[n-2].x==path.back().x && path.back().x==p.x) ||
                     (path[n-2].y==path.back().y && path.back().y==p.y)))
            path.back()=p;
        else path.push_back(p);
        if (v==source) break;
    }
    std::reverse(out.points.begin(),out.points.end());
    return out;
}

} // namespace eez::daily
