#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnequalNeighborRaiseCosts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnequalNeighborRaiseCosts.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct UnequalRaisePlan {
  std::int64_t cost;
  std::vector<int> add;
};
inline UnequalRaisePlan unequal_neighbor_raise_costs(const std::vector<int> &a,
                                                     const std::vector<int> &price) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() != price.size()) {
    throw std::invalid_argument("length mismatch");
  }
  for (int x : price) {
    if (x < 0) {
      throw std::invalid_argument("negative raise price");
    }
  }
  using L = std::int64_t;
  int n = (int)a.size();
  if (!n) {
    return {0, {}};
  }
  std::array<L, 3> d = {0, price[0], 2 * L(price[0])};
  std::vector<std::array<int, 3>> from(n);
  for (int i = 1; i < n; ++i) {
    std::array<L, 3> next{};
    for (int x = 0; x < 3; ++x) {
      L best = std::numeric_limits<L>::max();
      for (int y = 0; y < 3; ++y) {
        if (L(a[i]) + x != L(a[i - 1]) + y && d[y] < best) {
          best = d[y];
          from[i][x] = y;
        }
      }
      next[x] = best + L(x) * price[i];
    }
    d = next;
  }
  int x = (int)(std::min_element(d.begin(), d.end()) - d.begin());
  L cost = d[x];
  std::vector<int> additions(n);
  for (int i = n; i-- > 0;) {
    additions[i] = x;
    if (i) {
      x = from[i][x];
    }
  }
  return {cost, additions};
}
} // namespace eez::daily
