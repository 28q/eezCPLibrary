#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexAreaChord.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexAreaChord.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {

struct ConvexAreaChord {
    std::size_t first, last;
    std::uint64_t area_twice, polygon_area_twice;
    std::uint64_t error_whole;
    std::uint32_t error_numerator, error_denominator;
};

// Polygon vertices in cyclic order, either orientation, no repeated vertices.
// Collinear consecutive vertices are allowed; both returned pieces have positive area.
inline std::optional<ConvexAreaChord>
closest_convex_area_chord(std::span<const IntPoint> polygon, std::uint32_t numerator,
                         std::uint32_t denominator) {
    using U = std::uint64_t;
    using Id = std::size_t;
    if (!denominator || numerator > denominator)
        throw std::invalid_argument("convex area chord fraction outside [0,1]");
    for (const auto p : polygon)
        if (p.x < -1000000000LL || p.x > 1000000000LL ||
            p.y < -1000000000LL || p.y > 1000000000LL)
            throw std::invalid_argument("convex area chord coordinate outside [-1e9,1e9]");
    const Id n = polygon.size();
    if (n < 4) return std::nullopt;
    const auto at = [&](Id i) { return polygon[i<n ? i : i-n]; };
    const auto triangle = [&](Id i,Id j,Id k) -> U {
        const auto c=cross(at(i),at(j),at(k));
        return c<0 ? U(-c) : U(c);
    };
    U total=0;
    for (Id i=1; i+1<n; ++i) total+=triangle(0,i,i+1);
    if (total < 2) return std::nullopt;

    // Separate the target into integer and fractional parts without total*numerator.
    const U b=denominator, small=(total%b)*numerator;
    const U whole=(total/b)*numerator+small/b, frac=small%b;
    const U threshold=std::clamp(whole+(frac!=0),U(1),total-1);
    std::optional<ConvexAreaChord> best;
    const auto consider = [&](Id i,Id j,U a) {
        if (!a || a==total) return;
        const std::pair<U,U> error = a<=whole ? std::pair{whole-a,frac} :
            (frac ? std::pair{a-whole-1,b-frac} : std::pair{a-whole,U(0)});
        if (!best || error < std::pair<U,U>{best->error_whole,best->error_numerator})
            best=ConvexAreaChord{i,j<n ? j : j-n,a,total,error.first,
                                static_cast<std::uint32_t>(error.second),denominator};
    };

    Id j=1;
    U area=0;
    for (Id i=0; i<n; ++i) {
        while (j<i+2 || (j+2<i+n && area<threshold)) {
            area+=triangle(i,j,j+1);
            ++j;
        }
        consider(i,j,area);
        if (j>i+2) consider(i,j-1,area-triangle(i,j-1,j));
        area-=triangle(i,i+1,j);
    }
    return best;
}

} // namespace eez::daily
