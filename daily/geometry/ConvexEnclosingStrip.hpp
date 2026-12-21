#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexEnclosingStrip.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexEnclosingStrip.hpp.html
#include "IntegerGeometry.hpp"
#include <cmath>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>

namespace eez::daily {

struct ConvexEnclosingStrip {
    std::size_t edge_start, opposite;
    long double width;
};

// Strict CCW convex vertices, without a repeated endpoint.
inline std::optional<ConvexEnclosingStrip> minimum_convex_strip(std::span<const IntPoint> p) {
    const auto n = p.size();
    if (n == 0) return std::nullopt;
    if (n < 3) return ConvexEnclosingStrip{0,n-1,0};
    ConvexEnclosingStrip best{0,0,std::numeric_limits<long double>::infinity()};
    for (std::size_t i = 0, j = 1; i < n; ++i) {
        const auto k = (i + 1) % n;
        auto area = [&](std::size_t m) { return cross(p[i],p[k],p[m]); };
        while (area((j + 1) % n) > area(j)) j = (j + 1) % n;
        const auto width = area(j) / std::sqrt(static_cast<long double>(squared_distance(p[i],p[k])));
        if (width < best.width) best = {i,j,width};
    }
    return best;
}

} // namespace eez::daily
