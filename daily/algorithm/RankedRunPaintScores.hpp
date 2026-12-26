// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedRunPaintScores.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RankedRunPaintScores.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> ranked_run_paint_scores(const std::vector<std::vector<int>> &a,
                                                         int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  const int n = (int)a.size();
  if (k < 0) {
    throw std::invalid_argument("negative rank count");
  }
  for (int l = 0; l < n; ++l) {
    if (a[l].size() != static_cast<std::size_t>(n - l)) {
      throw std::invalid_argument("triangular reward table required");
    }
  }
  if (!k) {
    return {};
  }
  struct Item {
    I score, delta;
    int earlier, j;
    bool operator<(const Item &b) const { return score < b.score; }
  };
  std::vector<std::vector<I>> dp(n + 1);
  dp[0] = {0};
  for (int r = 1; r <= n; ++r) {
    std::vector<Item> choices;
    choices.push_back({dp[r - 1][0], 0, r - 1, 0});
    for (int l = 0; l < r; ++l) {
      I d = a[l][r - 1 - l];
      int p = std::max(0, l - 1);
      choices.push_back({dp[p][0] + d, d, p, 0});
    }
    std::priority_queue<Item> heap(std::less<Item>(), std::move(choices));
    while (!heap.empty() && (int)dp[r].size() < k) {
      auto top = heap.top();
      heap.pop();
      dp[r].push_back(top.score);
      ++top.j;
      if (top.j < (int)dp[top.earlier].size()) {
        top.score = dp[top.earlier][top.j] + top.delta;
        heap.push(top);
      }
    }
  }
  return std::move(dp[n]);
}
} // namespace eez::daily
