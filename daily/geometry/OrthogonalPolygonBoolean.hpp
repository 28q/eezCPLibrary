#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/OrthogonalPolygonBoolean.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalPolygonBoolean.hpp.html
#include "GridRegionBoundary.hpp"
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

enum class OrthogonalBoolean : unsigned {
    intersection=8, combine=14, difference=2, reverse_difference=4, symmetric_difference=6
};
struct OrthogonalBooleanResult {
    std::uint64_t area=0,perimeter=0;
    std::vector<std::vector<IntPoint>> contours;
};

// Even/odd fill for each polygon set. Output is regularized: isolated edges/points are omitted.
inline OrthogonalBooleanResult orthogonal_polygon_boolean(
    std::span<const std::vector<IntPoint>> a,std::span<const std::vector<IntPoint>> b,
    OrthogonalBoolean operation,std::size_t cell_budget=2'000'000){
    using I=std::int64_t;
    using U=std::uint64_t;
    const auto mask=static_cast<unsigned>(operation);
    if(mask>15||(mask&1))throw std::invalid_argument("unbounded orthogonal boolean operation");
    struct Vertical{I x,lo,hi;unsigned bit;};
    std::vector<I> xs,ys;
    std::vector<Vertical> edges;
    const auto read=[&](auto rings,unsigned bit){
        for(const auto& ring:rings){
            if(ring.empty())continue;
            if(ring.size()<4)throw std::invalid_argument("short orthogonal ring");
            auto prev=ring.back();
            for(auto p:ring){
                if((p.x==prev.x)==(p.y==prev.y))throw std::invalid_argument("invalid orthogonal edge");
                xs.push_back(p.x);ys.push_back(p.y);
                if(p.x==prev.x)edges.push_back({p.x,std::min(p.y,prev.y),std::max(p.y,prev.y),bit});
                prev=p;
            }
        }
    };
    read(a,1);read(b,2);
    const auto uniq=[](auto& a){std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());};
    uniq(xs);uniq(ys);
    if(xs.size()<2||ys.size()<2)return {};
    const auto w=xs.size()-1,h=ys.size()-1;
    if(w>cell_budget/h)throw std::length_error("orthogonal boolean cell budget");
    std::sort(edges.begin(),edges.end(),[](auto l,auto r){return l.x<r.x;});
    std::vector<unsigned> diff(ys.size());
    std::vector<std::vector<bool>> grid(h,std::vector<bool>(w));
    OrthogonalBooleanResult out;
    std::size_t i=0;
    constexpr auto lim=std::numeric_limits<U>::max();
    for(std::size_t c=0;c<w;++c){
        while(i<edges.size()&&edges[i].x==xs[c]){
            const auto e=edges[i++];
            diff[std::lower_bound(ys.begin(),ys.end(),e.lo)-ys.begin()]^=e.bit;
            diff[std::lower_bound(ys.begin(),ys.end(),e.hi)-ys.begin()]^=e.bit;
        }
        const auto dx=U(xs[c+1])-U(xs[c]);
        unsigned state=0;
        for(std::size_t r=0;r<h;++r){
            state^=diff[r];
            if(!(mask&(1u<<state)))continue;
            grid[r][c]=true;
            auto dy=U(ys[r+1])-U(ys[r]);
            if(dy>(lim-out.area)/dx)throw std::overflow_error("orthogonal boolean area");
            out.area+=dx*dy;
        }
    }
    const auto distance=[](I a,I b){return U(std::max(a,b))-U(std::min(a,b));};
    for(const auto& ring:grid_region_boundary(grid)){
        auto& q=out.contours.emplace_back();
        for(auto [r,c]:ring)q.push_back({xs[c],ys[r]});
        auto prev=q.back();
        for(auto p:q){
            const U len=p.x==prev.x?distance(p.y,prev.y):distance(p.x,prev.x);
            if(len>lim-out.perimeter)throw std::overflow_error("orthogonal boolean perimeter");
            out.perimeter+=len;
            prev=p;
        }
    }
    return out;
}

} // namespace eez::daily
