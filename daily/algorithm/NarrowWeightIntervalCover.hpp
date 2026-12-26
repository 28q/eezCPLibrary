// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NarrowWeightIntervalCover.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NarrowWeightIntervalCover.hpp.html
#pragma once
#include "../data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct WeightedCoverSegment {
  int l, r, weight;
};
struct WeightBandCover {
  std::int64_t width = 0;
  std::vector<int> chosen;
};
inline std::optional<WeightBandCover>
narrow_weight_interval_cover(int d, const std::vector<WeightedCoverSegment> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (d < 0) {
    throw std::invalid_argument("negative endpoint");
  }
  const int m = (int)a.size();
  std::vector<int> coords{0, d};
  for (auto [l, r, w] : a) {
    (void)w;
    if (l < 0 || r <= l || r > d) {
      throw std::invalid_argument("invalid closed interval");
    }
    coords.push_back(l);
    coords.push_back(r);
  }
  if (!d) {
    return WeightBandCover{};
  }
  std::sort(coords.begin(), coords.end());
  coords.erase(std::unique(coords.begin(), coords.end()), coords.end());
  std::vector<int> id(m), lo(m), hi(m);
  std::iota(id.begin(), id.end(), 0);
  std::sort(id.begin(), id.end(), [&](int i, int j) { return a[i].weight < a[j].weight; });
  for (int i = 0; i < m; ++i) {
    lo[i] = (int)(std::lower_bound(coords.begin(), coords.end(), a[i].l) - coords.begin());
    hi[i] = (int)(std::lower_bound(coords.begin(), coords.end(), a[i].r) - coords.begin());
  }
  const int inf = std::numeric_limits<int>::max();
  auto cover = make_lazy_segment_tree<int>(
      std::vector<int>(coords.size() - 1, 0), inf, [](int x, int y) { return std::min(x, y); },
      [](int f, int v) { return v == std::numeric_limits<int>::max() ? v : v + f; },
      [](int x, int y) { return x + y; });
  int left = 0, bl = -1, br = -1;
  std::int64_t best = std::numeric_limits<std::int64_t>::max();
  for (int r = 0; r < m; ++r) {
    int p = id[r];
    cover.apply(lo[p], hi[p], 1);
    while (left <= r && cover.all_fold() > 0) {
      std::int64_t w = static_cast<std::int64_t>(a[p].weight) - a[id[left]].weight;
      if (w < best) {
        best = w;
        bl = left;
        br = r + 1;
      }
      int q = id[left++];
      cover.apply(lo[q], hi[q], -1);
    }
  }
  if (bl < 0) {
    return std::nullopt;
  }
  return WeightBandCover{best, std::vector<int>(id.begin() + bl, id.begin() + br)};
}
} // namespace eez::daily
