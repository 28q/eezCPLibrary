#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixSolventRetention.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixSolventRetention.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<int> prefix_solvent_retention(const std::vector<int> &a, int initial = 0) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (initial < 0) {
    throw std::invalid_argument("negative initial balance");
  }
  std::int64_t balance = initial;
  std::priority_queue<std::pair<std::int64_t, int>> cost;
  std::vector<bool> keep(a.size(), true);
  for (int i = 0; i < static_cast<int>(a.size()); ++i) {
    balance += a[i];
    if (a[i] < 0) {
      cost.emplace(-std::int64_t(a[i]), i);
    }
    if (balance < 0) {
      int j = cost.top().second;
      cost.pop();
      balance -= a[j];
      keep[j] = false;
    }
  }
  std::vector<int> out;
  for (int i = 0; i < static_cast<int>(a.size()); ++i) {
    if (keep[i]) {
      out.push_back(i);
    }
  }
  return out;
}
} // namespace eez::daily
