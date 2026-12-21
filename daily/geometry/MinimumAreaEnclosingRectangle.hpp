#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MinimumAreaEnclosingRectangle.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/MinimumAreaEnclosingRectangle.hpp.html
#include "IntegerGeometry.hpp"
#include "PlanarProjection.hpp"
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>

namespace eez::daily {

struct EnclosingRectangle {
    long double area;
    std::array<planar::Point,4> corners; // CCW, with repetitions for degenerate results
    std::size_t edge;
};

// Strict CCW convex polygon (or segment / point); IntPoint coordinate bounds apply.
inline std::optional<EnclosingRectangle> minimum_area_enclosing_rectangle(
    std::span<const IntPoint> p) {
    using planar::Point;
    const auto n=p.size();
    const auto point=[](IntPoint q) {return Point(q.x,q.y);};
    if(!n)return std::nullopt;
    if(n<=2) {
        auto a=point(p.front()), b=point(p.back());
        return EnclosingRectangle{0,{a,b,b,a},0};
    }
    auto score=[&](std::size_t i,std::size_t j,int kind) {
        auto a=p[i], b=p[(i+1)%n], c=p[j];
        if(kind==2)return cross(a,b,c);
        auto d=(b.x-a.x)*(c.x-a.x)+(b.y-a.y)*(c.y-a.y);
        return kind==0?d:-d;
    };
    std::array<std::size_t,3> support{};
    for(int k=0;k<3;++k)
        for(std::size_t j=0;j<n;++j)
            if(score(0,j,k)>score(0,support[k],k))support[k]=j;
    EnclosingRectangle best{std::numeric_limits<long double>::infinity(),{},0};
    for(std::size_t i=0;i<n;++i){
        for(int k=0;k<3;++k){
            auto& s=support[k];
            for(std::size_t steps=0;steps<n;++steps){
                const auto q=(s+1)%n;
                if(score(i,q,k)<score(i,s,k))break;
                s=q;
            }
        }
        const auto a=point(p[i]), d=point(p[(i+1)%n])-a;
        const auto d2=std::norm(d);
        const auto right=static_cast<long double>(score(i,support[0],0));
        const auto left=-static_cast<long double>(score(i,support[1],1));
        const auto top=static_cast<long double>(score(i,support[2],2));
        const auto rect_area=(right-left)*top/d2;
        if(rect_area<best.area){
            auto u=a+d*(left/d2), v=a+d*(right/d2);
            auto height=Point(-d.imag(),d.real())*(top/d2);
            best={rect_area,{u,v,v+height,u+height},i};
        }
    }
    return best;
}

} // namespace eez::daily
