#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/KSmallestSum.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/KSmallestSum.hpp.html
#include <cstddef>
#include <iterator>
#include <set>

namespace eez::daily {

template<class T, class Sum = T>
class KSmallestSum {
    std::multiset<T> lo_, hi_;
    std::size_t k_;
    Sum sum_{};

    void balance() {
        while (lo_.size() > k_) {
            auto it = std::prev(lo_.end());
            sum_ -= Sum(*it);
            hi_.insert(lo_.extract(it));
        }
        while (lo_.size() < k_ && !hi_.empty()) {
            auto it = hi_.begin();
            sum_ += Sum(*it);
            lo_.insert(hi_.extract(it));
        }
    }

public:
    explicit KSmallestSum(std::size_t k = 0) : k_(k) {}
    std::size_t size() const { return lo_.size() + hi_.size(); }
    std::size_t k() const { return k_; }
    Sum sum() const { return sum_; }
    void set_k(std::size_t k) { k_ = k; balance(); }

    void insert(const T& x) {
        if (!lo_.empty() && !(*std::prev(lo_.end()) < x)) {
            lo_.insert(x);
            sum_ += Sum(x);
        } else {
            hi_.insert(x);
        }
        balance();
    }

    bool erase_one(const T& x) {
        if (auto it = lo_.find(x); it != lo_.end()) {
            sum_ -= Sum(*it);
            lo_.erase(it);
            balance();
            return true;
        }
        if (auto it = hi_.find(x); it != hi_.end()) {
            hi_.erase(it);
            return true;
        }
        return false;
    }
};

} // namespace eez::daily
