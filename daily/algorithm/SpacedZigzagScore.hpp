// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpacedZigzagScore.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SpacedZigzagScore.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <array>
#include <optional>
#include <utility>
namespace eez::daily {
struct SpacedZigzagPlan {
  std::int64_t score;
  std::vector<int> positions;
};
inline std::optional<SpacedZigzagPlan> spaced_zigzag_score(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k <= 0) {
    throw std::invalid_argument("nonpositive spacing");
  }
  if (a.empty()) {
    return std::nullopt;
  }
  auto xs = a;
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  int n = int(a.size()), D = int(xs.size());
  auto rank = [&](int i) { return int(std::lower_bound(xs.begin(), xs.end(), a[i]) - xs.begin()); };
  using P = std::pair<std::int64_t, int>;
  const P nil{std::numeric_limits<std::int64_t>::min(), -1};
  std::vector<P> tree[2] = {std::vector<P>(D + 1, nil), std::vector<P>(D + 1, nil)};
  auto put = [](auto &t, int j, P p) {
    for (; j < int(t.size()); j += j & -j) {
      t[j] = std::max(t[j], p);
    }
  };
  auto get = [&](auto &t, int j) {
    P v = nil;
    for (; j; j -= j & -j) {
      v = std::max(v, t[j]);
    }
    return v;
  };
  std::vector<std::array<std::int64_t, 2>> dp(n);
  std::vector<std::array<int, 2>> prev(n, {-1, -1});
  int id = 0, dir = 0;
  for (int i = 0; i < n; ++i) {
    if (i >= k) {
      int j = i - k, r = rank(j);
      put(tree[0], r + 1, {dp[j][1], j});
      put(tree[1], D - r, {dp[j][0], j});
    }
    int r = rank(i);
    for (int t = 0; t < 2; ++t) {
      P p = t ? get(tree[1], D - 1 - r) : get(tree[0], r);
      dp[i][t] = a[i];
      if (p.first > 0) {
        dp[i][t] += p.first;
        prev[i][t] = p.second;
      }
      if (dp[i][t] > dp[id][dir]) {
        id = i;
        dir = t;
      }
    }
  }
  SpacedZigzagPlan out{dp[id][dir], {}};
  for (; id != -1; dir ^= 1) {
    out.positions.push_back(id);
    id = prev[id][dir];
  }
  std::reverse(out.positions.begin(), out.positions.end());
  return out;
}
} // namespace eez::daily
