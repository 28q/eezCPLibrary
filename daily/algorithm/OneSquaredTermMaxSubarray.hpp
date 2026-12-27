// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneSquaredTermMaxSubarray.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneSquaredTermMaxSubarray.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SquaredTermWindow {
  std::int64_t sum;
  int l, r, squared;
};
inline std::optional<SquaredTermWindow> one_squared_term_max_subarray(const std::vector<int> &a) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  if (!n) {
    return std::nullopt;
  }
  std::vector<I> p(n + 1);
  std::vector<int> high(n + 1, n);
  for (int i = 0; i < n; ++i) {
    p[i + 1] = p[i] + a[i];
  }
  for (int i = n - 1; i >= 0; --i) {
    high[i] = p[i] >= p[high[i + 1]] ? i : high[i + 1];
  }
  int min_l = 0;
  std::optional<SquaredTermWindow> best;
  for (int i = 0; i < n; ++i) {
    if (p[i] < p[min_l]) {
      min_l = i;
    }
    int r = high[i + 1];
    I x = a[i], sum = p[r] - p[min_l] + x * x - x;
    std::array<int, 3> t{min_l, r, i};
    if (!best || sum > best->sum ||
        (sum == best->sum && t < std::array<int, 3>{best->l, best->r, best->squared})) {
      best = SquaredTermWindow{sum, min_l, r, i};
    }
  }
  return best;
}
} // namespace eez::daily
