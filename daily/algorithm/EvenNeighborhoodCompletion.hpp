// https://28q.github.io/eezCPLibrary/daily/algorithm/EvenNeighborhoodCompletion.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EvenNeighborhoodCompletion.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct EvenNeighborFill {
  int added;
  Bits board;
};
inline std::optional<EvenNeighborFill> even_neighborhood_completion(const Bits &a) {
  auto [h, w] = detail::bits(a);
  if (w > 20) {
    throw std::length_error("width");
  }
  if (!h || !w) {
    return EvenNeighborFill{0, a};
  }
  unsigned lim = 1U << w, mask = lim - 1;
  std::vector<unsigned> v(h), best;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      v[r] |= unsigned(a[r][c] - '0') << c;
    }
  }
  int score = std::numeric_limits<int>::max();
  std::vector<unsigned> row(h);
  for (unsigned f = 0; f < lim; ++f) {
    unsigned prev = 0, cur = f;
    int cnt = 0, i = 0;
    for (; i < h; ++i) {
      if ((cur & v[i]) != v[i]) {
        break;
      }
      row[i] = cur;
      cnt += std::popcount(cur ^ v[i]);
      unsigned next = (prev ^ (cur >> 1) ^ (cur << 1)) & mask;
      prev = cur;
      cur = next;
    }
    if (i == h && !cur && cnt < score) {
      score = cnt;
      best = row;
    }
  }
  if (best.empty()) {
    return {};
  }
  Bits b = a;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      b[i][j] = char('0' + ((best[i] >> j) & 1));
    }
  }
  return EvenNeighborFill{score, std::move(b)};
}
} // namespace eez::daily::board
