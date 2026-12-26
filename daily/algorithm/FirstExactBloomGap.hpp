#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstExactBloomGap.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstExactBloomGap.hpp.html
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ExactBloomGap {
  int day, left, right;
};
inline std::optional<ExactBloomGap> first_exact_bloom_gap(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0) {
    throw std::invalid_argument("negative gap");
  }
  std::set<int> s;
  std::optional<ExactBloomGap> first;
  int n = (int)a.size();
  for (int i = 0; i < n; ++i) {
    int x = a[i];
    if (x < 0 || x >= n) {
      throw std::invalid_argument("invalid flower position");
    }
    auto [it, ok] = s.insert(x);
    if (!ok) {
      throw std::invalid_argument("duplicate flower");
    }
    if (first) {
      continue;
    }
    if (it != s.begin()) {
      int l = *std::prev(it);
      if (x - l - 1 == k) {
        first = ExactBloomGap{i + 1, l, x};
      }
    }
    auto nx = std::next(it);
    if (!first && nx != s.end() && *nx - x - 1 == k) {
      first = ExactBloomGap{i + 1, x, *nx};
    }
  }
  return first;
}
} // namespace eez::daily
