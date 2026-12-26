#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTowerSessions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTowerSessions.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct AlternatingTowerPlan {
  std::int64_t cost;
  std::vector<int> takes;
};
inline AlternatingTowerPlan alternating_tower_sessions(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using L = std::int64_t;
  int n = (int)a.size();
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative cost");
    }
  }
  std::vector<std::array<L, 2>> d(n + 1);
  std::vector<std::array<int, 2>> take(n);
  for (int i = n; i-- > 0;) {
    for (int p = 0; p < 2; ++p) {
      d[i][p] = d[i + 1][1 - p] + (p ? 0 : a[i]);
      take[i][p] = 1;
      if (i + 1 < n) {
        L c = d[i + 2][1 - p] + (p ? 0 : L(a[i]) + a[i + 1]);
        if (c < d[i][p]) {
          d[i][p] = c;
          take[i][p] = 2;
        }
      }
    }
  }
  std::vector<int> v;
  for (int i = 0, p = 0; i < n; p ^= 1) {
    int k = take[i][p];
    v.push_back(k);
    i += k;
  }
  return {d[0][0], v};
}
} // namespace eez::daily
