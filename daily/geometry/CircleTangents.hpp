#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CircleTangents.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/CircleTangents.hpp.html
#include "PlanarProjection.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily::planar {

inline constexpr long double tangent_eps = 64 * std::numeric_limits<long double>::epsilon();

struct CircleTangent {
    Point first, second, normal;
    bool external;
};
struct CommonTangents {
    bool infinite;
    std::vector<CircleTangent> lines;
};

namespace tangent_detail {
inline void validate(long double r, long double eps) {
    if (!std::isfinite(r) || r <= 0 || !std::isfinite(eps) || eps < 0 || eps >= 1)
        throw std::invalid_argument("invalid tangent radius or epsilon");
}
template<class Add>
void normals(Point d, long double len, long double delta, long double eps, Add add) {
    const auto gap = len - std::abs(delta), tol = eps * std::max(len, std::abs(delta));
    if (gap < -tol) return;
    const auto u = d / len;
    if (gap <= tol) { add(delta < 0 ? -u : u); return; }
    const auto q = delta / len;
    const auto h = std::sqrt((gap / len) * (1 + std::abs(q)));
    const Point v{-u.imag(), u.real()};
    add(q * u - h * v);
    add(q * u + h * v);
}
} // namespace tangent_detail

inline std::vector<Point> tangent_points(Point center, long double radius, Point source,
                                          long double eps = tangent_eps) {
    tangent_detail::validate(radius, eps);
    const auto d = source - center;
    const auto len = std::abs(d);
    std::vector<Point> points;
    if (len != 0) tangent_detail::normals(d, len, radius, eps, [&](Point n) {
        points.push_back(center + radius * n);
    });
    return points;
}

// Tangent line represented by the first contact and unit normal.
inline CommonTangents common_tangents(Point a, long double r, Point b, long double s,
                                      long double eps = tangent_eps) {
    tangent_detail::validate(r, eps);
    tangent_detail::validate(s, eps);
    const auto d = b - a;
    const auto len = std::abs(d);
    if (len == 0) return {r == s, {}};
    std::vector<CircleTangent> lines;
    for (bool external : {true, false}) {
        const auto t = external ? s : -s;
        tangent_detail::normals(d, len, r - t, eps, [&](Point n) {
            lines.push_back({a + r * n, b + t * n, n, external});
        });
    }
    return {false, std::move(lines)};
}

} // namespace eez::daily::planar
