// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualExtremeThreeBlockCuts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualExtremeThreeBlockCuts.hpp.html
#pragma once
#include "../data-structure/SegmentTree.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct EqualExtremeThreeCuts {
  std::int64_t count = 0;
  std::vector<std::array<int, 3>> ranges;
};
inline EqualExtremeThreeCuts equal_extreme_three_block_cuts(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  int n = int(a.size());
  if (n < 3) {
    return {};
  }
  auto mn = [](I x, I y) { return std::min(x, y); };
  SegmentTree<I, decltype(mn)> tree(std::vector<I>(a.begin(), a.end()),
                                    std::numeric_limits<I>::max(), mn);
  auto suf = a;
  for (int i = n - 2; i >= 0; --i) {
    suf[i] = std::max(suf[i], suf[i + 1]);
  }
  EqualExtremeThreeCuts out;
  int p = a[0];
  for (int l = 1; l + 1 < n; ++l) {
    p = std::max(p, a[l - 1]);
    auto [f, g] = std::equal_range(suf.begin(), suf.end(), p, std::greater<int>());
    int lo = std::max(int(f - suf.begin()), int(tree.max_right(l, [&](I z) { return z > p; })) + 1);
    int hi =
        std::min(int(g - suf.begin()), int(tree.max_right(l, [&](I z) { return z >= p; })) + 1);
    if (lo < hi) {
      out.count += hi - lo;
      out.ranges.push_back({l, lo, hi});
    }
  }
  return out;
}
} // namespace eez::daily
