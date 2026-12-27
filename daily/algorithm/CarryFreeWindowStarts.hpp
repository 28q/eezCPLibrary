// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CarryFreeWindowStarts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CarryFreeWindowStarts.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> carry_free_window_starts(const std::vector<std::uint32_t> &a) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::array<int, 32> last;
  last.fill(-1);
  int left = 0;
  std::vector<int> start;
  for (int i = 0; i < int(a.size()); ++i) {
    auto x = a[i];
    while (x) {
      int b = int(std::countr_zero(x));
      left = std::max(left, last[b] + 1);
      last[b] = i;
      x &= x - 1;
    }
    start.push_back(left);
  }
  return start;
}
} // namespace eez::daily
