// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuffixOrSaturationWidths.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SuffixOrSaturationWidths.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> suffix_or_saturation_widths(const std::vector<std::uint32_t> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::array<int, 32> next;
  next.fill(-1);
  std::vector<int> out(a.size());
  for (int i = int(a.size()) - 1; i >= 0; --i) {
    int end = i;
    for (int b = 0; b < 32; ++b) {
      if ((a[i] >> b) & 1u) {
        next[b] = i;
      }
      end = std::max(end, next[b]);
    }
    out[i] = end - i + 1;
  }
  return out;
}
} // namespace eez::daily
