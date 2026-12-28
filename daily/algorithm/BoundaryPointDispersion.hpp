// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundaryPointDispersion.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundaryPointDispersion.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct BoundaryDispersion {
  int distance;
  std::vector<int> ids;
};
inline BoundaryDispersion boundary_point_dispersion(int side, const std::vector<Cell> &p, int k) {
  if (side <= 0 || k < 4 || p.size() < std::size_t(k) ||
      p.size() > std::size_t(std::numeric_limits<int>::max() / 3)) {
    throw std::invalid_argument("size");
  }
  using I = std::int64_t;
  I L = 4LL * side;
  std::vector<std::pair<I, int>> a;
  for (int i = 0; i < int(p.size()); ++i) {
    auto [r, c] = p[i];
    if (r < 0 || c < 0 || r > side || c > side || (r > 0 && c > 0 && r < side && c < side)) {
      throw std::invalid_argument("not boundary");
    }
    I v = r == 0 ? c : c == side ? I(side) + r : r == side ? 3LL * side - c : L - r;
    a.emplace_back(v, i);
  }
  std::sort(a.begin(), a.end());
  int n = a.size();
  for (int i = 1; i < n; ++i) {
    if (a[i - 1].first == a[i].first) {
      throw std::invalid_argument("duplicate");
    }
  }
  std::vector<I> x(2 * n);
  for (int i = 0; i < 2 * n; ++i) {
    x[i] = a[i % n].first + (i >= n ? L : 0);
  }
  auto evaluate = [&](int d, bool witness) -> std::optional<std::vector<int>> {
    int m = 2 * n, lg = std::bit_width(unsigned(k - 1));
    std::vector<std::vector<int>> jump(lg, std::vector<int>(m + 1, m));
    int j = 0;
    for (int i = 0; i < m; ++i) {
      j = std::max(j, i + 1);
      while (j < m && x[j] - x[i] < d) {
        ++j;
      }
      jump[0][i] = j;
    }
    for (int z = 1; z < lg; ++z) {
      for (int i = 0; i < m; ++i) {
        jump[z][i] = jump[z - 1][jump[z - 1][i]];
      }
    }
    for (int i = 0; i < n; ++i) {
      int t = i;
      for (int z = 0; z < lg; ++z) {
        if ((k - 1) >> z & 1) {
          t = jump[z][t];
        }
      }
      if (t < i + n && x[i] + L - x[t] >= d) {
        std::vector<int> ids;
        if (witness) {
          for (int q = 0, u = i; q < k; ++q, u = jump[0][u]) {
            ids.push_back(a[u % n].second);
          }
        }
        return ids;
      }
    }
    return {};
  };
  int lo = 0;
  I hi = I(side) + 1;
  while (I(lo) + 1 < hi) {
    int mid = int((lo + hi) / 2);
    if (evaluate(mid, false)) {
      lo = mid;
    } else {
      hi = mid;
    }
  }
  return {lo, *evaluate(lo, true)};
}
} // namespace eez::daily::board
