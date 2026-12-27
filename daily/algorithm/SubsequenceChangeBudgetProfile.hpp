// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsequenceChangeBudgetProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubsequenceChangeBudgetProfile.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> subsequence_change_budget_profile(const std::vector<int> &a, int k) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0 || k > int(a.size())) {
    throw std::invalid_argument("invalid change budget");
  }
  std::map<int, std::vector<int>> end;
  std::vector<int> best(k + 1);
  for (int x : a) {
    auto &v = end.try_emplace(x, k + 1, 0).first->second;
    for (int t = k; t >= 0; --t) {
      v[t] = 1 + std::max(v[t], t ? best[t - 1] : 0);
      best[t] = std::max(best[t], v[t]);
    }
  }
  return best;
}
} // namespace eez::daily
