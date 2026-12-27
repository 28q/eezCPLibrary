#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PointBonusSubarraySpectrum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PointBonusSubarraySpectrum.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> point_bonus_subarray_spectrum(const std::vector<int> &a, int x) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  const int n = (int)a.size();
  std::vector<I> best(n + 1, std::numeric_limits<I>::min());
  best[0] = 0;
  for (int l = 0; l < n; ++l) {
    I sum = 0;
    for (int r = l; r < n; ++r) {
      sum += a[r];
      int len = r - l + 1;
      best[len] = std::max(best[len], sum);
    }
  }
  std::vector<I> out(n + 1);
  for (int k = 0; k <= n; ++k) {
    for (int len = 1; len <= n; ++len) {
      int inside = x >= 0 ? std::min(k, len) : std::max(0, k - (n - len));
      out[k] = std::max(out[k], best[len] + static_cast<I>(inside) * x);
    }
  }
  return out;
}
} // namespace eez::daily
