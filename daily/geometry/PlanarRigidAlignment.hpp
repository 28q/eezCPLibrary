#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PlanarRigidAlignment.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarRigidAlignment.hpp.html
#include "PlanarProjection.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <span>
#include <stdexcept>

namespace eez::daily::planar {

struct PlanarAlignmentPair {Point source,target;long double weight=1;};
struct PlanarRigidTransform {
    Point unit_rotation, translation;
    bool reflected;
    long double weighted_squared_error;
    Point apply(Point p)const{return unit_rotation*(reflected?std::conj(p):p)+translation;}
};

inline PlanarRigidTransform planar_rigid_alignment(std::span<const PlanarAlignmentPair> pairs,
                                                   bool allow_reflection=false){
    long double total=0;
    Point p{},q{},anchor_p{},anchor_q{};
    for(const auto& [a,b,w]:pairs){
        const auto valid=[](Point x){return std::abs(x.real())<=1e12L&&std::abs(x.imag())<=1e12L;};
        if(!valid(a)||!valid(b)||!(0<=w&&w<=1e12L))throw std::invalid_argument("invalid alignment data");
        if(w==0)continue;
        if(total==0){anchor_p=a;anchor_q=b;}
        total+=w;
        p+=(a-anchor_p)*w;q+=(b-anchor_q)*w;
    }
    if(total==0)return {{1,0},{},false,0};
    p/=total;q/=total;
    Point direct{},mirror{};
    for(const auto& [a,b,w]:pairs){
        const auto x=(a-anchor_p)-p,y=(b-anchor_q)-q;
        direct+=y*std::conj(x)*w;
        if(allow_reflection)mirror+=y*x*w;
    }
    bool reflected=allow_reflection&&std::abs(mirror)>std::abs(direct);
    const auto h=reflected?mirror:direct;
    const auto r=h==Point{}?Point(1,0):h/std::abs(h);
    const auto orient=[&](Point x){return reflected?std::conj(x):x;};
    auto t=(anchor_q+q)-r*orient(anchor_p+p);
    long double err=0;
    for(const auto& [a,b,w]:pairs)
        err+=w*std::norm(r*orient((a-anchor_p)-p)-((b-anchor_q)-q));
    return {r,t,reflected,err};
}

} // namespace eez::daily::planar
