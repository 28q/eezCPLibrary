// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CardFlipVisibleSumCosts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CardFlipVisibleSumCosts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<int> card_flip_visible_sum_costs(const std::vector<std::pair<int, int>> &cards) {
  if (cards.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many cards");
  }
  using I = std::int64_t;
  I w = 0, initial = 0;
  std::map<int, int> freq;
  for (auto [a, b] : cards) {
    if (a < 0 || b < 0) {
      throw std::invalid_argument("negative card");
    }
    w += std::max(a, b);
    if (w > std::numeric_limits<int>::max() / 2) {
      throw std::length_error("sum budget too large");
    }
    initial += a;
    if (a != b) {
      ++freq[b - a];
    }
  }
  int m = int(w), inf = int(cards.size()) + 1;
  std::vector<int> dp(m + 1, inf);
  dp[initial] = 0;
  for (auto [delta, c] : freq) {
    int chunk = 1;
    while (c > 0) {
      int count = std::min(c, chunk);
      c -= count;
      int step = delta * count;
      if (step > 0) {
        for (int s = m; s >= step; --s) {
          if (dp[s - step] < inf) {
            dp[s] = std::min(dp[s], dp[s - step] + count);
          }
        }
      } else {
        for (int s = 0; s <= m + step; ++s) {
          if (dp[s - step] < inf) {
            dp[s] = std::min(dp[s], dp[s - step] + count);
          }
        }
      }
      if (c) {
        chunk = int(std::min<I>(I(chunk) * 2, c));
      }
    }
  }
  for (int &x : dp) {
    if (x == inf) {
      x = -1;
    }
  }
  return dp;
}
} // namespace eez::daily
