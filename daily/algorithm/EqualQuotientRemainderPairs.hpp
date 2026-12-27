#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualQuotientRemainderPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualQuotientRemainderPairs.hpp.html
#include <algorithm>
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
inline std::uint64_t equal_quotient_remainder_pairs(std::uint64_t x, std::uint64_t y) {
    if (x > 1000000000000ULL)
        throw std::out_of_range("numerator limit");
    std::uint64_t z = 0;
    for (std::uint64_t q = 1; q < y && x / q >= q + 2; ++q)
        z += std::min(y, x / q - 1) - q;
    return z;
}
} // namespace eez::daily
