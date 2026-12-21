#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ManhattanNearest.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanNearest.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <tuple>
#include <vector>

namespace eez::daily {

struct ManhattanNeighbor { std::size_t id; std::int64_t distance; };

// Coordinates are in [-10^9,10^9]. Ties favor the smallest site index.
inline std::vector<std::optional<ManhattanNeighbor>> manhattan_nearest(
    std::span<const IntPoint> sites, std::span<const IntPoint> queries) {
    using I = std::int64_t;
    using Index = std::size_t;
    const auto none = std::numeric_limits<Index>::max();
    struct Event {
        I x, y;
        bool query;
        Index id;
    };
    struct Best { I score = 0; Index id = std::numeric_limits<Index>::max(); };
    const auto better = [](Best a, Best b) {
        return b.id == std::numeric_limits<Index>::max() ||
               (a.id != std::numeric_limits<Index>::max() &&
                (a.score > b.score || (a.score == b.score && a.id < b.id)));
    };
    std::vector<std::optional<ManhattanNeighbor>> out(queries.size());
    if (sites.empty() || queries.empty()) return out;
    for (I sx : {-1, 1}) for (I sy : {-1, 1}) {
        std::vector<Event> events;
        std::vector<I> ys;
        for (Index i = 0; i < sites.size(); ++i) {
            events.push_back({sx * sites[i].x, sy * sites[i].y, false, i});
            ys.push_back(sy * sites[i].y);
        }
        for (Index i = 0; i < queries.size(); ++i)
            events.push_back({sx * queries[i].x, sy * queries[i].y, true, i});
        std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) {
            return std::tie(a.x, a.query) < std::tie(b.x, b.query);
        });
        std::sort(ys.begin(), ys.end());
        ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
        std::vector<Best> fw(ys.size() + 1);
        for (auto e : events) {
            Index k = std::upper_bound(ys.begin(), ys.end(), e.y) - ys.begin();
            if (!e.query) {
                const Best v{e.x + e.y, e.id};
                for (; k < fw.size(); k += k & (Index(0) - k))
                    if (better(v, fw[k])) fw[k] = v;
            } else {
                Best got;
                for (; k; k &= k - 1)
                    if (better(fw[k], got)) got = fw[k];
                if (got.id == none) continue;
                auto d = e.x + e.y - got.score;
                auto& ans = out[e.id];
                if (!ans || std::tie(d, got.id) < std::tie(ans->distance, ans->id))
                    ans = ManhattanNeighbor{got.id, d};
            }
        }
    }
    return out;
}

} // namespace eez::daily
