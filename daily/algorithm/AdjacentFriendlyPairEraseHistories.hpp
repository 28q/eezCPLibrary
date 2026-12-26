// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline int adjacent_friendly_pair_erase_histories(int n,
                                                  const std::vector<std::pair<int, int>> &pairs,
                                                  int mod = 998244353) {
  if (mod <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  if (n < 0 || n % 2) {
    throw std::invalid_argument("nonnegative even length required");
  }
  if (n > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("too many positions");
  }
  using I = std::int64_t;
  std::vector<std::vector<char>> ok(n, std::vector<char>(n));
  for (auto [i, j] : pairs) {
    if (i < 0 || j < 0 || i >= n || j >= n || i == j) {
      throw std::invalid_argument("invalid pair");
    }
    if (j < i) {
      std::swap(i, j);
    }
    ok[i][j] = 1;
  }
  std::vector<std::vector<int>> choose(n / 2 + 1, std::vector<int>(n / 2 + 1));
  for (int i = 0; i <= n / 2; ++i) {
    choose[i][0] = 1 % mod;
    for (int j = 1; j <= i; ++j) {
      choose[i][j] = int((I(choose[i - 1][j - 1]) + choose[i - 1][j]) % mod);
    }
  }
  std::vector<std::vector<int>> dp(n + 1, std::vector<int>(n + 1));
  for (int l = 0; l <= n; ++l) {
    dp[l][l] = 1 % mod;
  }
  for (int len = 2; len <= n; len += 2) {
    for (int l = 0; l + len <= n; ++l) {
      int r = l + len;
      I sum = 0;
      for (int j = l + 1; j < r; j += 2) {
        if (ok[l][j]) {
          I v = I(dp[l + 1][j]) * dp[j + 1][r] % mod;
          sum = (sum + v * choose[len / 2][(j - l + 1) / 2]) % mod;
        }
      }
      dp[l][r] = int(sum);
    }
  }
  return dp[0][n];
}
} // namespace eez::daily
