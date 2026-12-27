// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareCostSequencePartition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareCostSequencePartition.hpp.html
#pragma once
#include "../dp/DivideConquerDP.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SquareCostPartition {
  std::int64_t cost;
  std::vector<int> ends;
};
inline std::optional<SquareCostPartition> square_cost_sequence_partition(const std::vector<int> &a,
                                                                         int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0) {
    throw std::invalid_argument("negative blocks");
  }
  using I = std::int64_t;
  int n = int(a.size());
  std::vector<I> p(n + 1);
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0) {
      throw std::invalid_argument("negative element");
    }
    p[i + 1] = p[i] + a[i];
    if (p[i + 1] > 3037000499LL) {
      throw std::overflow_error("squared sum domain");
    }
  }
  if (k > n || (n && !k)) {
    return std::nullopt;
  }
  if (!n) {
    return SquareCostPartition{0, {}};
  }
  constexpr I inf = std::numeric_limits<I>::max();
  std::vector<I> old(n + 1, inf), next(n + 1, inf);
  std::vector<std::vector<int>> cuts(k);
  old[0] = 0;
  for (int t = 1; t <= k; ++t) {
    int m = n - t + 1;
    auto value = [&](int row, int col) {
      int l = t - 1 + col, r = t + row;
      if (l >= r || old[l] == inf) {
        return inf;
      }
      I s = p[r] - p[l];
      return old[l] + s * s;
    };
    auto opt = monotone_row_minima(m, m, value);
    for (int i = 0; i < m; ++i) {
      next[t + i] = value(i, opt[i]);
    }
    cuts[t - 1] = std::move(opt);
    old.swap(next);
  }
  SquareCostPartition out{old[n], {}};
  for (int t = k, r = n; t; --t) {
    out.ends.push_back(r);
    r = t - 1 + cuts[t - 1][r - t];
  }
  std::reverse(out.ends.begin(), out.ends.end());
  return out;
}
} // namespace eez::daily
