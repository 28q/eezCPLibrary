#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingHitBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingHitBudget.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_last_hits_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_last_hits_detail
inline std::uint64_t maximum_last_hits(std::span<const std::uint32_t> hp, std::uint32_t a,
                                       std::uint32_t b, std::uint64_t skips) {
    using namespace maximum_last_hits_detail;

    check(hp.size());
    if (!a)
        throw std::invalid_argument("zero first hit");
    std::vector<U> cost;
    for (U h : hp) {
        if (!h)
            throw std::invalid_argument("positive health required");
        cost.push_back((h - 1) % (U(a) + b) / a);
    }
    std::sort(cost.begin(), cost.end());
    U ans = 0;
    for (U c : cost) {
        if (c > skips)
            break;
        skips -= c;
        ++ans;
    }
    return ans;
}
} // namespace eez::daily
