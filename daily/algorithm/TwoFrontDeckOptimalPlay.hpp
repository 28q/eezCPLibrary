// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoFrontDeckOptimalPlay.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoFrontDeckOptimalPlay.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct TwoDeckPlay {
  std::int64_t first, second;
  std::vector<int> decks;
};
inline TwoDeckPlay two_front_deck_optimal_play(const std::vector<int> &a,
                                               const std::vector<int> &b) {
  using I = std::int64_t;
  if (std::max(a.size(), b.size()) > std::size_t(std::numeric_limits<int>::max() / 2) ||
      a.size() + b.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many items");
  }
  int n = int(a.size()), m = int(b.size());
  std::vector<std::vector<bool>> left(n, std::vector<bool>(m + 1));
  std::vector<I> dp(m + 1);
  for (int j = m - 1; j >= 0; --j) {
    dp[j] = I(b[j]) - dp[j + 1];
  }
  for (int i = n - 1; i >= 0; --i) {
    for (int j = m; j >= 0; --j) {
      I p = I(a[i]) - dp[j];
      if (j == m || p >= I(b[j]) - dp[j + 1]) {
        dp[j] = p;
        left[i][j] = true;
      } else {
        dp[j] = I(b[j]) - dp[j + 1];
      }
    }
  }
  TwoDeckPlay q{0, 0, {}};
  for (int i = 0, j = 0; i < n || j < m;) {
    bool first = i < n && left[i][j];
    I x = first ? a[i++] : b[j++];
    (q.decks.size() % 2 ? q.second : q.first) += x;
    q.decks.push_back(first ? 0 : 1);
  }
  return q;
}
} // namespace eez::daily
