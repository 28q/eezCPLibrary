#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/WeightedManhattanMedian.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/WeightedManhattanMedian.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily::planar {

struct WeightedManhattanPoint {
    std::int64_t x,y;
    std::uint64_t weight;
};
struct ManhattanMedianBox {
    std::int64_t min_x=INT64_MIN,max_x=INT64_MAX;
    std::int64_t min_y=INT64_MIN,max_y=INT64_MAX;
};
struct WeightedManhattanMedianResult {
    ManhattanMedianBox minimizers;
    std::optional<std::uint64_t> cost;
};

// All sides are inclusive. If the cost cannot fit in uint64_t, the box
// is still exact and cost is nullopt.
inline WeightedManhattanMedianResult weighted_manhattan_median(
        std::span<const WeightedManhattanPoint> points,ManhattanMedianBox bounds={}) {
    using I=std::int64_t;
    using U=std::uint64_t;
    constexpr auto max=std::numeric_limits<U>::max();
    if(bounds.min_x>bounds.max_x||bounds.min_y>bounds.max_y)
        throw std::invalid_argument("empty Manhattan median box");
    U total=0;
    for(auto p:points){
        if(p.weight>max-total)throw std::overflow_error("Manhattan median total weight");
        total+=p.weight;
    }
    if(!total)return {bounds,U{0}};
    std::vector<std::pair<I,U>> coords;
    coords.reserve(points.size());
    auto axis=[&](bool y,I low,I high){
        coords.clear();
        for(auto p:points)if(p.weight)coords.emplace_back(y?p.y:p.x,p.weight);
        std::sort(coords.begin(),coords.end());
        // The two central ranks of the expanded weighted list.
        U a=(total-1)/2,b=total/2;
        I left=0,right=0;
        bool found=false;
        for(auto [x,w]:coords){
            if(!found){
                if(a<w){left=x;found=true;}
                else a-=w;
            }
            if(b<w){right=x;break;}
            b-=w;
        }
        return std::pair{std::clamp(left,low,high),std::clamp(right,low,high)};
    };
    auto [lx,rx]=axis(false,bounds.min_x,bounds.max_x);
    auto [ly,ry]=axis(true,bounds.min_y,bounds.max_y);
    const auto dist=[](I a,I b){return a<b?U(b)-U(a):U(a)-U(b);};
    U cost=0;
    WeightedManhattanMedianResult out{{lx,rx,ly,ry},std::nullopt};
    for(auto p:points)if(p.weight){
        for(U d:{dist(p.x,lx),dist(p.y,ly)}){
            if(d>(max-cost)/p.weight)return out;
            cost+=d*p.weight;
        }
    }
    out.cost=cost;
    return out;
}

} // namespace eez::daily::planar
