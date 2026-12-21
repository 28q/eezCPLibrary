#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/Hessenberg.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/Hessenberg.hpp.html
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
struct HessenbergForm {
    std::vector<T> matrix;               // Row-major H.
    std::optional<std::vector<T>> basis;  // Row-major P; A*P = P*H.
};

namespace hessenberg_detail {
inline void validate(std::size_t n, std::size_t count) {
    if ((n && n > std::numeric_limits<std::size_t>::max() / n) || n * n != count)
        throw std::invalid_argument("Hessenberg input must be square and row-major");
}
} // namespace hessenberg_detail

template<class T, class Inverse>
HessenbergForm<T> upper_hessenberg(std::size_t n, std::span<const T> matrix,
                                  const T& zero, const T& one, Inverse inverse,
                                  bool with_basis = false) {
    using Size = std::size_t;
    hessenberg_detail::validate(n, matrix.size());
    HessenbergForm<T> result{std::vector<T>(matrix.begin(), matrix.end()), std::nullopt};
    if (with_basis) {
        result.basis.emplace(n * n, zero);
        for (Size i = 0; i < n; ++i) (*result.basis)[i * n + i] = one;
    }
    auto& h = result.matrix;
    for (Size k = 1; k + 1 < n; ++k) {
        const Size col = k - 1;
        Size pivot = k;
        while (pivot < n && h[pivot * n + col] == zero) ++pivot;
        if (pivot == n) continue;
        if (pivot != k) {
            for (Size j = 0; j < n; ++j) std::swap(h[k * n + j], h[pivot * n + j]);
            for (Size i = 0; i < n; ++i) std::swap(h[i * n + k], h[i * n + pivot]);
            if (result.basis)
                for (Size i = 0; i < n; ++i)
                    std::swap((*result.basis)[i * n + k], (*result.basis)[i * n + pivot]);
        }
        const T inv = inverse(h[k * n + col]);
        for (Size i = k + 1; i < n; ++i) {
            if (h[i * n + col] == zero) continue;
            const T a = h[i * n + col] * inv;
            for (Size j = col; j < n; ++j)
                h[i * n + j] = h[i * n + j] - a * h[k * n + j];
            // Column update uses H after the row update.
            for (Size j = 0; j < n; ++j)
                h[j * n + k] = h[j * n + k] + a * h[j * n + i];
            if (result.basis)
                for (Size j = 0; j < n; ++j) {
                    auto& p = *result.basis;
                    p[j * n + k] = p[j * n + k] + a * p[j * n + i];
                }
        }
    }
    return result;
}

template<class T>
std::vector<T> hessenberg_characteristic_polynomial(
    std::size_t n, std::span<const T> h, const T& zero, const T& one) {
    using Size = std::size_t;
    hessenberg_detail::validate(n, h.size());
    for (Size i = 2; i < n; ++i)
        for (Size j = 0; j + 1 < i; ++j)
            if (!(h[i * n + j] == zero)) throw std::invalid_argument("matrix is not upper Hessenberg");
    std::vector<std::vector<T>> q;
    q.reserve(n + 1);
    q.push_back({one});
    for (Size i = 0; i < n; ++i) {
        auto& p = q.emplace_back(i + 2, zero);
        const T diag = h[i * n + i];
        for (Size j = 0; j <= i; ++j) {
            p[j] = p[j] - diag * q[i][j];
            p[j + 1] = p[j + 1] + q[i][j];
        }
        T sub = one;
        for (Size j = i; j-- > 0;) {
            sub = sub * h[(j + 1) * n + j];
            if (sub == zero) break;
            const T scale = sub * h[j * n + i];
            if (scale == zero) continue;
            for (Size k = 0; k <= j; ++k) p[k] = p[k] - scale * q[j][k];
        }
    }
    return std::move(q.back());
}

template<class T, class Inverse>
std::vector<T> characteristic_polynomial(std::size_t n, std::span<const T> matrix,
                                         const T& zero, const T& one, Inverse inverse) {
    const auto h = upper_hessenberg<T>(n, matrix, zero, one, std::move(inverse));
    return hessenberg_characteristic_polynomial<T>(n, h.matrix, zero, one);
}

} // namespace eez::daily
