// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicBlizzardCrossing.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicBlizzardCrossing.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <numeric>
#include <string_view>
namespace eez::daily::board {
inline std::optional<std::uint64_t> periodic_blizzard_crossing(const std::vector<std::string> &a,
                                                               std::uint64_t start = 0,
                                                               bool reverse = false,
                                                               std::size_t cap = 20000000) {
  auto [h0, w0] = detail::shape(a);
  if (h0 < 3 || w0 < 3) {
    throw std::invalid_argument("valley shape");
  }
  int h = h0 - 2, w = w0 - 2;
  auto hole = [&](int r) {
    int p = -1;
    for (int c = 0; c < w0; ++c) {
      if (a[r][c] == '.' && p < 0 && c > 0 && c + 1 < w0) {
        p = c - 1;
      } else if (a[r][c] != '#') {
        throw std::invalid_argument("valley border");
      }
    }
    if (p < 0) {
      throw std::invalid_argument("missing hole");
    }
    return p;
  };
  int upper = hole(0), lower = hole(h0 - 1);
  for (int r = 1; r <= h; ++r) {
    if (a[r][0] != '#' || a[r][w + 1] != '#') {
      throw std::invalid_argument("side wall");
    }
    for (int c = 1; c <= w; ++c) {
      if (std::string_view(".^>v<").find(a[r][c]) == std::string_view::npos) {
        throw std::invalid_argument("wind");
      }
    }
  }
  int n = h * w + 2, period = std::lcm(h, w);
  if (std::uint64_t(period) > cap / std::size_t(n)) {
    throw std::length_error("weather phases");
  }
  int top = h * w, bot = top + 1, src = reverse ? bot : top, end = reverse ? top : bot;
  std::vector<bool> vis(std::size_t(period) * n);
  int t = int(start % period);
  std::vector<int> front{src};
  vis[std::size_t(t) * n + src] = true;
  std::uint64_t time = start;
  auto mod = [](std::int64_t x, int m) {
    int r = int(x % m);
    return r < 0 ? r + m : r;
  };
  while (!front.empty()) {
    if (time == UINT64_MAX) {
      throw std::overflow_error("arrival time");
    }
    ++time;
    t = (t + 1) % period;
    std::vector<int> next;
    for (int v : front) {
      int r = v == top ? -1 : v == bot ? h : v / w, c = v == top ? upper : v == bot ? lower : v % w;
      for (int d = 0; d < 5; ++d) {
        int y = r + (d < 4 ? detail::dr[d] : 0), x = c + (d < 4 ? detail::dc[d] : 0), i;
        if (y == -1 && x == upper) {
          i = top;
        } else if (y == h && x == lower) {
          i = bot;
        } else if (y >= 0 && y < h && x >= 0 && x < w) {
          i = y * w + x;
          if (a[y + 1][1 + mod(std::int64_t(x) - t, w)] == '>' ||
              a[y + 1][1 + mod(std::int64_t(x) + t, w)] == '<' ||
              a[1 + mod(std::int64_t(y) - t, h)][x + 1] == 'v' ||
              a[1 + mod(std::int64_t(y) + t, h)][x + 1] == '^') {
            continue;
          }
        } else {
          continue;
        }
        if (i == end) {
          return time;
        }
        std::size_t key = std::size_t(t) * n + i;
        if (!vis[key]) {
          vis[key] = true;
          next.push_back(i);
        }
      }
    }
    front.swap(next);
  }
  return {};
}
} // namespace eez::daily::board
