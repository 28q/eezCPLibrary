#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeMajorityIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeMajorityIndex.hpp.html
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<class T>
class RangeMajorityIndex {
    struct Vote { std::size_t id = 0, weight = 0; };
    std::vector<T> values_;
    std::vector<Vote> tree_;
    std::vector<std::vector<std::size_t>> positions_;
    std::size_t n_;

    static Vote combine(Vote a, Vote b) {
        if (a.id == b.id) return {a.id, a.weight + b.weight};
        if (a.weight >= b.weight) return {a.id, a.weight - b.weight};
        return {b.id, b.weight - a.weight};
    }

    std::size_t id(const T& x) const {
        return std::lower_bound(values_.begin(), values_.end(), x) - values_.begin();
    }
    std::size_t frequency(std::size_t l, std::size_t r, std::size_t i) const {
        const auto& p = positions_[i];
        return std::lower_bound(p.begin(), p.end(), r) - std::lower_bound(p.begin(), p.end(), l);
    }

public:
    explicit RangeMajorityIndex(const std::vector<T>& a) : values_(a), n_(a.size()) {
        if (n_ > tree_.max_size() / 2) throw std::length_error("range majority table too large");
        std::sort(values_.begin(), values_.end());
        values_.erase(std::unique(values_.begin(), values_.end(),
                                  [](const T& x, const T& y) { return !(x < y) && !(y < x); }),
                      values_.end());
        tree_.resize(2*n_);
        positions_.resize(values_.size());
        for (std::size_t i = 0; i < n_; ++i) {
            const auto p = id(a[i]);
            positions_[p].push_back(i);
            tree_[n_ + i] = {p, 1};
        }
        for (auto i = n_; i > 1;) {
            --i;
            tree_[i] = combine(tree_[2*i], tree_[2*i + 1]);
        }
    }

    std::size_t size() const { return n_; }
    std::size_t count(std::size_t l, std::size_t r, const T& x) const {
        assert(l <= r && r <= n_);
        const auto p = id(x);
        return p == values_.size() || x < values_[p] ? 0 : frequency(l, r, p);
    }

    std::optional<T> majority(std::size_t l, std::size_t r) const {
        assert(l <= r && r <= n_);
        Vote a, b;
        for (auto x = l + n_, y = r + n_; x < y; x /= 2, y /= 2) {
            if (x % 2) a = combine(a, tree_[x++]);
            if (y % 2) b = combine(tree_[--y], b);
        }
        const auto p = combine(a, b);
        if (p.weight && frequency(l, r, p.id) > (r - l)/2) return values_[p.id];
        return std::nullopt;
    }
};

} // namespace eez::daily
