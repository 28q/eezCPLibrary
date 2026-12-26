// https://28q.github.io/eezCPLibrary/daily/algorithm/MonopoleMagnetComponents.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonopoleMagnetComponents.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<int> monopole_magnet_components(const Bits &g) {
  auto [h, w] = detail::bits(g);
  if (!h || !w) {
    throw std::invalid_argument("empty board");
  }
  bool er = false, ec = false;
  for (int r = 0; r < h; ++r) {
    int runs = 0;
    for (int c = 0; c < w; ++c) {
      if (g[r][c] == '1' && (!c || g[r][c - 1] == '0')) {
        ++runs;
      }
    }
    if (runs > 1) {
      return std::nullopt;
    }
    er |= runs == 0;
  }
  for (int c = 0; c < w; ++c) {
    int runs = 0;
    for (int r = 0; r < h; ++r) {
      if (g[r][c] == '1' && (!r || g[r - 1][c] == '0')) {
        ++runs;
      }
    }
    if (runs > 1) {
      return std::nullopt;
    }
    ec |= runs == 0;
  }
  if (er != ec) {
    return std::nullopt;
  }
  std::vector<bool> seen(h * w);
  int result = 0;
  for (int s = 0; s < h * w; ++s) {
    if (g[s / w][s % w] == '0' || seen[s]) {
      continue;
    }
    ++result;
    std::vector<int> q{s};
    seen[s] = true;
    for (std::size_t i = 0; i < q.size(); ++i) {
      int v = q[i];
      for (int d = 0; d < 4; ++d) {
        int r = v / w + detail::dr[d], c = v % w + detail::dc[d];
        if (r >= 0 && r < h && c >= 0 && c < w && g[r][c] == '1' && !seen[r * w + c]) {
          seen[r * w + c] = true;
          q.push_back(r * w + c);
        }
      }
    }
  }
  return result;
}
} // namespace eez::daily::board
