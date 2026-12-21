#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PlanarProjection.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarProjection.hpp.html
#include <algorithm>
#include <complex>
#include <stdexcept>

namespace eez::daily::planar {

using Point = std::complex<long double>;
inline long double dot(Point a, Point b) {
    return a.real() * b.real() + a.imag() * b.imag();
}
inline long double cross(Point a, Point b) {
    return a.real() * b.imag() - a.imag() * b.real();
}
inline Point unit_vector(Point a) {
    auto len = std::abs(a);
    if (len == 0) throw std::invalid_argument("zero planar direction");
    return a / len;
}
inline Point project_line(Point p, Point a, Point b) {
    const auto u = unit_vector(b - a);
    return a + dot(p - a, u) * u;
}
inline Point project_segment(Point p, Point a, Point b) {
    const auto d = b - a;
    const auto len = std::abs(d);
    if (len == 0) return a;
    const auto u = d / len;
    const auto t = dot(p - a, u);
    return t <= 0 ? a : t >= len ? b : a + t * u;
}
inline Point reflect_line(Point p, Point a, Point b) {
    auto foot = project_line(p, a, b);
    return foot + (foot - p);
}
inline long double distance_line(Point p, Point a, Point b) {
    return std::abs(cross(unit_vector(b - a), p - a));
}
inline long double distance_segment(Point p, Point a, Point b) {
    return std::abs(p - project_segment(p, a, b));
}

} // namespace eez::daily::planar
