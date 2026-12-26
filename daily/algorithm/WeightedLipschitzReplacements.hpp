#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedLipschitzReplacements.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedLipschitzReplacements.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct WeightedLipschitzRepair {
  std::int64_t cost;
  std::vector<int> values;
};
// Replacing a point with any integer costs price[i] once.
inline WeightedLipschitzRepair weighted_lipschitz_replacements(const std::vector<int> &a,
                                                               const std::vector<int> &price,
                                                               int slope) {
  if (a.size() != price.size() || slope < 0) {
    throw std::invalid_argument("invalid Lipschitz input");
  }
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many points");
  }
  const int n = static_cast<int>(a.size());
  if (!n) {
    return {0, {}};
  }
  struct Point {
    std::int64_t x, y;
    int i;
  };
  std::vector<Point> p;
  std::vector<std::int64_t> ys;
  std::int64_t total = 0;
  for (int i = 0; i < n; ++i) {
    if (price[i] < 0) {
      throw std::invalid_argument("negative price");
    }
    const auto t = std::int64_t(i) * slope;
    p.push_back({t + a[i], t - a[i], i});
    ys.push_back(t - a[i]);
    total += price[i];
  }
  // At slope zero, only equal original values can coexist; avoid comparing
  // -a in int and use original order to break coincident coordinates.
  std::sort(p.begin(), p.end(), [](const auto &u, const auto &v) {
    if (u.x != v.x) {
      return u.x < v.x;
    }
    if (u.y != v.y) {
      return u.y < v.y;
    }
    return u.i < v.i;
  });
  std::sort(ys.begin(), ys.end());
  ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
  using Best = std::pair<std::int64_t, int>;
  std::vector<Best> bit(ys.size() + 1, {0, -1});
  std::vector<int> pred(n, -1);
  Best winner{0, -1};
  for (const auto &q : p) {
    int t = static_cast<int>(std::lower_bound(ys.begin(), ys.end(), q.y) - ys.begin()) + 1;
    Best prev{0, -1};
    for (int j = t; j > 0; j -= j & -j) {
      prev = std::max(prev, bit[j]);
    }
    pred[q.i] = prev.second;
    Best now{prev.first + price[q.i], q.i};
    winner = std::max(winner, now);
    for (int j = t; j < static_cast<int>(bit.size()); j += j & -j) {
      bit[j] = std::max(bit[j], now);
    }
  }
  std::vector<int> keep;
  for (int i = winner.second; i >= 0; i = pred[i]) {
    keep.push_back(i);
  }
  std::reverse(keep.begin(), keep.end());
  std::vector<int> out(n, a[keep.front()]);
  for (std::size_t h = 1; h < keep.size(); ++h) {
    const int l = keep[h - 1], r = keep[h];
    for (int i = l + 1; i <= r; ++i) {
      const auto last = std::int64_t(out[i - 1]);
      out[i] = static_cast<int>(std::clamp<std::int64_t>(a[r], last - slope, last + slope));
    }
  }
  std::fill(out.begin() + keep.back(), out.end(), a[keep.back()]);
  return {total - winner.first, std::move(out)};
}
} // namespace eez::daily
