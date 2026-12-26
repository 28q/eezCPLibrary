// https://28q.github.io/eezCPLibrary/daily/algorithm/BrokenMineralCave.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BrokenMineralCave.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline Bits broken_mineral_cave(Bits g, const std::vector<int> &rows) {
  auto [h, w] = detail::bits(g);
  if (!h || !w) {
    throw std::invalid_argument("empty");
  }
  auto fill = [&](std::vector<char> &seen, std::vector<int> &queue) {
    for (std::size_t k = 0; k < queue.size(); ++k) {
      int v = queue[k];
      for (int d = 0; d < 4; ++d) {
        int r = v / w + detail::dr[d], c = v % w + detail::dc[d];
        if (r < 0 || r >= h || c < 0 || c >= w || g[r][c] != '1' || seen[r * w + c]) {
          continue;
        }
        seen[r * w + c] = 1;
        queue.push_back(r * w + c);
      }
    }
  };
  auto hanging = [&]() {
    std::vector<char> seen(h * w);
    std::vector<int> floor;
    for (int j = 0; j < w; ++j) {
      if (g.back()[j] == '1') {
        floor.push_back((h - 1) * w + j);
        seen[floor.back()] = 1;
      }
    }
    fill(seen, floor);
    std::vector<int> flies;
    for (int v = 0; v < h * w; ++v) {
      if (g[v / w][v % w] == '1' && !seen[v]) {
        flies.push_back(v);
      }
    }
    return flies;
  };
  if (!hanging().empty()) {
    throw std::invalid_argument("floating initial minerals");
  }
  bool left = true;
  for (int r : rows) {
    if (r < 0 || r >= h) {
      throw std::invalid_argument("shot height");
    }
    auto pos = left ? g[r].find('1') : g[r].rfind('1');
    left = !left;
    if (pos == std::string::npos) {
      continue;
    }
    g[r][pos] = '0';
    auto cluster = hanging();
    if (cluster.empty()) {
      continue;
    }
    std::vector<char> mask(h * w);
    std::vector<int> connected{cluster[0]};
    mask[cluster[0]] = 1;
    fill(mask, connected);
    if (connected.size() != cluster.size()) {
      throw std::invalid_argument("multiple falling clusters");
    }
    for (int v : cluster) {
      g[v / w][v % w] = '0';
    }
    int drop = h;
    for (int j = 0; j < w; ++j) {
      int floor = h;
      for (int i = h - 1; i >= 0; --i) {
        if (g[i][j] == '1') {
          floor = i;
        } else if (mask[i * w + j]) {
          drop = std::min(drop, floor - i - 1);
        }
      }
    }
    for (int v : cluster) {
      g[v / w + drop][v % w] = '1';
    }
  }
  return g;
}
} // namespace eez::daily::board
