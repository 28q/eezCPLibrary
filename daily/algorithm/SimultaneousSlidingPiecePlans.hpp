// https://28q.github.io/eezCPLibrary/daily/algorithm/SimultaneousSlidingPiecePlans.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SimultaneousSlidingPiecePlans.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline int simultaneous_sliding_piece_plans(const std::vector<std::string> &pieces,
                                            const std::vector<Cell> &start) {
  int n = pieces.size();
  if (n > 4 || start.size() != pieces.size()) {
    throw std::invalid_argument("piece count");
  }
  using Path = std::array<Cell, 8>;
  std::vector<std::vector<Path>> paths(n);
  for (int i = 0; i < n; ++i) {
    auto s = start[i];
    if (s.r < 0 || s.r >= 8 || s.c < 0 || s.c >= 8 ||
        std::find(start.begin(), start.begin() + i, s) != start.begin() + i) {
      throw std::invalid_argument("position");
    }
    auto &v = paths[i];
    Path stay;
    stay.fill(s);
    v.push_back(stay);
    if (pieces[i] != "queen" && pieces[i] != "rook" && pieces[i] != "bishop") {
      throw std::invalid_argument("piece");
    }
    for (int dr = -1; dr <= 1; ++dr) {
      for (int dc = -1; dc <= 1; ++dc) {
        if (!dr && !dc) {
          continue;
        }
        if ((dr && dc && pieces[i] == "rook") || ((!dr || !dc) && pieces[i] == "bishop")) {
          continue;
        }
        for (int len = 1; len < 8; ++len) {
          int r = s.r + dr * len, c = s.c + dc * len;
          if (r < 0 || r >= 8 || c < 0 || c >= 8) {
            break;
          }
          Path p;
          for (int t = 0; t < 8; ++t) {
            p[t] = {s.r + dr * std::min(t, len), s.c + dc * std::min(t, len)};
          }
          v.push_back(p);
        }
      }
    }
  }
  std::array<const Path *, 4> chosen{};
  auto dfs = [&](auto &&self, int i) -> int {
    if (i == n) {
      return 1;
    }
    int ans = 0;
    for (auto &p : paths[i]) {
      bool ok = true;
      for (int j = 0; j < i && ok; ++j) {
        for (int t = 1; t < 8; ++t) {
          if ((*chosen[j])[t] == p[t]) {
            ok = false;
            break;
          }
        }
      }
      if (ok) {
        chosen[i] = &p;
        ans += self(self, i + 1);
      }
    }
    return ans;
  };
  return dfs(dfs, 0);
}
} // namespace eez::daily::board
