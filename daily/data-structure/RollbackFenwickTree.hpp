#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackFenwickTree.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackFenwickTree.hpp.html
#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
class RollbackFenwickTree {
    std::vector<T> tree_;
    std::vector<std::pair<std::size_t, T>> history_;
    std::vector<std::size_t> starts_;

    static std::size_t lowbit(std::size_t i) { return i & (std::size_t(0) - i); }

public:
    explicit RollbackFenwickTree(std::size_t n) : tree_(n, T{}) {}
    std::size_t size() const { return tree_.size(); }
    std::size_t snapshot() const { return starts_.size(); }

    void add(std::size_t i, const T& x) {
        assert(i < size());
        starts_.push_back(history_.size());
        for (++i;;) {
            auto& cell = tree_[i - 1];
            history_.emplace_back(i - 1, cell);
            cell += x;
            const auto step = lowbit(i);
            if (step > size() - i) break;
            i += step;
        }
    }

    T prefix_sum(std::size_t r) const {
        assert(r <= size());
        T value{};
        for (; r; r -= lowbit(r)) value += tree_[r - 1];
        return value;
    }

    T sum(std::size_t l, std::size_t r) const {
        assert(l <= r && r <= size());
        return prefix_sum(r) - prefix_sum(l);
    }

    void rollback(std::size_t snapshot) {
        assert(snapshot <= starts_.size());
        if (snapshot == starts_.size()) return;
        const auto limit = starts_[snapshot];
        while (history_.size() > limit) {
            auto& [i, value] = history_.back();
            tree_[i] = std::move(value);
            history_.pop_back();
        }
        starts_.resize(snapshot);
    }
};

} // namespace eez::daily
