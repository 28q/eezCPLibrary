// https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingFishHunt.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingFishHunt.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct FishHuntResult {
  std::int64_t time;
  int size;
  std::vector<Cell> meals;
};
inline FishHuntResult growing_fish_hunt(Matrix a, Cell p) {
  auto [h, w] = detail::shape(a);
  if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w || a[p.r][p.c]) {
    throw std::invalid_argument("start");
  }
  for (const auto &row : a) {
    for (auto x : row) {
      if (x < 0) {
        throw std::invalid_argument("animal size");
      }
    }
  }
  FishHuntResult out{0, 2, {}};
  int need = 2;
  for (;;) {
    std::vector<int> dist(h * w, -1);
    std::queue<int> q;
    q.push(p.r * w + p.c);
    dist[q.front()] = 0;
    int best = -1;
    while (!q.empty()) {
      int v = q.front();
      q.pop();
      int i = v / w, j = v % w;
      if (best >= 0 && dist[v] > dist[best]) {
        break;
      }
      if (a[i][j] > 0 && a[i][j] < out.size) {
        if (best < 0 || v < best) {
          best = v;
        }
        continue;
      }
      for (int d = 0; d < 4; ++d) {
        int r = i + detail::dr[d], c = j + detail::dc[d];
        if (r < 0 || r >= h || c < 0 || c >= w || a[r][c] > out.size) {
          continue;
        }
        int u = r * w + c;
        if (dist[u] < 0) {
          dist[u] = dist[v] + 1;
          q.push(u);
        }
      }
    }
    if (best < 0) {
      break;
    }
    p = {best / w, best % w};
    out.time += dist[best];
    out.meals.push_back(p);
    a[p.r][p.c] = 0;
    if (!--need) {
      need = ++out.size;
    }
  }
  return out;
}
} // namespace eez::daily::board
