// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedIntervalHitRewards.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedIntervalHitRewards.hpp.html
#pragma once
#include "../data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SignedIntervalHitPlan {
  std::int64_t score;
  std::vector<int> points;
};
inline SignedIntervalHitPlan
signed_interval_hit_rewards(int n, const std::vector<std::array<int, 3>> &ranges) {
  if (n < 0) {
    throw std::invalid_argument("negative length");
  }
  if (n > std::numeric_limits<int>::max() / 2 ||
      ranges.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many intervals or positions");
  }
  using I = std::int64_t;
  using P = std::pair<I, int>;
  std::vector<std::vector<std::pair<int, int>>> end(n + 1);
  for (auto [l, r, w] : ranges) {
    if (l < 0 || l >= r || r > n) {
      throw std::out_of_range("invalid interval");
    }
    end[r].push_back({l, w});
  }
  constexpr I neg = std::numeric_limits<I>::min();
  auto op = [](P a, P b) { return std::max(a, b); };
  auto map = [](I w, P s) {
    if (s.first != std::numeric_limits<I>::min()) {
      s.first += w;
    }
    return s;
  };
  auto compose = [](I a, I b) { return a + b; };
  std::vector<P> init(n + 1, {neg, -1});
  init[0] = {0, 0};
  auto tree = make_lazy_segment_tree<I>(std::move(init), P{neg, -1}, op, map, compose);
  std::vector<int> parent(n + 1);
  for (int i = 1; i <= n; ++i) {
    auto best = tree.fold(0, i);
    parent[i] = best.second;
    tree.set(i, {best.first, i});
    for (auto [l, s] : end[i]) {
      tree.apply(l + 1, i + 1, I(s));
    }
  }
  auto [score, i] = tree.all_fold();
  SignedIntervalHitPlan out{score, {}};
  for (; i; i = parent[i]) {
    out.points.push_back(i - 1);
  }
  std::reverse(out.points.begin(), out.points.end());
  return out;
}
} // namespace eez::daily
