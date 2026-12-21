#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/DiskPolygonMoments.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/DiskPolygonMoments.hpp.html
#include "PlanarProjection.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <numbers>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily::planar {

struct DiskPolygonMoments {
    long double area = 0;
    std::optional<Point> centroid;
    long double xx = 0, xy = 0, yy = 0; // raw area moments about the disk center
};

inline DiskPolygonMoments
disk_polygon_moments(std::span<const Point> polygon,Point center,long double radius) {
    const auto valid=[](Point p) {
        return std::isfinite(p.real()) && std::isfinite(p.imag()) &&
               std::abs(p.real())<=1e12L && std::abs(p.imag())<=1e12L;
    };
    if (!valid(center) || !std::isfinite(radius) || radius<0 ||
        (radius>0 && radius<1e-12L) || radius>1e12L)
        throw std::invalid_argument("disk polygon moments: center or radius outside domain");
    for (const auto p:polygon)
        if (!valid(p)) throw std::invalid_argument("disk polygon moments: vertex outside domain");
    if (polygon.size()<3 || radius==0) return {};

    struct Sum {
        long double value=0,error=0;
        void add(long double x) {
            const auto y=value+x;
            error+=std::abs(value)>=std::abs(x) ? (value-y)+x : (x-y)+value;
            value=y;
        }
        long double get() const { return value+error; }
    };
    std::array<Sum,6> s{};
    const auto triangle=[&](Point a,Point b) {
        const auto x=a.real(),y=a.imag(),u=b.real(),v=b.imag(),w=cross(a,b)/2;
        s[0].add(w);
        s[1].add(w*(x+u)/3);
        s[2].add(w*(y+v)/3);
        s[3].add(w*(x*x+x*u+u*u)/6);
        s[4].add(w*(2*x*y+x*v+u*y+2*u*v)/12);
        s[5].add(w*(y*y+y*v+v*v)/6);
    };
    const auto sector=[&](Point a,Point b) {
        a/=std::abs(a); b/=std::abs(b);
        const auto x=a.real(),y=a.imag(),u=b.real(),v=b.imag();
        const auto angle=std::atan2(cross(a,b),dot(a,b)), t=u*v-x*y;
        s[0].add(angle/2);
        s[1].add((v-y)/3);
        s[2].add((x-u)/3);
        s[3].add((angle+t)/8);
        s[4].add((v*v-y*y)/8);
        s[5].add((angle-t)/8);
    };

    bool center_inside=false, boundary_inside=false;
    auto a=(polygon.back()-center)/radius;
    for (auto p:polygon) {
        const auto b=(p-center)/radius;
        const auto ca=cross(a,b);
        if ((a.imag()>0)!=(b.imag()>0) &&
            (b.imag()>a.imag() ? ca>0 : ca<0)) center_inside=!center_inside;
        const auto delta=b-a;
        const auto len=std::abs(delta);
        if (len!=0) {
            const auto u=delta/len;
            const auto side=cross(u,a);
            const auto d=std::abs(side);
            if (d>=1) sector(a,b);
            else {
                const auto h=std::sqrt((1-d)*(1+d));
                const auto l=dot(a,u),r=dot(b,u);
                const auto inside_l=std::max(l,-h),inside_r=std::min(r,h);
                if (inside_l<inside_r) {
                    const Point foot{-side*u.imag(),side*u.real()};
                    const auto left=l>=-h ? a : foot-h*u;
                    const auto right=r<=h ? b : foot+h*u;
                    if (l < -h) sector(a,left);
                    triangle(left,right);
                    if (r > h) sector(right,b);
                    boundary_inside=true;
                } else if (std::abs(a)<1 && std::abs(b)<1) {
                    triangle(a,b);
                    boundary_inside=true;
                } else sector(a,b);
            }
        }
        a=b;
    }

    constexpr auto pi=std::numbers::pi_v<long double>;
    const auto r2=radius*radius,r4=r2*r2;
    if (!boundary_inside) {
        if (!center_inside) return {};
        const auto m=pi*r4/4;
        return {pi*r2,center,m,0,m};
    }
    const auto oriented_area=s[0].get(), area=std::abs(oriented_area);
    if (area==0) return {};
    const auto sign=oriented_area>0 ? 1 : -1;
    return {area*r2,center+radius*Point{s[1].get()/oriented_area,s[2].get()/oriented_area},
            std::max(0.0L,sign*s[3].get()*r4),sign*s[4].get()*r4,
            std::max(0.0L,sign*s[5].get()*r4)};
}

} // namespace eez::daily::planar
