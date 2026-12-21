#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/BucketMultiset.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/BucketMultiset.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T, class Less = std::less<T>>
class BucketMultiset {
    using S = std::size_t;
    Less less_;
    S n_ = 0, base_ = 0, width_ = 1;
    std::vector<std::vector<T>> buckets_;

    bool eq(const T& a, const T& b) const { return !less_(a, b) && !less_(b, a); }

    void reset(std::vector<T> sorted) {
        base_ = n_;
        width_ = 1 + static_cast<S>(std::sqrt(static_cast<long double>(n_)));
        buckets_.clear();
        for (S i = 0; i < n_;) {
            S end = i + std::min(width_, n_ - i);
            auto& b = buckets_.emplace_back();
            b.reserve(end - i);
            for (; i < end; ++i) b.push_back(std::move(sorted[i]));
        }
    }
    void rebuild() {
        std::vector<T> sorted;
        sorted.reserve(n_);
        for (auto& b : buckets_)
            for (auto&& x : b) sorted.push_back(std::move(x));
        reset(std::move(sorted));
    }
    S location(const T& x) const {
        for (S i = 0; i < buckets_.size(); ++i)
            if (!less_(buckets_[i].back(), x)) return i;
        return buckets_.empty() ? 0 : buckets_.size() - 1;
    }

public:
    explicit BucketMultiset(Less less = {}) : less_(std::move(less)) {}
    explicit BucketMultiset(std::vector<T> a, Less less = {})
        : less_(std::move(less)), n_(a.size()) {
        std::stable_sort(a.begin(), a.end(), less_);
        reset(std::move(a));
    }
    S size() const { return n_; }
    bool empty() const { return n_ == 0; }
    void insert(T x) {
        if (buckets_.empty()) buckets_.emplace_back();
        // Find the first possible bucket, or the last bucket when the key exceeds them all.
        S i = buckets_.front().empty() ? 0 : location(x);
        auto& b = buckets_[i];
        b.insert(std::lower_bound(b.begin(), b.end(), x, less_), std::move(x));
        ++n_;
        if (!base_ || n_ - std::min(base_, n_) > base_ || b.size() / 4 >= width_) rebuild();
    }
    bool erase_one(const T& x) {
        if (empty()) return false;
        auto i = location(x);
        auto& b = buckets_[i];
        auto it = std::lower_bound(b.begin(), b.end(), x, less_);
        if (it == b.end() || !eq(*it, x)) return false;
        b.erase(it);
        --n_;
        if (b.empty()) buckets_.erase(buckets_.begin() + i);
        if (n_ < base_ / 2) rebuild();
        return true;
    }
    S rank(const T& x) const {
        S out = 0;
        for (const auto& b : buckets_) {
            if (!less_(b.back(), x))
                return out + static_cast<S>(std::lower_bound(b.begin(), b.end(), x, less_) - b.begin());
            out += b.size();
        }
        return out;
    }
    S upper_rank(const T& x) const {
        S out = 0;
        for (const auto& b : buckets_) {
            if (less_(x, b.back()))
                return out + static_cast<S>(std::upper_bound(b.begin(), b.end(), x, less_) - b.begin());
            out += b.size();
        }
        return out;
    }
    S count(const T& x) const { return upper_rank(x) - rank(x); }
    std::optional<T> kth(S k) const {
        for (const auto& b : buckets_) {
            if (k < b.size()) return b[k];
            k -= b.size();
        }
        return std::nullopt;
    }
    std::optional<T> lower_bound(const T& x) const { return kth(rank(x)); }
    std::optional<T> upper_bound(const T& x) const { return kth(upper_rank(x)); }
};

} // namespace eez::daily
