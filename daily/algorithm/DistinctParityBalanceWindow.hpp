// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctParityBalanceWindow.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctParityBalanceWindow.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <map>
#include <optional>
#include <utility>
#include "../data-structure/LazySegmentTree.hpp"
namespace eez::daily {
inline std::optional<std::pair<int, int>>
distinct_parity_balance_window(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using P = std::pair<int, int>;
  P empty{std::numeric_limits<int>::max(), std::numeric_limits<int>::min()};
  auto op = [](P x, P y) { return P{std::min(x.first, y.first), std::max(x.second, y.second)}; };
  auto map = [](int v, P x) {
    if (x.first <= x.second) {
      x.first += v;
      x.second += v;
    }
    return x;
  };
  int n = int(a.size());
  auto seg = make_lazy_segment_tree<int>(std::vector<P>(n, {0, 0}), empty, op, map,
                                         [](int v, int w) { return v + w; });
  std::map<int, int> last;
  std::optional<P> best;
  for (int r = 0; r < n; ++r) {
    int &prev = last[a[r]];
    seg.apply(prev, r + 1, a[r] % 2 ? -1 : 1);
    prev = r + 1;
    int l = int(seg.max_right(0, [](P p) { return p.first > 0 || p.second < 0; }));
    if (l <= r && (!best || r + 1 - l > best->second - best->first)) {
      best = {l, r + 1};
    }
  }
  return best;
}
} // namespace eez::daily
