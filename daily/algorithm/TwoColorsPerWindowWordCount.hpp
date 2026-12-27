// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoColorsPerWindowWordCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoColorsPerWindowWordCount.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int two_colors_per_window_word_count(int n, int k, std::uint64_t colors) {
  using I = std::int64_t;
  constexpr int mod = 998244353;
  if (n < 0 || k <= 0) {
    throw std::invalid_argument("invalid length");
  }
  if (n > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("word too long");
  }
  I c = I(colors % mod);
  if (!n) {
    return 1;
  }
  if (n < k || k <= 2) {
    I p = c, r = 1;
    for (int e = n; e; e >>= 1) {
      if (e & 1) {
        r = r * p % mod;
      }
      p = p * p % mod;
    }
    return int(r);
  }
  std::vector<I> dp(n + 1);
  dp[1] = c;
  for (int length = 1; length < n; ++length) {
    I uniform = length <= k - 1 ? c : dp[length - k + 2];
    dp[length + 1] = (2 * dp[length] + (c + mod - 2) % mod * uniform) % mod;
  }
  return int(dp[n]);
}
} // namespace eez::daily
