#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowColumnEraseCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RowColumnEraseCount.hpp.html
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::uint32_t> row_column_erase_count(const Bits &g, int k,
                                                           std::uint32_t mod = 1000000007) {
    auto [h, w] = detail::bits(g);
    if (!mod)
        throw std::invalid_argument("zero modulus");
    int small = std::min(h, w), longer = std::max(h, w);
    if (k < 0 || k > h * w)
        return 0;
    if (small > 16)
        return std::nullopt;
    std::uint64_t ans = 0;
    std::vector<int> sum(longer);
    std::vector<std::uint32_t> dp(static_cast<std::size_t>(k) + 1);
    for (int m = 0; m < (1 << small); ++m) {
        if (m) {
            int bit = std::countr_zero(static_cast<unsigned>(m)), sign = ((m ^ (m >> 1)) >> bit & 1) ? 1 : -1;
            for (int j = 0; j < longer; ++j)
                if ((h <= w ? g[bit][j] : g[j][bit]) == '1')
                    sum[j] += sign;
        }
        std::fill(dp.begin(), dp.end(), 0);
        dp[0] = 1 % mod;
        for (int x : sum)
            for (int v = k; v >= x; --v)
                dp[v] = (std::uint64_t(dp[v]) + dp[v - x]) % mod;
        ans = (ans + dp[k]) % mod;
    }
    return static_cast<std::uint32_t>(ans);
}
} // namespace eez::daily::board
