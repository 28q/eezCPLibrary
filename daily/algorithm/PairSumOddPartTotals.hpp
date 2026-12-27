// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairSumOddPartTotals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairSumOddPartTotals.hpp.html
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::uint64_t pair_sum_odd_part_totals(const std::vector<std::uint32_t> &a) {
  using U = std::uint64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::uint32_t mx = 0;
  for (auto x : a) {
    if (x == 0) {
      throw std::invalid_argument("positive input required");
    }
    mx = std::max(mx, x);
  }
  U ans = 0;
  for (unsigned b = 0; b < unsigned(std::bit_width(U(mx) * 2)); ++b) {
    U bit = U(1) << b, mask = bit * 2 - 1;
    std::map<U, std::pair<U, U>> seen;
    for (U x : a) {
      auto &[n, s] = seen[x & mask];
      ++n;
      s += x >> b;
      auto it = seen.find((bit - (x & mask)) & mask);
      if (it == seen.end()) {
        continue;
      }
      auto [qty, weight] = it->second;
      U z = weight + qty * ((x >> b) + ((x & (bit - 1)) != 0));
      if (z > std::numeric_limits<U>::max() - ans) {
        throw std::overflow_error("odd-part total too large");
      }
      ans += z;
    }
  }
  return ans;
}
} // namespace eez::daily
