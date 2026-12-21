#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DifferenceArray.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DifferenceArray.hpp.html
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<class T>
class DifferenceArray {
    std::vector<T> diff_;

public:
    explicit DifferenceArray(std::size_t n) : diff_(n, T{}) {}
    std::size_t size() const noexcept { return diff_.size(); }

    void add(std::size_t l, std::size_t r, const T& value) {
        if (l > r || r > size()) throw std::out_of_range("DifferenceArray range");
        if (l == r) return;
        diff_[l] += value;
        if (r < size()) diff_[r] -= value;
    }

    std::vector<T> materialize() const {
        auto result = diff_;
        for (std::size_t i = 1; i < size(); ++i) result[i] += result[i - 1];
        return result;
    }
};

template<class T>
class DifferenceArray2D {
    std::size_t w_;
    std::vector<std::vector<T>> diff_;

public:
    DifferenceArray2D(std::size_t h, std::size_t w) : w_(w), diff_(h) {
        for (auto& row : diff_) row.resize(w_, T{});
    }

    std::size_t height() const noexcept { return diff_.size(); }
    std::size_t width() const noexcept { return w_; }

    void add(std::size_t y0, std::size_t x0, std::size_t y1, std::size_t x1, const T& value) {
        if (y0 > y1 || x0 > x1 || y1 > height() || x1 > width())
            throw std::out_of_range("DifferenceArray2D rectangle");
        if (y0 == y1 || x0 == x1) return;
        diff_[y0][x0] += value;
        if (x1 < width()) diff_[y0][x1] -= value;
        if (y1 < height()) {
            diff_[y1][x0] -= value;
            if (x1 < width()) diff_[y1][x1] += value;
        }
    }

    std::vector<std::vector<T>> materialize() const {
        auto result = diff_;
        for (std::size_t y = 0; y < height(); ++y)
            for (std::size_t x = 1; x < width(); ++x) result[y][x] += result[y][x - 1];
        for (std::size_t y = 1; y < height(); ++y)
            for (std::size_t x = 0; x < width(); ++x) result[y][x] += result[y - 1][x];
        return result;
    }
};

} // namespace eez::daily
