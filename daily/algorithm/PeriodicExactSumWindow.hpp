// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicExactSumWindow.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicExactSumWindow.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PeriodicSumWitness {
  int start;
  std::int64_t length;
};
inline std::optional<PeriodicSumWitness> periodic_exact_sum_window(const std::vector<int> &a,
                                                                   std::int64_t target) {
  using I = std::int64_t;
  if (a.empty()) {
    throw std::invalid_argument("empty cycle");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("cycle too long");
  }
  I S = 0;
  for (int x : a) {
    if (x <= 0) {
      throw std::invalid_argument("nonpositive cycle entry");
    }
    S += x;
  }
  if (target <= 0) {
    return std::nullopt;
  }
  int n = int(a.size());
  I blocks = target / S, extra = target % S;
  if (extra == 0) {
    return PeriodicSumWitness{0, blocks * n};
  }
  I sum = 0;
  int r = 0;
  std::optional<PeriodicSumWitness> best;
  for (int l = 0; l < n; ++l) {
    while (r < l + n && sum < extra) {
      sum += a[r % n];
      ++r;
    }
    if (sum == extra) {
      I len = blocks * n + (r - l);
      if (!best || len < best->length) {
        best = PeriodicSumWitness{l, len};
      }
    }
    sum -= a[l];
  }
  return best;
}
} // namespace eez::daily
