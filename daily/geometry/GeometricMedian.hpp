#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GeometricMedian.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/GeometricMedian.hpp.html
#include "PlanarProjection.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>

namespace eez::daily::planar {

struct WeightedPlanarPoint { Point point; long double weight; };
struct GeometricMedianResult {
    Point point;
    long double objective, gap_upper_estimate;
    std::size_t iterations;
    bool converged;
};

// Modified Weiszfeld, with a subgradient certificate on the input bounding box.
inline GeometricMedianResult geometric_median(std::span<const WeightedPlanarPoint> sites,
                                               long double abs_gap=1e-9L,
                                               std::size_t max_iterations=512) {
    if(!std::isfinite(abs_gap)||abs_gap<0)throw std::invalid_argument("invalid median tolerance");
    long double wmax=0;
    for(auto [p,w]:sites){
        constexpr auto limit=1e12L;
        if(!(std::abs(p.real())<=limit&&std::abs(p.imag())<=limit&&0<=w&&w<=limit))
            throw std::invalid_argument("invalid weighted planar point");
        wmax=std::max(wmax,w);
    }
    if(wmax==0)return {{},0,0,0,true};
    long double lo_x=1e12L,lo_y=1e12L,hi_x=-1e12L,hi_y=-1e12L;
    const auto clamp=[&](Point q){
        return Point(std::clamp(q.real(),lo_x,hi_x),std::clamp(q.imag(),lo_y,hi_y));
    };
    Point x{};
    long double total=0;
    for(auto [p,w]:sites)if(w>0){
        const auto a=w/wmax;
        total+=a;x+=p*a;
        lo_x=std::min(lo_x,p.real());hi_x=std::max(hi_x,p.real());
        lo_y=std::min(lo_y,p.imag());hi_y=std::max(hi_y,p.imag());
    }
    x=clamp(x/total);
    for(std::size_t it=0;;++it){
        Point g{};
        long double value=0, at_x=0, min_distance=std::numeric_limits<long double>::infinity();
        for(auto [p,w]:sites)if(w>0){
            const auto a=w/wmax;
            auto v=x-p;auto d=std::abs(v);
            if(d==0)at_x+=a;
            else{
                min_distance=std::min(min_distance,d);
                g+=(v/d)*a;
                value+=a*d;
            }
        }
        const auto magnitude=std::abs(g);
        const auto fraction=magnitude<=at_x?0.L:1-at_x/magnitude;
        const auto s=g*fraction;
        const auto dx=s.real()>=0?x.real()-lo_x:x.real()-hi_x;
        const auto dy=s.imag()>=0?x.imag()-lo_y:x.imag()-hi_y;
        const auto gap=wmax*(s.real()*dx+s.imag()*dy);
        GeometricMedianResult out{x,value*wmax,gap,it,gap<=abs_gap};
        if(out.converged||it==max_iterations)return out;
        long double weight=0;
        Point correction{};
        for(auto [p,w]:sites)if(w>0){
            auto v=p-x; auto d=std::abs(v);
            if(d>0){
                auto a=(w/wmax)*(min_distance/d);
                weight+=a;
                correction+=v*a;
            }
        }
        if(weight==0)return out;
        auto next=clamp(x+(correction/weight)*fraction);
        if(next==x)return out;
        x=next;
    }
}

} // namespace eez::daily::planar
