#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/FieldLinearSystem.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/FieldLinearSystem.hpp.html

#include "DenseMatrix.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
struct FieldReduction {
    DenseMatrix<T> matrix;
    std::vector<std::size_t> pivots;
    std::optional<T> determinant;  // Present iff the coefficient block is square.
};

template<class T>
FieldReduction<T> field_rref(DenseMatrix<T> a, std::size_t variables) {
    if (variables > a.cols()) throw std::invalid_argument("invalid coefficient width");
    std::vector<std::size_t> pivots;
    T det{1};
    for (std::size_t c = 0; c < variables && pivots.size() < a.rows(); ++c) {
        const auto r = pivots.size();
        auto p = r;
        while (p < a.rows() && a(p, c) == T{}) ++p;
        if (p == a.rows()) continue;
        if (p != r) {
            for (std::size_t j = c; j < a.cols(); ++j) std::swap(a(p, j), a(r, j));
            det = T{} - det;
        }
        const T d = a(r, c), inv = T{1} / d;
        det = det * d;
        for (std::size_t j = c; j < a.cols(); ++j) a(r, j) = a(r, j) * inv;
        for (std::size_t i = 0; i < a.rows(); ++i) {
            if (i == r || a(i, c) == T{}) continue;
            const T f = a(i, c);
            for (std::size_t j = c; j < a.cols(); ++j) a(i, j) = a(i, j) - f * a(r, j);
        }
        pivots.push_back(c);
    }
    std::optional<T> determinant;
    if (a.rows() == variables) determinant = pivots.size() == variables ? det : T{};
    return {std::move(a), std::move(pivots), determinant};
}

template<class T>
FieldReduction<T> field_rref(DenseMatrix<T> a) {
    auto cols = a.cols();
    return field_rref(std::move(a), cols);
}

template<class T>
struct FieldSolutions {
    std::vector<T> particular;
    std::vector<std::vector<T>> nullspace;
};

template<class T>
std::optional<FieldSolutions<T>> field_solve(const DenseMatrix<T>& a, const std::vector<T>& b) {
    if (b.size() != a.rows()) throw std::invalid_argument("right-hand side size");
    const auto m = a.cols();
    if (m == std::numeric_limits<std::size_t>::max()) throw std::length_error("matrix too wide");
    DenseMatrix<T> aug(a.rows(), m + 1);
    for (std::size_t i = 0; i < a.rows(); ++i) {
        for (std::size_t j = 0; j < m; ++j) aug(i, j) = a(i, j);
        aug(i, m) = b[i];
    }
    auto r = field_rref(std::move(aug), m);
    const auto rank = r.pivots.size();
    for (std::size_t i = rank; i < a.rows(); ++i)
        if (r.matrix(i, m) != T{}) return std::nullopt;
    FieldSolutions<T> s;
    s.particular.resize(m);
    for (std::size_t i = 0; i < rank; ++i) s.particular[r.pivots[i]] = r.matrix(i, m);
    for (std::size_t j = 0, i = 0; j < m; ++j) {
        if (i < rank && r.pivots[i] == j) { ++i; continue; }
        auto& v = s.nullspace.emplace_back(m);
        v[j] = T{1};
        for (std::size_t p = 0; p < rank; ++p) v[r.pivots[p]] = T{} - r.matrix(p, j);
    }
    return s;
}

template<class T>
std::optional<DenseMatrix<T>> field_inverse(const DenseMatrix<T>& a) {
    const auto n = a.rows();
    if (n != a.cols()) throw std::invalid_argument("inverse needs square matrix");
    if (n > std::numeric_limits<std::size_t>::max() / 2) throw std::length_error("matrix too wide");
    DenseMatrix<T> aug(n, n * 2);
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) aug(i, j) = a(i, j);
        aug(i, i + n) = T{1};
    }
    auto r = field_rref(std::move(aug), n);
    if (r.pivots.size() != n) return std::nullopt;
    DenseMatrix<T> inv(n, n);
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = 0; j < n; ++j) inv(i, j) = r.matrix(i, j + n);
    return inv;
}

}  // namespace eez::daily
