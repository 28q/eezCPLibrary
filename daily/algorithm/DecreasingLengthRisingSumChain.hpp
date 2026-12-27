// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecreasingLengthRisingSumChain.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DecreasingLengthRisingSumChain.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int decreasing_length_rising_sum_chain(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  const int n = (int)a.size();
  constexpr I invalid = std::numeric_limits<I>::min();
  std::vector<I> pref(n + 1), old(n + 1, std::numeric_limits<I>::max()), next(n + 1);
  for (int i = 0; i < n; ++i) {
    pref[i + 1] = pref[i] + a[i];
  }
  int k = 0;
  for (int len = 1; static_cast<I>(len) * (len + 1) / 2 <= n; ++len) {
    std::fill(next.begin(), next.end(), invalid);
    for (int i = n - len; i >= 0; --i) {
      I s = pref[i + len] - pref[i];
      next[i] = next[i + 1];
      if (s < old[i + len]) {
        next[i] = std::max(next[i], s);
      }
    }
    if (next[0] == invalid) {
      break;
    }
    old.swap(next);
    k = len;
  }
  return k;
}
} // namespace eez::daily
