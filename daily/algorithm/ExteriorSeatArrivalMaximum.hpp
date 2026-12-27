// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExteriorSeatArrivalMaximum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExteriorSeatArrivalMaximum.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline int exterior_seat_arrival_maximum(int seats, const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (seats < 0) {
    throw std::invalid_argument("negative capacity");
  }
  int L = 0, R = 0;
  std::vector<int> b;
  for (int x : a) {
    if (x == -1) {
      ++L;
    } else if (x == -2) {
      ++R;
    } else if (x >= 1 && x <= seats) {
      b.push_back(x);
    } else {
      throw std::invalid_argument("invalid preference");
    }
  }
  std::sort(b.begin(), b.end());
  b.erase(std::unique(b.begin(), b.end()), b.end());
  int n = int(b.size()), best = std::min(seats, n + std::max(L, R));
  for (int i = 0; i < n; ++i) {
    int l = b[i] - 1 - i, r = seats - b[i] - (n - i - 1);
    best = std::max(best, n + std::min(L, l) + std::min(R, r));
  }
  return best;
}
} // namespace eez::daily
