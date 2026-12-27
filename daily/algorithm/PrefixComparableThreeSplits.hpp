// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixComparableThreeSplits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixComparableThreeSplits.hpp.html
#pragma once
#include "../string/ZAlgorithm.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t prefix_comparable_three_splits(const std::vector<int> &a) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  auto first = z_algorithm(a);
  std::span<const int> all(a);
  std::uint64_t out = 0;
  for (int i = 1; i + 1 < n; ++i) {
    auto second = z_algorithm(all.subspan(std::size_t(i)));
    for (int j = i + 1; j < n; ++j) {
      int w = j - i;
      out += ((w >= i && first[i] >= std::size_t(i)) || second[w] >= std::size_t(w));
    }
  }
  return out;
}
} // namespace eez::daily
