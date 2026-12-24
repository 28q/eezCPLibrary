#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BottleLiquidConsolidation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BottleLiquidConsolidation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace minimum_remaining_bottles_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_remaining_bottles_detail
inline std::pair<std::uint64_t, std::uint64_t>
minimum_remaining_bottles(std::span<const std::uint32_t> cap, std::span<const std::uint32_t> water,
                          std::size_t volume_limit = 2000000) {
    using namespace minimum_remaining_bottles_detail;

    check(cap.size());
    check(water.size());
    if (cap.size() != water.size())
        throw std::invalid_argument("different lengths");
    U total = 0;
    for (std::size_t i = 0; i < cap.size(); ++i) {
        if (water[i] > cap[i])
            throw std::invalid_argument("water exceeds capacity");
        total += water[i];
    }
    if (total > volume_limit || total >= std::numeric_limits<std::size_t>::max())
        throw std::length_error("liquid DP limit");
    U bad = std::numeric_limits<U>::max();
    std::vector<std::pair<U, U>> dp(static_cast<std::size_t>(total) + 1, {bad, 0});
    dp[0] = {0, 0};
    for (std::size_t i = 0; i < cap.size(); ++i)
        for (U s = total + 1; s-- > 0;)
            if (dp[s].first != bad) {
                U t = std::min<U>(total, s + cap[i]);
                auto [n, kept] = dp[s];
                ++n;
                kept += water[i];
                if (n < dp[t].first || (n == dp[t].first && kept > dp[t].second))
                    dp[t] = {n, kept};
            }
    return {dp[total].first, total - dp[total].second};
}
} // namespace eez::daily
