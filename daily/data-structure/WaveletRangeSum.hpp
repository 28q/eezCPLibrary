#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/WaveletRangeSum.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletRangeSum.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Key, class Weight, class Less = std::less<Key>>
class WaveletRangeSum {
    using S = std::size_t;
    struct Layer { std::vector<S> zero; std::vector<Weight> zero_weight; };
    struct Item { S id; Weight weight; };
    std::vector<Key> keys_;
    std::vector<Layer> levels_;
    std::vector<Weight> prefix_, tail_;
    [[no_unique_address]] Less less_;

    S key_rank(const Key& key) const {
        return static_cast<S>(std::lower_bound(keys_.begin(), keys_.end(), key, less_) - keys_.begin());
    }
    Weight less_than(S l, S r, S rank) const {
        if (!rank) return Weight{};
        if (rank == keys_.size()) return prefix_[r] - prefix_[l];
        Weight out{};
        for (S b = levels_.size(); b-- > 0;) {
            const auto& a = levels_[b];
            if ((rank >> b) & 1) {
                out += a.zero_weight[r] - a.zero_weight[l];
                const S zeros = a.zero.back();
                l = zeros + (l - a.zero[l]); r = zeros + (r - a.zero[r]);
            } else { l = a.zero[l]; r = a.zero[r]; }
        }
        return out;
    }
    void check(S l, S r) const {
        if (l > r || r > size()) throw std::out_of_range("WaveletRangeSum index range");
    }

public:
    WaveletRangeSum(const std::vector<Key>& keys, const std::vector<Weight>& weights, Less less = {})
        : keys_(keys), less_(std::move(less)) {
        if (keys.size() != weights.size()) throw std::invalid_argument("WaveletRangeSum lengths");
        if (weights.size() >= prefix_.max_size()) throw std::length_error("WaveletRangeSum length");
        std::sort(keys_.begin(), keys_.end(), less_);
        keys_.erase(std::unique(keys_.begin(), keys_.end(), [&](const Key& a,const Key& b){
            return !less_(a,b) && !less_(b,a);
        }), keys_.end());
        if (!keys_.empty()) levels_.resize(std::bit_width(keys_.size()-1));
        std::vector<Item> a;
        a.reserve(keys.size());
        prefix_.resize(keys.size()+1);
        for (S i = 0; i < keys.size(); ++i) {
            a.push_back({key_rank(keys[i]), weights[i]});
            prefix_[i+1] = prefix_[i]; prefix_[i+1] += weights[i];
        }
        std::vector<Item> ordered;
        ordered.reserve(a.size());
        for (S b = levels_.size(); b-- > 0;) {
            auto& level = levels_[b];
            level.zero.resize(a.size()+1);
            level.zero_weight.resize(a.size()+1);
            auto is_zero = [b](const Item& i) { return ((i.id >> b) & 1) == 0; };
            for (S i = 0; i < a.size(); ++i) {
                const bool z = is_zero(a[i]);
                level.zero[i+1] = level.zero[i] + z;
                level.zero_weight[i+1] = level.zero_weight[i];
                if (z) level.zero_weight[i+1] += a[i].weight;
            }
            for (auto& x : a) if (is_zero(x)) ordered.push_back(std::move(x));
            for (auto& x : a) if (!is_zero(x)) ordered.push_back(std::move(x));
            a.swap(ordered);
            ordered.clear();
        }
        tail_.resize(a.size()+1);
        for (S i = 0; i < a.size(); ++i) { tail_[i+1] = tail_[i]; tail_[i+1] += a[i].weight; }
    }
    S size() const { return prefix_.size()-1; }
    Weight less_sum(S l, S r, const Key& high) const {
        check(l,r);
        return less_than(l,r,key_rank(high));
    }
    Weight box_sum(S l, S r, const Key& low, const Key& high) const {
        check(l,r);
        if (less_(high,low)) throw std::out_of_range("WaveletRangeSum key range");
        return less_than(l,r,key_rank(high)) - less_than(l,r,key_rank(low));
    }
    Weight smallest_sum(S l, S r, S k) const {
        check(l,r);
        if (k > r-l) throw std::out_of_range("WaveletRangeSum rank");
        Weight out{};
        for (S b = levels_.size(); b-- > 0 && k;) {
            const auto& a = levels_[b];
            const S cnt = a.zero[r] - a.zero[l];
            if (k <= cnt) { l = a.zero[l]; r = a.zero[r]; }
            else {
                k -= cnt;
                out += a.zero_weight[r] - a.zero_weight[l];
                const S zeros = a.zero.back();
                l = zeros + (l - a.zero[l]); r = zeros + (r - a.zero[r]);
            }
        }
        out += tail_[l+k] - tail_[l];
        return out;
    }
};

} // namespace eez::daily
