#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroAndSegmentPacking.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroAndSegmentPacking.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ZeroAndPacking {
  std::uint32_t minimum;
  std::vector<int> ends;
};
inline ZeroAndPacking zero_and_segment_packing(const std::vector<std::uint32_t> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty()) {
    return {0, {}};
  }
  const int n = static_cast<int>(a.size());
  std::uint32_t global = ~std::uint32_t(0);
  for (auto v : a) {
    global &= v;
  }
  if (global) {
    return {global, {n}};
  }
  std::uint32_t cur = ~std::uint32_t(0);
  std::vector<int> ends;
  for (int i = 0; i < n; ++i) {
    cur &= a[i];
    if (!cur) {
      ends.push_back(i + 1);
      cur = ~std::uint32_t(0);
    }
  }
  ends.back() = n;
  return {0, ends};
}
} // namespace eez::daily
