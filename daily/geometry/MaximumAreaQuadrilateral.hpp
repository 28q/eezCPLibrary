#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MaximumAreaQuadrilateral.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/MaximumAreaQuadrilateral.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {

struct AreaQuadrilateral {
    std::array<std::size_t,4> indices;
    std::int64_t area_twice;
};

namespace quadrilateral_detail {
inline void validate(std::span<const IntPoint> p) {
    constexpr auto b = 1000000000LL;
    for (const auto v : p)
        if (v.x < -b || v.x > b || v.y < -b || v.y > b)
            throw std::invalid_argument("maximum area quadrilateral coordinate outside [-1e9,1e9]");
}
} // namespace quadrilateral_detail

inline std::optional<AreaQuadrilateral>
maximum_area_quadrilateral(std::span<const IntPoint> p) {
    quadrilateral_detail::validate(p);
    const auto n = p.size();
    std::optional<AreaQuadrilateral> best;
    for (std::size_t i=0; i<n; ++i) {
        for (std::size_t j=i+1; j<n; ++j) {
            std::int64_t mn = 0, mx = 0;
            std::size_t lo = 0, hi = 0;
            for (std::size_t k=0; k<n; ++k) {
                const auto a = cross(p[i],p[j],p[k]);
                if (a < mn) { mn = a; lo = k; }
                if (a > mx) { mx = a; hi = k; }
            }
            if (mn && mx && (!best || mx-mn > best->area_twice))
                best = AreaQuadrilateral{ {i,lo,j,hi}, mx-mn };
        }
    }
    return best;
}

// Requires the vertices of a strictly convex polygon in consecutive cyclic order.
inline std::optional<AreaQuadrilateral>
maximum_area_convex_quadrilateral(std::span<const IntPoint> p) {
    quadrilateral_detail::validate(p);
    const auto n = p.size();
    if (n < 4) return std::nullopt;
    const bool reverse = cross(p[0],p[1],p[2]) < 0;
    const auto index = [&](std::size_t i) {
        if (i >= n) i -= n;
        return reverse ? n - 1 - i : i;
    };
    const auto at = [&](std::size_t i) { return p[index(i)]; };
    AreaQuadrilateral best{{0,0,0,0},0};
    for (std::size_t i=0; i<n; ++i) {
        std::size_t a = i+1, b = i+3;
        for (std::size_t j=i+2; j+1<i+n; ++j) {
            b = std::max(b,j+1);
            auto lo = cross(at(i),at(a),at(j));
            while (a+1 < j) {
                const auto v = cross(at(i),at(a+1),at(j));
                if (v < lo) break;
                lo = v;
                ++a;
            }
            auto hi = cross(at(i),at(j),at(b));
            while (b+1 < i+n) {
                const auto v = cross(at(i),at(j),at(b+1));
                if (v < hi) break;
                hi = v;
                ++b;
            }
            if (lo+hi > best.area_twice)
                best = AreaQuadrilateral{ {index(i),index(a),index(j),index(b)}, lo+hi };
        }
    }
    return best;
}

} // namespace eez::daily
