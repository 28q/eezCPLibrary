#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularNeighborFeedCover.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularNeighborFeedCover.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CircularFeedPlan {
  std::int64_t cost;
  std::vector<int> buys;
};
inline CircularFeedPlan circular_neighbor_feed_cover(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative price");
    }
  }
  if (a.empty()) {
    return {0, {}};
  }
  constexpr auto inf = std::numeric_limits<std::int64_t>::max();
  int n = static_cast<int>(a.size());
  CircularFeedPlan out{inf, {}};
  for (int first = 0; first <= 1; ++first) {
    std::array<std::int64_t, 2> d{inf, inf};
    d[first] = first ? a[0] : 0;
    std::vector<std::array<int, 2>> par(n);
    for (int i = 1; i < n; ++i) {
      int cheap = d[0] <= d[1] ? 0 : 1;
      par[i] = {1, cheap};
      d = {d[1], d[cheap] + a[i]};
    }
    int end = !first || d[1] < d[0] ? 1 : 0;
    if (d[end] >= out.cost) {
      continue;
    }
    out.cost = d[end];
    out.buys.clear();
    for (int i = n - 1; i >= 0; --i) {
      if (end) {
        out.buys.push_back(i);
      }
      if (i) {
        end = par[i][end];
      }
    }
    std::reverse(out.buys.begin(), out.buys.end());
  }
  return out;
}
} // namespace eez::daily
