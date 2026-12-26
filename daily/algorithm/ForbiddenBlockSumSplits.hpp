#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenBlockSumSplits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenBlockSumSplits.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int forbidden_block_sum_splits(const std::vector<int> &a, std::vector<int> forbidden,
                                      int mod) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0) {
    throw std::invalid_argument("nonpositive modulus");
  }
  std::sort(forbidden.begin(), forbidden.end());
  forbidden.erase(std::unique(forbidden.begin(), forbidden.end()), forbidden.end());
  std::map<std::int64_t, int> groups{{0, 1 % mod}};
  std::int64_t sum = 0;
  int all = 1 % mod, ways = all;
  for (int x : a) {
    sum += x;
    ways = all;
    for (int f : forbidden) {
      auto it = groups.find(sum - f);
      if (it != groups.end()) {
        ways -= it->second;
        if (ways < 0) {
          ways += mod;
        }
      }
    }
    auto &curr = groups[sum];
    curr = (int)((std::int64_t(curr) + ways) % mod);
    all = (int)((std::int64_t(all) + ways) % mod);
  }
  return ways;
}
} // namespace eez::daily
