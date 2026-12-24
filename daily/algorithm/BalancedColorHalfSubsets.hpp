#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedColorHalfSubsets.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedColorHalfSubsets.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace equal_palette_half_selections_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace equal_palette_half_selections_detail
inline std::uint64_t equal_palette_half_selections(std::span<const std::uint32_t> counts,
                                                   std::uint32_t mod) {
    using namespace equal_palette_half_selections_detail;

    check(counts.size());
    if (!mod)
        throw std::invalid_argument("positive modulus required");
    U s = 0;
    std::vector<unsigned> col;
    for (auto c : counts)
        if (c) {
            s += c;
            if (s > 60)
                throw std::length_error("at most 60 balls");
            col.push_back(c);
        }
    if (s % 2)
        return 0;
    unsigned D = col.size(), width = 2 * D + 1, H = s / 2;
    std::vector<std::vector<U>> bin(s + 1, std::vector<U>(s + 1));
    bin[0][0] = 1 % mod;
    for (unsigned i = 1; i <= s; ++i)
        for (unsigned j = 0; j <= i; ++j)
            bin[i][j] = ((j ? bin[i - 1][j - 1] : 0) + bin[i - 1][j]) % mod;
    std::vector<U> dp((H + 1) * width);
    dp[D] = 1 % mod;
    for (unsigned c : col) {
        std::vector<U> nxt(dp.size());
        for (unsigned a = 0; a <= H; ++a)
            for (unsigned j = 0; j < width; ++j)
                if (U v = dp[a * width + j]) {
                    for (unsigned t = 0; t <= c && a + t <= H; ++t) {
                        int u = int(j) + (t == c) - (t == 0);
                        if (u >= 0 && u < int(width)) {
                            auto &cell = nxt[(a + t) * width + unsigned(u)];
                            cell = (cell + v * bin[c][t]) % mod;
                        }
                    }
                }
        dp.swap(nxt);
    }
    return dp[H * width + D];
}
} // namespace eez::daily
