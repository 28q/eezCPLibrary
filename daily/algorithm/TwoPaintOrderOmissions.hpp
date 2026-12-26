#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPaintOrderOmissions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPaintOrderOmissions.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PaintOmissionPair {
  int covered, first, second;
};
inline PaintOmissionPair two_paint_order_omissions(int n,
                                                   const std::vector<std::pair<int, int>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (n < 0 || a.size() < 2) {
    throw std::invalid_argument("domain or number of orders invalid");
  }
  if (n > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("domain too large");
  }
  std::vector<int> diff(n + 1), once(n + 1), twice(n + 1);
  for (auto [l, r] : a) {
    if (l < 0 || r > n || r <= l) {
      throw std::invalid_argument("paint range");
    }
    ++diff[l];
    --diff[r];
  }
  int c = 0, base = 0;
  for (int i = 0; i < n; ++i) {
    c += diff[i];
    base += (c > 0);
    once[i + 1] = once[i] + (c == 1);
    twice[i + 1] = twice[i] + (c == 2);
  }
  PaintOmissionPair best{-1, 0, 1};
  for (int i = 0; i < (int)a.size(); ++i) {
    for (int j = 0; j < i; ++j) {
      auto [l, r] = a[i];
      auto [u, v] = a[j];
      int x = std::max(l, u), y = std::min(r, v);
      int rem =
          base - (once[r] - once[l]) - (once[v] - once[u]) - (x < y ? twice[y] - twice[x] : 0);
      if (rem > best.covered) {
        best = {rem, j, i};
      }
    }
  }
  return best;
}
} // namespace eez::daily
