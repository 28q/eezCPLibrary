#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IsolatedIntersectingIntervalPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IsolatedIntersectingIntervalPairs.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::pair<int, int>>
isolated_intersecting_interval_pairs(const std::vector<std::pair<int, int>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using E = std::pair<int, int>;
  int n = (int)a.size();
  std::vector<std::tuple<int, int, int>> ord;
  for (int i = 0; i < n; ++i) {
    auto [l, r] = a[i];
    if (l > r) {
      throw std::invalid_argument("reversed interval");
    }
    ord.emplace_back(r, l, i);
  }
  std::sort(ord.begin(), ord.end());
  std::vector<int> rights;
  std::size_t cap = 1;
  while (cap < a.size()) {
    cap *= 2;
  }
  E none{std::numeric_limits<int>::min(), -1};
  std::vector<E> seg(2 * cap, none);
  for (int i = 0; i < n; ++i) {
    auto [r, l, id] = ord[i];
    (void)id;
    rights.push_back(r);
    seg[cap + i] = {l, i};
  }
  for (std::size_t p = cap; p-- > 1;) {
    seg[p] = std::max(seg[2 * p], seg[2 * p + 1]);
  }
  auto maxleft = [&](int lo, int hi) {
    E best = none;
    for (std::size_t l = cap + lo, r = cap + hi; l < r; l /= 2, r /= 2) {
      if (l & 1) {
        best = std::max(best, seg[l++]);
      }
      if (r & 1) {
        best = std::max(best, seg[--r]);
      }
    }
    return best;
  };
  std::vector<int> d(n + 1), from(n + 1), mate(n + 1, -1);
  for (int i = 0; i < n; ++i) {
    auto [r, l, id] = ord[i];
    (void)r;
    (void)id;
    int first = (int)(std::lower_bound(rights.begin(), rights.end(), l) - rights.begin());
    d[i + 1] = d[i];
    from[i + 1] = i;
    if (first < i) {
      auto [lx, j] = maxleft(first, i);
      int k =
          (int)(std::lower_bound(rights.begin(), rights.end(), std::min(l, lx)) - rights.begin());
      if (d[k] + 1 > d[i + 1]) {
        d[i + 1] = d[k] + 1;
        from[i + 1] = k;
        mate[i + 1] = j;
      }
    }
  }
  std::vector<E> pairs;
  for (int i = n; i; i = from[i]) {
    if (mate[i] >= 0) {
      pairs.emplace_back(std::get<2>(ord[mate[i]]), std::get<2>(ord[i - 1]));
    }
  }
  std::reverse(pairs.begin(), pairs.end());
  return pairs;
}
} // namespace eez::daily
