#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuitMeldDecomposition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SuitMeldDecomposition.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace suit_melds_possible_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace suit_melds_possible_detail

inline bool suit_melds_possible(std::span<const std::uint32_t> a, bool pair = false) {
    using namespace suit_melds_possible_detail;
    check(a.size());
    auto solve = [&](std::size_t head) {
        U x = 0, y = 0;
        for (std::size_t i = 0; i < a.size(); ++i) {
            U c = a[i] - (i == head ? 2u : 0u);
            if (c < x + y)
                return false;
            U z = (c - x - y) % 3;
            x = y;
            y = z;
        }
        return x == 0 && y == 0;
    };
    if (!pair)
        return solve(a.size());
    for (std::size_t i = 0; i < a.size(); ++i)
        if (a[i] >= 2 && solve(i))
            return true;
    return false;
}
} // namespace eez::daily
