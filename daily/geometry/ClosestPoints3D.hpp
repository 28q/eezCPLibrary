#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ClosestPoints3D.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ClosestPoints3D.hpp.html
#include "Geometry3D.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace eez::daily::geo3d {

struct SegmentClosestPair3D { Vec first,second; long double t,u,distance; };
struct TriangleClosestPoint3D { Vec point; std::array<long double,3> barycentric; long double distance; };

namespace closest_detail {
inline void check(Vec p) {
    if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z))
        throw std::invalid_argument("closest point requires finite coordinates");
}
inline long double parameter(Vec p,Vec a,Vec d,long double len) {
    if (len==0) return 0;
    return std::clamp(dot(p-a,d/len)/len,0.0L,1.0L);
}
} // namespace closest_detail

inline SegmentClosestPair3D closest_segment_pair(Vec a,Vec b,Vec c,Vec d,
                                                long double angular_eps=axis_eps) {
    detail::tolerances(0,angular_eps);
    for (auto p:{a,b,c,d}) closest_detail::check(p);
    auto x=b-a,y=d-c;
    const auto lx=norm(x),ly=norm(y);
    SegmentClosestPair3D best{a,c,0,0,norm(a-c)};
    auto try_pair=[&](long double t,long double u) {
        const auto p=a+x*t,q=c+y*u;
        const auto delta=norm(p-q);
        if (delta<best.distance) best={p,q,t,u,delta};
    };
    try_pair(0,closest_detail::parameter(a,c,y,ly));
    try_pair(1,closest_detail::parameter(b,c,y,ly));
    try_pair(closest_detail::parameter(c,a,x,lx),0);
    try_pair(closest_detail::parameter(d,a,x,lx),1);
    if (lx>0 && ly>0) {
        const auto e=x/lx,f=y/ly,n=cross(e,f),w=c-a;
        const auto sine=norm(n);
        if (sine>angular_eps) {
            const auto normal=n/sine;
            const auto t=(dot(cross(w,f),normal)/sine)/lx;
            const auto u=(dot(cross(w,e),normal)/sine)/ly;
            if (0<=t && t<=1 && 0<=u && u<=1) try_pair(t,u);
        }
    }
    return best;
}

inline TriangleClosestPoint3D closest_point_on_triangle(Vec p,Vec a,Vec b,Vec c,
                                                       long double angular_eps=axis_eps) {
    detail::tolerances(0,angular_eps);
    for (auto v:{p,a,b,c}) closest_detail::check(v);
    auto x=b-a,y=c-a,z=c-b;
    const auto lx=norm(x),ly=norm(y),lz=norm(z);
    TriangleClosestPoint3D best{a,{1,0,0},norm(p-a)};
    auto try_point=[&](Vec q,std::array<long double,3> weights) {
        const auto delta=norm(p-q);
        if (delta<best.distance) best={q,weights,delta};
    };
    const auto u=closest_detail::parameter(p,a,x,lx);
    const auto v=closest_detail::parameter(p,a,y,ly);
    const auto w=closest_detail::parameter(p,b,z,lz);
    try_point(a+x*u,{1-u,u,0});
    try_point(a+y*v,{1-v,0,v});
    try_point(b+z*w,{0,1-w,w});
    if (lx>0 && ly>0) {
        const auto e=x/lx,f=y/ly,n=cross(e,f),off=p-a;
        const auto sine=norm(n);
        if (sine>angular_eps) {
            const auto normal=n/sine;
            const auto s=(dot(cross(off,f),normal)/sine)/lx;
            const auto t=(dot(cross(e,off),normal)/sine)/ly;
            if (s>=0 && t>=0 && s+t<=1) try_point(a+x*s+y*t,{1-s-t,s,t});
        }
    }
    return best;
}

} // namespace eez::daily::geo3d
