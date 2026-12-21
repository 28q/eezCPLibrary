#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolylineSimplification.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PolylineSimplification.hpp.html
#include "PlanarProjection.hpp"
#include <cmath>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily::planar {

struct SimplifiedPolyline {
    std::vector<std::size_t> indices;
    long double deviation_bound=0;
};

// Iterative Ramer–Douglas–Peucker with farthest-vertex splitting.
inline SimplifiedPolyline simplify_polyline(std::span<const Point> p,long double tolerance) {
    if(!std::isfinite(tolerance)||tolerance<0) throw std::invalid_argument("invalid polyline tolerance");
    if(p.empty())return {};
    SimplifiedPolyline out{{0},0};
    if(p.size()==1)return out;
    std::vector<std::pair<std::size_t,std::size_t>> todo{{0,p.size()-1}};
    while(!todo.empty()){
        auto [l,r]=todo.back();todo.pop_back();
        auto pick=l;
        long double m=0;
        for(auto i=l+1;i<r;++i){
            auto d=distance_segment(p[i],p[l],p[r]);
            if(d>m){m=d;pick=i;}
        }
        if(m>tolerance){todo.emplace_back(pick,r);todo.emplace_back(l,pick);}
        else{
            out.indices.push_back(r);
            if(m>out.deviation_bound)out.deviation_bound=m;
        }
    }
    return out;
}

} // namespace eez::daily::planar
