#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MonotoneConvexHullTrick.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/MonotoneConvexHullTrick.hpp.html
#include <cstddef>
#include <cstdint>
#include <deque>
#include <optional>
#include <stdexcept>

namespace eez::daily {

class MonotoneConvexHullTrick {
    struct Line { std::int64_t a, b; std::size_t id; };
    static constexpr std::int64_t limit = 1'000'000'000;
    std::deque<Line> hull_;
    std::size_t size_ = 0;
    std::optional<std::int64_t> last_x_;
    static bool outside(std::int64_t x) { return x < -limit || x > limit; }
    static std::int64_t eval(Line l, std::int64_t x) { return l.a * x + l.b; }
    static bool redundant(Line x, Line y, Line z) {
        return (y.b - x.b) * (y.a - z.a) >= (z.b - y.b) * (x.a - y.a);
    }

public:
    struct Minimum { std::int64_t value; std::size_t id; };

    // Slopes must be nonincreasing. IDs follow order of insertion.
    std::size_t add(std::int64_t a, std::int64_t b) {
        if (outside(a) || outside(b) || (!hull_.empty() && a > hull_.back().a))
            throw std::invalid_argument("monotone CHT line");
        const Line line{a, b, size_++};
        if (!hull_.empty() && a == hull_.back().a) {
            if (b >= hull_.back().b) return line.id;
            hull_.pop_back();
        }
        while (hull_.size() >= 2 && redundant(hull_[hull_.size() - 2], hull_.back(), line))
            hull_.pop_back();
        hull_.push_back(line);
        return line.id;
    }

    // Query x values must be nondecreasing. Equal values select the earliest ID.
    std::optional<Minimum> query(std::int64_t x) {
        if (outside(x) || (last_x_ && x < *last_x_))
            throw std::invalid_argument("monotone CHT query");
        last_x_ = x;
        while (hull_.size() >= 2 && eval(hull_[1], x) < eval(hull_[0], x))
            hull_.pop_front();
        if (hull_.empty()) return std::nullopt;
        return Minimum{eval(hull_.front(), x), hull_.front().id};
    }
};
} // namespace eez::daily
