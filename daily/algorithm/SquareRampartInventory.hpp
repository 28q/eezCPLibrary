// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareRampartInventory.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareRampartInventory.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t square_rampart_inventory(const Bits &a, int l) {
  auto [h, w] = detail::bits(a);
  if (l < 1) {
    throw std::invalid_argument("minimum side");
  }
  if (l > std::min(h, w)) {
    return 0;
  }
  int n = h * w;
  std::vector<int> f(n), b(n), col(w);
  for (int r = h - 1; r >= 0; --r) {
    int run = 0;
    for (int c = w - 1; c >= 0; --c) {
      if (a[r][c] == '0') {
        ++run;
        ++col[c];
      } else {
        run = col[c] = 0;
      }
      f[r * w + c] = std::min(run, col[c]);
    }
  }
  std::fill(col.begin(), col.end(), 0);
  for (int r = 0; r < h; ++r) {
    int run = 0;
    for (int c = 0; c < w; ++c) {
      if (a[r][c] == '0') {
        ++run;
        ++col[c];
      } else {
        run = col[c] = 0;
      }
      b[r * w + c] = std::min(run, col[c]);
    }
  }
  std::int64_t ans = 0;
  auto diag = [&](int r, int c) {
    int m = std::min(h - r, w - c);
    std::vector<std::pair<int, int>> ev;
    std::vector<int> bit(m + 1);
    for (int j = 0; j < m; ++j) {
      int v = b[(r + j) * w + c + j];
      if (v >= l) {
        ev.push_back({j - v + 1, j});
      }
    }
    std::sort(ev.begin(), ev.end());
    auto sum = [&](int p) {
      int v = 0;
      while (p) {
        v += bit[p];
        p -= p & -p;
      }
      return v;
    };
    std::size_t k = 0;
    for (int i = 0; i <= m - l; ++i) {
      while (k < ev.size() && ev[k].first <= i) {
        for (int z = ev[k++].second + 1; z <= m; z += z & -z) {
          ++bit[z];
        }
      }
      int hi = std::min(m - i, f[(r + i) * w + c + i]);
      if (hi >= l) {
        ans += sum(i + hi) - sum(i + l - 1);
      }
    }
  };
  for (int r = 0; r < h; ++r) {
    diag(r, 0);
  }
  for (int c = 1; c < w; ++c) {
    diag(0, c);
  }
  return ans;
}
} // namespace eez::daily::board
