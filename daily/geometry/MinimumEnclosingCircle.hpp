#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MinimumEnclosingCircle.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/MinimumEnclosingCircle.hpp.html
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct CirclePoint { std::int64_t x, y; };

class MinimumEnclosingCircle {
    using W = __int128_t;
    using U = __uint128_t;
    using Size = std::size_t;
    struct Vec { W x, y; };
    std::array<CirclePoint, 3> points_{};
    std::array<Size, 3> ids_{};
    Size size_ = 0;

    static void validate(CirclePoint p) {
        constexpr std::int64_t bound = std::int64_t(1) << 30;
        if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)
            throw std::out_of_range("minimum enclosing circle coordinates exceed 2^30");
    }
    static Vec diff(CirclePoint a, CirclePoint b) { return {W(a.x) - b.x, W(a.y) - b.y}; }
    static W dot(Vec a, Vec b) { return a.x * b.x + a.y * b.y; }
    static W cross(Vec a, Vec b) { return a.x * b.y - a.y * b.x; }
    static W dist2(CirclePoint a, CirclePoint b) { const auto d = diff(a, b); return dot(d, d); }

    void set(std::span<const CirclePoint> p, Size i) {
        size_ = 1; ids_[0] = i; points_[0] = p[i];
    }
    void set(std::span<const CirclePoint> p, Size i, Size j) {
        set(p, i);
        size_ = 2; ids_[1] = j; points_[1] = p[j];
    }
    void set(std::span<const CirclePoint> p, Size i, Size j, Size k) {
        const auto a = p[i], b = p[j], c = p[k];
        if (!cross(diff(b, a), diff(c, a))) {
            const W ab = dist2(a, b), bc = dist2(b, c), ca = dist2(c, a);
            if (ab >= bc && ab >= ca) set(p, i, j);
            else if (bc >= ca) set(p, j, k);
            else set(p, k, i);
        } else {
            set(p, i, j);
            size_ = 3; ids_[2] = k; points_[2] = c;
        }
    }

public:
    enum class Location { outside, boundary, inside };
    struct RationalCenter { W x_numerator, y_numerator, denominator; };

private:
    Location locate_unchecked(CirclePoint p) const {
        if (size_ == 0) return Location::outside;
        const auto a = diff(points_[0], p);
        if (size_ == 1) return !a.x && !a.y ? Location::boundary : Location::outside;
        const auto b = diff(points_[1], p);
        if (size_ == 2) {
            const W d = dot(a, b);
            return d < 0 ? Location::inside : d > 0 ? Location::outside : Location::boundary;
        }
        const auto c = diff(points_[2], p);
        // Each signed term fits. Compare two unsigned sums instead of a signed sum.
        U plus = 0, minus = 0;
        for (W x : {dot(a, a) * cross(b, c), dot(b, b) * cross(c, a), dot(c, c) * cross(a, b)})
            if (x < 0) minus += U(-x); else plus += U(x);
        if (plus == minus) return Location::boundary;
        const bool ccw = cross(diff(points_[1], points_[0]), diff(points_[2], points_[0])) > 0;
        return (plus > minus) == ccw ? Location::inside : Location::outside;
    }

public:
    explicit MinimumEnclosingCircle(std::span<const CirclePoint> points,
                                    std::uint64_t seed = 0x34a7ba8007981fd1ULL) {
        for (auto p : points) validate(p);
        std::vector<Size> order(points.size());
        std::iota(order.begin(), order.end(), Size(0));
        std::mt19937_64 rng(seed);
        std::shuffle(order.begin(), order.end(), rng);
        for (Size i = 0; i < order.size(); ++i) {
            if (locate_unchecked(points[order[i]]) != Location::outside) continue;
            set(points, order[i]);
            for (Size j = 0; j < i; ++j) {
                if (locate_unchecked(points[order[j]]) != Location::outside) continue;
                set(points, order[i], order[j]);
                for (Size k = 0; k < j; ++k)
                    if (locate_unchecked(points[order[k]]) == Location::outside)
                        set(points, order[i], order[j], order[k]);
            }
        }
    }

    std::span<const Size> support() const { return {ids_.data(), size_}; }

    Location locate(CirclePoint p) const { validate(p); return locate_unchecked(p); }

    std::optional<RationalCenter> center() const {
        if (!size_) return std::nullopt;
        const auto a = points_[0];
        if (size_ == 1) return RationalCenter{a.x, a.y, 1};
        const auto b = points_[1];
        if (size_ == 2) return RationalCenter{W(a.x) + b.x, W(a.y) + b.y, 2};
        const auto u = diff(b, a), v = diff(points_[2], a);
        W d = 2 * cross(u, v);
        const W uu = dot(u, u), vv = dot(v, v);
        W x = W(a.x) * d + uu * v.y - vv * u.y;
        W y = W(a.y) * d + u.x * vv - v.x * uu;
        if (d < 0) { d = -d; x = -x; y = -y; }
        return RationalCenter{x, y, d};
    }

    std::optional<long double> approximate_radius() const {
        const auto c = center();
        if (!c) return std::nullopt;
        const W dx = c->x_numerator - W(points_[0].x) * c->denominator;
        const W dy = c->y_numerator - W(points_[0].y) * c->denominator;
        return std::hypot(static_cast<long double>(dx), static_cast<long double>(dy)) /
               static_cast<long double>(c->denominator);
    }
};

} // namespace eez::daily
