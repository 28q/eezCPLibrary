#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowMinimumRemovalSpread.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WindowMinimumRemovalSpread.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::int64_t> window_minimum_removal_spread(const std::vector<int> &a, int w,
                                                                 int q) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (w <= 0 || q <= 0) {
    throw std::invalid_argument("positive width and removals required");
  }
  int n = static_cast<int>(a.size());
  if (w > n || q > n - w + 1) {
    return std::nullopt;
  }
  auto thresholds = a;
  std::sort(thresholds.begin(), thresholds.end());
  thresholds.erase(std::unique(thresholds.begin(), thresholds.end()), thresholds.end());
  std::int64_t best = std::numeric_limits<std::int64_t>::max();
  for (int y : thresholds) {
    std::vector<int> cand;
    for (int i = 0; i < n;) {
      if (a[i] < y) {
        ++i;
        continue;
      }
      int l = i;
      while (i < n && a[i] >= y) {
        ++i;
      }
      if (i - l >= w) {
        std::vector<int> block(a.begin() + l, a.begin() + i);
        std::sort(block.begin(), block.end());
        cand.insert(cand.end(), block.begin(), block.end() - (w - 1));
      }
    }
    if (static_cast<int>(cand.size()) >= q) {
      std::sort(cand.begin(), cand.end());
      best = std::min(best, std::int64_t(cand[q - 1]) - y);
    }
  }
  return best;
}
} // namespace eez::daily
