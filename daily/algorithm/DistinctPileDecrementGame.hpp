#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctPileDecrementGame.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctPileDecrementGame.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace eez::daily {
inline bool distinct_pile_decrement_first_wins(std::span<const std::uint64_t> a) {
    std::vector<std::uint64_t> p(a.begin(), a.end());
    std::sort(p.begin(), p.end());
    bool seen = false, odd = false;
    for (std::size_t i = 0; i < p.size(); ++i) {
        odd ^= ((p[i] ^ i) & 1U) != 0;
        if (i && p[i] == p[i - 1]) {
            if (seen || !p[i] || (i >= 2 && p[i - 2] == p[i] - 1))
                return false;
            seen = true;
        }
    }
    return odd;
}
} // namespace eez::daily
