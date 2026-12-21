#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/FixedRadiusDisk.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/FixedRadiusDisk.hpp.html
#include "CircleIntersection.hpp"
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numbers>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct FixedRadiusDisk { RealPoint center; std::size_t covered; };

inline std::optional<FixedRadiusDisk> max_fixed_radius_disk(std::span<const IntPoint> p,
                                                           long double radius) {
    if(radius<0 || !std::isfinite(radius))throw std::invalid_argument("invalid fixed disk radius");
    if(p.empty())return std::nullopt;
    auto real=[](IntPoint q){return RealPoint{static_cast<long double>(q.x),static_cast<long double>(q.y)};};
    constexpr long double eps=64*std::numeric_limits<long double>::epsilon();
    constexpr auto tau=2*std::numbers::pi_v<long double>;
    if(radius>=3e9L)return FixedRadiusDisk{real(p.front()),p.size()};
    const auto diam=2*radius;
    struct Event {long double angle;bool enter;};
    std::vector<Event> events;
    FixedRadiusDisk best{real(p.front()),0};
    for(auto a:p){
        events.clear();
        std::size_t votes=0;
        for(auto b:p){
            if(a==b){++votes;continue;}
            const auto d=std::sqrt(static_cast<long double>(squared_distance(a,b)));
            if(d-diam>eps*d)continue;
            // The center must have angular difference at most half from a->b.
            const auto gap=std::max(0.L,diam-d);
            const auto half=std::atan2(std::sqrt(gap*(diam+d)),d)+eps;
            auto l=std::atan2(static_cast<long double>(b.y-a.y),static_cast<long double>(b.x-a.x))-half;
            if(l<0)l+=tau;
            const auto r=l+2*half;
            events.push_back({l,true});events.push_back({r,false});
            events.push_back({l+tau,true});events.push_back({r+tau,false});
        }
        if(votes>best.covered)best={real(a),votes};
        std::sort(events.begin(),events.end(),[](auto a,auto b){
            return a.angle!=b.angle ? a.angle<b.angle : a.enter>b.enter;
        });
        for(auto [angle,enter]:events){
            if(!enter){--votes;continue;}
            if(++votes>best.covered){
                best={{a.x+radius*std::cos(angle),a.y+radius*std::sin(angle)},votes};
            }
        }
    }
    // Recount the reported witness, allowing roundoff after translating the center.
    const auto scale=std::max({1.L,radius,std::abs(best.center.x),std::abs(best.center.y)});
    best.covered=0;
    for(auto q:p)
        if(std::hypot(q.x-best.center.x,q.y-best.center.y)<=radius+4*eps*scale)++best.covered;
    return best;
}

} // namespace eez::daily
