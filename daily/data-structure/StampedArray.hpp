#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/StampedArray.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/StampedArray.hpp.html
#include <cassert>
#include <cstddef>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
class StampedArray {
    T initial_;
    std::vector<T> values_;
    std::vector<std::size_t> index_, order_;
    std::size_t used_ = 0;

public:
    explicit StampedArray(std::size_t n, T value = T{})
        : initial_(std::move(value)), values_(n, initial_), index_(n), order_(n) {}

    std::size_t size() const { return values_.size(); }
    bool touched(std::size_t i) const {
        assert(i < size());
        const auto p = index_[i];
        return p < used_ && order_[p] == i;
    }
    T get(std::size_t i) const { return touched(i) ? values_[i] : initial_; }

    void set(std::size_t i, T value) {
        assert(i < size());
        values_[i] = std::move(value);
        if (!touched(i)) {
            index_[i] = used_;
            order_[used_++] = i;
        }
    }

    std::span<const std::size_t> touched_indices() const { return {order_.data(), used_}; }
    void reset() { used_ = 0; }
    void reset(T value) {
        initial_ = std::move(value);
        reset();
    }
};
} // namespace eez::daily
