#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneStepOccupiedHouses.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneStepOccupiedHouses.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<std::size_t, std::size_t> one_step_occupied_houses(std::span<const std::int32_t> v) {
    std::vector<std::int32_t> a(v.begin(), v.end());
    std::sort(a.begin(), a.end());
    std::int64_t cover = std::numeric_limits<std::int64_t>::min(), last = cover;
    std::size_t lo = 0, hi = 0;
    for (std::int64_t p : a) {
        if (cover < p - 1) {
            cover = p + 1;
            ++lo;
        }
        auto at = std::max(last + 1, p - 1);
        if (at <= p + 1) {
            last = at;
            ++hi;
        }
    }
    return {lo, hi};
}
} // namespace eez::daily
