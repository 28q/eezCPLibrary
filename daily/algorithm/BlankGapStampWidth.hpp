#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlankGapStampWidth.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BlankGapStampWidth.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct GapStampPlan {
  int width, stamps;
};
inline GapStampPlan blank_gap_stamp_width(int n, const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (n < 0) {
    throw std::invalid_argument("negative length");
  }
  auto sorted = a;
  for (int x : sorted) {
    if (x < 0 || x >= n) {
      throw std::invalid_argument("blocked point outside line");
    }
  }
  std::sort(sorted.begin(), sorted.end());
  sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
  std::vector<int> gaps;
  int start = 0;
  for (int b : sorted) {
    if (start < b) {
      gaps.push_back(b - start);
    }
    start = b + 1;
  }
  if (start < n) {
    gaps.push_back(n - start);
  }
  if (gaps.empty()) {
    return {0, 0};
  }
  int w = *std::min_element(gaps.begin(), gaps.end()), count = 0;
  for (int len : gaps) {
    count += 1 + (len - 1) / w;
  }
  return {w, count};
}
} // namespace eez::daily
