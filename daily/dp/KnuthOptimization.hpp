#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/KnuthOptimization.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/KnuthOptimization.hpp.html
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace eez::daily {

template<class T> struct KnuthResult {
    std::vector<std::vector<T>> dp;
    std::vector<std::vector<int>> split;
};

// dp[l][r] = cost(l,r) + min_{l<k<r}(dp[l][k]+dp[k][r]); intervals [l,r).
// Optimal split (leftmost tie) must satisfy the Knuth monotonicity property.
template<class T, class Cost>
KnuthResult<T> knuth_optimization(int n, Cost cost) {
    if (n < 0) throw std::invalid_argument("knuth size");
    const auto d = static_cast<std::size_t>(n) + 1;
    KnuthResult<T> result{std::vector(d, std::vector<T>(d)),
                           std::vector(d, std::vector<int>(d, -1))};
    auto& [dp, opt] = result;
    for (std::size_t l = 0; l + 1 < d; ++l) opt[l][l + 1] = static_cast<int>(l + 1);
    for (std::size_t len = 2; len < d; ++len)
        for (std::size_t l = 0; l + len < d; ++l) {
            const std::size_t r = l + len;
            int lo = std::max(static_cast<int>(l) + 1, opt[l][r - 1]);
            const int hi = std::min(static_cast<int>(r) - 1, opt[l + 1][r]);
            if (lo > hi) throw std::invalid_argument("empty Knuth split range");
            opt[l][r] = lo;
            T best = dp[l][lo] + dp[lo][r];
            for (int k = lo + 1; k <= hi; ++k) {
                T v = dp[l][k] + dp[k][r];
                if (v < best) {
                    best = v;
                    opt[l][r] = k;
                }
            }
            dp[l][r] = best + cost(static_cast<int>(l), static_cast<int>(r));
        }
    return result;
}
} // namespace eez::daily
