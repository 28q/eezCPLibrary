// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdaptiveAttemptBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdaptiveAttemptBudget.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline long double adaptive_attempt_budget(const std::vector<std::array<int, 3>> &tasks,
                                           int budget) {
  if (budget < 0) {
    throw std::invalid_argument("negative budget");
  }
  for (auto [s, c, p] : tasks) {
    if (s < 0 || c <= 0 || p < 0 || p > 100) {
      throw std::invalid_argument("invalid task");
    }
  }
  if (tasks.size() > 20) {
    throw std::length_error("too many tasks");
  }
  int masks = 1 << tasks.size();
  std::int64_t width = std::int64_t(budget) + 1;
  if (width * masks > 8000000) {
    throw std::length_error("attempt table too large");
  }
  std::vector<long double> v(std::size_t(width * masks), 0);
  auto get = [&](int b, int mask) -> long double & { return v[std::size_t(b) * masks + mask]; };
  for (int b = 1; b <= budget; ++b) {
    for (int mask = 0; mask < masks; ++mask) {
      for (int j = 0; j < int(tasks.size()); ++j) {
        if (!(mask >> j & 1)) {
          auto [s, c, p] = tasks[j];
          if (c <= b) {
            long double win = s + get(b - c, mask | (1 << j)), lose = get(b - c, mask);
            get(b, mask) = std::max(get(b, mask), (win * p + lose * (100 - p)) / 100);
          }
        }
      }
    }
  }
  return get(budget, 0);
}
} // namespace eez::daily
