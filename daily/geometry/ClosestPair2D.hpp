#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ClosestPair2D.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ClosestPair2D.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct ClosestPoint2D { std::int64_t x, y; };
struct ClosestPair2D {
    std::size_t first, second;
    __uint128_t squared_low;
    bool squared_carry;
};

namespace closest_pair_detail {
using I = __int128_t;
using U = __uint128_t;
using Size = std::size_t;
struct Point { I x, y; Size id; };
using Wide = std::pair<unsigned, U>; // Ordered as (high limb, low limb).

inline U absolute(I x) { return x < 0 ? U(-x) : U(x); }

inline Wide square(U x) {
    const auto l = static_cast<std::uint64_t>(x);
    const U base = U(l) * l;
    if (!(x >> 64)) return {0, base};
    // Tile differences are < 2^65: x = 2^64 + l.
    const U cross = U(2) * l, low = base + (cross << 64);
    return {1U + static_cast<unsigned>(cross >> 64) + (low < base), low};
}

inline Wide squared_distance(U dx, U dy) {
    const auto [a, x] = square(dx);
    const auto [b, y] = square(dy);
    const U low = x + y;
    return {a + b + (low < x), low};
}

inline I normalize(std::int64_t x, std::uint64_t period) {
    if (!period) return x;
    const I r = I(x) % I(period);
    return r < 0 ? r + period : r;
}
} // namespace closest_pair_detail

inline std::optional<ClosestPair2D> closest_pair_2d(
    std::span<const ClosestPoint2D> points, std::uint64_t period_x = 0, std::uint64_t period_y = 0) {
    using namespace closest_pair_detail;
    const Size n = points.size();
    if (n < 2) return std::nullopt;
    const auto xy = [](const Point& a, const Point& b) {
        if (a.x != b.x) return a.x < b.x;
        if (a.y != b.y) return a.y < b.y;
        return a.id < b.id;
    };
    const auto yx = [](const Point& a, const Point& b) {
        if (a.y != b.y) return a.y < b.y;
        if (a.x != b.x) return a.x < b.x;
        return a.id < b.id;
    };
    std::vector<Point> p;
    const Size tiles = (period_x ? 2 : 1) * (period_y ? 2 : 1);
    if (n > p.max_size() / tiles) throw std::length_error("too many closest-pair tiles");
    p.reserve(tiles * n);
    for (Size i = 0; i < n; ++i)
        p.push_back({normalize(points[i].x, period_x), normalize(points[i].y, period_y), i});
    std::sort(p.begin(), p.end(), xy);
    std::optional<std::pair<Size, Size>> duplicate;
    for (Size i = 1; i < n; ++i)
        if (p[i-1].x == p[i].x && p[i-1].y == p[i].y) {
            const auto pair = std::pair{p[i-1].id, p[i].id};
            if (!duplicate || pair < *duplicate) duplicate = pair;
        }
    if (duplicate) return ClosestPair2D{duplicate->first, duplicate->second, 0, false};

    const auto wrapped = [](I a, I b, std::uint64_t period) {
        const U x = absolute(a - b);
        return period ? std::min(x, U(period) - x) : x;
    };
    Wide best = squared_distance(wrapped(p[0].x, p[1].x, period_x),
                                 wrapped(p[0].y, p[1].y, period_y));
    std::pair<Size, Size> pair = std::minmax(p[0].id, p[1].id);
    if (tiles != 1) {
        for (Size i = 0; i < n; ++i) {
            const Point a = p[i];
            if (period_x) p.push_back({a.x + period_x, a.y, a.id});
            if (period_y) p.push_back({a.x, a.y + period_y, a.id});
            if (period_x && period_y) p.push_back({a.x + period_x, a.y + period_y, a.id});
        }
        std::sort(p.begin(), p.end(), xy);
    }
    const auto visit = [&](const Point& a, const Point& b) {
        if (a.id == b.id) return;
        const auto d = squared_distance(absolute(a.x - b.x), absolute(a.y - b.y));
        const std::pair<Size, Size> ids = std::minmax(a.id, b.id);
        if (d < best || (d == best && ids < pair)) { best = d; pair = ids; }
    };
    std::vector<Point> buffer(p.size());
    std::vector<Size> strip;
    const auto solve = [&](const auto& self, Size l, Size r) -> void {
        if (r - l <= 8) {
            for (Size i = l; i < r; ++i)
                for (Size j = l; j < i; ++j) visit(p[i], p[j]);
            std::sort(p.begin() + l, p.begin() + r, yx);
            return;
        }
        const Size m = l + (r - l) / 2;
        const I middle = p[m].x;
        self(self, l, m);
        self(self, m, r);
        std::merge(p.begin() + l, p.begin() + m, p.begin() + m, p.begin() + r, buffer.begin() + l, yx);
        std::copy(buffer.begin() + l, buffer.begin() + r, p.begin() + l);
        strip.clear();
        for (Size i = l; i < r; ++i) {
            if (square(absolute(p[i].x - middle)) > best) continue;
            for (Size j = strip.size(); j-- > 0;) {
                const auto& q = p[strip[j]];
                if (square(absolute(p[i].y - q.y)) > best) break;
                visit(p[i], q);
            }
            strip.push_back(i);
        }
    };
    solve(solve, 0, p.size());
    return ClosestPair2D{pair.first, pair.second, best.second, best.first != 0};
}

} // namespace eez::daily
