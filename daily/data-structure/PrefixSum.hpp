#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PrefixSum.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/PrefixSum.hpp.html
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<class T>
class PrefixSum {
    std::vector<T> prefix_{T{}};

public:
    template<class U>
    explicit PrefixSum(const std::vector<U>& a) {
        if (a.size() >= prefix_.max_size()) throw std::length_error("PrefixSum too large");
        prefix_.reserve(a.size() + 1);
        for (const auto& x : a) {
            T next = prefix_.back();
            next += T(x);
            prefix_.push_back(next);
        }
    }

    std::size_t size() const noexcept { return prefix_.size() - 1; }
    T prefix_sum(std::size_t r) const { return prefix_.at(r); }

    T sum(std::size_t l, std::size_t r) const {
        if (l > r || r > size()) throw std::out_of_range("PrefixSum range");
        T result = prefix_[r];
        result -= prefix_[l];
        return result;
    }
};

template<class T>
class PrefixSum2D {
    std::size_t h_ = 0, w_ = 0;
    std::vector<T> prefix_;

    T at(std::size_t y, std::size_t x) const { return prefix_[y * (w_ + 1) + x]; }

public:
    template<class U>
    explicit PrefixSum2D(const std::vector<std::vector<U>>& a)
        : h_(a.size()), w_(a.empty() ? 0 : a.front().size()) {
        for (const auto& row : a)
            if (row.size() != w_) throw std::invalid_argument("PrefixSum2D ragged matrix");
        const auto lim = std::numeric_limits<std::size_t>::max();
        if (h_ == lim || w_ == lim || h_ + 1 > lim / (w_ + 1))
            throw std::length_error("PrefixSum2D too large");
        prefix_.assign((h_ + 1) * (w_ + 1), T{});
        for (std::size_t y = 0; y < h_; ++y) {
            T row{};
            for (std::size_t x = 0; x < w_; ++x) {
                row += T(a[y][x]);
                T value = at(y, x + 1);
                value += row;
                prefix_[(y + 1) * (w_ + 1) + x + 1] = value;
            }
        }
    }

    std::size_t height() const noexcept { return h_; }
    std::size_t width() const noexcept { return w_; }

    T prefix_sum(std::size_t y, std::size_t x) const {
        if (y > h_ || x > w_) throw std::out_of_range("PrefixSum2D prefix");
        return at(y, x);
    }

    T sum(std::size_t y0, std::size_t x0, std::size_t y1, std::size_t x1) const {
        if (y0 > y1 || x0 > x1 || y1 > h_ || x1 > w_)
            throw std::out_of_range("PrefixSum2D rectangle");
        if (y0 == y1 || x0 == x1) return T{};
        T right = at(y1, x1);
        right -= at(y0, x1);
        T left = at(y1, x0);
        left -= at(y0, x0);
        right -= left;
        return right;
    }
};

template<class T> PrefixSum(const std::vector<T>&) -> PrefixSum<T>;
template<class T> PrefixSum2D(const std::vector<std::vector<T>>&) -> PrefixSum2D<T>;

} // namespace eez::daily
