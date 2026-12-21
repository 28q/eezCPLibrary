#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/FenwickTree.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html
#include <bit>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
class FenwickTree {
    std::vector<T> tree_;
    static std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n); }

public:
    using size_type = std::size_t;
    explicit FenwickTree(size_type n) : tree_(n, T{}) {}
    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values)) {
        for (size_type i = 1; i <= size(); ++i) {
            const auto step = lowbit(i);
            if (step <= size() - i) tree_[i + step - 1] += tree_[i - 1];
        }
    }
    size_type size() const noexcept { return tree_.size(); }
    void add(size_type i, const T& value) {
        if (i >= size()) throw std::out_of_range("Fenwick index");
        for (++i;;) {
            tree_[i - 1] += value;
            const auto step = lowbit(i);
            if (step > size() - i) break;
            i += step;
        }
    }
    T prefix_sum(size_type r) const {
        if (r > size()) throw std::out_of_range("Fenwick prefix");
        T result{};
        for (; r; r -= lowbit(r)) result += tree_[r - 1];
        return result;
    }
    T sum(size_type l, size_type r) const {
        if (l > r) throw std::out_of_range("Fenwick range");
        return prefix_sum(r) - prefix_sum(l);
    }
    T get(size_type i) const {
        if (i >= size()) throw std::out_of_range("Fenwick index");
        return sum(i, i + 1);
    }
    void set(size_type i, const T& value) { add(i, value - get(i)); }

    // First i with prefix_sum(i+1) >= target; size() if none.
    // Point values must all be nonnegative and prefix sums must not overflow.
    size_type lower_bound(const T& target) const {
        if (!(T{} < target)) return 0;
        size_type i = 0;
        T sum{};
        for (auto step = std::bit_floor(size()); step; step >>= 1) {
            if (step > size() - i) continue;
            T next = sum + tree_[i + step - 1];
            if (next < target) {
                i += step;
                sum = std::move(next);
            }
        }
        return i;
    }
};

template<class T>
class RangeFenwickTree {
    static std::vector<T> differences(const std::vector<T>& a, bool weighted) {
        std::vector<T> d = a;
        for (std::size_t i = a.size(); i > 1; --i) d[i - 1] = a[i - 1] - a[i - 2];
        if (weighted)
            for (std::size_t i = 0; i < d.size(); ++i) d[i] = d[i] * T(i);
        return d;
    }
    FenwickTree<T> diff_, weighted_;
    void endpoint(std::size_t i, const T& value) {
        if (i == size()) return;
        diff_.add(i, value);
        weighted_.add(i, value * T(i));
    }

public:
    using size_type = std::size_t;
    explicit RangeFenwickTree(size_type n) : diff_(n), weighted_(n) {}
    explicit RangeFenwickTree(const std::vector<T>& a)
        : diff_(differences(a, false)), weighted_(differences(a, true)) {}
    size_type size() const noexcept { return diff_.size(); }
    void add(size_type l, size_type r, const T& value) {
        if (l > r || r > size()) throw std::out_of_range("RangeFenwick range");
        if (l == r) return;
        endpoint(l, value);
        if (r != size()) endpoint(r, T{} - value);
    }
    T prefix_sum(size_type r) const { return diff_.prefix_sum(r) * T(r) - weighted_.prefix_sum(r); }
    T sum(size_type l, size_type r) const {
        if (l > r) throw std::out_of_range("RangeFenwick range");
        return prefix_sum(r) - prefix_sum(l);
    }
    T get(size_type i) const {
        if (i >= size()) throw std::out_of_range("RangeFenwick index");
        return sum(i, i + 1);
    }
};

} // namespace eez::daily
