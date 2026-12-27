// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentRangeClearPrefix.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentRangeClearPrefix.hpp.html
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
inline std::optional<int>
independent_range_clear_prefix(const std::vector<int> &a,
                               const std::vector<std::array<int, 3>> &ops) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (ops.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many operations");
  }
  int n = int(a.size());
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative requirement");
    }
  }
  for (auto [l, r, v] : ops) {
    if (l < 0 || l > r || r > n || v < 0) {
      throw std::invalid_argument("invalid range capacity");
    }
  }
  std::vector<std::int64_t> diff(n + 1);
  std::int64_t cap = 0;
  int t = 0;
  for (int i = 0; i < n; ++i) {
    cap += diff[i];
    while (cap < a[i]) {
      if (t == (int)ops.size()) {
        return std::nullopt;
      }
      auto [l, r, v] = ops[t++];
      if (r <= i || r == l) {
        continue;
      }
      if (l <= i) {
        cap += v;
      } else {
        diff[l] += v;
      }
      diff[r] -= v;
    }
  }
  return t;
}
} // namespace eez::daily
