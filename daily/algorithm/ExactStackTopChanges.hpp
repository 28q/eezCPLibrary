#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactStackTopChanges.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactStackTopChanges.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<int> exact_stack_top_changes(const std::vector<int> &a, std::uint64_t k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.empty()) {
    return std::nullopt;
  }
  if (k == 0) {
    return a[0];
  }
  if (a.size() == 1) {
    return k % 2 ? std::nullopt : std::optional<int>(a[0]);
  }
  std::size_t cnt = static_cast<std::size_t>(std::min<std::uint64_t>(a.size(), k - 1));
  std::optional<int> best;
  if (cnt) {
    best = *std::max_element(a.begin(), a.begin() + cnt);
  }
  if (k < a.size() && (!best || *best < a[static_cast<std::size_t>(k)])) {
    best = a[static_cast<std::size_t>(k)];
  }
  return best;
}
} // namespace eez::daily
