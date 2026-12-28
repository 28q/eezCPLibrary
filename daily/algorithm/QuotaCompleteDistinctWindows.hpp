// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotaCompleteDistinctWindows.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/QuotaCompleteDistinctWindows.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <map>
#include <utility>
#include "../data-structure/LazySegmentTree.hpp"
namespace eez::daily {
inline std::vector<int> quota_complete_distinct_windows(const std::vector<int> &a, int k, int m) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k <= 0 || m <= 0) {
    throw std::invalid_argument("invalid quotas");
  }
  int n = int(a.size());
  using P = std::pair<int, int>;
  auto op = [](P a, P b) {
    if (a.first != b.first) {
      return a.first < b.first ? a : b;
    }
    return P{a.first, a.second + b.second};
  };
  auto apply = [](int v, P p) {
    if (p.second) {
      p.first += v;
    }
    return p;
  };
  auto seg =
      make_lazy_segment_tree<int>(std::vector<P>(n, {0, 1}), P{std::numeric_limits<int>::max(), 0},
                                  op, apply, [](int u, int v) { return u + v; });
  std::map<int, std::vector<int>> pos;
  std::map<int, int> f[2];
  int l[2] = {}, d[2] = {};
  std::vector<int> out(n);
  for (int r = 0; r < n; ++r) {
    auto &idx = pos[a[r]];
    auto edit = [&](int delta) {
      int t = int(idx.size());
      if (t) {
        seg.apply(t < m ? 0 : idx[t - m] + 1, idx.back() + 1, delta);
      }
    };
    edit(-1);
    idx.push_back(r);
    edit(1);
    for (int q = 0; q < 2; ++q) {
      if (!f[q][a[r]]++) {
        ++d[q];
      }
      while (d[q] > k - q) {
        if (!--f[q][a[l[q]++]]) {
          --d[q];
        }
      }
    }
    P par = seg.fold(l[0], l[1]);
    if (!par.first) {
      out[r] = par.second;
    }
  }
  return out;
}
} // namespace eez::daily
