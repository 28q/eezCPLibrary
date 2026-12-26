#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CapacityExpandingMerge.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CapacityExpandingMerge.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CapacityMergeStep {
  bool from_second;
  int index;
};
// Zero increases capacity by one; positive commands must not exceed current capacity.
inline std::optional<std::vector<CapacityMergeStep>>
capacity_expanding_merge(const std::vector<int> &a, const std::vector<int> &b, int capacity) {
  if (capacity < 0) {
    throw std::invalid_argument("negative capacity");
  }
  for (const auto *v : {&a, &b}) {
    if (v->size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("too many commands");
    }
    for (int x : *v) {
      if (x < 0) {
        throw std::invalid_argument("negative command");
      }
    }
  }
  int i = 0, j = 0;
  std::int64_t cap = capacity;
  std::vector<CapacityMergeStep> out;
  while (i < static_cast<int>(a.size()) || j < static_cast<int>(b.size())) {
    if (i < static_cast<int>(a.size()) && a[i] <= cap) {
      out.push_back({false, i});
      cap += a[i++] == 0;
    } else if (j < static_cast<int>(b.size()) && b[j] <= cap) {
      out.push_back({true, j});
      cap += b[j++] == 0;
    } else {
      return std::nullopt;
    }
  }
  return out;
}
} // namespace eez::daily
