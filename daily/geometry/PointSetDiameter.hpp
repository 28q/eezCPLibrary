#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PointSetDiameter.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PointSetDiameter.hpp.html
#include "ConvexHull.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {

struct PointSetDiameter {
    std::size_t first, second;
    std::int64_t distance_squared;
};

// Choose the lexicographically smallest sorted index pair among ties.
inline std::optional<PointSetDiameter> point_set_diameter(std::span<const IntPoint> p) {
    if (p.empty()) return std::nullopt;
    auto h = convex_hull(std::vector<IntPoint>(p.begin(), p.end()));
    if (h.size() == 1) return PointSetDiameter{0, p.size() > 1 ? std::size_t{1} : std::size_t{0}, 0};
    std::vector<std::pair<IntPoint, std::size_t>> keys;
    keys.reserve(p.size());
    for (std::size_t i = 0; i < p.size(); ++i) keys.emplace_back(p[i], i);
    std::sort(keys.begin(), keys.end());
    std::vector<std::size_t> ids;
    for (auto q : h) ids.push_back(std::lower_bound(keys.begin(), keys.end(), std::pair{q, std::size_t{0}})->second);
    PointSetDiameter best{0, 0, -1};
    auto test = [&](std::size_t i, std::size_t j) {
        auto [a, b] = std::minmax(ids[i], ids[j]);
        auto d = squared_distance(h[i], h[j]);
        if (d > best.distance_squared ||
            (d == best.distance_squared && std::pair{a, b} < std::pair{best.first, best.second}))
            best = {a, b, d};
    };
    const auto m = h.size();
    if (m == 2) test(0, 1);
    else for (std::size_t i = 0, j = 1; i < m; ++i) {
        auto ni = (i + 1) % m;
        auto area = [&](std::size_t k) { return cross(h[i], h[ni], h[k]); };
        while (area((j + 1) % m) > area(j)) j = (j + 1) % m;
        test(i, j); test(ni, j);
        auto nj = (j + 1) % m;
        if (area(j) == area(nj)) { test(i, nj); test(ni, nj); }
    }
    return best;
}

} // namespace eez::daily
