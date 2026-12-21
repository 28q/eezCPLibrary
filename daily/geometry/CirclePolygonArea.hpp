#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CirclePolygonArea.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/CirclePolygonArea.hpp.html
#include "PlanarProjection.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <numbers>
#include <span>
#include <stdexcept>

namespace eez::daily::planar {

// Polygon in cyclic order, either orientation. Returns a nonnegative area.
inline long double circle_polygon_area(
    std::span<const Point> polygon, Point center, long double radius) {
    if (!std::isfinite(radius) || radius < 0) throw std::invalid_argument("invalid disk radius");
    if (polygon.size()<3 || radius==0) return 0;
    long double sum=0, compensation=0;
    auto a=polygon.back()-center;
    for (auto p:polygon) {
        auto b=p-center, delta=b-a;
        const auto len=std::abs(delta);
        if (len!=0) {
            auto u=delta/len;
            const auto along=dot(a,u), away=std::abs(cross(a,u));
            std::array<long double,4> cuts{0,len,0,0};
            std::size_t n=2;
            if (away<radius) {
                const auto h=std::sqrt((radius-away)*(radius+away));
                for (auto x:{-along-h,-along+h}) if (0<x && x<len) cuts[n++]=x;
                // At most two interior chord crossings, already sorted by parameter.
                if (n==3) std::swap(cuts[1],cuts[2]);
                if (n==4) {std::swap(cuts[1],cuts[2]);std::swap(cuts[2],cuts[3]);}
            }
            for (std::size_t i=1;i<n;++i) {
                const auto l=cuts[i-1], r=cuts[i];
                const auto x=l==0?a:a+u*l, y=r==len?b:a+u*r;
                auto z=away<radius && std::abs(a+u*((l+r)/2))<radius
                    ? cross(x,y) : radius*radius*std::atan2(cross(x,y),dot(x,y));
                auto next=sum+(z-compensation);
                compensation=(next-sum)-(z-compensation);
                sum=next;
            }
        }
        a=b;
    }
    return std::min(std::abs(sum)/2,std::numbers::pi_v<long double>*radius*radius);
}

} // namespace eez::daily::planar
