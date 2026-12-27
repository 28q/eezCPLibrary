// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OnePointRisingRunRepair.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OnePointRisingRunRepair.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct RisingRunRepair {
  int l = 0, r = 0, index = -1;
  std::int64_t value = 0;
};
inline RisingRunRepair one_point_rising_run_repair(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = (int)a.size();
  std::vector<int> left(n, 1), right(n, 1);
  for (int i = 1; i < n; ++i) {
    if (a[i - 1] < a[i]) {
      left[i] = 1 + left[i - 1];
    }
  }
  for (int i = n - 2; i >= 0; --i) {
    if (a[i] < a[i + 1]) {
      right[i] = 1 + right[i + 1];
    }
  }
  RisingRunRepair o;
  auto offer = [&](int l, int r, int j, std::int64_t v) {
    if (r - l > o.r - o.l) {
      o = {l, r, j, v};
    }
  };
  for (int i = 0; i < n; ++i) {
    offer(i + 1 - left[i], i + 1, -1, 0);
    if (i) {
      offer(i - left[i - 1], i + 1, i, static_cast<std::int64_t>(a[i - 1]) + 1);
    }
    if (i + 1 < n) {
      offer(i, i + 1 + right[i + 1], i, static_cast<std::int64_t>(a[i + 1]) - 1);
    }
    if (i && i + 1 < n && static_cast<std::int64_t>(a[i - 1]) + 1 < a[i + 1]) {
      offer(i - left[i - 1], i + 1 + right[i + 1], i, static_cast<std::int64_t>(a[i - 1]) + 1);
    }
  }
  return o;
}
} // namespace eez::daily
