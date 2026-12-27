// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubledBlockHamiltonTour.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubledBlockHamiltonTour.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::string> doubled_block_hamilton_tour(const Bits &a) {
  auto [h, w] = detail::bits(a);
  int n = h * w;
  if (!n || a[0][0] == '0') {
    return {};
  }
  if (n > INT32_MAX / 4) {
    throw std::length_error("expanded board");
  }
  std::vector<int> nxt(4 * n);
  int open = 0;
  for (int i = 0; i < n; ++i) {
    if (a[i / w][i % w] == '1') {
      ++open;
      for (int k = 0; k < 4; ++k) {
        nxt[4 * i + k] = 4 * i + (k + 1) % 4;
      }
    }
  }
  std::vector<bool> seen(n);
  std::vector<int> order{0};
  seen[0] = true;
  for (std::size_t t = 0; t < order.size(); ++t) {
    int i = order[t];
    for (int d = 0; d < 4; ++d) {
      int r = i / w + detail::dr[d], c = i % w + detail::dc[d];
      if (r < 0 || c < 0 || r >= h || c >= w || a[r][c] == '0') {
        continue;
      }
      int j = r * w + c;
      if (seen[j]) {
        continue;
      }
      seen[j] = true;
      order.push_back(j);
      int u = std::min(i, j), v = std::max(i, j);
      if (i / w == j / w) {
        std::swap(nxt[4 * u + 1], nxt[4 * v + 3]);
      } else {
        std::swap(nxt[4 * u + 2], nxt[4 * v]);
      }
    }
  }
  if (int(order.size()) != open) {
    return {};
  }
  auto point = [&](int i) {
    int b = i / 4, t = i % 4;
    return Cell{2 * (b / w) + (t >= 2), 2 * (b % w) + (t == 1 || t == 2)};
  };
  std::string s;
  s.reserve(4 * open);
  int i = 0;
  do {
    int j = nxt[i];
    auto p = point(i), q = point(j);
    s += q.r < p.r ? 'N' : q.r > p.r ? 'S' : q.c < p.c ? 'W' : 'E';
    i = j;
  } while (i != 0);
  return s;
}
} // namespace eez::daily::board
