// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReversalVariationMaximum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReversalVariationMaximum.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ReversalVariationPlan {
  std::int64_t variation;
  int l, r;
};
inline ReversalVariationPlan reversal_variation_maximum(const std::vector<int> &a) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  auto absdiff = [](I x, I y) { return x > y ? x - y : y - x; };
  I base = 0;
  for (int j = 1; j < n; ++j) {
    base += absdiff(a[j - 1], a[j]);
  }
  ReversalVariationPlan best{base, 0, 0};
  auto take = [&](I gain, int l, int r) {
    I v = base + gain;
    if (v > best.variation ||
        (v == best.variation && std::pair{l, r} < std::pair{best.l, best.r})) {
      best = {v, l, r};
    }
  };
  std::array<I, 4> mx{};
  std::array<int, 4> at{};
  for (int j = 0; j + 1 < n; ++j) {
    I c = a[j], d = a[j + 1], e = absdiff(c, d);
    take(absdiff(a.front(), d) - e, 0, j + 1);
    take(absdiff(c, a.back()) - e, j + 1, n);
    for (int b = 0; b < 4; ++b) {
      I s = (b & 1) ? 1 : -1, t = (b & 2) ? 1 : -1;
      if (j) {
        take(mx[b] - s * c - t * d - e, at[b] + 1, j + 1);
      }
      I key = s * c + t * d - e;
      if (!j || key > mx[b]) {
        mx[b] = key;
        at[b] = j;
      }
    }
  }
  return best;
}
} // namespace eez::daily
