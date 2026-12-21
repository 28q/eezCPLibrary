#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SimplePolygon.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html
#include "IntegerGeometry.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {

inline std::int64_t signed_area_twice(std::span<const IntPoint> p) {
    std::int64_t sum = 0;
    for (std::size_t i = 0, j = p.empty() ? 0 : p.size() - 1; i < p.size(); j = i++) {
        const auto a = p[j], b = p[i];
        const auto v = a.x * b.y - a.y * b.x;
        if ((v > 0 && sum > std::numeric_limits<std::int64_t>::max() - v) ||
            (v < 0 && sum < std::numeric_limits<std::int64_t>::min() - v))
            throw std::overflow_error("polygon signed area prefix overflows");
        sum += v;
    }
    return sum;
}

enum class PolygonLocation { outside, boundary, inside };
inline PolygonLocation polygon_location(std::span<const IntPoint> p, IntPoint q) {
    bool inside = false;
    for (std::size_t i = 0, j = p.empty() ? 0 : p.size() - 1; i < p.size(); j = i++) {
        auto a = p[j], b = p[i];
        if (on_segment(a, b, q)) return PolygonLocation::boundary;
        if (a.y > b.y) std::swap(a, b);
        if (a.y <= q.y && q.y < b.y && cross(a, b, q) > 0) inside = !inside;
    }
    return inside ? PolygonLocation::inside : PolygonLocation::outside;
}

} // namespace eez::daily
