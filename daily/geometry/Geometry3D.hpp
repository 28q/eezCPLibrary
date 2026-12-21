#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/Geometry3D.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/Geometry3D.hpp.html
#include <cmath>
#include <limits>
#include <stdexcept>

namespace eez::daily::geo3d {

struct Vec {
    long double x,y,z;
    friend Vec operator+(Vec a, Vec b) { return {a.x+b.x,a.y+b.y,a.z+b.z}; }
    friend Vec operator-(Vec a, Vec b) { return {a.x-b.x,a.y-b.y,a.z-b.z}; }
    friend Vec operator*(Vec a, long double k) { return {a.x*k,a.y*k,a.z*k}; }
    friend Vec operator/(Vec a, long double k) { return {a.x/k,a.y/k,a.z/k}; }
};
inline long double dot(Vec a, Vec b) { return a.x*b.x+a.y*b.y+a.z*b.z; }
inline Vec cross(Vec a, Vec b) { return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x}; }
inline long double norm(Vec a) { return std::hypot(a.x,a.y,a.z); }
inline long double volume_six(Vec a, Vec b, Vec c, Vec d) { return dot(cross(b-a,c-a),d-a); }

struct Plane { Vec point, normal; };
struct Line { Vec point, direction; };
enum class Hit { none, unique, contained };
struct LinePlaneHit { Hit kind; Vec point; long double parameter; };
struct PlanePlaneHit { Hit kind; Line line; };
inline constexpr long double axis_eps = 64 * std::numeric_limits<long double>::epsilon();

namespace detail {
inline Vec unit(Vec v) {
    const auto d = norm(v);
    if (d == 0 || !std::isfinite(d)) throw std::invalid_argument("invalid 3D direction");
    return v / d;
}
inline void tolerances(long double linear, long double angular) {
    if (!std::isfinite(linear) || linear < 0 || !std::isfinite(angular) || angular < 0 || angular >= 1)
        throw std::invalid_argument("invalid geometry tolerance");
}
} // namespace detail

inline LinePlaneHit intersect_line_plane(Line l, Plane p, long double distance_eps = 0,
                                         long double angular_eps = axis_eps) {
    detail::tolerances(distance_eps, angular_eps);
    auto n = detail::unit(p.normal), d = detail::unit(l.direction);
    const auto offset = dot(n,p.point-l.point), speed = dot(n,d);
    if (std::abs(speed) <= angular_eps)
        return {std::abs(offset) <= distance_eps ? Hit::contained : Hit::none,{},0};
    const auto len = offset / speed;
    return {Hit::unique,l.point+d*len,len/norm(l.direction)};
}

inline LinePlaneHit intersect_segment_plane(Vec a, Vec b, Plane p, long double distance_eps = 0) {
    detail::tolerances(distance_eps,0);
    auto n = detail::unit(p.normal);
    const auto x = dot(n,a-p.point), y = dot(n,b-p.point);
    const bool on_a = std::abs(x) <= distance_eps, on_b = std::abs(y) <= distance_eps;
    if (on_a && on_b) {
        if (norm(b-a) != 0) return {Hit::contained,{},0};
        return {Hit::unique,a,0};
    }
    if (on_a) return {Hit::unique,a,0};
    if (on_b) return {Hit::unique,b,1};
    if ((x < 0) == (y < 0)) return {Hit::none,{},0};
    const auto t = x / (x - y);
    return {Hit::unique,a+(b-a)*t,t};
}

inline PlanePlaneHit intersect_planes(Plane a, Plane b, long double distance_eps = 0,
                                     long double angular_eps = axis_eps) {
    detail::tolerances(distance_eps,angular_eps);
    auto n = detail::unit(a.normal), m = detail::unit(b.normal), d = cross(n,m);
    const auto len = norm(d), off = dot(m,b.point-a.point);
    if (len <= angular_eps)
        return {std::abs(off) <= distance_eps ? Hit::contained : Hit::none,{}};
    d = d / len;
    return {Hit::unique,{a.point+cross(d,n)*(off/len),d}};
}

} // namespace eez::daily::geo3d
