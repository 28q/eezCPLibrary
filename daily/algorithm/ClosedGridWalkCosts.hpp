// https://28q.github.io/eezCPLibrary/daily/algorithm/ClosedGridWalkCosts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClosedGridWalkCosts.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<std::vector<std::int64_t>>
closed_grid_walk_costs(int h, int w, const Matrix &right, const Matrix &down, int k) {
  if (h <= 0 || w <= 0 || std::int64_t(h) * w > std::numeric_limits<int>::max() - 1 || k < 0) {
    throw std::invalid_argument("dimensions");
  }
  auto x = detail::shape(right), y = detail::shape(down);
  if (x.h != h || x.w != w - 1 || y.h != h - 1 || (h > 1 && y.w != w)) {
    throw std::invalid_argument("edge matrices");
  }
  for (const Matrix *g : {&right, &down}) {
    for (auto const &line : *g) {
      for (int cost : line) {
        if (cost < 0) {
          throw std::invalid_argument("negative edge");
        }
      }
    }
  }
  std::vector<std::vector<std::int64_t>> out(h, std::vector<std::int64_t>(w, -1));
  if (k % 2) {
    return out;
  }
  constexpr auto inf = std::numeric_limits<std::int64_t>::max();
  std::vector<std::int64_t> best(h * w), next(h * w);
  for (int step = 0; step < k / 2; ++step) {
    std::fill(next.begin(), next.end(), inf);
    for (int r = 0; r < h; ++r) {
      for (int c = 0; c < w; ++c) {
        int v = r * w + c;
        auto edge = [&](int u, int cost) {
          if (best[u] != inf) {
            next[v] = std::min(next[v], best[u] + cost);
          }
          if (best[v] != inf) {
            next[u] = std::min(next[u], best[v] + cost);
          }
        };
        if (c + 1 < w) {
          edge(v + 1, right[r][c]);
        }
        if (r + 1 < h) {
          edge(v + w, down[r][c]);
        }
      }
    }
    best.swap(next);
  }
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      auto cost = best[r * w + c];
      if (cost != inf) {
        out[r][c] = 2 * cost;
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
