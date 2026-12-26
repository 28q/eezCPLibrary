// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedDoorsForTwo.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedDoorsForTwo.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <deque>
namespace eez::daily::board {
inline std::optional<int> shared_doors_for_two(const Bits &g, Cell a, Cell b) {
  auto [h, w] = detail::shape(g);
  if (!h || !w ||
      (std::int64_t(h) + 2) * (std::int64_t(w) + 2) > std::numeric_limits<int>::max() - 1) {
    throw std::invalid_argument("size");
  }
  auto ok = [&](Cell p) {
    return p.r >= 0 && p.r < h && p.c >= 0 && p.c < w && g[p.r][p.c] == '.';
  };
  if (!ok(a) || !ok(b)) {
    throw std::invalid_argument("start");
  }
  int H = h + 2, W = w + 2, N = H * W;
  Bits lab(H, std::string(W, '.'));
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      char c = g[i][j];
      if (c != '.' && c != '*' && c != '#') {
        throw std::invalid_argument("cell");
      }
      lab[i + 1][j + 1] = c;
    }
  }
  auto distances = [&](int s) {
    std::vector<int> dist(N, N);
    std::vector<char> done(N);
    std::deque<int> q;
    q.push_back(s);
    dist[s] = 0;
    while (!q.empty()) {
      int v = q.front();
      q.pop_front();
      if (done[v]) {
        continue;
      }
      done[v] = 1;
      for (int d = 0; d < 4; ++d) {
        int i = v / W + detail::dr[d], j = v % W + detail::dc[d];
        if (i < 0 || i >= H || j < 0 || j >= W || lab[i][j] == '*') {
          continue;
        }
        int u = i * W + j, cost = lab[i][j] == '#';
        if (dist[u] > dist[v] + cost) {
          dist[u] = dist[v] + cost;
          if (cost) {
            q.push_back(u);
          } else {
            q.push_front(u);
          }
        }
      }
    }
    return dist;
  };
  auto x = distances(0), y = distances((a.r + 1) * W + a.c + 1),
       z = distances((b.r + 1) * W + b.c + 1);
  int best = N;
  for (int v = 0; v < N; ++v) {
    if (x[v] != N && y[v] != N && z[v] != N) {
      auto used = std::int64_t(x[v]) + y[v] + z[v] - 2 * (lab[v / W][v % W] == '#');
      if (used < best) {
        best = static_cast<int>(used);
      }
    }
  }
  if (best == N) {
    return std::nullopt;
  }
  return best;
}
} // namespace eez::daily::board
