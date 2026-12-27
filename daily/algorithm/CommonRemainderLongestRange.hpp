// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonRemainderLongestRange.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonRemainderLongestRange.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct CommonRemainderRange {
  int l, r;
  std::int64_t modulus;
};
inline CommonRemainderRange common_remainder_longest_range(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  using P = std::pair<I, int>;
  int n = int(a.size());
  CommonRemainderRange best{0, std::min(1, n), 2};
  std::vector<P> prev;
  for (int i = 1; i < n; ++i) {
    I d = std::abs(I(a[i]) - a[i - 1]);
    std::vector<P> next{{d, i - 1}};
    for (auto [g, l] : prev) {
      I h = std::gcd(g, d);
      if (next.back().first == h) {
        next.back().second = l;
      } else {
        next.emplace_back(h, l);
      }
    }
    for (auto [g, l] : next) {
      if (g != 1 && i + 1 - l > best.r - best.l) {
        best = {l, i + 1, g ? g : 2};
      }
    }
    prev.swap(next);
  }
  return best;
}
} // namespace eez::daily
