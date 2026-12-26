#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedBlockSumCuts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RankedBlockSumCuts.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct RankedSumCutPlan {
  std::int64_t value;
  std::vector<int> starts;
};
inline RankedSumCutPlan ranked_block_sum_cuts(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using L = std::int64_t;
  L all = 0;
  for (int x : a) {
    all += x;
  }
  RankedSumCutPlan ans{all, {}};
  if (a.empty()) {
    return ans;
  }
  ans.starts.push_back(0);
  L suffix = all;
  for (int i = 1; i < (int)a.size(); ++i) {
    suffix -= a[i - 1];
    if (suffix > 0) {
      if (ans.value > std::numeric_limits<L>::max() - suffix) {
        throw std::overflow_error("optimal weighted sum overflows");
      }
      ans.value += suffix;
      ans.starts.push_back(i);
    }
  }
  return ans;
}
} // namespace eez::daily
