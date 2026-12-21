#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/MaskSetCover.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/MaskSetCover.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CoverSet { std::uint32_t mask; long long cost; };
struct MaskSetCoverResult { long long cost; std::vector<std::size_t> indices; };

// Minimize cost over subsets of the given sets, each used at most once.
inline std::optional<MaskSetCoverResult> mask_set_cover(int elements, const std::vector<CoverSet>& sets) {
    if (elements < 0 || elements > 22 || elements >= std::numeric_limits<std::size_t>::digits)
        throw std::invalid_argument("mask set cover universe");
    const auto full = (std::size_t{1} << elements) - 1;
    std::vector<std::optional<long long>> dp(full + 1);
    std::vector<std::vector<bool>> take;
    take.reserve(sets.size());
    dp[0] = 0;
    for (auto [set, cost] : sets) {
        if (set > full) throw std::invalid_argument("mask set cover set");
        auto& row = take.emplace_back(full + 1);
        for (std::size_t m = full + 1; m-- > 0;) {
            auto prev = dp[m & ~std::size_t(set)];
            if (!prev) continue;
            auto cand = *prev + cost;
            if (!dp[m] || cand < *dp[m]) {
                dp[m] = cand;
                row[m] = true;
            }
        }
    }
    if (!dp[full]) return std::nullopt;
    MaskSetCoverResult res{*dp[full], {}};
    std::size_t remain = full;
    for (auto i = sets.size(); i-- > 0;)
        if (take[i][remain]) {
            res.indices.push_back(i);
            remain &= ~std::size_t(sets[i].mask);
        }
    std::reverse(res.indices.begin(), res.indices.end());
    return res;
}
} // namespace eez::daily
