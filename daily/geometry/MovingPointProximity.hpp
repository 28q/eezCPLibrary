#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MovingPointProximity.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/MovingPointProximity.hpp.html
#include "PlanarProjection.hpp"
#include <algorithm>
#include <cmath>
#include <optional>
#include <stdexcept>
#include <utility>

namespace eez::daily::planar {

struct MovingPlanarPoint {Point position,velocity;}; // position at t=0

inline std::optional<std::pair<long double,long double>> moving_point_proximity(
    MovingPlanarPoint a,MovingPlanarPoint b,long double radius,long double lo,long double hi){
    const auto valid=[](Point p){return std::abs(p.real())<=1e12L&&std::abs(p.imag())<=1e12L;};
    if(!(std::abs(lo)<=1e12L&&std::abs(hi)<=1e12L&&lo<=hi&&0<=radius&&radius<=1e12L&&
         valid(a.position)&&valid(a.velocity)&&valid(b.position)&&valid(b.velocity)))
        throw std::invalid_argument("invalid proximity query");
    auto base=a.position-b.position, v=a.velocity-b.velocity;
    auto speed=std::abs(v);
    if(speed==0){
        if(std::abs(base)<=radius)return std::pair{lo,hi};
        return std::nullopt;
    }
    auto u=v/speed;
    auto side=std::abs(cross(u,base));
    if(side>radius)return std::nullopt;
    auto along=dot(u,base);
    const auto product=(radius-side)*(radius+side);
    const auto half=side==0?radius:product>0?std::sqrt(product):
        std::sqrt(radius-side)*std::sqrt(radius+side);
    auto enter=std::max(lo,(-half-along)/speed);
    auto leave=std::min(hi,(half-along)/speed);
    if(enter>leave)return std::nullopt;
    return std::pair{enter,leave};
}

} // namespace eez::daily::planar
