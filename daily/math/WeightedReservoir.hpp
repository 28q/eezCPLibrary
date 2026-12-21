#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/WeightedReservoir.hpp
// https://28q.github.io/eezCPLibrary/daily/math/WeightedReservoir.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Mergeable exponential-race sample without replacement. IDs must be globally unique.
class WeightedReservoir {
    using R=long double;
    using Id=std::uint64_t;
    struct Entry {
        R key;
        Id id;
        bool operator<(const Entry& other) const noexcept {
            return key<other.key||(key==other.key&&id<other.id);
        }
    };

    std::size_t capacity_;
    std::vector<Entry> heap_;

    static void check_weight(R weight) {
        if (!std::isfinite(weight)||!(weight>=0))
            throw std::invalid_argument("invalid reservoir weight");
    }

    bool keep(Entry e) {
        if (!capacity_) return false;
        if (heap_.size()==capacity_) {
            if (!(e<heap_.front())) return false;
            std::pop_heap(heap_.begin(),heap_.end());
            heap_.back()=e;
        } else heap_.push_back(e);
        std::push_heap(heap_.begin(),heap_.end());
        return true;
    }

    bool positive_item(Id id,R weight,R unit) {
        return keep({std::log(-std::log(unit))-std::log(weight),id});
    }

public:
    explicit WeightedReservoir(std::size_t k):capacity_(k) {}
    std::size_t capacity() const noexcept { return capacity_; }
    std::size_t size() const noexcept { return heap_.size(); }

    // Each item uses one independent open-unit uniform variate.
    bool consider(Id id,R weight,R unit) {
        check_weight(weight);
        if (!(unit>0&&unit<1)) throw std::invalid_argument("reservoir unit must lie in (0,1)");
        return weight&&capacity_?positive_item(id,weight,unit):false;
    }

    template<class URBG>
    bool sample(Id id,R weight,URBG& engine) {
        check_weight(weight);
        if (!weight||!capacity_) return false;
        // 52-bit uniform ticket converted to the midpoint of a cell, not an endpoint.
        const auto ticket=std::uniform_int_distribution<Id>(0,(Id{1}<<52)-1)(engine);
        const R unit=std::ldexp(static_cast<R>(ticket)+0.5L,-52);
        return positive_item(id,weight,unit);
    }

    void merge(const WeightedReservoir& other) {
        if (this==&other||capacity_!=other.capacity_)
            throw std::invalid_argument("reservoir merge needs disjoint equal-capacity populations");
        for (const auto e:other.heap_) keep(e);
    }

    std::vector<Id> ordered_ids() const {
        auto entries=heap_;
        std::sort(entries.begin(),entries.end());
        std::vector<Id> ids;
        ids.reserve(entries.size());
        for (const auto e:entries) ids.push_back(e.id);
        return ids;
    }
};

} // namespace eez::daily
