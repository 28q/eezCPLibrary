#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SimplePolygonVisibility.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygonVisibility.hpp.html
#include "../math/RationalCompare.hpp"
#include "ArgumentSort.hpp"
#include "SimplePolygon.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct VisibilityRayHit {
    IntPoint direction;
    std::int64_t numerator,denominator;
    std::size_t edge;
};
struct SimplePolygonVisibility {
    IntPoint origin;
    std::vector<VisibilityRayHit> boundary;

    std::pair<long double,long double> approximate_point(std::size_t i) const {
        const auto& r=boundary.at(i);
        const auto scale=static_cast<long double>(r.numerator)/r.denominator;
        return {origin.x+scale*r.direction.x,origin.y+scale*r.direction.y};
    }
    long double approximate_area() const {
        long double twice=0;
        for (std::size_t i=0,j=boundary.empty() ? 0 : boundary.size()-1;i<boundary.size();j=i++) {
            const auto a=boundary[j],b=boundary[i];
            const auto x=a.direction,y=b.direction;
            const auto scale=(static_cast<long double>(a.numerator)/a.denominator)
                            *(static_cast<long double>(b.numerator)/b.denominator);
            twice+=scale*(x.x*y.y-x.y*y.x);
        }
        return twice/2;
    }
};

// Boundary of the regularized visibility region in a hole-free simple polygon.
inline std::optional<SimplePolygonVisibility>
simple_polygon_visibility(std::span<const IntPoint> p,IntPoint eye) {
    using Id=std::size_t;
    using I=std::int64_t;
    const auto validate=[](IntPoint a) {
        constexpr I b=500000000;
        if (a.x < -b || a.x > b || a.y < -b || a.y > b)
            throw std::invalid_argument("simple polygon visibility: coordinate outside [-5e8,5e8]");
    };
    validate(eye);
    for (const auto a:p) validate(a);
    if (p.size()<3 || polygon_location(p,eye)!=PolygonLocation::inside) return std::nullopt;
    const Id n=p.size();
    const auto det=[](IntPoint a,IntPoint b) {return a.x*b.y-a.y*b.x;};
    const auto plus=[](IntPoint a,IntPoint b)->IntPoint {return {a.x+b.x,a.y+b.y};};
    const auto sub=[](IntPoint a,IntPoint b)->IntPoint {return {a.x-b.x,a.y-b.y};};
    std::vector<IntPoint> rel,directions;
    rel.reserve(n);
    directions.reserve(n);
    for (const auto a:p) {
        const auto z=sub(a,eye);
        const auto g=std::gcd(z.x,z.y);
        rel.push_back(z);
        directions.push_back({z.x/g,z.y/g});
    }
    auto rays=directions;
    std::sort(rays.begin(),rays.end(),ArgumentLess{});
    rays.erase(std::unique(rays.begin(),rays.end()),rays.end());
    const Id m=rays.size();
    const auto ray_id=[&](IntPoint a) {return Id(std::lower_bound(rays.begin(),rays.end(),a,ArgumentLess{})-rays.begin());};
    const auto next_vertex=[&](Id i){return i+1==n ? 0 : i+1;};
    std::vector<std::vector<Id>> enter(m),leave(m);
    std::vector<Id> wrap;
    for (Id i=0;i<n;++i) {
        const Id j=next_vertex(i);
        const auto d=det(rel[i],rel[j]);
        if (d==0) continue; // radial edge has no open angular interval
        Id a=ray_id(directions[i]),b=ray_id(directions[j]);
        if (d<0) std::swap(a,b);
        enter[a].push_back(i);
        leave[b].push_back(i);
        if (a>b) wrap.push_back(i);
    }

    auto mid=plus(rays.back(),rays.front());
    const auto parameter=[&](IntPoint ray,Id e) {
        const auto a=rel[e],b=rel[next_vertex(e)];
        return std::pair{det(a,b),det(ray,sub(b,a))};
    };
    auto less=[&](Id a,Id b) {
        if (a==b) return false;
        const auto x=parameter(mid,a),y=parameter(mid,b);
        const int c=rational_compare(x.first,x.second,y.first,y.second);
        return c ? c<0 : a<b;
    };
    std::set<Id,decltype(less)> active(less);
    std::vector<decltype(active)::iterator> where(n,active.end());
    for (const auto e:wrap) where[e]=active.insert(e).first;

    SimplePolygonVisibility out{eye,{}};
    const auto same=[](const VisibilityRayHit& a,const VisibilityRayHit& b) {
        return a.direction==b.direction && a.numerator==b.numerator && a.denominator==b.denominator;
    };
    const auto push=[&](IntPoint d,Id e) {
        const auto [num,den]=parameter(d,e);
        auto g=std::gcd(num,den);
        if (den<0) g=-g;
        const VisibilityRayHit hit{d,num/g,den/g,e};
        if (out.boundary.empty() || !same(out.boundary.back(),hit)) out.boundary.push_back(hit);
    };
    for (Id i=0;i<m;++i) {
        for (const auto e:leave[i]) active.erase(where[e]);
        const auto l=rays[i],r=rays[i+1==m ? 0 : i+1];
        // Surviving edges cannot exchange order without intersecting inside the polygon.
        mid=plus(l,r);
        for (const auto e:enter[i]) where[e]=active.insert(e).first;
        if (active.empty()) throw std::invalid_argument("invalid polygon visibility boundary");
        const auto e=*active.begin();
        push(l,e);
        push(r,e);
    }
    if (out.boundary.size()>1 && same(out.boundary.front(),out.boundary.back())) out.boundary.pop_back();
    return out;
}

} // namespace eez::daily
