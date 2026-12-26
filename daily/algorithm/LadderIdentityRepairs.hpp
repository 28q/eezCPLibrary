// https://28q.github.io/eezCPLibrary/daily/algorithm/LadderIdentityRepairs.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LadderIdentityRepairs.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::vector<Cell>> ladder_identity_repairs(Bits g, int limit = 3) {
  auto [h, w] = detail::bits(g);
  if (h == 0 || w == 0 || limit < 0 || limit > 3) {
    throw std::invalid_argument("ladder");
  }
  for (auto &row : g) {
    for (int j = 1; j < w; ++j) {
      if (row[j] == '1' && row[j - 1] == '1') {
        throw std::invalid_argument("touching rungs");
      }
    }
  }
  auto identity = [&]() {
    std::vector<int> label(w + 1);
    for (int j = 0; j <= w; ++j) {
      label[j] = j;
    }
    for (auto &row : g) {
      for (int j = 0; j < w; ++j) {
        if (row[j] == '1') {
          std::swap(label[j], label[j + 1]);
        }
      }
    }
    for (int j = 0; j <= w; ++j) {
      if (label[j] != j) {
        return false;
      }
    }
    return true;
  };
  std::vector<Cell> path;
  auto dfs = [&](auto &&self, int from, int left) -> bool {
    if (!left) {
      return identity();
    }
    for (int v = from; v <= h * w - left; ++v) {
      int r = v / w, c = v % w;
      if (g[r][c] == '1' || (c && g[r][c - 1] == '1') || (c + 1 < w && g[r][c + 1] == '1')) {
        continue;
      }
      path.push_back({r, c});
      g[r][c] = '1';
      if (self(self, v + 1, left - 1)) {
        return true;
      }
      path.pop_back();
      g[r][c] = '0';
    }
    return false;
  };
  for (int count = 0; count <= limit; ++count) {
    if (dfs(dfs, 0, count)) {
      return path;
    }
  }
  return std::nullopt;
}
} // namespace eez::daily::board
