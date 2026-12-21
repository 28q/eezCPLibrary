#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/IntegerGeometry.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html
#include <algorithm>
#include <compare>
#include <cstdint>

namespace eez::daily {

// Each coordinate must lie in [-10^9, 10^9].
struct IntPoint {
    std::int64_t x, y;
    friend auto operator<=>(const IntPoint&, const IntPoint&) = default;
};

constexpr std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
constexpr int orientation(IntPoint a, IntPoint b, IntPoint c) {
    auto v = cross(a, b, c);
    return (v > 0) - (v < 0);
}
constexpr bool on_segment(IntPoint a, IntPoint b, IntPoint p) {
    return cross(a, b, p) == 0 && std::min(a, b) <= p && p <= std::max(a, b);
}
constexpr std::int64_t squared_distance(IntPoint a, IntPoint b) {
    auto x = a.x - b.x, y = a.y - b.y;
    return x * x + y * y;
}

enum class SegmentRelation { disjoint, touch, proper_cross, overlap };
constexpr SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint c, IntPoint d) {
    using R = SegmentRelation;
    int x = orientation(a, b, c), y = orientation(a, b, d);
    int u = orientation(c, d, a), v = orientation(c, d, b);
    if (!(x || y || u || v)) {
        auto lo = std::max(std::min(a, b), std::min(c, d));
        auto hi = std::min(std::max(a, b), std::max(c, d));
        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;
    }
    if (x * y < 0 && u * v < 0) return R::proper_cross;
    if (on_segment(a, b, c) || on_segment(a, b, d) ||
        on_segment(c, d, a) || on_segment(c, d, b)) return R::touch;
    return R::disjoint;
}

} // namespace eez::daily
