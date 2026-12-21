#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexHull.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <vector>

namespace eez::daily {

// Counterclockwise from the lexicographic minimum, without a repeated endpoint.
inline std::vector<IntPoint> convex_hull(std::vector<IntPoint> p, bool keep_collinear = false) {
    std::sort(p.begin(), p.end());
    p.erase(std::unique(p.begin(), p.end()), p.end());
    if (p.size() < 3) return p;
    if (keep_collinear &&
        std::all_of(p.begin(), p.end(), [&](IntPoint x) { return cross(p.front(), p.back(), x) == 0; }))
        return p;
    std::vector<IntPoint> h;
    auto add = [&](IntPoint x, std::size_t start) {
        while (h.size() >= start + 2) {
            auto z = cross(h[h.size() - 2], h.back(), x);
            if (z > 0 || (keep_collinear && z == 0)) break;
            h.pop_back();
        }
        h.push_back(x);
    };
    for (auto x : p) add(x, 0);
    const auto start = h.size() - 1;
    for (std::size_t i = p.size() - 1; i > 0; --i) add(p[i - 1], start);
    h.pop_back();
    return h;
}

} // namespace eez::daily
