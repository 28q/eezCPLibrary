#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PointLineCover.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PointLineCover.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct PointCoverLine {
    std::size_t first, second;
    // Distinct IDs describe their supporting line. Identical IDs describe y = points[first].y.
};

// Returns at most k lines covering the input, or nullopt. Not a minimum-cardinality witness.
inline std::optional<std::vector<PointCoverLine>>
point_line_cover(std::span<const IntPoint> points, std::size_t k) {
    using Id = std::size_t;
    for (const auto p : points)
        if (p.x < -1000000000LL || p.x > 1000000000LL ||
            p.y < -1000000000LL || p.y > 1000000000LL)
            throw std::invalid_argument("point_line_cover coordinate outside [-1e9,1e9]");
    if (points.empty()) return std::vector<PointCoverLine>{};
    if (k == 0) return std::nullopt;
    std::vector<Id> ids(points.size());
    std::iota(ids.begin(), ids.end(), Id(0));
    std::sort(ids.begin(), ids.end(), [&](Id a, Id b) {
        return points[a] != points[b] ? points[a] < points[b] : a < b;
    });
    ids.erase(std::unique(ids.begin(), ids.end(), [&](Id a, Id b) {
        return points[a] == points[b];
    }), ids.end());
    std::vector<PointCoverLine> out;
    const auto dfs = [&](auto&& self, const std::vector<Id>& rem, Id left) -> bool {
        const Id m = rem.size();
        if (m == 0) return true;
        if (left == 0) return false;
        if (left >= m / 2 + m % 2) {
            for (Id i = 0; i + 1 < m; i += 2)
                out.push_back({rem[i], rem[i + 1]});
            if (m % 2) out.push_back({rem.back(), rem.back()});
            return true;
        }
        std::vector<Id> next;
        next.reserve(m - 2);
        // At least two of these left+1 distinct positions share a line in any solution.
        for (Id i = 0; i <= left; ++i) {
            for (Id j = 0; j < i; ++j) {
                const Id a = rem[j], b = rem[i];
                next.clear();
                for (const Id c : rem)
                    if (cross(points[a], points[b], points[c]) != 0) next.push_back(c);
                out.push_back({a, b});
                if (self(self, next, left - 1)) return true;
                out.pop_back();
            }
        }
        return false;
    };
    if (!dfs(dfs, ids, k)) return std::nullopt;
    return out;
}

} // namespace eez::daily
