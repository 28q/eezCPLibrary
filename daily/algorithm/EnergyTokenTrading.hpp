#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EnergyTokenTrading.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EnergyTokenTrading.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_token_score_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_token_score_detail
inline std::uint64_t maximum_token_score(std::span<const std::uint32_t> p, std::uint64_t energy) {
    using namespace maximum_token_score_detail;

    check(p.size());
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.begin(), a.end());
    std::size_t l = 0, r = a.size();
    U score = 0, best = 0;
    while (l < r) {
        if (energy >= a[l]) {
            energy -= a[l++];
            ++score;
            best = std::max(best, score);
        } else if (score) {
            --score;
            energy += a[--r];
        } else
            break;
    }
    return best;
}
} // namespace eez::daily
