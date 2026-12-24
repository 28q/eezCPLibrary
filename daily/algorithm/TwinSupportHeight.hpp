#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwinSupportHeight.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwinSupportHeight.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_equal_support_height_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_equal_support_height_detail
inline std::uint64_t maximum_equal_support_height(std::span<const std::uint32_t> a,
                                                  std::size_t total_limit = 2000000) {
    using namespace maximum_equal_support_height_detail;

    check(a.size());
    U total = 0;
    for (auto x : a)
        total += x;
    if (total > total_limit || total >= std::numeric_limits<std::size_t>::max())
        throw std::length_error("support table limit");
    U bad = std::numeric_limits<U>::max();
    std::vector<U> dp(static_cast<std::size_t>(total) + 1, bad);
    dp[0] = 0;
    U used = 0;
    for (U x : a) {
        auto nd = dp;
        for (U d = 0; d <= used; ++d)
            if (dp[d] != bad) {
                auto upd = [&](U e, U v) {
                    if (nd[e] == bad || nd[e] < v)
                        nd[e] = v;
                };
                upd(d + x, dp[d]);
                upd(d > x ? d - x : x - d, dp[d] + std::min(d, x));
            }
        dp.swap(nd);
        used += x;
    }
    return dp[0];
}
} // namespace eez::daily
