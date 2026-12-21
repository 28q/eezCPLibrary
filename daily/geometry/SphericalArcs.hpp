#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SphericalArcs.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/SphericalArcs.hpp.html
#include "Geometry3D.hpp"
#include <cmath>
#include <numbers>
#include <stdexcept>
#include <vector>

namespace eez::daily::spherical {
using geo3d::Vec;

inline Vec from_latitude_longitude(long double lat,long double lon) {
    auto c=std::cos(lat);
    return {c*std::cos(lon),c*std::sin(lon),std::sin(lat)};
}
inline long double angular_distance(Vec a,Vec b) {
    auto u=geo3d::detail::unit(a), v=geo3d::detail::unit(b);
    return std::atan2(norm(cross(u,v)),dot(u,v));
}

namespace detail {
struct Arc {Vec a,b,n; long double length;};
inline Arc minor(Vec a,Vec b,long double eps) {
    a=geo3d::detail::unit(a);
    b=geo3d::detail::unit(b);
    auto n=cross(a,b);
    auto len=norm(n);
    auto theta=std::atan2(len,dot(a,b));
    if (theta>=std::numbers::pi_v<long double>-eps)
        throw std::invalid_argument("antipodal minor arc is not unique");
    if (theta<=eps) return {a,a,{},0};
    return {a,b,n/len,theta};
}
inline void check_eps(long double eps) {
    if (!std::isfinite(eps) || eps<geo3d::axis_eps || eps>=0.01L)
        throw std::invalid_argument("invalid spherical tolerance");
}
inline bool contains(Arc a,Vec x,long double eps) {
    if (a.length==0) return dot(a.a,x)>0 && norm(cross(a.a,x))<=eps;
    if (std::abs(dot(a.n,x))>eps) return false;
    auto s=std::atan2(dot(a.n,cross(a.a,x)),dot(a.a,x));
    return s>=-eps && s<=a.length+eps;
}
} // namespace detail

inline Vec interpolate_minor_arc(Vec a,Vec b,long double t,long double eps=geo3d::axis_eps) {
    detail::check_eps(eps);
    if (!std::isfinite(t)||t<0||t>1) throw std::invalid_argument("invalid arc fraction");
    auto p=detail::minor(a,b,eps);
    if (t==0 || p.length==0) return p.a;
    if (t==1) return p.b;
    auto ang=p.length*t;
    return geo3d::detail::unit(p.a*std::cos(ang)+cross(p.n,p.a)*std::sin(ang));
}

// Empty, a unique crossing, or endpoints of a positive-length coincident overlap.
inline std::vector<Vec> intersect_minor_arcs(
    Vec a,Vec b,Vec c,Vec d,long double eps=geo3d::axis_eps) {
    detail::check_eps(eps);
    auto u=detail::minor(a,b,eps), v=detail::minor(c,d,eps);
    if (u.length==0) return detail::contains(v,u.a,eps)?std::vector<Vec>{u.a}:std::vector<Vec>{};
    if (v.length==0) return detail::contains(u,v.a,eps)?std::vector<Vec>{v.a}:std::vector<Vec>{};
    auto x=cross(u.n,v.n);
    auto len=norm(x);
    std::vector<Vec> out;
    if (len>eps) {
        x=x/len;
        // Exact minor arcs cannot both contain antipodal candidates.
        for (auto p:{x,x*(-1)})
            if (detail::contains(u,p,eps)&&detail::contains(v,p,eps)) return {p};
    } else {
        for (auto p:{u.a,u.b,v.a,v.b}) {
            if (!detail::contains(u,p,eps)||!detail::contains(v,p,eps)) continue;
            bool repeat=false;
            for (auto q:out) repeat|=dot(p,q)>0 && norm(cross(p,q))<=eps;
            if (!repeat) out.push_back(p);
        }
        if (out.size()>1) {
            const auto signed_angle=[&](Vec p) {
                return std::atan2(dot(u.n,cross(u.a,p)),dot(u.a,p));
            };
            auto from=out.front(), to=from;
            for (auto p:out) {
                if (signed_angle(p)<signed_angle(from)) from=p;
                if (signed_angle(p)>signed_angle(to)) to=p;
            }
            return {from,to};
        }
    }
    return out;
}

} // namespace eez::daily::spherical
