#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonMassProperties.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonMassProperties.hpp.html
#include "PlanarProjection.hpp"
#include <array>
#include <cmath>
#include <cstddef>
#include <span>
#include <stdexcept>

namespace eez::daily::planar {

struct PolygonMassProperties {
    long double area;
    Point centroid;
    long double xx,xy,yy; // centered area integrals of x*x, x*y, y*y
};

inline PolygonMassProperties polygon_mass_properties(std::span<const Point> outer,
    std::span<const std::span<const Point>> holes={}) {
    auto validate=[](std::span<const Point> ring) {
        if (ring.size()<3) throw std::invalid_argument("polygon mass ring has fewer than three vertices");
        for (auto p:ring)
            if (!std::isfinite(p.real()) || !std::isfinite(p.imag()) ||
                std::abs(p.real())>1e12L || std::abs(p.imag())>1e12L)
                throw std::out_of_range("polygon mass coordinate outside range");
    };
    validate(outer);
    for (auto h:holes) validate(h);
    const Point origin=outer.front();
    struct Sum {
        long double value=0,error=0;
        void add(long double x) {
            const auto y=value+x;
            error+=std::abs(value)>=std::abs(x)?(value-y)+x:(x-y)+value;
            value=y;
        }
        long double total() const { return value+error; }
    };
    auto integrate=[&](Point shift,bool centered) {
        std::array<Sum,3> total{};
        Sum area;
        auto add_ring=[&](std::span<const Point> ring,bool hole) {
            std::array<Sum,3> sums{};
            Sum a2;
            auto a=(ring.back()-origin)-shift;
            for (auto point:ring) {
                const auto b=(point-origin)-shift;
                const auto x=a.real(),y=a.imag(),u=b.real(),v=b.imag();
                const auto s=cross(a,b);
                a2.add(s);
                if (!centered) {
                    sums[0].add(s*(x+u));
                    sums[1].add(s*(y+v));
                } else {
                    sums[0].add(s*(x*x+x*u+u*u));
                    sums[1].add(s*(2*x*y+x*v+u*y+2*u*v));
                    sums[2].add(s*(y*y+y*v+v*v));
                }
                a=b;
            }
            const auto signed_area=a2.total();
            if (signed_area==0) throw std::invalid_argument("polygon mass ring has zero computed area");
            const int sign=(signed_area>0)!=hole?1:-1;
            area.add(sign*signed_area);
            for (std::size_t j=0;j<sums.size();++j) total[j].add(sign*sums[j].total());
        };
        add_ring(outer,false);
        for (auto h:holes) add_ring(h,true);
        return std::array<long double,4>{area.total(),total[0].total(),total[1].total(),total[2].total()};
    };
    const auto [a2,mx6,my6,_]=integrate({},false);
    if (a2<=0) throw std::invalid_argument("polygon mass has nonpositive computed area");
    const Point center{mx6/(3*a2),my6/(3*a2)};
    const auto centered=integrate(center,true);
    return {a2/2,origin+center,centered[1]/12,centered[2]/24,centered[3]/12};
}

} // namespace eez::daily::planar
