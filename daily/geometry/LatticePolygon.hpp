#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LatticePolygon.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/LatticePolygon.hpp.html
#include "SimplePolygon.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct LatticePolygonCounts {
    std::uint64_t area_twice, boundary, interior;
};

// Simple outer ring, disjoint simple holes strictly inside it. Orientation is irrelevant.
inline LatticePolygonCounts lattice_polygon_counts(
    std::span<const IntPoint> outer, std::span<const std::vector<IntPoint>> holes = {}) {
    using U = std::uint64_t;
    const auto magnitude = [](std::int64_t x) {
        return x < 0 ? U(0) - U(x) : U(x);
    };
    const auto area = [&](std::span<const IntPoint> ring) {
        if (ring.size() < 3) throw std::invalid_argument("lattice ring has fewer than three vertices");
        auto a = magnitude(signed_area_twice(ring));
        if (a == 0) throw std::invalid_argument("zero lattice ring area");
        return a;
    };
    U a = area(outer), b = 0;
    const auto add_boundary = [&](std::span<const IntPoint> ring) {
        auto p = ring.back();
        for (auto q : ring) {
            auto g = std::gcd(magnitude(q.x - p.x), magnitude(q.y - p.y));
            if (g == 0) throw std::invalid_argument("repeated lattice ring vertex");
            if (b > std::numeric_limits<U>::max() - g)
                throw std::overflow_error("lattice polygon boundary overflow");
            b += g;
            p = q;
        }
    };
    add_boundary(outer);
    for (const auto& h : holes) {
        auto z = area(h);
        if (z >= a) throw std::invalid_argument("holes consume the outer area");
        a -= z;
        add_boundary(h);
    }
    auto left = a / 2 + 1;
    if ((a ^ b) & 1 || left < b / 2 || left - b / 2 < holes.size())
        throw std::invalid_argument("inconsistent lattice polygon");
    return {a, b, left - b / 2 - holes.size()};
}

} // namespace eez::daily
