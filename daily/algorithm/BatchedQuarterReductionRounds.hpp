// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BatchedQuarterReductionRounds.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BatchedQuarterReductionRounds.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint64_t>
batched_quarter_reduction_rounds(const std::vector<std::pair<std::uint32_t, std::uint32_t>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  auto prefix = [](std::uint64_t x) {
    std::uint64_t s = 0;
    for (std::uint64_t z = 1; z <= x; z *= 4) {
      s += x - z + 1;
    }
    return s;
  };
  std::vector<std::uint64_t> out;
  for (auto [l, r] : a) {
    if (l == 0 || l >= r) {
      throw std::invalid_argument("expected 1 <= l < r");
    }
    auto total = prefix(r) - prefix(l - 1);
    std::uint64_t depth = 0;
    for (auto x = r; x; x /= 4) {
      ++depth;
    }
    out.push_back(std::max(depth, (total + 1) / 2));
  }
  return out;
}
} // namespace eez::daily
