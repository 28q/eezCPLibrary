// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctValueSumThresholdWindow.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctValueSumThresholdWindow.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <map>
#include <optional>
#include <utility>
namespace eez::daily {
inline std::optional<std::pair<int, int>>
distinct_value_sum_threshold_window(const std::vector<int> &a, std::int64_t k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::map<int, int> f;
  std::int64_t s = 0;
  int l = 0;
  std::optional<std::pair<int, int>> out;
  for (int r = 0; r < int(a.size()); ++r) {
    if (a[r] < 0) {
      throw std::invalid_argument("negative value");
    }
    if (!f[a[r]]++) {
      s += a[r];
    }
    while (l <= r && s >= k) {
      if (!out || r + 1 - l < out->second - out->first) {
        out = {l, r + 1};
      }
      if (!--f[a[l]]) {
        s -= a[l];
      }
      ++l;
    }
  }
  return out;
}
} // namespace eez::daily
