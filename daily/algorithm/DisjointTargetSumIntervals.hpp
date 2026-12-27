// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointTargetSumIntervals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointTargetSumIntervals.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::pair<int, int>> disjoint_target_sum_intervals(const std::vector<int> &a,
                                                                      std::int64_t target) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::vector<std::pair<int, int>> out;
  std::map<I, int> pre{{0, 0}};
  I sum = 0;
  for (int i = 0; i < int(a.size()); ++i) {
    sum += a[i];
    if (!(target > 0 && sum < std::numeric_limits<I>::min() + target) &&
        !(target < 0 && sum > std::numeric_limits<I>::max() + target)) {
      auto p = pre.find(sum - target);
      if (p != pre.end()) {
        out.emplace_back(p->second, i + 1);
        pre.clear();
      }
    }
    pre.emplace(sum, i + 1);
  }
  return out;
}
} // namespace eez::daily
