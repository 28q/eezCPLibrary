// https://28q.github.io/eezCPLibrary/daily/algorithm/RetainKInlandLakes.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RetainKInlandLakes.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct InlandLakePlan {
  int filled;
  Bits board;
};
inline std::optional<InlandLakePlan> retain_k_inland_lakes(Bits g, int k) {
  auto [h, w] = detail::shape(g);
  if (!h || !w || k < 0) {
    throw std::invalid_argument("dimensions or k");
  }
  for (auto &row : g) {
    for (char c : row) {
      if (c != '.' && c != '*') {
        throw std::invalid_argument("terrain");
      }
    }
  }
  std::vector<bool> seen(h * w);
  std::vector<std::vector<int>> lakes;
  for (int v = 0; v < h * w; ++v) {
    if (!seen[v] && g[v / w][v % w] == '.') {
      std::vector<int> cells{v};
      seen[v] = true;
      bool shore = false;
      for (std::size_t i = 0; i < cells.size(); ++i) {
        int y = cells[i] / w, x = cells[i] % w;
        shore |= (y == 0 || y == h - 1 || x == 0 || x == w - 1);
        for (int d = 0; d < 4; ++d) {
          int r = y + detail::dr[d], c = x + detail::dc[d];
          if (r < 0 || r >= h || c < 0 || c >= w) {
            continue;
          }
          int u = r * w + c;
          if (!seen[u] && g[r][c] == '.') {
            seen[u] = true;
            cells.push_back(u);
          }
        }
      }
      if (!shore) {
        lakes.push_back(std::move(cells));
      }
    }
  }
  if (k > static_cast<int>(lakes.size())) {
    return std::nullopt;
  }
  std::sort(lakes.begin(), lakes.end(), [](const auto &a, const auto &b) {
    return std::pair{a.size(), a.front()} < std::pair{b.size(), b.front()};
  });
  int filled = 0;
  for (std::size_t i = 0; i < lakes.size() - static_cast<std::size_t>(k); ++i) {
    for (int u : lakes[i]) {
      g[u / w][u % w] = '*';
      ++filled;
    }
  }
  return InlandLakePlan{filled, std::move(g)};
}
} // namespace eez::daily::board
