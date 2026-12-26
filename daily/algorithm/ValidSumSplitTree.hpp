#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValidSumSplitTree.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ValidSumSplitTree.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SumSplitStep {
  int left, middle, right;
};
// A child may be an arbitrary singleton; larger children must have sum >= threshold.
inline std::optional<std::vector<SumSplitStep>> valid_sum_split_tree(const std::vector<int> &a,
                                                                     std::int64_t threshold) {
  if (std::any_of(a.begin(), a.end(), [](int x) { return x < 0; })) {
    throw std::invalid_argument("negative entry");
  }
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many cells");
  }
  const int n = static_cast<int>(a.size());
  std::vector<SumSplitStep> out;
  if (n <= 1) {
    return out;
  }
  if (n == 2) {
    out.push_back({0, 1, 2});
    return out;
  }
  int p = 0;
  while (p + 1 < n && std::int64_t(a[p]) + a[p + 1] < threshold) {
    ++p;
  }
  if (p + 1 >= n) {
    return std::nullopt;
  }
  for (int i = 0; i < p; ++i) {
    out.push_back({i, i + 1, n});
  }
  for (int r = n; r > p + 2; --r) {
    out.push_back({p, r - 1, r});
  }
  out.push_back({p, p + 1, p + 2});
  return out;
}
} // namespace eez::daily
