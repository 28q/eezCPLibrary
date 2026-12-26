#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoLossCyclicMovePlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NoLossCyclicMovePlan.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CyclicDuelPlan {
  int wins;
  std::vector<int> moves;
};
inline CyclicDuelPlan no_loss_cyclic_move_plan(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  for (int x : a) {
    if (x < 0 || x > 2) {
      throw std::invalid_argument("invalid hand");
    }
  }
  int n = (int)a.size();
  std::vector<std::array<int, 4>> choice(n);
  std::array<int, 4> next{}, curr{};
  for (int i = n; i-- > 0;) {
    int tie = a[i], win = (tie + 1) % 3;
    for (int p = 0; p < 4; ++p) {
      int s = p == win ? tie : (p == tie || next[win] + 1 >= next[tie] ? win : tie);
      choice[i][p] = s;
      curr[p] = next[s] + (s == win);
    }
    next = curr;
  }
  std::vector<int> moves;
  int last = 3;
  for (int i = 0; i < n; ++i) {
    last = choice[i][last];
    moves.push_back(last);
  }
  return {next[3], moves};
}
} // namespace eez::daily
