#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MaximumWeightHalfPlane.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/MaximumWeightHalfPlane.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct HalfPlaneWeightPoint { IntPoint point; std::int64_t weight; };
enum class HalfPlaneEmptyPolicy { require_point, allow_empty };

struct MaximumWeightHalfPlane {
    std::int64_t sum;
    IntPoint pivot,direction;
    bool after; // rotate the directed line infinitesimally counterclockwise if true

    // Only for coordinates in the same documented range and a returned witness.
    bool contains(IntPoint p) const {
        if (p==pivot) return true;
        const auto x=p.x-pivot.x,y=p.y-pivot.y;
        const auto d=direction.x*y-direction.y*x;
        if (d) return d>0;
        return !after || direction.x*x+direction.y*y<0;
    }
};

inline std::optional<MaximumWeightHalfPlane> maximum_weight_half_plane(
    std::span<const HalfPlaneWeightPoint> input,
    HalfPlaneEmptyPolicy policy=HalfPlaneEmptyPolicy::require_point) {
    using I=std::int64_t;
    using U=std::uint64_t;
    constexpr I bound=1000000000;
    constexpr U max=std::numeric_limits<I>::max();
    U pos=0,neg=0;
    std::vector<HalfPlaneWeightPoint> points(input.begin(),input.end());
    for (auto [p,w]:points) {
        if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)
            throw std::out_of_range("half-plane coordinate out of range");
        if (w>=0) {
            if (U(w)>max-pos) throw std::overflow_error("half-plane positive weight sum");
            pos+=U(w);
        } else {
            const U magnitude=0-U(w);
            if (magnitude>max+1-neg) throw std::overflow_error("half-plane negative weight sum");
            neg+=magnitude;
        }
    }
    std::sort(points.begin(),points.end(),[](auto a,auto b){return a.point<b.point;});
    std::size_t n=0;
    for (const auto p:points) {
        if (n && points[n-1].point==p.point) points[n-1].weight+=p.weight;
        else points[n++]=p;
    }
    points.resize(n);
    if (!n) return std::nullopt;

    auto cross=[](IntPoint a,IntPoint b){return a.x*b.y-a.y*b.x;};
    auto dot=[](IntPoint a,IntPoint b){return a.x*b.x+a.y*b.y;};
    auto half=[](IntPoint a){return a.y<0 || (a.y==0 && a.x<0);};
    struct Event { IntPoint ray; I enter,leave; };
    std::vector<Event> events;
    if (n-1>events.max_size()/2) throw std::length_error("too many half-plane events");
    events.reserve(2*(n-1));
    std::optional<MaximumWeightHalfPlane> best;
    auto consider=[&](I sum,IntPoint p,IntPoint direction,bool after) {
        if (!best || sum>best->sum) best=MaximumWeightHalfPlane{sum,p,direction,after};
    };
    for (auto pivot:points) {
        events.clear();
        for (auto [p,w]:points) if (p!=pivot.point) {
            const IntPoint d{p.x-pivot.point.x,p.y-pivot.point.y};
            events.push_back({d,0,w});
            events.push_back({{-d.x,-d.y},w,0});
        }
        if (events.empty()) {
            consider(pivot.weight,pivot.point,{1,0},false);
            continue;
        }
        std::sort(events.begin(),events.end(),[&](Event a,Event b) {
            if (half(a.ray)!=half(b.ray)) return half(a.ray)<half(b.ray);
            return cross(a.ray,b.ray)>0;
        });
        const auto first=events[0].ray;
        I before=pivot.weight;
        for (auto [p,w]:points) if (p!=pivot.point) {
            const IntPoint d{p.x-pivot.point.x,p.y-pivot.point.y};
            const auto a=cross(first,d);
            if (a>0 || (a==0 && dot(first,d)>0)) before+=w;
        }
        for (std::size_t l=0;l<events.size();) {
            const auto d=events[l].ray;
            std::size_t r=l;
            I enter=0,leave=0;
            do {
                enter+=events[r].enter;
                leave+=events[r].leave;
                ++r;
            } while (r<events.size() && half(d)==half(events[r].ray) && cross(d,events[r].ray)==0);
            const I on=before+enter;
            consider(on,pivot.point,d,false);
            before=on-leave;
            consider(before,pivot.point,d,true);
            l=r;
        }
    }
    if (policy==HalfPlaneEmptyPolicy::allow_empty && best->sum<0) return std::nullopt;
    return best;
}

} // namespace eez::daily
