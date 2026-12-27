// https://28q.github.io/eezCPLibrary/daily/algorithm/OneTunnelSavingHistogram.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTunnelSavingHistogram.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct TunnelSavings {
  int ordinary;
  std::map<int, std::uint64_t> counts;
};
inline std::optional<TunnelSavings> one_tunnel_saving_histogram(const std::vector<std::string> &a,
                                                                Cell s, Cell t, int k) {
  auto [h, w] = detail::shape(a);
  for (auto &r : a) {
    if (r.find_first_not_of(".#") != std::string::npos) {
      throw std::invalid_argument("tunnel tiles");
    }
  }
  auto ok = [&](int r, int c) { return r >= 0 && c >= 0 && r < h && c < w && a[r][c] == '.'; };
  if (!ok(s.r, s.c) || !ok(t.r, t.c) || k < 0) {
    throw std::invalid_argument("tunnel parameters");
  }
  auto bfs = [&](Cell start) {
    std::vector<int> d(h * w, -1), q{start.r * w + start.c};
    d[q[0]] = 0;
    for (std::size_t i = 0; i < q.size(); ++i) {
      int v = q[i];
      for (int dir = 0; dir < 4; ++dir) {
        int y = v / w + detail::dr[dir], x = v % w + detail::dc[dir];
        if (ok(y, x) && d[y * w + x] < 0) {
          d[y * w + x] = d[v] + 1;
          q.push_back(y * w + x);
        }
      }
    }
    return d;
  };
  auto f = bfs(s), g = bfs(t);
  int best = f[t.r * w + t.c];
  if (best < 0) {
    return {};
  }
  TunnelSavings z{best, {}};
  for (int i = 0; i < h * w; ++i) {
    if (f[i] >= 0) {
      int r = i / w, c = i % w;
      for (int y = std::max(0, r - k); y <= std::min<std::int64_t>(h - 1, std::int64_t(r) + k);
           ++y) {
        int reach = k - std::abs(y - r);
        for (int x = std::max(0, c - reach);
             x <= std::min<std::int64_t>(w - 1, std::int64_t(c) + reach); ++x) {
          int v = y * w + x;
          if (g[v] < 0) {
            continue;
          }
          auto time = std::int64_t(f[i]) + std::abs(y - r) + std::abs(x - c) + g[v];
          if (time < best) {
            ++z.counts[int(best - time)];
          }
        }
      }
    }
  }
  return z;
}
} // namespace eez::daily::board
