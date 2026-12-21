#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonLineSection.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonLineSection.hpp.html
#include "PlanarProjection.hpp"
#include <algorithm>
#include <cmath>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily::planar {

// Sorted closed intervals along line(t)=origin + t*unit(direction).
inline std::vector<std::pair<long double,long double>> polygon_line_section(
    std::span<const Point> polygon, Point origin, Point direction, long double eps=0) {
    if(!std::isfinite(eps)||eps<0)throw std::invalid_argument("invalid line section tolerance");
    const auto u=unit_vector(direction);
    if(polygon.empty())return {};
    std::vector<long double> crossings;
    std::vector<std::pair<long double,long double>> pieces;
    const auto position=[&](Point p){
        p-=origin;
        auto sd=cross(u,p);
        return std::pair{dot(u,p),std::abs(sd)<=eps?0.L:sd};
    };
    if(polygon.size()==2){
        auto [a,x]=position(polygon[0]);auto [b,y]=position(polygon[1]);
        if(x==0&&y==0)return {{std::min(a,b),std::max(a,b)}};
        if(x==0)return {{a,a}};
        if(y==0)return {{b,b}};
        if((x>0)==(y>0))return {};
        auto t=a+(b-a)*(x/(x-y));
        return {{t,t}};
    }
    for(std::size_t i=0;i<polygon.size();++i){
        auto [a,x]=position(polygon[i]);
        auto [b,y]=position(polygon[(i+1)%polygon.size()]);
        if(x==0&&y==0) pieces.emplace_back(std::min(a,b),std::max(a,b));
        else{
            if(x==0)pieces.emplace_back(a,a);
            if(y==0)pieces.emplace_back(b,b);
        }
        if((x>0)!=(y>0)){
            auto t=x==0?a:y==0?b:a+(b-a)*(x/(x-y));
            crossings.push_back(t);
        }
    }
    std::sort(crossings.begin(),crossings.end());
    for(std::size_t i=1;i<crossings.size();i+=2)pieces.emplace_back(crossings[i-1],crossings[i]);
    std::sort(pieces.begin(),pieces.end());
    std::size_t n=0;
    for(auto p:pieces){
        if(n!=0&&pieces[n-1].second>=p.first)pieces[n-1].second=std::max(pieces[n-1].second,p.second);
        else pieces[n++]=p;
    }
    pieces.resize(n);
    return pieces;
}

} // namespace eez::daily::planar
