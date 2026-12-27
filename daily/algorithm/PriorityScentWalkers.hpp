// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityScentWalkers.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityScentWalkers.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct ScentWalker {
  Cell cell;
  int facing;
  std::array<std::array<int, 4>, 4> order;
};
inline int priority_scent_walkers(int h, int w, std::vector<ScentWalker> a, int life, int limit) {
  if (h < 1 || w < 1 || std::int64_t(h) * w >= std::numeric_limits<int>::max() || life < 1 ||
      limit < 0 || a.empty() || a.size() > static_cast<std::size_t>(h * w)) {
    throw std::invalid_argument("board or limits");
  }
  int n = h * w, m = static_cast<int>(a.size());
  std::vector<int> owner(n, -1), claim(n, -1);
  std::vector<std::int64_t> expires(n);
  for (int i = 0; i < m; ++i) {
    auto [r, c] = a[i].cell;
    if (r < 0 || r >= h || c < 0 || c >= w || owner[r * w + c] != -1 || a[i].facing < 0 ||
        a[i].facing >= 4) {
      throw std::invalid_argument("walker");
    }
    for (auto row : a[i].order) {
      std::sort(row.begin(), row.end());
      if (row != std::array<int, 4>{0, 1, 2, 3}) {
        throw std::invalid_argument("priority");
      }
    }
    owner[r * w + c] = i;
    expires[r * w + c] = life;
  }
  if (m == 1) {
    return 0;
  }
  for (int t = 0; t < limit; ++t) {
    std::fill(claim.begin(), claim.end(), -1);
    for (int i = 0; i < m; ++i) {
      auto &x = a[i];
      if (x.cell.r < 0) {
        continue;
      }
      auto [r, c] = x.cell;
      int choice = -1;
      for (int pass = 0; pass < 2 && choice < 0; ++pass) {
        for (int d : x.order[x.facing]) {
          int y = r + detail::dr[d], z = c + detail::dc[d];
          if (y < 0 || y >= h || z < 0 || z >= w) {
            continue;
          }
          int j = y * w + z;
          if ((pass == 0 && expires[j] <= t) || (pass == 1 && owner[j] == i && expires[j] > t)) {
            choice = d;
            break;
          }
        }
      }
      if (choice >= 0) {
        x.cell = {r + detail::dr[choice], c + detail::dc[choice]};
        x.facing = choice;
      }
      int j = x.cell.r * w + x.cell.c;
      if (claim[j] < 0) {
        claim[j] = i;
      } else {
        x.cell.r = -1;
      }
    }
    int alive = 0;
    for (int j = 0; j < n; ++j) {
      if (claim[j] >= 0) {
        ++alive;
        owner[j] = claim[j];
        expires[j] = std::int64_t(t) + 1 + life;
      }
    }
    if (alive == 1) {
      return t + 1;
    }
  }
  return -1;
}
} // namespace eez::daily::board
