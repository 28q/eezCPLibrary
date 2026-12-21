#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexPolygonClip.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexPolygonClip.hpp.html
#include "PlanarProjection.hpp"
#include <cmath>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily::planar {

// Keep the left closed half-plane of a->b, expanded outward by 'expand'.
inline std::vector<Point> clip_left(std::span<const Point> polygon, Point a, Point b,
                                    long double expand = 0) {
    const auto u = unit_vector(b - a);
    if (!std::isfinite(expand) || expand < 0) throw std::invalid_argument("invalid half-plane expansion");
    if (polygon.empty()) return {};
    std::vector<Point> result;
    auto add = [&](Point v) { if (result.empty() || result.back() != v) result.push_back(v); };
    auto signed_distance = [&](Point v) { return cross(u, v - a) + expand; };
    Point p = polygon.back();
    auto s = signed_distance(p);
    for (Point q : polygon) {
        const auto t = signed_distance(q);
        if ((s < 0 && t > 0) || (s > 0 && t < 0)) {
            const auto ps = std::abs(s), qs = std::abs(t), sum = ps + qs;
            // Symmetric on reversed edges, including a two-vertex polygon.
            add((qs / sum) * p + (ps / sum) * q);
        }
        if (t >= 0) add(q);
        p = q;
        s = t;
    }
    if (result.size() > 1 && result.front() == result.back()) result.pop_back();
    return result;
}

// clipper must be a nondegenerate CCW convex polygon, with no zero-length edges.
inline std::vector<Point> intersect_convex_polygons(std::span<const Point> subject,
                                                    std::span<const Point> clipper) {
    if (clipper.size() < 3) throw std::invalid_argument("clipper needs three vertices");
    std::vector<Point> result(subject.begin(), subject.end());
    for (std::size_t i = 0; i < clipper.size() && !result.empty(); ++i)
        result = clip_left(result, clipper[i], clipper[(i + 1) % clipper.size()]);
    return result;
}

} // namespace eez::daily::planar
