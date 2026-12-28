// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctRewardPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctRewardPartition.hpp.html
#pragma once
#include "../data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct DistinctRewardCuts {
  int score;
  std::vector<int> ends;
};
inline std::optional<DistinctRewardCuts> distinct_reward_partition(const std::vector<int> &a,
                                                                   int k) {
  if (k < 0) {
    throw std::invalid_argument("negative block count");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 4)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  if (k > n || (!k && n)) {
    return std::nullopt;
  }
  using P = std::pair<int, int>;
  std::vector<int> previous(n), dp(n + 1, -1);
  dp[0] = 0;
  std::map<int, int> last;
  for (int i = 0; i < n; i++) {
    auto it = last.find(a[i]);
    previous[i] = it == last.end() ? -1 : it->second;
    last[a[i]] = i;
  }
  std::vector<std::vector<int>> cut(k, std::vector<int>(n + 1));
  for (int t = 0; t < k; ++t) {
    std::vector<P> values;
    for (int j = 0; j < n; ++j) {
      values.emplace_back(dp[j], j);
    }
    auto tree = make_lazy_segment_tree<int>(
        std::move(values), P{-1, -1}, [](P x, P y) { return std::max(x, y); },
        [](int f, P x) {
          if (x.first >= 0) {
            x.first += f;
          }
          return x;
        },
        [](int x, int y) { return x + y; });
    std::fill(dp.begin(), dp.end(), -1);
    for (int r = 0; r < n; ++r) {
      tree.apply(previous[r] + 1, r + 1, 1);
      auto [v, j] = tree.fold(0, r + 1);
      dp[r + 1] = v;
      cut[t][r + 1] = j;
    }
  }
  DistinctRewardCuts out{dp[n], std::vector<int>(k)};
  for (int t = k, j = n; t-- > 0;) {
    out.ends[t] = j;
    j = cut[t][j];
  }
  return out;
}
} // namespace eez::daily
