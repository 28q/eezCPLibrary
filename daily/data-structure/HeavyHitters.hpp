#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/HeavyHitters.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/HeavyHitters.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Weighted Misra–Gries sketch with deterministic additive error bounds.
template<class Key, class Less = std::less<Key>>
class HeavyHitters {
    using U = std::uint64_t;
    std::size_t k_;
    std::map<Key, U, Less> counters_;
    U mass_ = 0, error_ = 0;

    void insert(const Key& key, U weight) {
        if (!weight) return;
        auto hit = counters_.find(key);
        if (hit != counters_.end()) { hit->second += weight; return; }
        if (counters_.size() == k_) {
            U cut = weight;
            for (const auto& [_, v] : counters_) cut = std::min(cut, v);
            for (auto i = counters_.begin(); i != counters_.end();) {
                i->second -= cut;
                if (!i->second) i = counters_.erase(i);
                else ++i;
            }
            error_ += cut;
            weight -= cut;
        }
        if (weight) counters_.emplace(key, weight);
    }
    void check_mass(U b) const {
        if (b > std::numeric_limits<U>::max() - mass_) throw std::overflow_error("HeavyHitters total weight");
    }

public:
    struct Bounds { U lower, upper; };
    explicit HeavyHitters(std::size_t counters, Less less = {})
        : k_(counters), counters_(std::move(less)) {
        if (!k_) throw std::invalid_argument("HeavyHitters needs a counter");
    }
    std::size_t capacity() const { return k_; }
    U total_weight() const { return mass_; }
    U additive_error_bound() const { return error_; }
    void add(const Key& key, U weight = 1) {
        check_mass(weight);
        insert(key, weight);
        mass_ += weight;
    }
    Bounds bounds(const Key& key) const {
        auto p = counters_.find(key);
        U lo = p == counters_.end() ? 0 : p->second;
        return {lo, lo + std::min(error_, mass_ - lo)};
    }
    std::vector<std::pair<Key, U>> candidates() const {
        return std::vector<std::pair<Key, U>>(counters_.begin(), counters_.end());
    }
    // Sketches must use the same capacity and comparison equivalence.
    void merge(const HeavyHitters& b) {
        if (k_ != b.k_) throw std::invalid_argument("HeavyHitters capacity mismatch");
        check_mass(b.mass_);
        if (this == &b) {
            auto copy = b;
            merge(copy);
            return;
        }
        error_ += b.error_;
        for (const auto& [x, v] : b.counters_) insert(x, v);
        mass_ += b.mass_;
    }
};

} // namespace eez::daily
