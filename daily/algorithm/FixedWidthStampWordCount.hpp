#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedWidthStampWordCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedWidthStampWordCount.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int fixed_width_stamp_word_count(int n, int colors, int width, int mod) {
  if (n < 0 || colors < 0 || width <= 0 || mod <= 0) {
    throw std::invalid_argument("invalid paint parameters");
  }
  if (n > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("sequence too long");
  }
  if (n == 0) {
    return 1 % mod;
  }
  if (width > n || !colors) {
    return 0;
  }
  std::int64_t total = 1 % mod, window = 0;
  std::vector<int> missing(n + 1);
  for (int i = 1; i <= n; ++i) {
    total = total * colors % mod;
    if (width == 1) {
      continue;
    }
    missing[i] =
        i < width ? static_cast<int>(total) : static_cast<int>(window * (colors - 1) % mod);
    window = (window + missing[i]) % mod;
    if (i >= width) {
      window = (window - missing[i - width + 1] + mod) % mod;
    }
  }
  return static_cast<int>((total - missing[n] + mod) % mod);
}
} // namespace eez::daily
