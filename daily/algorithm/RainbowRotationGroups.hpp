// https://28q.github.io/eezCPLibrary/daily/algorithm/RainbowRotationGroups.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RainbowRotationGroups.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::pair<std::int64_t, Matrix> rainbow_rotation_groups(Matrix a) {
  auto [h, w] = detail::shape(a);
  if (h != w || h > 128) {
    throw std::invalid_argument("square side <=128");
  }
  int n = h, N = n * n;
  for (auto &row : a) {
    for (auto v : row) {
      if (v < -2) {
        throw std::invalid_argument("block");
      }
    }
  }
  std::int64_t score = 0;
  auto gravity = [&]() {
    for (int c = 0; c < n; ++c) {
      int dst = n - 1;
      for (int r = n - 1; r >= 0; --r) {
        if (a[r][c] == -1) {
          dst = r - 1;
          continue;
        }
        if (a[r][c] >= 0) {
          auto v = a[r][c];
          a[r][c] = -2;
          a[dst--][c] = v;
        }
      }
    }
  };
  while (true) {
    std::vector<int> seen(N, -1), done(N), best;
    std::array<int, 3> key{1, -1, -1};
    for (int s = 0; s < N; ++s) {
      int color = a[s / n][s % n];
      if (color <= 0 || done[s]) {
        continue;
      }
      std::vector<int> q{s};
      seen[s] = s;
      int rain = 0, first = s;
      for (std::size_t z = 0; z < q.size(); ++z) {
        int i = q[z];
        if (a[i / n][i % n] == 0) {
          ++rain;
        } else {
          done[i] = 1;
          first = std::min(first, i);
        }
        for (int d = 0; d < 4; ++d) {
          int y = i / n + detail::dr[d], x = i % n + detail::dc[d];
          if (y < 0 || y >= n || x < 0 || x >= n) {
            continue;
          }
          int j = y * n + x, v = a[y][x];
          if ((v == color || v == 0) && seen[j] != s) {
            seen[j] = s;
            q.push_back(j);
          }
        }
      }
      std::array<int, 3> curr{int(q.size()), rain, first};
      if (q.size() >= 2 && curr > key) {
        key = curr;
        best = std::move(q);
      }
    }
    if (best.empty()) {
      break;
    }
    score += std::int64_t(best.size()) * int(best.size());
    for (int v : best) {
      a[v / n][v % n] = -2;
    }
    gravity();
    Matrix b(n, std::vector<std::int32_t>(n));
    for (int r = 0; r < n; ++r) {
      for (int c = 0; c < n; ++c) {
        b[n - 1 - c][r] = a[r][c];
      }
    }
    a.swap(b);
    gravity();
  }
  return {score, std::move(a)};
}
} // namespace eez::daily::board
