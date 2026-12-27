// https://28q.github.io/eezCPLibrary/daily/algorithm/FreeSquareRectangleTiling.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FreeSquareRectangleTiling.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <unordered_map>
namespace eez::daily::board {
struct FreeSquareTile {
  Cell at;
  int side;
};
inline std::vector<FreeSquareTile> free_square_rectangle_tiling(int h, int w) {
  if (h < 1 || w < 1 || h > 13 || w > 13) {
    throw std::invalid_argument("1..13");
  }
  bool tr = h < w;
  if (tr) {
    std::swap(h, w);
  }
  std::vector<int> level(w);
  std::vector<FreeSquareTile> cur, best;
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      best.push_back({{r, c}, 1});
    }
  }
  std::unordered_map<std::uint64_t, int> memo;
  auto dfs = [&](auto &&self) -> void {
    if (cur.size() >= best.size()) {
      return;
    }
    int p = std::min_element(level.begin(), level.end()) - level.begin(), v = level[p];
    if (v == h) {
      best = cur;
      return;
    }
    std::uint64_t key = 0;
    for (int a : level) {
      key = key * 14 + a;
    }
    auto [it, ins] = memo.emplace(key, int(cur.size()));
    if (!ins) {
      if (it->second <= int(cur.size())) {
        return;
      }
      it->second = cur.size();
    }
    int m = 0;
    while (p + m < w && v + m < h && level[p + m] == v) {
      ++m;
    }
    for (int s = m; s > 0; --s) {
      for (int j = 0; j < s; ++j) {
        level[p + j] += s;
      }
      cur.push_back({{v, p}, s});
      self(self);
      cur.pop_back();
      for (int j = 0; j < s; ++j) {
        level[p + j] -= s;
      }
    }
  };
  dfs(dfs);
  if (tr) {
    for (auto &v : best) {
      std::swap(v.at.r, v.at.c);
    }
  }
  return best;
}
} // namespace eez::daily::board
