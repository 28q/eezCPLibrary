#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RangeModeIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeModeIndex.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T, class Less = std::less<T>>
class RangeModeIndex {
    using S = std::size_t;
    Less less_;
    S width_, blocks_;
    std::vector<T> keys_;
    std::vector<S> ids_, occurrence_, mode_;
    std::vector<std::vector<S>> positions_;

public:
    struct Result { T value; S frequency; };

    explicit RangeModeIndex(const std::vector<T>& a, Less less = {})
        : less_(std::move(less)), width_(1 + static_cast<S>(std::sqrt(static_cast<long double>(a.size())))),
          blocks_(a.size() / width_), keys_(a), ids_(a.size()), occurrence_(a.size()) {
        std::stable_sort(keys_.begin(), keys_.end(), less_);
        keys_.erase(std::unique(keys_.begin(), keys_.end(),
            [&](const T& a, const T& b) { return !less_(a, b) && !less_(b, a); }), keys_.end());
        positions_.resize(keys_.size());
        for (S i = 0; i < a.size(); ++i) {
            ids_[i] = static_cast<S>(std::lower_bound(keys_.begin(), keys_.end(), a[i], less_) - keys_.begin());
            occurrence_[i] = positions_[ids_[i]].size();
            positions_[ids_[i]].push_back(i);
        }
        if (blocks_ && blocks_ > mode_.max_size() / blocks_) throw std::length_error("RangeModeIndex");
        mode_.resize(blocks_ * blocks_);
        for (S i = 0; i < blocks_; ++i) {
            std::vector<S> counts(keys_.size());
            S best = ids_[i * width_];
            for (S j = i * width_; j < blocks_ * width_; ++j) {
                S k = ids_[j];
                ++counts[k];
                if (counts[k] > counts[best] || (counts[k] == counts[best] && k < best)) best = k;
                if (j % width_ == width_ - 1) mode_[i * blocks_ + j / width_] = best;
            }
        }
    }
    S size() const { return ids_.size(); }
    std::optional<Result> mode(S l, S r) const {
        if (l > r || r > size()) throw std::out_of_range("RangeModeIndex range");
        if (l == r) return std::nullopt;
        S best = ids_[l], count = 0;
        const auto lo = l / width_ + (l % width_ != 0), hi = r / width_;
        if (lo < hi) {
            best = mode_[lo * blocks_ + hi - 1];
            const auto& p = positions_[best];
            count = static_cast<S>(std::lower_bound(p.begin(), p.end(), r)
                                  - std::lower_bound(p.begin(), p.end(), l));
        }
        auto consider = [&](S i, bool from_left) {
            const S k = ids_[i], rank = occurrence_[i];
            const auto& p = positions_[k];
            if (from_left ? (rank && p[rank - 1] >= l)
                          : (rank + 1 < p.size() && p[rank + 1] < r)) return;
            const S available = from_left ? p.size() - rank : rank + 1;
            auto exists = [&](S offset) {
                return offset < available && (from_left ? p[rank + offset] < r : p[rank - offset] >= l);
            };
            if (count && !exists(count - 1)) return;
            S f = count;
            while (exists(f)) ++f;
            if (f > count || (f == count && k < best)) { best = k; count = f; }
        };
        if (lo < hi) {
            for (S i = l; i < lo * width_; ++i) consider(i, true);
            for (S i = r; i > hi * width_;) consider(--i, false);
        } else {
            for (S i = l; i < r; ++i) consider(i, true);
        }
        return Result{keys_[best], count};
    }
};

} // namespace eez::daily
