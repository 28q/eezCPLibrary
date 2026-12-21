#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/LeastSquaresQR.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/LeastSquaresQR.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct LeastSquaresResult {
    std::vector<long double> x;
    std::size_t rank;
    long double residual_norm;
};

// Pivoted Householder QR. In rank-deficient problems, free pivot coordinates are set to zero.
inline LeastSquaresResult least_squares_qr(
    std::vector<std::vector<long double>> a, std::vector<long double> b,
    long double relative_tolerance = 64 * std::numeric_limits<long double>::epsilon()) {
    const auto m = a.size(), n = m ? a[0].size() : 0;
    if (b.size() != m || !(relative_tolerance >= 0 && relative_tolerance < 1))
        throw std::invalid_argument("invalid least-squares data");
    long double scale = 0, rhs_scale = 0;
    for (const auto& row : a) {
        if (row.size() != n) throw std::invalid_argument("ragged matrix");
        for (const auto x : row) {
            if (!std::isfinite(x)) throw std::invalid_argument("nonfinite matrix");
            scale = std::max(scale, std::abs(x));
        }
    }
    for (const auto x : b) {
        if (!std::isfinite(x)) throw std::invalid_argument("nonfinite rhs");
        rhs_scale = std::max(rhs_scale, std::abs(x));
    }
    if (scale != 0) for (auto& row : a) for (auto& x : row) x /= scale;
    if (rhs_scale != 0) for (auto& x : b) x /= rhs_scale;
    std::vector<std::size_t> p(n);
    std::iota(p.begin(), p.end(), std::size_t{0});
    std::vector<long double> v(m), z(n), x(n);
    std::size_t r = 0;
    long double initial_norm = 0;
    for (; r < std::min(m, n); ++r) {
        std::size_t pivot = r;
        long double norm = 0;
        for (auto j = r; j < n; ++j) {
            long double t = 0;
            for (auto i = r; i < m; ++i) t = std::hypot(t, a[i][j]);
            if (t > norm) { norm = t; pivot = j; }
        }
        if (r == 0) initial_norm = norm;
        if (norm <= relative_tolerance * initial_norm) break;
        std::swap(p[r], p[pivot]);
        for (auto& row : a) std::swap(row[r], row[pivot]);
        const auto sign = std::copysign(1.0L, a[r][r]);
        for (auto i = r; i < m; ++i) v[i] = a[i][r] / norm;
        v[r] += sign;
        const auto den = std::sqrt(2 * std::abs(v[r]));
        for (auto i = r; i < m; ++i) v[i] /= den;
        for (auto j = r + 1; j < n; ++j) {
            long double s = 0;
            for (auto i = r; i < m; ++i) s += v[i] * a[i][j];
            for (auto i = r; i < m; ++i) a[i][j] -= (2 * s) * v[i];
        }
        long double s = 0;
        for (auto i = r; i < m; ++i) s += v[i] * b[i];
        for (auto i = r; i < m; ++i) b[i] -= (2 * s) * v[i];
        a[r][r] = -sign * norm;
    }
    for (auto i = r; i-- > 0;) {
        auto sum = b[i];
        for (auto j = i + 1; j < r; ++j) sum -= a[i][j] * z[j];
        z[i] = sum / a[i][i];
        if (!std::isfinite(z[i])) throw std::overflow_error("least-squares solution overflows");
        if (z[i] != 0 && rhs_scale != 0) {
            int ze, be, ae;
            const auto zm = std::frexp(z[i], &ze), bm = std::frexp(rhs_scale, &be);
            const auto am = std::frexp(scale, &ae);
            x[p[i]] = std::ldexp((zm * bm) / am, ze + be - ae);
        }
        if (!std::isfinite(x[p[i]]))
            throw std::overflow_error("least-squares solution overflows");
    }
    long double residual = 0;
    for (auto i = r; i < m; ++i) residual = std::hypot(residual, b[i]);
    residual *= rhs_scale;
    if (!std::isfinite(residual)) throw std::overflow_error("least-squares residual overflows");
    return {std::move(x), r, residual};
}
}  // namespace eez::daily
