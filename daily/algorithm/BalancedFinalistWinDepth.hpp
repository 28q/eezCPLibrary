#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedFinalistWinDepth.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedFinalistWinDepth.hpp.html
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
inline unsigned balanced_finalist_win_depth(std::uint64_t n) {
    if (!n)
        throw std::invalid_argument("empty bracket");
    std::uint64_t a = 1, b = 2;
    unsigned h = 0;
    while (b <= n) {
        ++h;
        if (a > n - b)
            break;
        auto c = a + b;
        a = b;
        b = c;
    }
    return h;
}
} // namespace eez::daily
