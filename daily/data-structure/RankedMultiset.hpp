#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RankedMultiset.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RankedMultiset.hpp.html
#include "FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
class RankedMultiset {
    using Count = std::uint64_t;
    static std::vector<T> keys(std::vector<T> a) {
        std::sort(a.begin(),a.end());
        a.erase(std::unique(a.begin(),a.end(),[](const T& x,const T& y){return !(x<y)&&!(y<x);}),a.end());
        return a;
    }

    std::vector<T> values_;
    FenwickTree<Count> freq_;
    Count size_ = 0;

    std::size_t id(const T& x) const {
        return std::lower_bound(values_.begin(),values_.end(),x)-values_.begin();
    }
    bool equal_at(const T& x,std::size_t i) const {
        return i<values_.size() && !(x<values_[i]);
    }

public:
    explicit RankedMultiset(std::vector<T> universe) : values_(keys(std::move(universe))),freq_(values_.size()) {}
    Count size() const { return size_; }
    Count order_of_key(const T& x) const { return freq_.prefix_sum(id(x)); }

    Count count(const T& x) const {
        auto i=id(x);
        return equal_at(x,i) ? freq_.get(i) : 0;
    }

    void insert(const T& x) {
        auto i=id(x);
        if (!equal_at(x,i)) throw std::out_of_range("unregistered multiset key");
        if (size_==std::numeric_limits<Count>::max()) throw std::overflow_error("too many multiset keys");
        freq_.add(i,1);
        ++size_;
    }

    bool erase_one(const T& x) {
        auto i=id(x);
        if (!equal_at(x,i)) return false;
        auto c=freq_.get(i);
        if (!c) return false;
        freq_.set(i,c-1);
        --size_;
        return true;
    }

    std::optional<T> kth(Count k) const {
        if (k>=size_) return std::nullopt;
        return values_[freq_.lower_bound(k+1)];
    }

    std::optional<T> predecessor(const T& x) const {
        auto k=order_of_key(x);
        return k ? kth(k-1) : std::nullopt;
    }

    std::optional<T> successor(const T& x) const { return kth(order_of_key(x)); }
};

} // namespace eez::daily
