#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/MonotoneCubicSpline.hpp
// https://28q.github.io/eezCPLibrary/daily/math/MonotoneCubicSpline.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class MonotoneCubicSpline {
    std::vector<long double> x_, y_, d_;

    static bool same_sign(long double a, long double b) {
        return a != 0 && b != 0 && std::signbit(a) == std::signbit(b);
    }

    static long double endpoint(long double a, long double b, long double h, long double k) {
        if (a == 0) return 0;
        const auto scale = std::max(h, k);
        const auto w = (h / scale) / (h / scale + k / scale);
        const auto d = a + w * a - w * b;
        if (!same_sign(a, d)) return 0;
        if (!same_sign(a, b) && std::abs(d) / 3 > std::abs(a)) return 3 * a;
        return d;
    }

    std::size_t interval(long double x) const {
        if (!std::isfinite(x) || x < x_.front() || x > x_.back())
            throw std::out_of_range("spline argument outside knots");
        return x == x_.back() ? x_.size() - 2
            : std::upper_bound(x_.begin(), x_.end(), x) - x_.begin() - 1;
    }

public:
    MonotoneCubicSpline(std::vector<long double> x, std::vector<long double> y)
        : x_(std::move(x)), y_(std::move(y)), d_(x_.size()) {
        const auto n = x_.size();
        if (n < 2 || n != y_.size()) throw std::invalid_argument("invalid spline knots");
        for (std::size_t i = 0; i < n; ++i)
            if (!std::isfinite(x_[i]) || !std::isfinite(y_[i]) || (i && x_[i] <= x_[i - 1]))
                throw std::invalid_argument("invalid spline knots");
        std::vector<long double> h(n - 1), s(n - 1);
        for (std::size_t i = 0; i + 1 < n; ++i) {
            h[i] = x_[i + 1] - x_[i];
            s[i] = (y_[i + 1] - y_[i]) / h[i];
            if (!std::isfinite(h[i]) || !std::isfinite(s[i]))
                throw std::overflow_error("spline interval overflows");
        }
        if (n == 2) { d_[0] = d_[1] = s[0]; return; }
        d_[0] = endpoint(s[0], s[1], h[0], h[1]);
        d_[n - 1] = endpoint(s[n - 2], s[n - 3], h[n - 2], h[n - 3]);
        for (std::size_t i = 1; i + 1 < n; ++i) if (same_sign(s[i - 1], s[i])) {
            const auto max_h = std::max(h[i - 1], h[i]);
            const auto a = h[i - 1] / max_h, b = h[i] / max_h;
            const auto weight = (a + 2*b) / (3 * (a+b));
            const auto low = std::min(std::abs(s[i - 1]), std::abs(s[i]));
            d_[i] = low / (weight*(low/s[i - 1]) + (1-weight)*(low/s[i]));
        }
        for (const auto d : d_) if (!std::isfinite(d))
            throw std::overflow_error("spline tangent overflows");
    }

    long double value(long double x) const {
        const auto i = interval(x);
        const auto h = x_[i + 1] - x_[i], t = (x - x_[i]) / h;
        const auto a = y_[i], b = y_[i + 1];
        if (a == b) return a;
        const auto s = (b - a) / h;
        if (s == 0) return std::lerp(a, b, t);
        // The interior control points are between the endpoint values.
        const auto p = std::lerp(a, b, std::clamp((d_[i] / s) / 3, 0.0L, 1.0L));
        const auto q = std::lerp(b, a, std::clamp((d_[i + 1] / s) / 3, 0.0L, 1.0L));
        const auto u = std::lerp(a, p, t), v = std::lerp(p, q, t), w = std::lerp(q, b, t);
        return std::lerp(std::lerp(u, v, t), std::lerp(v, w, t), t);
    }

    long double derivative(long double x) const {
        const auto i = interval(x);
        if (x == x_[i]) return d_[i];
        if (x == x_[i + 1]) return d_[i + 1];
        const auto h = x_[i + 1] - x_[i], t = (x - x_[i]) / h;
        const auto s = (y_[i + 1] - y_[i]) / h;
        const auto result = d_[i]*(1-t)*(1-t) + d_[i+1]*t*t
                          + (s - d_[i]/3 - d_[i+1]/3) * (6*t*(1-t));
        if (!std::isfinite(result)) throw std::overflow_error("spline derivative overflows");
        return result;
    }
};
}  // namespace eez::daily
