#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ExactPlanarAffineMap.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ExactPlanarAffineMap.hpp.html
#include "IntegerGeometry.hpp"
#include <array>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {

struct PlanarAffineCorrespondence { IntPoint source, target; };
struct RationalPlanarImage { IntPoint numerator; std::int64_t denominator; };

class ExactPlanarAffineMap {
public:
    using Matrix = std::array<std::array<std::int64_t, 2>, 2>;

    static std::optional<ExactPlanarAffineMap> fit(std::span<const PlanarAffineCorrespondence> pairs) {
        for (const auto& p : pairs) {
            validate(p.source);
            validate(p.target);
        }
        ExactPlanarAffineMap map;
        if (pairs.empty()) {
            map.linear_[0][0] = map.linear_[1][1] = 1;
            return map;
        }
        const auto base = pairs.front();
        map.source_ = base.source;
        map.target_ = base.target;
        const auto first = [&]() {
            for (const auto& p : pairs)
                if (p.source != base.source) return &p;
            return static_cast<const PlanarAffineCorrespondence*>(nullptr);
        }();
        if (first) {
            const auto u = subtract(first->source, base.source);
            const auto s = subtract(first->target, base.target);
            map.rank_ = 1;
            for (const auto& p : pairs) {
                const auto v = subtract(p.source, base.source);
                const auto det = u.x * v.y - u.y * v.x;
                if (det == 0) continue;
                const auto t = subtract(p.target, base.target);
                map.rank_ = 2;
                map.denominator_ = det;
                map.linear_[0] = {s.x * v.y - t.x * u.y, t.x * u.x - s.x * v.x};
                map.linear_[1] = {s.y * v.y - t.y * u.y, t.y * u.x - s.y * v.x};
                break;
            }
            if (map.rank_ == 1) {
                const unsigned axis = (u.x == 0);
                map.denominator_ = axis ? u.y : u.x;
                map.linear_[0][axis] = s.x;
                map.linear_[1][axis] = s.y;
            }
        }
        map.normalize();
        for (const auto& p : pairs) {
            const auto got = map.image_numerator(p.source);
            if (got.x != p.target.x * map.denominator_ ||
                got.y != p.target.y * map.denominator_) return std::nullopt;
        }
        return map;
    }

    RationalPlanarImage apply(IntPoint p) const {
        validate(p);
        return {image_numerator(p), denominator_};
    }

    unsigned source_rank() const { return rank_; }
    IntPoint source_anchor() const { return source_; }
    IntPoint target_anchor() const { return target_; }
    const Matrix& linear_numerator() const { return linear_; }
    std::int64_t denominator() const { return denominator_; }

private:
    ExactPlanarAffineMap() = default;

    IntPoint source_{}, target_{};
    Matrix linear_{};
    std::int64_t denominator_ = 1;
    unsigned rank_ = 0;

    static void validate(IntPoint p) {
        constexpr auto limit = 500000LL;
        if (p.x < -limit || p.x > limit || p.y < -limit || p.y > limit)
            throw std::invalid_argument("exact planar affine map coordinate outside [-500000,500000]");
    }
    static IntPoint subtract(IntPoint a, IntPoint b) { return {a.x - b.x, a.y - b.y}; }
    IntPoint image_numerator(IntPoint p) const {
        const auto z = subtract(p, source_);
        return {target_.x * denominator_ + linear_[0][0] * z.x + linear_[0][1] * z.y,
                target_.y * denominator_ + linear_[1][0] * z.x + linear_[1][1] * z.y};
    }
    void normalize() {
        auto g = denominator_;
        for (const auto& row : linear_)
            for (const auto x : row) g = std::gcd(g, x);
        if (denominator_ < 0) g = -g;
        denominator_ /= g;
        for (auto& row : linear_)
            for (auto& x : row) x /= g;
    }
};

} // namespace eez::daily
