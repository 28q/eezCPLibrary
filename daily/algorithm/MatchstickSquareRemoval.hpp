// https://28q.github.io/eezCPLibrary/daily/algorithm/MatchstickSquareRemoval.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchstickSquareRemoval.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<int> matchstick_square_removal(int n, const std::vector<int> &missing) {
  if (n < 1 || n > 5) {
    throw std::invalid_argument("1..5");
  }
  using U = std::uint64_t;
  int e = 2 * n * (n + 1), stride = 2 * n + 1;
  U avail = (U(1) << e) - 1;
  for (int v : missing) {
    if (v < 0 || v >= e) {
      throw std::out_of_range("edge");
    }
    avail &= ~(U(1) << v);
  }
  std::vector<U> sq;
  for (int k = 1; k <= n; ++k) {
    for (int r = 0; r + k <= n; ++r) {
      for (int c = 0; c + k <= n; ++c) {
        U m = 0;
        for (int t = 0; t < k; ++t) {
          for (int v : {r * stride + c + t, (r + k) * stride + c + t, (r + t) * stride + n + c,
                        (r + t) * stride + n + c + k}) {
            m |= U(1) << v;
          }
        }
        sq.push_back(m);
      }
    }
  }
  std::vector<int> path;
  auto dfs = [&](auto &&self, U left, int d) -> bool {
    U used = 0, cand = 0;
    int lower = 0;
    for (U s : sq) {
      if ((s & left) == s) {
        if (!cand) {
          cand = s;
        }
        if (!(s & used)) {
          used |= s;
          ++lower;
        }
      }
    }
    if (!cand) {
      return true;
    }
    if (lower > d) {
      return false;
    }
    while (cand) {
      int i = std::countr_zero(cand);
      cand &= cand - 1;
      path.push_back(i);
      if (self(self, left ^ (U(1) << i), d - 1)) {
        return true;
      }
      path.pop_back();
    }
    return false;
  };
  for (int d = 0; !dfs(dfs, avail, d); ++d) {
  }
  return path;
}
} // namespace eez::daily::board
