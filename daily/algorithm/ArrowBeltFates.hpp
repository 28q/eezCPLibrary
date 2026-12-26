// https://28q.github.io/eezCPLibrary/daily/algorithm/ArrowBeltFates.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrowBeltFates.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <string_view>
namespace eez::daily::board {
struct BeltFate {
  Cell anchor;
  int distance, period;
};
inline std::vector<std::vector<BeltFate>> arrow_belt_fates(const Bits &g) {
  auto [h, w] = detail::shape(g);
  int n = h * w;
  std::vector<int> to(n, -1), state(n), where(n);
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      auto d = std::string_view("URDL").find(g[i][j]);
      if (d >= 4) {
        throw std::invalid_argument("belt");
      }
      int r = i + detail::dr[d], c = j + detail::dc[d];
      if (r >= 0 && r < h && c >= 0 && c < w) {
        to[i * w + j] = r * w + c;
      }
    }
  }
  std::vector<std::vector<BeltFate>> out(h, std::vector<BeltFate>(w));
  auto at = [&](int v) -> BeltFate & { return out[v / w][v % w]; };
  std::vector<int> path;
  for (int v = 0; v < n; ++v) {
    if (!state[v]) {
      path.clear();
      int x = v;
      while (x >= 0 && !state[x]) {
        state[x] = 1;
        where[x] = static_cast<int>(path.size());
        path.push_back(x);
        x = to[x];
      }
      int pending = static_cast<int>(path.size());
      if (x < 0) {
        int u = path[--pending];
        at(u) = {{u / w, u % w}, 0, 0};
        state[u] = 2;
      } else if (state[x] == 1) {
        pending = where[x];
        int period = static_cast<int>(path.size()) - pending;
        for (int k = pending; k < static_cast<int>(path.size()); ++k) {
          int u = path[k];
          at(u) = {{u / w, u % w}, 0, period};
          state[u] = 2;
        }
      }
      while (pending) {
        int u = path[--pending];
        at(u) = at(to[u]);
        ++at(u).distance;
        state[u] = 2;
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
