// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnockoutPrizeAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/KnockoutPrizeAllocation.hpp.html
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct KnockoutPrizeProfile {
  std::int64_t best;
  std::vector<std::int64_t> champion;
};
inline KnockoutPrizeProfile knockout_prize_allocation(const std::vector<std::vector<int>> &c) {
  using I = std::int64_t;
  if (c.empty() || !std::has_single_bit(c.size())) {
    throw std::invalid_argument("need a power of two players");
  }
  if (c.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("bracket too large");
  }
  int n = int(c.size()), R = int(std::countr_zero(c.size()));
  for (const auto &w : c) {
    if (int(w.size()) != R + 1) {
      throw std::invalid_argument("bad prize row");
    }
  }
  std::vector<I> v(n);
  for (int h = 0; h < R; ++h) {
    int d = 1 << h;
    for (int l = 0; l < n; l += 2 * d) {
      I left = std::numeric_limits<I>::min(), right = left;
      for (int i = l; i < l + d; ++i) {
        left = std::max(left, v[i] + c[i][h]);
      }
      for (int i = l + d; i < l + 2 * d; ++i) {
        right = std::max(right, v[i] + c[i][h]);
      }
      for (int i = l; i < l + d; ++i) {
        v[i] += right;
      }
      for (int i = l + d; i < l + 2 * d; ++i) {
        v[i] += left;
      }
    }
  }
  for (int i = 0; i < n; ++i) {
    v[i] += c[i][R];
  }
  return {*std::max_element(v.begin(), v.end()), v};
}
} // namespace eez::daily
