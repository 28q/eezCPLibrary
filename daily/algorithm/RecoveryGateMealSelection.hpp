// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecoveryGateMealSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RecoveryGateMealSelection.hpp.html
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
struct RecoveryGateMeals {
  std::int64_t score;
  std::vector<int> indices;
};
inline RecoveryGateMeals recovery_gate_meal_selection(const std::vector<std::pair<int, int>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  constexpr I neg = std::numeric_limits<I>::min();
  std::array<I, 2> dp{0, neg};
  std::vector<std::array<int, 2>> prev;
  for (auto [type, value] : a) {
    if (type < 0 || type > 1) {
      throw std::invalid_argument("unknown meal");
    }
    auto next = dp;
    std::array<int, 2> codes{0, 1};
    for (int old = 0; old < 2; ++old) {
      if (dp[old] != neg && (!type || !old) && next[type] < dp[old] + value) {
        next[type] = dp[old] + value;
        codes[type] = old + 2;
      }
    }
    prev.push_back(codes);
    dp = next;
  }
  int s = dp[1] > dp[0];
  RecoveryGateMeals out{dp[s], {}};
  for (int i = int(a.size()) - 1; i >= 0; --i) {
    int code = prev[i][s];
    if (code >= 2) {
      out.indices.push_back(i);
    }
    s = code % 2;
  }
  std::reverse(out.indices.begin(), out.indices.end());
  return out;
}
} // namespace eez::daily
