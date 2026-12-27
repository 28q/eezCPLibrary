// https://28q.github.io/eezCPLibrary/daily/algorithm/ManhattanBudgetLatticePoints.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ManhattanBudgetLatticePoints.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::uint64_t manhattan_budget_lattice_points(const std::vector<std::pair<int, int>> &p,
                                                     std::int64_t d,
                                                     std::size_t axis_cap = 5000000) {
  using I = std::int64_t;
  using U = std::uint64_t;
  if (p.empty() || p.size() > 1000000 || d < 0 || d > 1000000000000LL || axis_cap > 100000000) {
    throw std::invalid_argument("points, budget or cap");
  }
  int n = p.size();
  std::vector<int> X, Y;
  for (auto [x, y] : p) {
    X.push_back(x);
    Y.push_back(y);
  }
  auto setup = [&](auto &v) {
    std::sort(v.begin(), v.end());
    I m = v[n / 2], cost = 0;
    for (int x : v) {
      cost += std::abs(I(x) - m);
    }
    return cost;
  };
  I sx = setup(X), sy = setup(Y);
  if (sx + sy > d) {
    return 0;
  }
  auto costs = [&](const auto &v, I initial, I cap) {
    std::vector<I> a;
    auto put = [&](I cost) {
      if (a.size() >= axis_cap) {
        throw std::length_error("axis enumeration");
      }
      a.push_back(cost);
    };
    put(initial);
    I mid = v[n / 2], x = mid, c = initial;
    int j = std::upper_bound(v.begin(), v.end(), mid) - v.begin();
    while (true) {
      c += 2LL * j - n;
      if (c > cap) {
        break;
      }
      put(c);
      ++x;
      while (j < n && v[j] <= x) {
        ++j;
      }
    }
    x = mid;
    c = initial;
    j = std::lower_bound(v.begin(), v.end(), mid) - v.begin();
    while (true) {
      c += n - 2LL * j;
      if (c > cap) {
        break;
      }
      put(c);
      --x;
      while (j > 0 && v[j - 1] >= x) {
        --j;
      }
    }
    std::sort(a.begin(), a.end());
    return a;
  };
  auto a = costs(X, sx, d - sy), b = costs(Y, sy, d - sx);
  U ans = 0;
  std::size_t j = b.size();
  for (I x : a) {
    while (j && x + b[j - 1] > d) {
      --j;
    }
    ans += j;
  }
  return ans;
}
} // namespace eez::daily::board
