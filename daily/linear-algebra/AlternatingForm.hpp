#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/AlternatingForm.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/AlternatingForm.hpp.html
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
struct AlternatingForm {
    T pfaffian;
    std::vector<T> pivots;
    std::optional<std::vector<T>> basis; // Row-major Q, columns are the new basis.
    std::size_t rank() const { return 2 * pivots.size(); }
};

template<class T, class Inverse>
AlternatingForm<T> reduce_alternating_form(
    std::size_t n, std::span<const T> matrix, const T& zero, const T& one,
    Inverse inverse, bool with_basis = false) {
    using Size = std::size_t;
    if ((n && n > std::numeric_limits<Size>::max() / n) || matrix.size() != n * n)
        throw std::invalid_argument("alternating form needs a square row-major matrix");
    for (Size i = 0; i < n; ++i) {
        if (!(matrix[i * n + i] == zero)) throw std::invalid_argument("nonzero alternating diagonal");
        for (Size j = i + 1; j < n; ++j)
            if (!(matrix[j * n + i] == zero - matrix[i * n + j]))
                throw std::invalid_argument("alternating entries are not negatives across the diagonal");
    }
    AlternatingForm<T> result{one, {}, std::nullopt};
    if (with_basis) {
        result.basis.emplace(n * n, zero);
        for (Size i = 0; i < n; ++i) (*result.basis)[i * n + i] = one;
    }
    std::vector<T> a(matrix.begin(), matrix.end()), u(n, zero), v(n, zero);
    if (n % 2) result.pfaffian = zero;
    const auto permute = [&](Size x, Size y) {
        if (x == y) return;
        for (Size j = 0; j < n; ++j) std::swap(a[x * n + j], a[y * n + j]);
        for (Size i = 0; i < n; ++i) std::swap(a[i * n + x], a[i * n + y]);
        if (result.basis)
            for (Size i = 0; i < n; ++i)
                std::swap((*result.basis)[i * n + x], (*result.basis)[i * n + y]);
        result.pfaffian = zero - result.pfaffian;
    };
    for (Size k = 0; k + 1 < n; k += 2) {
        Size x = k, y = n;
        for (; x + 1 < n; ++x) {
            y = x + 1;
            while (y < n && a[x * n + y] == zero) ++y;
            if (y < n) break;
        }
        if (y == n) break;
        permute(k, x);
        permute(k + 1, y);
        const T pivot = a[k * n + k + 1], inv = inverse(pivot);
        result.pivots.push_back(pivot);
        result.pfaffian = result.pfaffian * pivot;
        for (Size j = k + 2; j < n; ++j) {
            u[j] = a[k * n + j] * inv;
            v[j] = a[(k + 1) * n + j] * inv;
        }
        if (result.basis) {
            auto& q = *result.basis;
            for (Size i = 0; i < n; ++i)
                for (Size j = k + 2; j < n; ++j)
                    q[i * n + j] = q[i * n + j] + q[i * n + k] * v[j] - q[i * n + k + 1] * u[j];
        }
        for (Size i = k + 2; i < n; ++i)
            for (Size j = i + 1; j < n; ++j) {
                const T value = a[i * n + j] + v[i] * a[k * n + j] - u[i] * a[(k + 1) * n + j];
                a[i * n + j] = value;
                a[j * n + i] = zero - value;
            }
        // Earlier rows are never read again by a pivot or Schur update.
    }
    if (result.rank() != n) result.pfaffian = zero;
    return result;
}

} // namespace eez::daily
