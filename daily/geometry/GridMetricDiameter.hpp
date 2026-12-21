#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridMetricDiameter.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/GridMetricDiameter.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>

namespace eez::daily {

enum class GridMetric { manhattan, chebyshev };
struct GridMetricDiameter {
    std::size_t first, second;
    std::int64_t distance;
};

inline std::optional<GridMetricDiameter> grid_metric_diameter(
        std::span<const IntPoint> p, GridMetric metric = GridMetric::manhattan) {
    if (p.empty()) return std::nullopt;
    if (p.size() == 1) return GridMetricDiameter{0,0,0};
    auto key = [&](IntPoint a) -> std::array<std::int64_t,2> {
        if (metric == GridMetric::manhattan) return {a.x + a.y, a.x - a.y};
        return {a.x, a.y};
    };
    std::array<std::size_t,2> lo{}, hi{};
    auto lower = key(p.front()), upper = lower;
    for (std::size_t i = 1; i < p.size(); ++i) {
        auto x = key(p[i]);
        for (int j = 0; j < 2; ++j) {
            if (x[j] < lower[j]) { lower[j] = x[j]; lo[j] = i; }
            if (x[j] > upper[j]) { upper[j] = x[j]; hi[j] = i; }
        }
    }
    GridMetricDiameter best{0,1,0};
    for (int j = 0; j < 2; ++j) {
        const auto d = upper[j] - lower[j];
        const auto [a,b] = std::minmax(lo[j], hi[j]);
        if (d > best.distance || (d > 0 && d == best.distance &&
            std::pair{a,b} < std::pair{best.first,best.second})) best = {a,b,d};
    }
    return best;
}

} // namespace eez::daily
