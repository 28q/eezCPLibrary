#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/AdaptiveSimpson.hpp
// https://28q.github.io/eezCPLibrary/daily/math/AdaptiveSimpson.hpp.html
#include <cmath>
#include <cstddef>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct AdaptiveSimpsonResult {
    long double value, estimated_error;
    std::size_t evaluations;
    bool converged;
};

// Local Richardson difference is an estimator, not a certified error bound.
template<class F>
AdaptiveSimpsonResult adaptive_simpson(
    F&& f, long double l, long double r, long double absolute_tolerance,
    std::size_t max_evaluations = 100001, unsigned max_depth = 40) {
    if (!std::isfinite(l) || !std::isfinite(r) || !std::isfinite(absolute_tolerance)
        || absolute_tolerance <= 0 || max_evaluations < 3)
        throw std::invalid_argument("invalid adaptive Simpson data");
    if (l == r) return {0, 0, 0, true};
    const auto sign = l < r ? 1 : -1;
    if (sign < 0) std::swap(l, r);
    const auto midpoint = std::midpoint(l, r);
    const auto eval = [&f](long double x) {
        const long double y = f(x);
        if (!std::isfinite(y)) throw std::domain_error("nonfinite integrand sample");
        return y;
    };
    const auto panel = [](long double a, long double b, long double fa,
                          long double fm, long double fb) {
        const auto value = (b - a) * (fa / 6 + fm * (2.0L / 3) + fb / 6);
        if (!std::isfinite(value)) throw std::overflow_error("Simpson panel overflows");
        return value;
    };
    const auto fl = eval(l), fm = eval(midpoint), fr = eval(r);
    struct Item { long double a, m, b, fa, fm, fb, coarse, tol; unsigned depth; };
    std::vector<Item> stack{{l, midpoint, r, fl, fm, fr,
                             panel(l, r, fl, fm, fr), absolute_tolerance, 0}};
    AdaptiveSimpsonResult result{0, 0, 3, true};
    constexpr auto inf = std::numeric_limits<long double>::infinity();
    while (!stack.empty()) {
        const auto cur = stack.back();
        stack.pop_back();
        const auto [a, m, b, fa, mid, fb, coarse, tol, depth] = cur;
        const auto x = std::midpoint(a, m), y = std::midpoint(m, b);
        if (!(a < x && x < m && m < y && y < b)
            || max_evaluations - result.evaluations < 2) {
            result.value += coarse;
            result.estimated_error = inf;
            result.converged = false;
            continue;
        }
        const auto fx = eval(x), fy = eval(y);
        result.evaluations += 2;
        const auto left = panel(a, m, fa, fx, mid), right = panel(m, b, mid, fy, fb);
        const auto fine = left + right, correction = (fine - coarse) / 15;
        if (!std::isfinite(correction)) throw std::overflow_error("Simpson refinement overflows");
        if (std::abs(correction) <= tol || depth == max_depth || tol / 2 == 0) {
            result.value += fine + correction;
            result.estimated_error += std::abs(correction);
            result.converged &= std::abs(correction) <= tol;
        } else {
            stack.push_back({m, y, b, mid, fy, fb, right, tol / 2, depth + 1});
            stack.push_back({a, x, m, fa, fx, mid, left, tol / 2, depth + 1});
        }
    }
    if (!std::isfinite(result.value)) throw std::overflow_error("Simpson result overflows");
    result.value *= sign;
    return result;
}
}  // namespace eez::daily
