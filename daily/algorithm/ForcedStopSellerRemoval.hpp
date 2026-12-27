// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForcedStopSellerRemoval.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ForcedStopSellerRemoval.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ForcedStopRemoval {
  int stops;
  std::vector<int> sellers;
};
inline ForcedStopRemoval forced_stop_seller_removal(int end, int step, const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (end <= 0 || step <= 0 || a.empty()) {
    throw std::invalid_argument("invalid route or no seller");
  }
  int n = (int)a.size(), prev = 1, base = 1;
  auto mid = [&](int l, int r) { return (r - l - 1) / step + 1; };
  for (int i = 0; i < n; ++i) {
    if (a[i] < 1 || a[i] > end || (i && a[i] <= a[i - 1])) {
      throw std::invalid_argument("invalid sellers");
    }
    if (a[i] != 1) {
      base += mid(prev, a[i]);
    }
    prev = a[i];
  }
  base += (end - prev) / step;
  ForcedStopRemoval out{base, {}};
  for (int j = 0; j < n; ++j) {
    int v = base, l = j ? a[j - 1] : 1, x = a[j];
    if (x != 1) {
      int after = j + 1 < n ? mid(x, a[j + 1]) : (end - x) / step;
      int fused = j + 1 < n ? mid(l, a[j + 1]) : (end - l) / step;
      v -= mid(l, x) + after;
      v += fused;
    }
    if (v < out.stops) {
      out.stops = v;
      out.sellers.clear();
    }
    if (v == out.stops) {
      out.sellers.push_back(j);
    }
  }
  return out;
}
} // namespace eez::daily
