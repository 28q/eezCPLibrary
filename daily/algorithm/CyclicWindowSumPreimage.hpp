#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicWindowSumPreimage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicWindowSumPreimage.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// Bounds are closed. sums[i] observes k entries beginning at i (wrapping).
inline std::optional<std::vector<int>>
cyclic_window_sum_preimage(const std::vector<std::int64_t> &sums, int k,
                           const std::vector<int> &lower, const std::vector<int> &upper) {
  if (sums.size() != lower.size() || sums.size() != upper.size()) {
    throw std::invalid_argument("window bound size mismatch");
  }
  if (sums.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("window array too long");
  }
  const int n = static_cast<int>(sums.size());
  if (k < 1 || k > n) {
    throw std::invalid_argument("expected 1 <= k <= n");
  }
  for (int i = 0; i < n; ++i) {
    if (lower[i] > upper[i]) {
      return std::nullopt;
    }
    if (sums[i] < std::int64_t(k) * std::numeric_limits<int>::min() ||
        sums[i] > std::int64_t(k) * std::numeric_limits<int>::max()) {
      return std::nullopt;
    }
  }
  const int g = std::gcd(n, k);
  std::vector<std::int64_t> offset(n), lo(g), hi(g);
  for (int r = 0; r < g; ++r) {
    lo[r] = lower[r];
    hi[r] = upper[r];
    for (int i = r;;) {
      const int j = (i + k) % n;
      const std::int64_t diff = sums[(i + 1) % n] - sums[i];
      // Feasible offsets are differences of two int values.
      constexpr std::int64_t span =
          std::int64_t(std::numeric_limits<int>::max()) - std::numeric_limits<int>::min();
      if (diff < -span || diff > span) {
        return std::nullopt;
      }
      const std::int64_t v = offset[i] + diff;
      if (j == r) {
        if (v != 0) {
          return std::nullopt;
        }
        break;
      }
      if (v < -span || v > span) {
        return std::nullopt;
      }
      offset[j] = v;
      lo[r] = std::max(lo[r], lower[j] - v);
      hi[r] = std::min(hi[r], upper[j] - v);
      if (lo[r] > hi[r]) {
        return std::nullopt;
      }
      i = j;
    }
  }
  std::int64_t first = 0;
  for (int i = 0; i < k; ++i) {
    first += offset[i] + lo[i % g];
  }
  std::int64_t extra = sums[0] - first;
  if (extra < 0 || extra % (k / g) != 0) {
    return std::nullopt;
  }
  extra /= k / g;
  for (int r = 0; r < g; ++r) {
    const auto take = std::min(extra, hi[r] - lo[r]);
    lo[r] += take;
    extra -= take;
  }
  if (extra) {
    return std::nullopt;
  }
  std::vector<int> x(n);
  for (int i = 0; i < n; ++i) {
    x[i] = static_cast<int>(lo[i % g] + offset[i]);
  }
  return x;
}
} // namespace eez::daily
