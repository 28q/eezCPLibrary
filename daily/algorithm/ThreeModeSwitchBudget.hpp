#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeModeSwitchBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeModeSwitchBudget.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t three_mode_switch_budget(const std::vector<std::array<int, 3>> &a, int budget) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (budget < 0) {
    throw std::invalid_argument("negative switch budget");
  }
  if (a.empty()) {
    return 0;
  }
  int k = std::min(budget, static_cast<int>(a.size()) - 1);
  using T = std::array<std::int64_t, 3>;
  std::vector<T> d(k + 1), old;
  for (auto &r : d) {
    for (int s = 0; s < 3; ++s) {
      r[s] = a[0][s];
    }
  }
  for (std::size_t i = 1; i < a.size(); ++i) {
    old = d;
    for (int j = 0; j <= k; ++j) {
      for (int s = 0; s < 3; ++s) {
        auto v = old[j][s];
        if (j) {
          v = std::max({v, old[j - 1][(s + 1) % 3], old[j - 1][(s + 2) % 3]});
        }
        d[j][s] = v + a[i][s];
      }
    }
  }
  return *std::max_element(d[k].begin(), d[k].end());
}
} // namespace eez::daily
