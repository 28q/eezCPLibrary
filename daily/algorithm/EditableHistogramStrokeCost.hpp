// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableHistogramStrokeCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EditableHistogramStrokeCost.hpp.html
#pragma once
#include "../data-structure/SegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::int64_t editable_histogram_stroke_cost(const std::vector<int> &h, int k) {
  using I = std::int64_t;
  const I inf = std::numeric_limits<I>::max() / 2;
  if (h.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many bars");
  }
  int n = int(h.size());
  if (k < 0 || k > n) {
    throw std::invalid_argument("invalid edit budget");
  }
  for (int x : h) {
    if (x < 0) {
      throw std::invalid_argument("negative bar");
    }
  }
  if (n == k) {
    return 0;
  }
  std::vector<int> xs = h;
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  std::vector<int> idx;
  for (int x : h) {
    idx.push_back(int(std::lower_bound(xs.begin(), xs.end(), x) - xs.begin()));
  }
  std::vector<I> v(h.begin(), h.end());
  auto mn = [](I x, I y) { return std::min(x, y); };
  for (int keep = 2; keep <= n - k; ++keep) {
    SegmentTree<I, decltype(mn)> lo(xs.size(), inf, mn), hi(xs.size(), inf, mn);
    std::vector<I> w(n, inf);
    for (int j = 0; j < n; ++j) {
      int r = idx[j];
      w[j] = std::min(lo.fold(0, r + 1) + h[j], hi.fold(r, xs.size()));
      if (v[j] < inf) {
        lo.set(r, std::min(lo.get(r), v[j] - h[j]));
        hi.set(r, std::min(hi.get(r), v[j]));
      }
    }
    v.swap(w);
  }
  return *std::min_element(v.begin(), v.end());
}
} // namespace eez::daily
