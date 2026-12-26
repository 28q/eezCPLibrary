// https://28q.github.io/eezCPLibrary/daily/algorithm/StackedFiveMaze.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedFiveMaze.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct FiveMazeLayout {
  int distance;
  std::array<int, 5> layers, turns;
};
inline std::optional<FiveMazeLayout> stacked_five_maze(const std::vector<Bits> &layers) {
  if (layers.size() != 5) {
    throw std::invalid_argument("five layers");
  }
  std::array<std::array<unsigned, 4>, 5> masks{};
  for (int i = 0; i < 5; ++i) {
    auto b = layers[i];
    auto [h, w] = detail::bits(b);
    if (h != 5 || w != 5) {
      throw std::invalid_argument("5x5 layers");
    }
    for (int d = 0; d < 4; ++d) {
      Bits nxt(5, std::string(5, '0'));
      for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
          if (b[r][c] == '1') {
            masks[i][d] |= 1u << (r * 5 + c);
          }
          nxt[c][4 - r] = b[r][c];
        }
      }
      b.swap(nxt);
    }
  }
  std::array<unsigned, 5> placed{};
  std::array<int, 5> ids{}, ds{};
  std::optional<FiveMazeLayout> best;
  auto check = [&]() {
    std::array<int, 125> d;
    d.fill(-1);
    std::array<int, 125> q{};
    int lo = 0, hi = 1;
    d[0] = 0;
    while (lo < hi) {
      int v = q[lo++], z = v / 25, r = v % 25 / 5, c = v % 5;
      if (v == 124) {
        return d[v];
      }
      auto step = [&](int k, int y, int x) {
        if (k >= 0 && k < 5 && y >= 0 && y < 5 && x >= 0 && x < 5 &&
            (placed[k] >> (y * 5 + x) & 1u)) {
          int u = k * 25 + y * 5 + x;
          if (d[u] < 0) {
            d[u] = d[v] + 1;
            q[hi++] = u;
          }
        }
      };
      for (int j = 0; j < 4; ++j) {
        step(z, r + detail::dr[j], c + detail::dc[j]);
      }
      step(z - 1, r, c);
      step(z + 1, r, c);
    }
    return -1;
  };
  auto rec = [&](auto &&self, int depth, int used) -> void {
    if (best && best->distance == 12) {
      return;
    }
    if (depth == 5) {
      int v = check();
      if (v >= 0 && (!best || v < best->distance)) {
        best = FiveMazeLayout{v, ids, ds};
      }
      return;
    }
    for (int i = 0; i < 5; ++i) {
      if (used >> i & 1) {
        continue;
      }
      for (int d = 0; d < 4; ++d) {
        auto m = masks[i][d];
        if (std::find(masks[i].begin(), masks[i].begin() + d, m) != masks[i].begin() + d ||
            (!depth && !(m & 1u)) || (depth == 4 && !(m >> 24 & 1u)) ||
            (depth && !(placed[depth - 1] & m))) {
          continue;
        }
        ids[depth] = i;
        ds[depth] = d;
        placed[depth] = m;
        self(self, depth + 1, used | (1 << i));
      }
    }
  };
  rec(rec, 0, 0);
  return best;
}
} // namespace eez::daily::board
