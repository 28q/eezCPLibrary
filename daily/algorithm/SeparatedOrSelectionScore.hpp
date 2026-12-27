// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedOrSelectionScore.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedOrSelectionScore.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SeparatedOrScore {
  int value, left_or, right_or, split;
};
inline SeparatedOrScore separated_or_selection_score(const std::vector<int> &a, int k, int bits) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  if (k <= 0 || k > n / 2 || bits < 0 || bits > 10) {
    throw std::invalid_argument("invalid OR dimensions");
  }
  int U = 1 << bits;
  for (int x : a) {
    if (x < 0 || x >= U) {
      throw std::out_of_range("value outside bit width");
    }
  }
  auto boundary = [&](bool rev) {
    std::vector<std::vector<bool>> v(k + 1, std::vector<bool>(U));
    v[0][0] = true;
    std::vector<int> b(U, n + 1);
    for (int j = 0; j < n; ++j) {
      int x = a[rev ? n - 1 - j : j];
      for (int c = std::min(k, j + 1); c > 0; --c) {
        for (int s = 0; s < U; ++s) {
          if (v[c - 1][s]) {
            v[c][s | x] = true;
          }
        }
      }
      for (int s = 0; s < U; ++s) {
        if (v[k][s]) {
          b[s] = std::min(b[s], j + 1);
        }
      }
    }
    return b;
  };
  auto l = boundary(false), r = boundary(true);
  SeparatedOrScore ans{-1, 0, 0, 0};
  for (int x = 0; x < U; ++x) {
    for (int y = 0; y < U; ++y) {
      if (l[x] <= n - r[y] && (x ^ y) > ans.value) {
        ans = {x ^ y, x, y, l[x]};
      }
    }
  }
  return ans;
}
} // namespace eez::daily
