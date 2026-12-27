// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleWindowIncrementPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleWindowIncrementPlan.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct DivisibleWindowIncrements {
  std::int64_t moves;
  std::vector<int> residues;
};
inline DivisibleWindowIncrements divisible_window_increment_plan(const std::vector<int> &a, int L,
                                                                 int m) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("array too long");
  }
  if (L <= 0 || L > int(a.size()) || m <= 0) {
    throw std::invalid_argument("invalid width or modulus");
  }
  const I inf = std::numeric_limits<I>::max();
  std::vector<I> v(m, inf);
  v[0] = 0;
  std::vector<std::vector<int>> take(L, std::vector<int>(m));
  for (int g = 0; g < L; ++g) {
    std::vector<I> cost(m), w(m, inf);
    for (std::size_t i = g; i < a.size(); i += L) {
      int z = int((I(a[i]) % m + m) % m);
      for (int t = 0; t < m; ++t) {
        cost[t] += (I(t) - z + m) % m;
      }
    }
    for (int r = 0; r < m; ++r) {
      if (v[r] != inf) {
        for (int t = 0; t < m; ++t) {
          int s = int((I(r) + t) % m);
          if (v[r] + cost[t] < w[s]) {
            w[s] = v[r] + cost[t];
            take[g][s] = t;
          }
        }
      }
    }
    v.swap(w);
  }
  std::vector<int> res(L);
  int s = 0;
  for (int g = L - 1; g >= 0; --g) {
    int t = take[g][s];
    res[g] = t;
    s = int((I(s) - t + m) % m);
  }
  return {v[0], res};
}
} // namespace eez::daily
