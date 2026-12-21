#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/OrthogonalCrossings.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalCrossings.hpp.html
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct HorizontalSegment { std::int64_t y, x0, x1; };
struct VerticalSegment { std::int64_t x, y0, y1; };
struct OrthogonalCrossings {
    std::uint64_t pairs;
    std::vector<std::size_t> by_horizontal, by_vertical;
};

namespace orthogonal_crossings_detail {
struct Segment { std::int64_t fixed, lo, hi; };
inline std::vector<std::size_t> sweep(std::span<const Segment> active, std::span<const Segment> query) {
    struct Event { std::int64_t pos; int type; std::size_t id; };
    std::vector<std::int64_t> coord;
    std::vector<Event> events;
    for (std::size_t i = 0; i < active.size(); ++i) {
        auto [f, l, r] = active[i];
        coord.push_back(f);
        events.push_back({l, 0, i});
        events.push_back({r, 2, i});
    }
    for (std::size_t i = 0; i < query.size(); ++i) events.push_back({query[i].fixed, 1, i});
    std::sort(coord.begin(), coord.end());
    coord.erase(std::unique(coord.begin(), coord.end()), coord.end());
    std::sort(events.begin(), events.end(), [](auto a, auto b) {
        return a.pos != b.pos ? a.pos < b.pos : a.type < b.type;
    });
    auto lower = [&](std::int64_t x) { return std::lower_bound(coord.begin(), coord.end(), x) - coord.begin(); };
    FenwickTree<std::size_t> counts(coord.size());
    std::vector<std::size_t> answer(query.size());
    for (auto [x, k, i] : events) {
        if (k == 1) {
            auto [f, lo, hi] = query[i];
            auto up = std::upper_bound(coord.begin(), coord.end(), hi) - coord.begin();
            answer[i] = counts.sum(lower(lo), up);
        } else {
            counts.add(lower(active[i].fixed), k == 0 ? 1 : std::size_t{0} - 1);
        }
        (void)x;
    }
    return answer;
}
} // namespace orthogonal_crossings_detail

inline OrthogonalCrossings orthogonal_crossings(std::span<const HorizontalSegment> horizontal,
                                                std::span<const VerticalSegment> vertical) {
    using namespace orthogonal_crossings_detail;
    std::vector<Segment> h, v;
    for (auto [y, a, b] : horizontal) h.push_back({y, std::min(a, b), std::max(a, b)});
    for (auto [x, a, b] : vertical) v.push_back({x, std::min(a, b), std::max(a, b)});
    OrthogonalCrossings out{0, sweep(v, h), sweep(h, v)};
    for (auto n : out.by_vertical) {
        if (n > std::numeric_limits<std::uint64_t>::max() - out.pairs)
            throw std::overflow_error("orthogonal crossing pair count");
        out.pairs += n;
    }
    return out;
}

} // namespace eez::daily
