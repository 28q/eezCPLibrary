#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflinePointRectangleSum.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflinePointRectangleSum.hpp.html
#include "FenwickTree.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<class Coord, class Sum>
struct WeightedPoint2D { Coord x, y; Sum weight; };

template<class Coord>
struct QueryRectangle { Coord xl, yl, xr, yr; };

template<class Coord, class Sum>
std::vector<Sum> offline_point_rectangle_sum(
    std::vector<WeightedPoint2D<Coord, Sum>> points,
    const std::vector<QueryRectangle<Coord>>& queries) {
    struct Event { Coord x; std::size_t id; bool right; };
    std::vector<Event> events;
    if (queries.size() > events.max_size()/2) throw std::length_error("too many rectangle queries");
    events.reserve(queries.size()*2);
    for (std::size_t i = 0; i < queries.size(); ++i) {
        const auto& q = queries[i];
        assert(!(q.xr < q.xl) && !(q.yr < q.yl));
        if (q.xl < q.xr && q.yl < q.yr) {
            events.push_back({q.xl, i, false});
            events.push_back({q.xr, i, true});
        }
    }
    std::vector<Sum> answer(queries.size());
    if (points.empty() || events.empty()) return answer;

    std::vector<Coord> ys;
    ys.reserve(points.size());
    for (const auto& p : points) ys.push_back(p.y);
    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end(),
                         [](const Coord& a, const Coord& b) { return !(a < b) && !(b < a); }),
             ys.end());
    auto id = [&](const Coord& y) { return std::lower_bound(ys.begin(), ys.end(), y) - ys.begin(); };
    std::sort(points.begin(), points.end(), [](const auto& a, const auto& b) { return a.x < b.x; });
    std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) { return a.x < b.x; });

    FenwickTree<Sum> fw(ys.size());
    std::size_t p = 0;
    for (const auto& e : events) {
        for (; p < points.size() && points[p].x < e.x; ++p)
            fw.add(id(points[p].y), points[p].weight);
        const auto& q = queries[e.id];
        const auto value = fw.sum(id(q.yl), id(q.yr));
        if (e.right) answer[e.id] = value - answer[e.id];
        else answer[e.id] = value; // Every nonempty query has xl < xr.
    }
    return answer;
}
} // namespace eez::daily
