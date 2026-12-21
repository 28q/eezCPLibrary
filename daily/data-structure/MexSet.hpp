#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MexSet.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/MexSet.hpp.html
#include "IntervalSet.hpp"
#include <cstddef>
#include <cstdint>
#include <map>

namespace eez::daily {

class MexSet {
    std::map<std::int32_t, std::size_t> freq_;
    IntervalSet<std::int64_t> present_;

    static std::int64_t end_after(std::int32_t x) { return std::int64_t(x) + 1; }

public:
    void insert(std::int32_t x) {
        if (++freq_[x] == 1 && x >= 0) present_.add(x, end_after(x));
    }

    bool erase_one(std::int32_t x) {
        const auto it = freq_.find(x);
        if (it == freq_.end()) return false;
        if (--it->second == 0) {
            freq_.erase(it);
            if (x >= 0) present_.erase(x, end_after(x));
        }
        return true;
    }

    std::size_t count(std::int32_t x) const {
        const auto it = freq_.find(x);
        return it == freq_.end() ? 0 : it->second;
    }

    std::int64_t mex() const {
        const auto& ranges = present_.intervals();
        return !ranges.empty() && ranges.begin()->first == 0 ? ranges.begin()->second : 0;
    }
};

} // namespace eez::daily
