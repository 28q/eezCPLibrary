#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridDistanceTransform.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/GridDistanceTransform.hpp.html
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct GridNearestFeature {
    std::int64_t distance_squared = -1;
    std::int64_t row = -1, column = -1;
};

// Exact squared Euclidean distances; ties use lexicographically smallest (row,column).
inline std::vector<std::vector<GridNearestFeature>>
grid_euclidean_distance_transform(const std::vector<std::vector<bool>>& feature) {
    using I = std::int64_t;
    constexpr std::size_t limit = 1'000'000'000;
    const auto w = feature.empty() ? 0 : feature.front().size();
    if (feature.size() > limit || w > limit)
        throw std::length_error("distance grid axis too large");
    const I n = feature.size(), m = w;
    std::vector<std::vector<GridNearestFeature>> out;
    out.reserve(n);
    for (I i = 0; i < n; ++i) {
        if (feature[i].size() != w) throw std::invalid_argument("ragged distance grid");
        auto& row = out.emplace_back(w);
        I last = -1;
        for (I j = 0; j < m; ++j) {
            if (feature[i][j]) last = j;
            if (last >= 0) row[j] = {(j-last)*(j-last), i, last};
        }
        last = -1;
        for (I j = m; j-- > 0;) {
            if (feature[i][j]) last = j;
            if (last < 0) continue;
            I d = (last-j)*(last-j);
            if (row[j].distance_squared < 0 || d < row[j].distance_squared)
                row[j] = {d, i, last};
        }
    }
    struct Arc { I first, row, col, cost; };
    std::vector<Arc> hull;
    hull.reserve(n);
    for (I j = 0; j < m; ++j) {
        hull.clear();
        for (I i = 0; i < n; ++i) {
            auto [d, row, col] = out[i][j];
            if (d < 0) continue;
            I first = 0;
            while (!hull.empty()) {
                const auto& p = hull.back();
                const I numer = d + i*i - p.cost - p.row*p.row;
                const I den = 2*(i-p.row);
                // First integer where this parabola wins strictly (earlier row wins ties).
                first = numer/den - (numer%den < 0) + 1;
                if (first > p.first) break;
                hull.pop_back();
            }
            if (hull.empty()) first = 0;
            if (first < n) hull.push_back({first, row, col, d});
        }
        if (hull.empty()) continue;
        std::size_t k = 0;
        for (I i = 0; i < n; ++i) {
            if (k+1 < hull.size() && hull[k+1].first == i) ++k;
            const auto& p = hull[k];
            const auto dy = i-p.row;
            out[i][j] = {dy*dy+p.cost, p.row, p.col};
        }
    }
    return out;
}

} // namespace eez::daily
