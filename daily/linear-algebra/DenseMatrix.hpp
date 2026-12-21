#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/DenseMatrix.hpp
// https://28q.github.io/eezCPLibrary/daily/linear-algebra/DenseMatrix.hpp.html

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<class T>
class DenseMatrix {
    std::size_t rows_, cols_;
    std::vector<T> data_;

public:
    DenseMatrix(std::size_t n, std::size_t m, const T& fill = T{}) : rows_(n), cols_(m) {
        if (m && n > data_.max_size() / m) throw std::length_error("matrix too large");
        data_.assign(n * m, fill);
    }
    std::size_t rows() const { return rows_; }
    std::size_t cols() const { return cols_; }
    typename std::vector<T>::reference operator()(std::size_t i, std::size_t j) {
        assert(i < rows_ && j < cols_);
        return data_[i * cols_ + j];
    }
    typename std::vector<T>::const_reference operator()(std::size_t i, std::size_t j) const {
        assert(i < rows_ && j < cols_);
        return data_[i * cols_ + j];
    }
};

template<class T, class Add = std::plus<T>, class Mul = std::multiplies<T>>
DenseMatrix<T> matrix_product(const DenseMatrix<T>& a, const DenseMatrix<T>& b,
                              T zero = T{}, Add add = {}, Mul mul = {}) {
    if (a.cols() != b.rows()) throw std::invalid_argument("matrix product dimensions");
    DenseMatrix<T> c(a.rows(), b.cols(), zero);
    for (std::size_t i = 0; i < a.rows(); ++i)
        for (std::size_t k = 0; k < a.cols(); ++k)
            for (std::size_t j = 0; j < b.cols(); ++j)
                c(i, j) = add(c(i, j), mul(a(i, k), b(k, j)));
    return c;
}

template<class T, class Add = std::plus<T>, class Mul = std::multiplies<T>>
DenseMatrix<T> matrix_power(DenseMatrix<T> a, std::uint64_t k, T zero = T{},
                            T one = T{1}, Add add = {}, Mul mul = {}) {
    if (a.rows() != a.cols()) throw std::invalid_argument("matrix power needs square matrix");
    DenseMatrix<T> r(a.rows(), a.cols(), zero);
    for (std::size_t i = 0; i < r.rows(); ++i) r(i, i) = one;
    for (; k; k >>= 1) {
        if (k & 1) r = matrix_product(r, a, zero, add, mul);
        if (k > 1) a = matrix_product(a, a, zero, add, mul);
    }
    return r;
}

}  // namespace eez::daily
