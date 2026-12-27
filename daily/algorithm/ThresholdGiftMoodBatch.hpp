// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdGiftMoodBatch.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdGiftMoodBatch.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> threshold_gift_mood_batch(const std::vector<std::array<int, 3>> &g,
                                                           const std::vector<std::int64_t> &q) {
  using I = std::int64_t;
  if (std::max(g.size(), q.size()) > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("input too long");
  }
  int n = int(g.size()), U = 0;
  std::vector<I> loss(n + 1);
  for (int i = 0; i < n; ++i) {
    auto [p, a, b] = g[i];
    if (std::min({p, a, b}) < 0) {
      throw std::invalid_argument("negative gift");
    }
    if (I(p) + a > 2000000) {
      throw std::length_error("small mood bounds too large");
    }
    U = std::max(U, p + a);
    loss[i + 1] = loss[i] + b;
  }
  std::vector<I> ans(q.size());
  std::vector<std::vector<std::pair<int, int>>> bucket(n + 1);
  for (int j = 0; j < int(q.size()); ++j) {
    I x = q[j];
    if (x < 0) {
      throw std::invalid_argument("negative mood");
    }
    if (x - U > loss.back()) {
      ans[j] = x - loss.back();
      continue;
    }
    int t = int(std::lower_bound(loss.begin(), loss.end(), x - U) - loss.begin());
    bucket[t].emplace_back(j, int(std::max<I>(0, x - loss[t])));
  }
  std::vector<int> v(U + 1), w(U + 1);
  for (int x = 0; x <= U; ++x) {
    v[x] = x;
  }
  for (int i = n;; --i) {
    for (auto [idx, x] : bucket[i]) {
      ans[idx] = v[x];
    }
    if (i == 0) {
      break;
    }
    auto [p, a, b] = g[i - 1];
    for (int x = 0; x <= U; ++x) {
      w[x] = v[x <= p ? x + a : std::max(0, x - b)];
    }
    v.swap(w);
  }
  return ans;
}
} // namespace eez::daily
