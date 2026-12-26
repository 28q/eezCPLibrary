// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedBlockPenaltySubarray.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedBlockPenaltySubarray.hpp.html
#pragma once
#include "../data-structure/SegmentTree.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct RoundedPenaltySlice {
  std::int64_t score = 0;
  int l = 0, r = 0;
};
inline RoundedPenaltySlice rounded_block_penalty_subarray(const std::vector<int> &a, int m, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  using P = std::pair<I, int>;
  if (m < 1 || k < 0) {
    throw std::invalid_argument("invalid charge");
  }
  int n = (int)a.size(), d = std::min(n + 1, m);
  const P nil{std::numeric_limits<I>::max(), -1};
  auto op = [](const P &x, const P &y) { return std::min(x, y); };
  SegmentTree<P, decltype(op)> tr(d, nil, op);
  tr.set(0, {0, 0});
  I s = 0;
  RoundedPenaltySlice out;
  for (int r = 1; r <= n; ++r) {
    s += a[r - 1];
    I v = s - static_cast<I>(r / m) * k;
    int b = r % m;
    P l = tr.fold(0, b), h = tr.fold(b, d);
    if (l.second >= 0) {
      I score = v - l.first - k;
      if (score > out.score) {
        out = {score, l.second, r};
      }
    }
    if (h.second >= 0) {
      I score = v - h.first;
      if (score > out.score) {
        out = {score, h.second, r};
      }
    }
    tr.set(b, std::min(tr.get(b), P{v, r}));
  }
  return out;
}
} // namespace eez::daily
