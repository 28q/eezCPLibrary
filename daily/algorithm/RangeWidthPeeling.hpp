#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeWidthPeeling.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RangeWidthPeeling.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_peeling_width_sum_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_peeling_width_sum_detail
inline std::uint64_t minimum_peeling_width_sum(std::span<const std::uint32_t> p,
                                               std::size_t n_limit = 6000) {
    using namespace minimum_peeling_width_sum_detail;

    check(p.size());
    if (p.size() > n_limit)
        throw std::length_error("interval DP limit");
    if (p.empty())
        return 0;
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.begin(), a.end());
    std::vector<U> dp(a.size());
    for (std::size_t d = 1; d < a.size(); ++d)
        for (std::size_t l = 0; l + d < a.size(); ++l)
            dp[l] = std::min(dp[l], dp[l + 1]) + U(a[l + d]) - a[l];
    return dp[0];
}
} // namespace eez::daily
