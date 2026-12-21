#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MaximumCollinearPoints.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/MaximumCollinearPoints.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

struct CollinearPointChoice {
    std::vector<std::size_t> indices;
    std::optional<std::pair<std::size_t,std::size_t>> line;
};

// Multiplicity counts; line is empty when the result has at most one distinct coordinate.
inline CollinearPointChoice maximum_collinear_points(std::span<const IntPoint> p){
    using Id=std::size_t;
    const Id n=p.size();
    if(!n)return {};
    Id best=0,best_a=0,best_b=n;
    using Entry=std::tuple<std::int64_t,std::int64_t,Id>;
    std::vector<Entry> direction;
    direction.reserve(n-1);
    for(Id i=0;i<n;++i){
        direction.clear();
        Id repeated=0;
        for(Id j=0;j<n;++j){
            auto dx=p[j].x-p[i].x,dy=p[j].y-p[i].y;
            if(!dx&&!dy){++repeated;continue;}
            auto g=std::gcd(dx,dy);
            if(dx<0||(!dx&&dy<0))g=-g;
            direction.emplace_back(dx/g,dy/g,j);
        }
        if(repeated>best){best=repeated;best_a=i;best_b=n;}
        std::sort(direction.begin(),direction.end());
        for(Id j=0;j<direction.size();){
            auto [dx,dy,k]=direction[j];
            Id b=j++;
            while(j<direction.size()&&std::get<0>(direction[j])==dx&&std::get<1>(direction[j])==dy)++j;
            if(j-b+repeated>best){best=j-b+repeated;best_a=i;best_b=k;}
        }
    }
    CollinearPointChoice out;
    if(best_b!=n)out.line={best_a,best_b};
    out.indices.reserve(best);
    for(Id i=0;i<n;++i){
        if(best_b==n?p[i]==p[best_a]:cross(p[best_a],p[best_b],p[i])==0)out.indices.push_back(i);
    }
    return out;
}

} // namespace eez::daily
