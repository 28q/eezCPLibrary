#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborRatingRewards.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborRatingRewards.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct NeighborRewards {
  std::int64_t total;
  std::vector<int> amount;
};
inline NeighborRewards neighbor_rating_rewards(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = (int)a.size();
  std::vector<int> v(n, 1);
  for (int i = 1; i < n; ++i) {
    if (a[i] > a[i - 1]) {
      v[i] = v[i - 1] + 1;
    }
  }
  for (int i = n - 2; i >= 0; --i) {
    if (a[i] > a[i + 1]) {
      v[i] = std::max(v[i], v[i + 1] + 1);
    }
  }
  return {std::accumulate(v.begin(), v.end(), std::int64_t(0)), v};
}
} // namespace eez::daily
