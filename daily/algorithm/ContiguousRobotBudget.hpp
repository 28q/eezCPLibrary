#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContiguousRobotBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ContiguousRobotBudget.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<int, int> contiguous_robot_budget(const std::vector<int> &a,
                                                   const std::vector<int> &running,
                                                   std::int64_t budget) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() != running.size() || budget < 0) {
    throw std::invalid_argument("invalid budget or length");
  }
  std::deque<int> q;
  std::pair<int, int> best{0, 0};
  std::int64_t sum = 0;
  int l = 0;
  for (int i = 0; i < (int)a.size(); ++i) {
    if (a[i] < 0 || running[i] < 0) {
      throw std::invalid_argument("negative cost");
    }
    while (!q.empty() && a[q.back()] <= a[i]) {
      q.pop_back();
    }
    q.push_back(i);
    sum += running[i];
    while (l <= i && (a[q.front()] > budget || sum > (budget - a[q.front()]) / (i - l + 1))) {
      if (q.front() == l) {
        q.pop_front();
      }
      sum -= running[l++];
    }
    if (i + 1 - l > best.second - best.first) {
      best = {l, i + 1};
    }
  }
  return best;
}
} // namespace eez::daily
