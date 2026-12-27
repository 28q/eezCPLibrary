// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualSumSplitWithThreeOmissions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualSumSplitWithThreeOmissions.hpp.html
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::array<int, 3>>
equal_sum_split_with_three_omissions(const std::vector<int> &a) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  std::vector<I> p(n + 1);
  for (int i = 0; i < n; ++i) {
    p[i + 1] = p[i] + a[i];
  }
  for (int j = 3; j + 3 < n; ++j) {
    std::map<I, int> left;
    for (int i = 1; i + 1 < j; ++i) {
      if (p[i] == p[j] - p[i + 1]) {
        left.emplace(p[i], i);
      }
    }
    for (int k = j + 2; k + 1 < n; ++k) {
      I z = p[k] - p[j + 1];
      if (z == p[n] - p[k + 1]) {
        auto it = left.find(z);
        if (it != left.end()) {
          return std::array<int, 3>{it->second, j, k};
        }
      }
    }
  }
  return std::nullopt;
}
} // namespace eez::daily
