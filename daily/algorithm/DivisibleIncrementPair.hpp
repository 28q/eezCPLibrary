#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleIncrementPair.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleIncrementPair.hpp.html
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace eez::daily {
struct DivisiblePairAdditions {
    std::uint64_t total, first, second;
};
inline DivisiblePairAdditions divisible_increment_pair(std::uint32_t a, std::uint32_t b) {
    using U = std::uint64_t;
    if (!a || !b || a > 1000000000 || b > 1000000000)
        throw std::out_of_range("positive values <=1e9");
    DivisiblePairAdditions best{std::numeric_limits<U>::max(), 0, 0};
    for (U s = a;;) {
        U q = (b - 1) / s, x = s - a, y = (q + 1) * s - b;
        if (x + y < best.total)
            best = {x + y, x, y};
        if (!q)
            break;
        s = (b - 1) / q + 1;
    }
    return best;
}
} // namespace eez::daily
