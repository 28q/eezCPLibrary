#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoupledSuffixDialAlignment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CoupledSuffixDialAlignment.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CoupledDialPlan {
  std::int64_t cost;
  std::vector<int> turns;
};
inline CoupledDialPlan coupled_suffix_dial_alignment(const std::vector<int> &a,
                                                     const std::vector<int> &target) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() != target.size()) {
    throw std::invalid_argument("different lengths");
  }
  int n = static_cast<int>(a.size());
  std::array<std::int64_t, 10> next{}, cur{};
  std::vector<std::array<int, 10>> move(n);
  for (int i = n - 1; i >= 0; --i) {
    if (a[i] < 0 || a[i] > 9 || target[i] < 0 || target[i] > 9) {
      throw std::invalid_argument("nondecimal digit");
    }
    for (int c = 0; c < 10; ++c) {
      int up = (target[i] - a[i] - c + 20) % 10, down = (10 - up) % 10;
      auto x = up + next[(c + up) % 10], y = down + next[c];
      move[i][c] = x < y ? up : -down;
      cur[c] = std::min(x, y);
    }
    next = cur;
  }
  std::vector<int> turns;
  int carry = 0;
  for (auto &row : move) {
    int q = row[carry];
    turns.push_back(q);
    if (q > 0) {
      carry = (carry + q) % 10;
    }
  }
  return {next[0], turns};
}
} // namespace eez::daily
