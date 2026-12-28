// https://28q.github.io/eezCPLibrary/daily/algorithm/KnightThreatKingRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightThreatKingRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::vector<Cell>> knight_threat_king_route(const Bits &a) {
  auto [h, w] = detail::shape(a);
  int s = -1, t = -1;
  std::vector<bool> blocked(h * w);
  for (int p = 0; p < h * w; ++p) {
    char v = a[p / w][p % w];
    if (v == 'A' || v == 'B') {
      int &j = v == 'A' ? s : t;
      if (j >= 0) {
        throw std::invalid_argument("duplicate endpoint");
      }
      j = p;
    } else if (v == 'Z') {
      blocked[p] = true;
      for (int dr = -2; dr <= 2; ++dr) {
        for (int dc = -2; dc <= 2; ++dc) {
          if (std::abs(dr) * std::abs(dc) == 2) {
            int r = p / w + dr, c = p % w + dc;
            if (r >= 0 && r < h && c >= 0 && c < w) {
              blocked[r * w + c] = true;
            }
          }
        }
      }
    } else if (v != '.') {
      throw std::invalid_argument("board");
    }
  }
  if (s < 0 || t < 0) {
    throw std::invalid_argument("missing endpoint");
  }
  blocked[s] = blocked[t] = false;
  std::vector<int> parent(h * w, -1), q{s};
  parent[s] = s;
  for (std::size_t i = 0; i < q.size() && parent[t] < 0; ++i) {
    int p = q[i];
    for (int dr = -1; dr <= 1; ++dr) {
      for (int dc = -1; dc <= 1; ++dc) {
        int r = p / w + dr, c = p % w + dc;
        if (r < 0 || r >= h || c < 0 || c >= w) {
          continue;
        }
        int z = r * w + c;
        if (!blocked[z] && parent[z] < 0) {
          parent[z] = p;
          q.push_back(z);
        }
      }
    }
  }
  if (parent[t] < 0) {
    return {};
  }
  std::vector<Cell> path;
  for (int p = t;; p = parent[p]) {
    path.push_back({p / w, p % w});
    if (p == s) {
      break;
    }
  }
  std::reverse(path.begin(), path.end());
  return path;
}
} // namespace eez::daily::board
