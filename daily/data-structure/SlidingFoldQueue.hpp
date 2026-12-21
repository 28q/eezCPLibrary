#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SlidingFoldQueue.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/SlidingFoldQueue.hpp.html
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Queue aggregation in front-to-back order, including noncommutative operations.
template<class T, class Op>
class SlidingFoldQueue {
    T identity_;
    [[no_unique_address]] Op op_;
    std::vector<std::pair<T, T>> in_, out_;

    void transfer() {
        if (!out_.empty()) return;
        while (!in_.empty()) {
            T value = std::move(in_.back().first);
            T suffix = out_.empty() ? value : op_(value, out_.back().second);
            out_.emplace_back(std::move(value), std::move(suffix));
            in_.pop_back();
        }
    }

public:
    SlidingFoldQueue(T identity, Op op) : identity_(std::move(identity)), op_(std::move(op)) {}
    bool empty() const noexcept { return in_.empty() && out_.empty(); }
    std::size_t size() const noexcept { return in_.size() + out_.size(); }
    void push(T value) {
        T prefix = in_.empty() ? value : op_(in_.back().second, value);
        in_.emplace_back(std::move(value), std::move(prefix));
    }
    const T& front() {
        transfer();
        if (out_.empty()) throw std::out_of_range("empty fold queue");
        return out_.back().first;
    }
    void pop() {
        transfer();
        if (out_.empty()) throw std::out_of_range("empty fold queue");
        out_.pop_back();
    }
    T fold() const {
        if (out_.empty()) return in_.empty() ? identity_ : in_.back().second;
        if (in_.empty()) return out_.back().second;
        return op_(out_.back().second, in_.back().second);
    }
};

} // namespace eez::daily
