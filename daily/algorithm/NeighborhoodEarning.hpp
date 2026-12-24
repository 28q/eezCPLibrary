#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborhoodEarning.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborhoodEarning.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_neighborhood_earnings_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_neighborhood_earnings_detail
inline std::uint64_t maximum_neighborhood_earnings(std::span<const std::uint32_t> a,
                                                   std::uint32_t radius) {
    using namespace maximum_neighborhood_earnings_detail;

    check(a.size());
    std::map<U, U> f;
    for (U x : a)
        f[x] += x;
    std::vector<U> key, best{0};
    std::size_t j = 0;
    for (auto [x, w] : f) {
        while (j < key.size() && x - key[j] > radius)
            ++j;
        best.push_back(std::max(best.back(), best[j] + w));
        key.push_back(x);
    }
    return best.back();
}
} // namespace eez::daily
