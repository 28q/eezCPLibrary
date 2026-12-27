// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenPositionReversalGain.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EvenPositionReversalGain.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct EvenReversalResult {
  std::int64_t sum;
  int l, r;
};
inline EvenReversalResult even_position_reversal_gain(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  int n = (int)a.size();
  I base = 0, s = 0, best = 0;
  std::array<I, 2> minval{0, std::numeric_limits<I>::max()};
  std::array<int, 2> at{};
  int L = 0, R = 0;
  for (int i = 0; i < n; ++i) {
    if (i % 2) {
      s += a[i];
    } else {
      base += a[i];
      s -= a[i];
    }
    int p = (i + 1) % 2;
    if (minval[p] != std::numeric_limits<I>::max() && s - minval[p] > best) {
      best = s - minval[p];
      L = at[p];
      R = i + 1;
    }
    if (s < minval[p]) {
      minval[p] = s;
      at[p] = i + 1;
    }
  }
  return {base + best, L, R};
}
} // namespace eez::daily
