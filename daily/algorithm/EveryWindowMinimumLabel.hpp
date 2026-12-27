// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EveryWindowMinimumLabel.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EveryWindowMinimumLabel.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::optional<int>> every_window_minimum_label(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::map<int, std::pair<int, int>> info;
  int n = int(a.size());
  for (int i = 0; i < n; ++i) {
    auto &[last, gap] = info[a[i]];
    gap = std::max(gap, i + 1 - last);
    last = i + 1;
  }
  std::vector<std::optional<int>> out(n);
  auto write = [](auto &z, int x) {
    if (!z || x < *z) {
      z = x;
    }
  };
  for (auto [v, p] : info) {
    write(out[std::max(p.second, n + 1 - p.first) - 1], v);
  }
  for (int i = 1; i < n; ++i) {
    if (out[i - 1]) {
      write(out[i], *out[i - 1]);
    }
  }
  return out;
}
} // namespace eez::daily
