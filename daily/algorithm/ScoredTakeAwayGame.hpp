// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoredTakeAwayGame.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ScoredTakeAwayGame.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ScoredTakeAwayProfile {
  std::vector<int> points, first;
};
inline ScoredTakeAwayProfile scored_take_away_game(int n, std::vector<int> d) {
  if (n < 0) {
    throw std::invalid_argument("negative heap");
  }
  if (n > std::numeric_limits<int>::max() / 2 ||
      d.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("game too large");
  }
  std::sort(d.begin(), d.end());
  d.erase(std::unique(d.begin(), d.end()), d.end());
  if (d.empty() || d.front() != 1) {
    throw std::invalid_argument("positive moves including one required");
  }
  ScoredTakeAwayProfile q{std::vector<int>(n + 1), std::vector<int>(n + 1)};
  for (int j = 1; j <= n; ++j) {
    for (int a : d) {
      if (a > j) {
        break;
      }
      int z = j - q.points[j - a];
      if (!q.first[j] || z > q.points[j]) {
        q.points[j] = z;
        q.first[j] = a;
      }
    }
  }
  return q;
}
} // namespace eez::daily
