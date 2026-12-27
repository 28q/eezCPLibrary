// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneIncrementWindowEnds.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneIncrementWindowEnds.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<int> monotone_increment_window_ends(const std::vector<int> &a,
                                                       std::int64_t budget) {
  using I = std::int64_t;
  if (budget < 0) {
    throw std::invalid_argument("negative budget");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size()), r = n - 1;
  std::vector<int> out(n);
  std::deque<std::pair<int, int>> blocks;
  I cost = 0;
  for (int l = n - 1; l >= 0; --l) {
    int len = 1;
    while (!blocks.empty() && blocks.front().first <= a[l]) {
      auto [h, c] = blocks.front();
      blocks.pop_front();
      cost += (I(a[l]) - h) * c;
      len += c;
    }
    blocks.emplace_front(a[l], len);
    while (cost > budget) {
      auto &[h, c] = blocks.back();
      cost -= I(h) - a[r--];
      if (--c == 0) {
        blocks.pop_back();
      }
    }
    out[l] = r + 1;
  }
  return out;
}
} // namespace eez::daily
