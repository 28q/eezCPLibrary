#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquaredPileReduction.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SquaredPileReduction.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace minimum_squared_piles_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_squared_piles_detail
inline std::uint64_t minimum_squared_piles(std::span<const std::uint32_t> a, std::uint64_t budget) {
    using namespace minimum_squared_piles_detail;

    check(a.size());
    if (a.empty())
        return 0;
    U hi = *std::max_element(a.begin(), a.end()), lo = 0;
    auto cost = [&](U h) {
        U s = 0;
        for (U x : a)
            if (x > h)
                s += x - h;
        return s;
    };
    if (cost(0) <= budget)
        return 0;
    while (lo + 1 < hi) {
        U m = (lo + hi) / 2;
        if (cost(m) <= budget)
            hi = m;
        else
            lo = m;
    }
    U spare = budget - cost(hi), ans = 0;
    for (U x : a) {
        U y = std::min(x, hi);
        if (y == hi && spare) {
            --spare;
            --y;
        }
        U v = y * y;
        if (v > std::numeric_limits<U>::max() - ans)
            throw std::overflow_error("square sum overflow");
        ans += v;
    }
    return ans;
}
} // namespace eez::daily
