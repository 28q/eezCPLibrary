#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSpacingColoringCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSpacingColoringCount.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int two_spacing_coloring_count(const std::vector<std::uint64_t> &a, std::uint64_t ga,
                                      std::uint64_t gb, int mod) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (mod <= 0 || !std::is_sorted(a.begin(), a.end())) {
    throw std::invalid_argument("invalid modulus or unsorted coordinates");
  }
  if (a.empty()) {
    return 1 % mod;
  }
  struct Totals {
    int mod;
    std::size_t start;
    std::vector<int> p;
    int get(std::size_t count) const {
      auto j = std::min(count, p.size() - 1);
      if (j <= start) {
        return 0;
      }
      return static_cast<int>((std::int64_t(p[j]) - p[start] + mod) % mod);
    }
    void clear() { start = p.size() - 1; }
    void append(int x) { p.push_back(static_cast<int>((std::int64_t(p.back()) + x) % mod)); }
  };
  Totals x{mod, 0, {0, 1 % mod}}, y = x;
  std::size_t pa = 0, pb = 0;
  for (std::size_t i = 1; i < a.size(); ++i) {
    while (pa < i && a[i] - a[pa] >= ga) {
      ++pa;
    }
    while (pb < i && a[i] - a[pb] >= gb) {
      ++pb;
    }
    int newx = y.get(pa + 1), newy = x.get(pb + 1);
    if (a[i] - a[i - 1] < ga) {
      x.clear();
    }
    if (a[i] - a[i - 1] < gb) {
      y.clear();
    }
    x.append(newx);
    y.append(newy);
  }
  return static_cast<int>((std::int64_t(x.get(a.size())) + y.get(a.size())) % mod);
}
} // namespace eez::daily
