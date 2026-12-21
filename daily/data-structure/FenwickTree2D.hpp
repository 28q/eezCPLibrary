#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/FenwickTree2D.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree2D.hpp.html
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<class T>
class FenwickTree2D {
    using S = std::size_t;
    S h_, w_;
    std::vector<T> a_;

    static S lowbit(S i) { return i & (S(0) - i); }
    T& cell(S y, S x) { return a_[(y - 1) * w_ + x - 1]; }
    const T& cell(S y, S x) const { return a_[(y - 1) * w_ + x - 1]; }

public:
    FenwickTree2D(S height, S width) : h_(height), w_(width) {
        if (w_ && h_ > a_.max_size() / w_) throw std::length_error("FenwickTree2D dimensions");
        a_.resize(h_ * w_);
    }
    explicit FenwickTree2D(const std::vector<std::vector<T>>& grid)
        : FenwickTree2D(grid.size(), grid.empty() ? 0 : grid.front().size()) {
        for (S y = 0; y < h_; ++y) {
            if (grid[y].size() != w_) throw std::invalid_argument("FenwickTree2D ragged input");
            for (S x = 0; x < w_; ++x) cell(y + 1, x + 1) = grid[y][x];
        }
        if (a_.empty()) return;
        for (S x = 1; x <= w_; ++x)
            if (lowbit(x) <= w_ - x)
                for (S y = 1; y <= h_; ++y) cell(y, x + lowbit(x)) += cell(y, x);
        for (S y = 1; y <= h_; ++y)
            if (lowbit(y) <= h_ - y)
                for (S x = 1; x <= w_; ++x) cell(y + lowbit(y), x) += cell(y, x);
    }
    S height() const { return h_; }
    S width() const { return w_; }
    void add(S y, S x, const T& delta) {
        if (y >= h_ || x >= w_) throw std::out_of_range("FenwickTree2D cell");
        for (S i = y + 1;; i += lowbit(i)) {
            for (S j = x + 1;; j += lowbit(j)) {
                cell(i, j) += delta;
                if (lowbit(j) > w_ - j) break;
            }
            if (lowbit(i) > h_ - i) break;
        }
    }
    T prefix_sum(S y, S x) const {
        if (y > h_ || x > w_) throw std::out_of_range("FenwickTree2D prefix");
        T out{};
        if (!x) return out;
        for (S i = y; i; i -= lowbit(i))
            for (S j = x; j; j -= lowbit(j)) out += cell(i, j);
        return out;
    }
    T sum(S y0, S x0, S y1, S x1) const {
        if (y0 > y1 || x0 > x1) throw std::out_of_range("FenwickTree2D rectangle");
        return (prefix_sum(y1, x1) - prefix_sum(y0, x1))
             - (prefix_sum(y1, x0) - prefix_sum(y0, x0));
    }
    T get(S y, S x) const {
        if (y >= h_ || x >= w_) throw std::out_of_range("FenwickTree2D cell");
        return sum(y, x, y + 1, x + 1);
    }
    void set(S y, S x, const T& value) { add(y, x, value - get(y, x)); }
};

} // namespace eez::daily
