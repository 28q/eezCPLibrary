// https://28q.github.io/eezCPLibrary/daily/algorithm/CatMouseFoodRace.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CatMouseFoodRace.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int cat_mouse_food_race(const Bits &b, int cj, int mj) {
  auto [h, w] = detail::shape(b);
  if (cj < 0 || mj < 0) {
    throw std::invalid_argument("jump");
  }
  std::vector<int> ids(h * w, -1);
  std::vector<Cell> pos;
  int m = -1, c = -1, f = -1;
  for (int r = 0; r < h; ++r) {
    for (int x = 0; x < w; ++x) {
      char ch = b[r][x];
      if (ch == '#') {
        continue;
      }
      int id = pos.size();
      if (ch == 'C' && c < 0) {
        c = id;
      } else if (ch == 'M' && m < 0) {
        m = id;
      } else if (ch == 'F' && f < 0) {
        f = id;
      } else if (ch != '.') {
        throw std::invalid_argument("cell or duplicate");
      }
      if (id >= 64) {
        throw std::length_error("floor count");
      }
      ids[r * w + x] = id;
      pos.push_back({r, x});
    }
  }
  if (m < 0 || c < 0 || f < 0) {
    throw std::invalid_argument("M,C,F");
  }
  int n = pos.size();
  auto moves = [&](int limit) {
    std::vector<std::vector<int>> g(n);
    for (int i = 0; i < n; ++i) {
      g[i].push_back(i);
      for (int d = 0; d < 4; ++d) {
        auto [r, x] = pos[i];
        for (int k = 0; k < limit; ++k) {
          r += detail::dr[d];
          x += detail::dc[d];
          if (r < 0 || r >= h || x < 0 || x >= w || ids[r * w + x] < 0) {
            break;
          }
          g[i].push_back(ids[r * w + x]);
        }
      }
    }
    return g;
  };
  auto mg = moves(mj), cg = moves(cj);
  auto id = [&](int i, int j, int t) { return (i * n + j) * 2 + t; };
  std::vector<int> time(2 * n * n, -1), remaining(2 * n * n), q;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      for (int t = 0; t < 2; ++t) {
        int s = id(i, j, t);
        remaining[s] = cg[j].size();
        if (i == j || j == f) {
          time[s] = -2;
        } else if (i == f) {
          time[s] = 0;
          q.push_back(s);
        }
      }
    }
  }
  for (std::size_t z = 0; z < q.size(); ++z) {
    int s = q[z], i = (s / 2) / n, j = (s / 2) % n, t = s % 2;
    for (int k : (t ? mg[i] : cg[j])) {
      int p = t ? id(k, j, 0) : id(i, k, 1);
      if (time[p] != -1) {
        continue;
      }
      if (t || --remaining[p] == 0) {
        time[p] = time[s] + 1;
        q.push_back(p);
      }
    }
  }
  return std::max(-1, time[id(m, c, 0)]);
}
} // namespace eez::daily::board
