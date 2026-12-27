// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDifferenceProductTriplet.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDifferenceProductTriplet.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct OrderedDifferenceProduct {
  std::int64_t score;
  std::array<int, 3> indices;
};
inline std::optional<OrderedDifferenceProduct>
ordered_difference_product_triplet(const std::vector<int> &a) {
  using I = std::int64_t;
  using P = std::pair<int, int>;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() < 3) {
    return std::nullopt;
  }
  int xmin = 0, xmax = 0;
  I mind = 0, maxd = 0;
  P lo{}, hi{};
  std::optional<OrderedDifferenceProduct> best;
  for (int j = 1; j < int(a.size()); ++j) {
    if (j >= 2) {
      auto take = [&](I d, P p) {
        I s = d * a[j];
        std::array<int, 3> t{p.first, p.second, j};
        if (!best || s > best->score || (s == best->score && t < best->indices)) {
          best = OrderedDifferenceProduct{s, t};
        }
      };
      if (a[j] == 0) {
        take(0, {0, 1});
      } else if (a[j] > 0) {
        take(maxd, hi);
      } else {
        take(mind, lo);
      }
    }
    I low = I(a[xmin]) - a[j], high = I(a[xmax]) - a[j];
    P p{xmin, j}, q{xmax, j};
    if (j == 1 || low < mind || (low == mind && p < lo)) {
      mind = low;
      lo = p;
    }
    if (j == 1 || high > maxd || (high == maxd && q < hi)) {
      maxd = high;
      hi = q;
    }
    if (a[j] < a[xmin]) {
      xmin = j;
    }
    if (a[j] > a[xmax]) {
      xmax = j;
    }
  }
  return best;
}
} // namespace eez::daily
