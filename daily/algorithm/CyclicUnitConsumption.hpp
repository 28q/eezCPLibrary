#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicUnitConsumption.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicUnitConsumption.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> cyclic_unit_consumption(const std::vector<int> &a, std::uint64_t k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int lo = 0, hi = 0;
  std::uint64_t total = 0;
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative inventory");
    }
    hi = std::max(hi, x);
    total += static_cast<unsigned>(x);
  }
  if (k >= total) {
    return std::vector<int>(a.size(), 0);
  }
  auto spent = [&](int h) {
    std::uint64_t s = 0;
    for (int x : a) {
      s += static_cast<unsigned>(std::min(x, h));
    }
    return s;
  };
  while (lo < hi) {
    int m = static_cast<int>((std::int64_t(lo) + hi + 1) / 2);
    if (spent(m) <= k) {
      lo = m;
    } else {
      hi = m - 1;
    }
  }
  k -= spent(lo);
  std::vector<int> out = a;
  for (int &x : out) {
    x = std::max(0, x - lo);
    if (x && k) {
      --x;
      --k;
    }
  }
  return out;
}
} // namespace eez::daily
