#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumLengthStreakPacking.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumLengthStreakPacking.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace long_streak_decomposition_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace long_streak_decomposition_detail
inline bool long_streak_decomposition(std::span<const std::uint32_t> a, std::uint32_t k) {
    using namespace long_streak_decomposition_detail;

    check(a.size());
    if (!k)
        return false;
    std::map<U, U> f, end;
    for (U x : a)
        ++f[x];
    while (!f.empty()) {
        U x = f.begin()->first;
        if (x && end[x - 1]) {
            --end[x - 1];
            ++end[x];
            if (!--f.begin()->second)
                f.erase(f.begin());
            continue;
        }
        for (U j = 0; j < k; ++j) {
            auto it = f.find(x + j);
            if (it == f.end())
                return false;
            if (!--it->second)
                f.erase(it);
        }
        ++end[x + k - 1];
    }
    return true;
}
} // namespace eez::daily
