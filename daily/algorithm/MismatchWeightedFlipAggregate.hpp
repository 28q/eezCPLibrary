// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MismatchWeightedFlipAggregate.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MismatchWeightedFlipAggregate.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int mismatch_weighted_flip_aggregate(std::vector<int> costs) {
  constexpr int mod = 1000000007;
  using I = std::int64_t;
  if (costs.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many costs");
  }
  for (int c : costs) {
    if (c < 0) {
      throw std::invalid_argument("nonnegative costs required");
    }
  }
  std::sort(costs.begin(), costs.end());
  int n = int(costs.size());
  if (!n) {
    return 0;
  }
  I all = 1;
  for (int i = 0; i < n; ++i) {
    all = all * 2 % mod;
  }
  I singleton = all * ((mod + 1) / 2) % mod, together = singleton * ((mod + 1) / 2) % mod,
    total = 0;
  for (int i = 0; i < n; ++i) {
    I coefficient = (singleton + (n - 1 - i) * together) % mod;
    total = (total + coefficient * costs[i]) % mod;
  }
  return int(total * all % mod);
}
} // namespace eez::daily
