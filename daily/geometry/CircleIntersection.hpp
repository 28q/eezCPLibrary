#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CircleIntersection.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/CircleIntersection.hpp.html
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace eez::daily {

struct RealPoint { long double x, y; };
struct Circle { RealPoint center; long double radius; };
enum class IntersectionCount { none, one, two, coincident };
struct CircleIntersection {
    IntersectionCount count;
    std::array<RealPoint, 2> points{};
};

namespace circle_intersection_detail {
inline CircleIntersection chord(RealPoint p, RealPoint normal, long double half, bool tangent) {
    if (tangent) return {IntersectionCount::one, {p, p}};
    return {IntersectionCount::two, {{{p.x - half * normal.x, p.y - half * normal.y},
                                      {p.x + half * normal.x, p.y + half * normal.y}}}};
}
inline void validate(Circle c, long double eps) {
    if (!std::isfinite(c.radius) || c.radius < 0 || !std::isfinite(eps) || eps < 0)
        throw std::invalid_argument("invalid radius or epsilon");
}
}

inline constexpr long double circle_intersection_epsilon =
    64 * std::numeric_limits<long double>::epsilon();

// Intersection with the infinite line through distinct points a and b.
inline CircleIntersection intersect_circle_line(Circle c, RealPoint a, RealPoint b,
                                                long double eps = circle_intersection_epsilon) {
    using namespace circle_intersection_detail;
    validate(c, eps);
    auto dx = b.x - a.x, dy = b.y - a.y, len = std::hypot(dx, dy);
    if (len == 0) throw std::invalid_argument("line needs distinct points");
    RealPoint d{dx / len, dy / len};
    const auto v = (c.center.x - a.x) * d.y - (c.center.y - a.y) * d.x;
    auto h = std::abs(v), r = c.radius, tol = eps * std::max(h, r);
    if (h - r > tol) return {IntersectionCount::none};
    RealPoint foot{c.center.x - v * d.y, c.center.y + v * d.x};
    const bool tangent = std::abs(h - r) <= tol;
    return chord(foot, d, tangent ? 0 : std::sqrt((r - h) * (r + h)), tangent);
}

inline CircleIntersection intersect_circles(Circle a, Circle b,
                                           long double eps = circle_intersection_epsilon) {
    using namespace circle_intersection_detail;
    validate(a, eps); validate(b, eps);
    auto dx = b.center.x - a.center.x, dy = b.center.y - a.center.y;
    auto d = std::hypot(dx, dy), r = a.radius, s = b.radius;
    if (d == 0) {
        if (r != s) return {IntersectionCount::none};
        if (r == 0) return {IntersectionCount::one, {a.center, a.center}};
        return {IntersectionCount::coincident};
    }
    const auto sum = r + s, diff = std::abs(r - s);
    const auto outer_tol = eps * std::max(d, sum), inner_tol = eps * std::max(d, diff);
    const auto outer = sum - d, inner = d - diff;
    if (outer < -outer_tol || inner < -inner_tol) return {IntersectionCount::none};
    const auto x = ((r - s) / d * (r + s) + d) / 2;
    RealPoint v{dx / d, dy / d}, mid{a.center.x + x * v.x, a.center.y + x * v.y};
    const bool tangent = outer <= outer_tol || inner <= inner_tol;
    // Factorization avoids subtracting nearly equal squares close to tangency.
    auto half = tangent ? 0 : std::sqrt((outer * (sum + d)) * ((inner / d) * ((d + diff) / d))) / 2;
    return chord(mid, {-v.y, v.x}, half, tangent);
}

} // namespace eez::daily
