#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualXorBlockPartition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualXorBlockPartition.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
// At least two nonempty consecutive parts, all with the same XOR.
inline std::optional<std::vector<int>>
equal_xor_block_partition(const std::vector<std::uint32_t> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many cells");
  }
  const int n = static_cast<int>(a.size());
  if (n < 2) {
    return std::nullopt;
  }
  std::uint32_t all = 0;
  for (auto x : a) {
    all ^= x;
  }
  if (all == 0) {
    return std::vector<int>{1, n};
  }
  std::uint32_t pref = 0;
  int first = -1;
  for (int i = 0; i + 1 < n; ++i) {
    pref ^= a[i];
    if (first < 0 && pref == all) {
      first = i + 1;
    } else if (first >= 0 && pref == 0) {
      return std::vector<int>{first, i + 1, n};
    }
  }
  return std::nullopt;
}
} // namespace eez::daily
