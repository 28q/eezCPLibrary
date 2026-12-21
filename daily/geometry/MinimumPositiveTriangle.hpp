#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MinimumPositiveTriangle.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/MinimumPositiveTriangle.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct MinimumPositiveTriangle {
    std::int64_t twice_area;
    std::array<std::size_t,3> vertices;
};

inline std::optional<MinimumPositiveTriangle> minimum_positive_triangle(
    std::span<const IntPoint> points) {
    using Z=std::size_t;
    using I=std::int64_t;
    std::vector<std::pair<IntPoint,Z>> p;
    p.reserve(points.size());
    for (Z i=0;i<points.size();++i) {
        const auto a=points[i];
        constexpr I bound=1000000000;
        if (a.x < -bound || a.x > bound || a.y < -bound || a.y > bound)
            throw std::out_of_range("minimum triangle coordinate out of range");
        p.emplace_back(a,i);
    }
    std::sort(p.begin(),p.end());
    p.erase(std::unique(p.begin(),p.end(),[](const auto& a,const auto& b){return a.first==b.first;}),p.end());
    const auto n=p.size();
    if (n<3) return std::nullopt;

    struct Event { IntPoint d; Z a,b; };
    std::vector<Event> events;
    const auto a=n%2?n:n/2,b=n%2?(n-1)/2:n-1;
    if (a>events.max_size()/b) throw std::length_error("too many minimum triangle events");
    events.reserve(a*b);
    for (Z i=0;i<n;++i) for (auto j=i+1;j<n;++j) {
        const auto x=p[i].first,y=p[j].first;
        events.push_back({{y.x-x.x,y.y-x.y},i,j});
    }
    auto turn=[](IntPoint a,IntPoint b){return a.x*b.y-a.y*b.x;};
    // All event angles lie in (-pi/2, pi/2]. Initially the projections
    // just after -pi/2 are ordered by (x,y); equal blocks reverse at each event.
    std::sort(events.begin(),events.end(),[&](const Event& a,const Event& b){return turn(a.d,b.d)>0;});
    std::vector<Z> order(n),position(n);
    std::iota(order.begin(),order.end(),Z{0});
    std::iota(position.begin(),position.end(),Z{0});
    std::vector<std::pair<Z,Z>> blocks;
    std::optional<MinimumPositiveTriangle> best;
    auto evaluate=[&](Z l,Z r) {
        auto d=squared_distance(p[order[l]].first,p[order[l+1]].first);
        auto x=l;
        for (Z i=l+1;i<r;++i) {
            const auto alt=squared_distance(p[order[i]].first,p[order[i+1]].first);
            if (alt<d) {d=alt;x=i;}
        }
        auto consider=[&](Z i) {
            const auto a=order[x],b=order[x+1],c=order[i];
            const auto value=cross(p[a].first,p[b].first,p[c].first);
            const auto area=value<0?-value:value;
            if (area && (!best || area<best->twice_area))
                best=MinimumPositiveTriangle{area,{p[a].second,p[b].second,p[c].second}};
        };
        if (l) consider(l-1);
        if (r+1<n) consider(r+1);
        std::reverse(order.begin()+l,order.begin()+r+1);
        for (Z i=l;i<=r;++i) position[order[i]]=i;
    };
    for (Z i=0;i<events.size();) {
        const auto d=events[i].d;
        blocks.clear();
        do {
            const auto& q=events[i++];
            const auto a=position[q.a],b=position[q.b];
            blocks.emplace_back(std::min(a,b),std::max(a,b));
        } while (i<events.size() && turn(d,events[i].d)==0);
        std::sort(blocks.begin(),blocks.end());
        auto [l,r]=blocks[0];
        for (Z j=1;j<blocks.size();++j) {
            const auto [a,b]=blocks[j];
            if (a<=r) r=std::max(r,b);
            else {evaluate(l,r);l=a;r=b;}
        }
        evaluate(l,r);
    }
    return best;
}

} // namespace eez::daily
