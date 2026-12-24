#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastStoneDiscrepancy.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LastStoneDiscrepancy.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_last_stone_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_last_stone_detail
inline std::uint64_t minimum_last_stone(std::span<const std::uint32_t> p,
                                        std::size_t half_sum_limit = 2000000) {
    using namespace minimum_last_stone_detail;

    check(p.size());
    U s = 0;
    for (U x : p)
        s += x;
    U half = s / 2;
    if (half > half_sum_limit || half >= std::numeric_limits<std::size_t>::max())
        throw std::length_error("subset sum table limit");
    std::vector<unsigned char> have(static_cast<std::size_t>(half) + 1);
    have[0] = 1;
    for (U x : p)
        if (x && x <= half)
            for (U j = half + 1; j-- > x;)
                if (have[j - x])
                    have[j] = 1;
    while (!have[half])
        --half;
    return s - 2 * half;
}
} // namespace eez::daily
