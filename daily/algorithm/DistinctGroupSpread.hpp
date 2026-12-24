#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctGroupSpread.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctGroupSpread.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_distinct_group_spread_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_distinct_group_spread_detail
inline std::optional<std::uint64_t> minimum_distinct_group_spread(std::span<const std::uint32_t> a,
                                                                  std::uint32_t k) {
    using namespace minimum_distinct_group_spread_detail;

    check(a.size());
    if (a.size() > 16)
        throw std::length_error("at most 16 items");
    if (!k)
        return a.empty() ? std::optional<std::uint64_t>{0} : std::optional<std::uint64_t>{};
    if (k > a.size() || a.size() % k)
        return std::nullopt;
    unsigned n = a.size(), full = (1u << n) - 1;
    U bad = std::numeric_limits<U>::max();
    std::vector<U> w(full + 1, bad), dp(full + 1, bad);
    dp[0] = 0;
    for (unsigned m = 1; m <= full; ++m) {
        U lo = bad, hi = 0;
        unsigned cnt = 0;
        bool unique = true;
        for (unsigned i = 0; i < n; ++i)
            if (m >> i & 1) {
                ++cnt;
                lo = std::min<U>(lo, a[i]);
                hi = std::max<U>(hi, a[i]);
                for (unsigned j = 0; j < i; ++j)
                    if ((m >> j & 1) && a[i] == a[j])
                        unique = false;
            }
        if (unique && cnt == n / k)
            w[m] = hi - lo;
    }
    for (unsigned mask = 0; mask < full; ++mask)
        if (dp[mask] != bad) {
            unsigned rest = full ^ mask, pivot = rest & -rest;
            for (unsigned t = rest; t; t = (t - 1) & rest)
                if ((t & pivot) && w[t] != bad)
                    dp[mask | t] = std::min(dp[mask | t], dp[mask] + w[t]);
        }
    if (dp[full] == bad)
        return std::nullopt;
    return dp[full];
}
} // namespace eez::daily
