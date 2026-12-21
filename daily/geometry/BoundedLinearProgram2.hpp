#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/BoundedLinearProgram2.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/BoundedLinearProgram2.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct LinearInequality2 { std::int64_t a, b, h; }; // a*x+b*y <= h
struct LinearBox2 { std::int64_t xl, xr, yl, yr; };
struct LinearPoint2 { __int128_t x, y, denominator; };
struct LinearProgram2Result {
    std::optional<LinearPoint2> point;
    std::vector<std::size_t> certificate;
};

inline LinearProgram2Result bounded_linear_program_2(
    LinearBox2 box, std::span<const LinearInequality2> inequalities,
    std::int64_t cx, std::int64_t cy, std::uint64_t seed = 0x943099577dfac16aULL) {
    using I = __int128_t;
    using Size = std::size_t;
    constexpr Size fixed = std::numeric_limits<Size>::max();
    const auto validate = [](std::int64_t value) {
        constexpr std::int64_t bound = std::int64_t(1) << 30;
        if (value < -bound || value > bound)
            throw std::out_of_range("linear program coefficient exceeds 2^30");
    };
    for (auto x : {box.xl, box.xr, box.yl, box.yr, cx, cy}) validate(x);
    if (box.xl > box.xr || box.yl > box.yr) throw std::invalid_argument("reversed linear program box");
    for (const auto& h : inequalities) { validate(h.a); validate(h.b); validate(h.h); }
    const std::array<LinearInequality2, 4> box_constraints{
        LinearInequality2{1, 0, box.xr}, {-1, 0, -box.xl},
        {0, 1, box.yr}, {0, -1, -box.yl}};
    LinearPoint2 best{cx > 0 ? box.xr : box.xl, cy > 0 ? box.yr : box.yl, 1};
    LinearProgram2Result result{best, {}};
    result.certificate.reserve(3);
    std::vector<Size> order(inequalities.size());
    std::iota(order.begin(), order.end(), Size(0));
    std::mt19937_64 rng(seed);
    std::shuffle(order.begin(), order.end(), rng);

    struct Fraction { I num, den; Size id; };
    const auto less = [](Fraction a, Fraction b) { return a.num * b.den < b.num * a.den; };
    for (Size i = 0; i < order.size(); ++i) {
        const Size id = order[i];
        const auto [a, b, h] = inequalities[id];
        if (a * best.x + b * best.y <= h * best.denominator) continue;
        result.certificate.clear();
        result.certificate.push_back(id);
        if (a == 0 && b == 0) { result.point.reset(); return result; }

        // On this line, t is x for a nonvertical line, y otherwise.
        I x = b ? 0 : h, y = b ? h : 0, dx = b, dy = b ? -I(a) : I(a), den = b ? b : a;
        if (den < 0) { x = -x; y = -y; dx = -dx; dy = -dy; den = -den; }
        std::optional<Fraction> lower, upper;
        const auto apply = [&](LinearInequality2 c, Size source) {
            const I coeff = c.a * dx + c.b * dy;
            const I bound = c.h * den - c.a * x - c.b * y;
            if (!coeff) {
                if (bound >= 0) return true;
                if (source != fixed) result.certificate.push_back(source);
                return false;
            }
            if (coeff < 0) {
                const Fraction f{-bound, -coeff, source};
                if (!lower || less(*lower, f)) lower = f;
            } else {
                const Fraction f{bound, coeff, source};
                if (!upper || less(f, *upper)) upper = f;
            }
            return true;
        };
        for (const auto& c : box_constraints)
            if (!apply(c, fixed)) { result.point.reset(); return result; }
        for (Size j = 0; j < i; ++j)
            if (!apply(inequalities[order[j]], order[j])) { result.point.reset(); return result; }
        // The box contributes finite bounds in both directions.
        if (less(*upper, *lower)) {
            if (lower->id != fixed) result.certificate.push_back(lower->id);
            if (upper->id != fixed) result.certificate.push_back(upper->id);
            result.point.reset();
            return result;
        }
        // At zero slope the lower parameter is also lexicographically smaller.
        const auto t = cx * dx + cy * dy > 0 ? *upper : *lower;
        best = {x * t.den + dx * t.num, y * t.den + dy * t.num, den * t.den};
        if (t.id != fixed) result.certificate.push_back(t.id);
        result.point = best;
    }
    return result;
}

} // namespace eez::daily
