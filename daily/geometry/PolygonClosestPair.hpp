#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonClosestPair.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonClosestPair.hpp.html
#include "PlanarProjection.hpp"
#include "SimplePolygon.hpp"
#include <cmath>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>

namespace eez::daily {

struct PolygonClosestResult {
    bool intersects;
    planar::Point first, second;
    long double distance_squared;
};

// Each filled set is a point, segment, or simple polygon in either cyclic orientation.
inline std::optional<PolygonClosestResult> polygon_closest_pair(
    std::span<const IntPoint> a, std::span<const IntPoint> b) {
    using planar::Point;
    if (a.empty() || b.empty()) return std::nullopt;
    const auto to_point=[](IntPoint p) { return Point(p.x,p.y); };
    const auto contact=[](Point p) { return PolygonClosestResult{true,p,p,0}; };
    PolygonClosestResult best{false,{},{},std::numeric_limits<long double>::infinity()};
    const auto consider=[&](Point p,Point q) {
        const auto d=std::norm(p-q);
        if (d<best.distance_squared) best={false,p,q,d};
    };
    for (std::size_t i=0;i<a.size();++i) {
        auto u=a[i], v=a[(i+1)%a.size()];
        auto up=to_point(u), vp=to_point(v);
        for (std::size_t j=0;j<b.size();++j) {
            auto x=b[j], y=b[(j+1)%b.size()];
            auto xp=to_point(x), yp=to_point(y);
            const auto f=segment_relation(u,v,x,y);
            if (f==SegmentRelation::proper_cross) {
                auto c0=static_cast<long double>(cross(x,y,u));
                auto c1=static_cast<long double>(cross(x,y,v));
                return contact(up+(vp-up)*(c0/(c0-c1)));
            }
            if (f!=SegmentRelation::disjoint) {
                if (on_segment(x,y,u)) return contact(up);
                if (on_segment(x,y,v)) return contact(vp);
                if (on_segment(u,v,x)) return contact(xp);
                return contact(yp);
            }
            consider(up,planar::project_segment(up,xp,yp));
            consider(vp,planar::project_segment(vp,xp,yp));
            consider(planar::project_segment(xp,up,vp),xp);
            consider(planar::project_segment(yp,up,vp),yp);
        }
    }
    if (b.size()>=3 && polygon_location(b,a.front())!=PolygonLocation::outside)
        return contact(to_point(a.front()));
    if (a.size()>=3 && polygon_location(a,b.front())!=PolygonLocation::outside)
        return contact(to_point(b.front()));
    return best;
}

} // namespace eez::daily
