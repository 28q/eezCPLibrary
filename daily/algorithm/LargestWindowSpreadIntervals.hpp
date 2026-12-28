// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestWindowSpreadIntervals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestWindowSpreadIntervals.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <tuple>
#include <queue>
#include <utility>
namespace eez::daily {
struct WindowSpread {
  std::int64_t spread;
  int left, end;
};
inline std::vector<WindowSpread> largest_window_spread_intervals(const std::vector<int> &a,
                                                                 std::uint64_t k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  if (!k || !n) {
    return {};
  }
  using P = std::pair<int, int>;
  P empty{std::numeric_limits<int>::max(), std::numeric_limits<int>::min()};
  auto op = [](P u, P v) { return P{std::min(u.first, v.first), std::max(u.second, v.second)}; };
  std::vector<P> t(2 * n);
  for (int i = 0; i < n; ++i) {
    t[n + i] = {a[i], a[i]};
  }
  for (int i = n - 1; i > 0; --i) {
    t[i] = op(t[2 * i], t[2 * i + 1]);
  }
  auto width = [&](int l, int r) {
    P p = empty;
    for (l += n, r += n; l < r; l /= 2, r /= 2) {
      if (l & 1) {
        p = op(p, t[l++]);
      }
      if (r & 1) {
        p = op(p, t[--r]);
      }
    }
    return std::int64_t(p.second) - p.first;
  };
  std::priority_queue<std::tuple<std::int64_t, int, int>> heap;
  for (int l = 0; l < n; ++l) {
    heap.emplace(width(l, n), l, n);
  }
  std::vector<WindowSpread> out;
  while (k && !heap.empty()) {
    --k;
    auto [s, l, r] = heap.top();
    heap.pop();
    out.push_back({s, l, r});
    if (l + 1 < r) {
      heap.emplace(width(l, r - 1), l, r - 1);
    }
  }
  return out;
}
} // namespace eez::daily
