#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MonotonePolygonIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/MonotonePolygonIndex.hpp.html
#include "SimplePolygon.hpp"
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class MonotonePolygonIndex {
    std::vector<IntPoint> lower_,upper_;

    static int relative(const std::vector<IntPoint>& chain,IntPoint q){
        const auto it=std::lower_bound(chain.begin(),chain.end(),q.x,[](IntPoint p,auto x){return p.x<x;});
        if(it->x==q.x){
            auto last=std::upper_bound(it,chain.end(),q.x,[](auto x,IntPoint p){return x<p.x;})-1;
            if(q.y<std::min(it->y,last->y))return -1;
            if(q.y>std::max(it->y,last->y))return 1;
            return 0;
        }
        return orientation(*(it-1),*it,q);
    }
public:
    // Simple x-monotone polygon, with vertical edges allowed on either chain.
    explicit MonotonePolygonIndex(std::span<const IntPoint> polygon){
        auto n=polygon.size();
        if(n<3)throw std::invalid_argument("too few monotone polygon vertices");
        auto area=signed_area_twice(polygon);
        if(area==0)throw std::invalid_argument("zero monotone polygon area");
        const auto l=static_cast<std::size_t>(std::min_element(polygon.begin(),polygon.end())-polygon.begin());
        auto r=l;
        for(std::size_t i=0;i<n;++i)
            if(polygon[i].x>polygon[r].x||(polygon[i].x==polygon[r].x&&polygon[i].y<polygon[r].y))r=i;
        const auto build=[&](std::vector<IntPoint>& a,bool forward){
            auto i=l;
            a.push_back(polygon[i]);
            while(i!=r){
                i=forward?(i+1)%n:i?i-1:n-1;
                if(a.back().x>polygon[i].x||a.back()==polygon[i])
                    throw std::invalid_argument("polygon chains must advance in x");
                a.push_back(polygon[i]);
            }
        };
        build(lower_,area>0);build(upper_,area<0);
    }
    PolygonLocation locate(IntPoint q)const{
        if(q.x<lower_.front().x||q.x>lower_.back().x)return PolygonLocation::outside;
        auto l=relative(lower_,q),u=relative(upper_,q);
        if(l<0||u>0)return PolygonLocation::outside;
        if(l==0||u==0)return PolygonLocation::boundary;
        return PolygonLocation::inside;
    }
};

} // namespace eez::daily
