#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SphericalPolygonMeasure.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/SphericalPolygonMeasure.hpp.html
#include "Geometry3D.hpp"
#include <cmath>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily::spherical {
using geo3d::Vec;

struct SphericalPolygonMeasure {long double signed_area_steradians, angular_perimeter;};

// Simple minor-arc polygon lying in the open hemisphere with given center direction.
inline SphericalPolygonMeasure spherical_polygon_measure(std::span<const Vec> polygon,Vec hemisphere){
    const auto axis=geo3d::detail::unit(hemisphere);
    std::vector<Vec> p;
    p.reserve(polygon.size());
    for(auto x:polygon){
        x=geo3d::detail::unit(x);
        if(dot(x,axis)<=0)throw std::invalid_argument("vertex outside open hemisphere");
        p.push_back(x);
    }
    SphericalPolygonMeasure out{0,0};
    if(p.empty())return out;
    const auto anchor=p.front();
    for(std::size_t i=0;i<p.size();++i){
        auto a=p[i],b=p[(i+1)%p.size()];
        auto n=cross(a,b);
        out.angular_perimeter+=std::atan2(norm(n),dot(a,b));
        if(i>0&&i+1<p.size())
            out.signed_area_steradians+=2*std::atan2(dot(anchor,n),
                1+dot(anchor,a)+dot(a,b)+dot(b,anchor));
    }
    return out;
}

} // namespace eez::daily::spherical
