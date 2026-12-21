#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SphereIntersections.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/SphereIntersections.hpp.html
#include "Geometry3D.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>

namespace eez::daily::geo3d {

struct Sphere {Vec center; long double radius;};
enum class SphereIntersectionKind {none,point,two_points,circle,coincident};
struct SphereLineIntersection {
    SphereIntersectionKind kind;
    std::array<Vec,2> points{};
};
struct SphereCircleIntersection {
    SphereIntersectionKind kind;
    Vec center{}, normal{};
    long double radius=0;
};

namespace sphere_intersections_detail {
inline void check(Sphere s,long double eps){
    if(!std::isfinite(s.radius)||s.radius<0||!std::isfinite(eps)||eps<0)
        throw std::invalid_argument("invalid sphere or tolerance");
}
inline long double half_chord(long double r,long double d){
    return std::sqrt(std::max(0.L,(r-d)*(r+d)));
}
} // namespace sphere_intersections_detail

inline SphereLineIntersection intersect_sphere_line(Sphere s,Line l,long double eps=0){
    using K=SphereIntersectionKind;
    sphere_intersections_detail::check(s,eps);
    auto u=detail::unit(l.direction),v=s.center-l.point;
    auto along=dot(u,v);
    auto d=norm(v-u*along);
    auto p=l.point+u*along;
    if(d-s.radius>eps)return {K::none};
    if(std::abs(d-s.radius)<=eps)return {K::point,{p,p}};
    auto step=u*sphere_intersections_detail::half_chord(s.radius,d);
    return {K::two_points,{p-step,p+step}};
}

inline SphereCircleIntersection intersect_sphere_plane(Sphere s,Plane p,long double eps=0){
    using K=SphereIntersectionKind;
    sphere_intersections_detail::check(s,eps);
    auto n=detail::unit(p.normal);
    auto offset=dot(n,s.center-p.point), distance=std::abs(offset);
    if(distance-s.radius>eps)return {K::none};
    auto foot=s.center-n*offset;
    if(std::abs(distance-s.radius)<=eps)return {K::point,foot};
    return {K::circle,foot,n,sphere_intersections_detail::half_chord(s.radius,distance)};
}

inline SphereCircleIntersection intersect_spheres(Sphere a,Sphere b,long double eps=0){
    using K=SphereIntersectionKind;
    sphere_intersections_detail::check(a,eps);sphere_intersections_detail::check(b,eps);
    auto v=b.center-a.center;
    auto d=norm(v),r=a.radius,s=b.radius;
    if(d==0){
        if(r!=s)return {K::none};
        if(r==0)return {K::point,a.center};
        return {K::coincident};
    }
    auto outer=r+s-d,inner=d-std::abs(r-s);
    if(outer<-eps||inner<-eps)return {K::none};
    auto n=v/d;
    if(outer<=eps||inner<=eps){
        auto t=(inner<outer&&s>r)?-r:r;
        return {K::point,a.center+n*t};
    }
    auto x=((r-s)/d*(r+s)+d)/2;
    auto diff=std::abs(r-s);
    auto radius=std::sqrt(outer*(r+s+d)*(inner/d)*((d+diff)/d))/2;
    return {K::circle,a.center+n*x,n,radius};
}

} // namespace eez::daily::geo3d
