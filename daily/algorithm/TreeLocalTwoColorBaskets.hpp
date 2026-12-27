// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeLocalTwoColorBaskets.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeLocalTwoColorBaskets.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::int64_t tree_local_two_color_baskets(const std::vector<std::pair<int, int>> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k <= 0) {
    throw std::invalid_argument("nonpositive capacity");
  }
  if (k > std::numeric_limits<int>::max() / 2 - 1) {
    throw std::length_error("basket capacity");
  }
  using I = std::int64_t;
  I red = 0, blue = 0;
  for (auto [r, b] : a) {
    if (r < 0 || b < 0) {
      throw std::invalid_argument("negative stock");
    }
    red += r;
    blue += b;
  }
  if (red + blue < k) {
    return 0;
  }
  std::vector<char> dp(k);
  dp[0] = 1;
  std::vector<int> pref(2 * k + 1);
  for (auto [r, b] : a) {
    int l = std::max(1, k - b), h = std::min(r, k - 1);
    if (l > h) {
      continue;
    }
    for (int j = 0; j < 2 * k; ++j) {
      pref[j + 1] = pref[j] + dp[j % k];
    }
    for (int j = 0; j < k; ++j) {
      if (pref[j + k - l + 1] > pref[j + k - h]) {
        dp[j] = 1;
      }
    }
  }
  I best = 0;
  for (int u = 0; u < k; ++u) {
    if (dp[u]) {
      I unused = (red - u) % k + (blue + u) % k;
      best = std::max(best, (red + blue - unused) / k);
    }
  }
  return best;
}
} // namespace eez::daily
