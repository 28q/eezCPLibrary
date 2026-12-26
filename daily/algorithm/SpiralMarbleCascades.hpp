// https://28q.github.io/eezCPLibrary/daily/algorithm/SpiralMarbleCascades.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpiralMarbleCascades.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct MarbleCascade {
  std::array<std::int64_t, 4> exploded{};
  Matrix board;
};
inline MarbleCascade spiral_marble_cascades(Matrix a,
                                            const std::vector<std::pair<int, int>> &spells) {
  auto [h, w] = detail::shape(a);
  if (!h || h != w || !(h & 1) || a[h / 2][w / 2] != 0) {
    throw std::invalid_argument("center/size");
  }
  for (auto const &row : a) {
    for (int v : row) {
      if (v < 0 || v > 3) {
        throw std::invalid_argument("color");
      }
    }
  }
  int r = h / 2, c = w / 2, sz = h * w - 1;
  std::vector<Cell> path;
  for (int len = 1, d = 3; static_cast<int>(path.size()) < sz; ++len) {
    for (int k = 0; k < 2; ++k) {
      for (int j = 0; j < len && static_cast<int>(path.size()) < sz; ++j) {
        r += detail::dr[d];
        c += detail::dc[d];
        path.push_back({r, c});
      }
      d = (d + 3) % 4;
    }
  }
  MarbleCascade ans;
  for (auto [d, dist] : spells) {
    if (d < 0 || d > 3 || dist < 0 || dist > h / 2) {
      throw std::invalid_argument("spell");
    }
    for (int i = 1; i <= dist; ++i) {
      a[h / 2 + i * detail::dr[d]][w / 2 + i * detail::dc[d]] = 0;
    }
    std::vector<int> line;
    for (auto [y, x] : path) {
      if (a[y][x]) {
        line.push_back(a[y][x]);
      }
    }
    for (;;) {
      std::vector<int> rest;
      bool changed = false;
      for (std::size_t i = 0; i < line.size();) {
        std::size_t j = i + 1;
        while (j < line.size() && line[j] == line[i]) {
          ++j;
        }
        if (j - i >= 4) {
          auto n = static_cast<std::int64_t>(j - i);
          auto &v = ans.exploded[line[i]];
          if (v > std::numeric_limits<std::int64_t>::max() - n) {
            throw std::overflow_error("score");
          }
          v += n;
          changed = true;
        } else {
          rest.insert(rest.end(), j - i, line[i]);
        }
        i = j;
      }
      if (!changed) {
        break;
      }
      line.swap(rest);
    }
    std::vector<int> next;
    for (std::size_t i = 0; i < line.size() && next.size() < path.size();) {
      std::size_t j = i + 1;
      while (j < line.size() && line[j] == line[i]) {
        ++j;
      }
      next.push_back(static_cast<int>(j - i));
      next.push_back(line[i]);
      i = j;
    }
    for (std::size_t i = 0; i < path.size(); ++i) {
      auto p = path[i];
      a[p.r][p.c] = i < next.size() ? next[i] : 0;
    }
  }
  ans.board = std::move(a);
  return ans;
}
} // namespace eez::daily::board
