// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctAdjacentSumOutcomes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctAdjacentSumOutcomes.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int distinct_adjacent_sum_outcomes(const std::vector<int> &a, int mod = 998244353) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  using I = std::int64_t;
  I s = 0;
  int count = 1 % mod;
  std::map<I, int> last;
  for (int i = 0; i + 1 < (int)a.size(); ++i) {
    s += a[i];
    int &old = last[s];
    int next = int((I(2) * count - old + mod) % mod);
    old = count;
    count = next;
  }
  return count;
}
} // namespace eez::daily
