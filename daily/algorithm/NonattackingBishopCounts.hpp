// https://28q.github.io/eezCPLibrary/daily/algorithm/NonattackingBishopCounts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonattackingBishopCounts.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::uint32_t nonattacking_bishop_counts(int n, int k, std::uint32_t mod) {
  if (n < 0 || n > 1000 || k < 0 || !mod) {
    throw std::invalid_argument("size/count/mod");
  }
  if (!k) {
    return 1 % mod;
  }
  if (n == 0 || k > (n == 1 ? 1 : 2 * n - 2)) {
    return 0;
  }
  std::array<std::vector<int>, 2> lens;
  for (int d = 1 - n; d < n; ++d) {
    lens[static_cast<unsigned>(d) & 1u].push_back(n - std::abs(d));
  }
  std::array<std::vector<std::uint32_t>, 2> dp;
  for (int c = 0; c < 2; ++c) {
    std::sort(lens[c].begin(), lens[c].end());
    dp[c].assign(k + 1, 0);
    dp[c][0] = 1 % mod;
    for (int len : lens[c]) {
      for (int j = std::min(k, len); j >= 1; --j) {
        dp[c][j] = static_cast<std::uint32_t>(
            (dp[c][j] + std::uint64_t(dp[c][j - 1]) * (len - j + 1)) % mod);
      }
    }
  }
  std::uint64_t ans = 0;
  for (int j = 0; j <= k; ++j) {
    ans = (ans + std::uint64_t(dp[0][j]) * dp[1][k - j]) % mod;
  }
  return static_cast<std::uint32_t>(ans);
}
} // namespace eez::daily::board
