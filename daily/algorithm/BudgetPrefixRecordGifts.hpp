#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetPrefixRecordGifts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetPrefixRecordGifts.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t budget_prefix_record_gifts(std::span<const std::uint32_t> a, unsigned k) {
    using S = std::int64_t;
    if (a.size() > 1000000 || k > 400)
        throw std::length_error("score domain");
    std::vector<std::size_t> pos(k + 1);
    unsigned h = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        while (h < std::min(a[i], k))
            pos[++h] = i;
    std::vector<std::vector<S>> dp(k + 1, std::vector<S>(h + 1, -1));
    dp[0][0] = 0;
    S best = 0;
    for (unsigned x = 1; x <= h; ++x)
        for (unsigned b = x; b <= k; ++b)
            for (unsigned j = 0; j < x; ++j) {
                auto old = dp[b - x][j];
                if (old < 0 || (j && pos[j] == pos[x]))
                    continue;
                dp[b][x] = std::max(dp[b][x], old + S(x - j) * S(a.size() - pos[x]));
                best = std::max(best, dp[b][x]);
            }
    return static_cast<std::uint64_t>(best);
}
} // namespace eez::daily
