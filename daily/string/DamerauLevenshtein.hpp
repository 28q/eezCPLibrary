#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DamerauLevenshtein.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DamerauLevenshtein.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

// Unrestricted unit-cost distance, not optimal string alignment (OSA).
inline std::size_t damerau_levenshtein(std::string_view a, std::string_view b) {
    const auto n = a.size(), m = b.size();
    if (!n || !m) return std::max(n, m);
    constexpr auto max = std::numeric_limits<std::size_t>::max();
    std::vector<std::size_t> dp;
    if (n == max || m == max || n + 1 > dp.max_size() / (m + 1))
        throw std::length_error("Damerau-Levenshtein table too large");
    dp.resize((n + 1) * (m + 1));
    const auto at = [&](std::size_t i, std::size_t j) -> std::size_t& { return dp[i * (m + 1) + j]; };
    for (std::size_t i = 1; i <= n; ++i) at(i, 0) = i;
    for (std::size_t j = 1; j <= m; ++j) at(0, j) = j;
    std::array<std::size_t, 256> last_a{};
    for (std::size_t i = 1; i <= n; ++i) {
        std::size_t last_b = 0;
        for (std::size_t j = 1; j <= m; ++j) {
            const auto bi = static_cast<unsigned char>(b[j - 1]);
            const auto p = last_a[bi], q = last_b;
            const bool equal = a[i - 1] == b[j - 1];
            if (equal) last_b = j;
            auto value = std::min({at(i - 1, j) + 1, at(i, j - 1) + 1, at(i - 1, j - 1) + !equal});
            if (p && q)
                value = std::min(value, at(p - 1, q - 1) + (i - p - 1) + 1 + (j - q - 1));
            at(i, j) = value;
        }
        last_a[static_cast<unsigned char>(a[i - 1])] = i;
    }
    return at(n, m);
}

} // namespace eez::daily
