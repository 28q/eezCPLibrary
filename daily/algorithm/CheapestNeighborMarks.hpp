#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheapestNeighborMarks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CheapestNeighborMarks.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CheapestMarkPlan {
  std::int64_t score;
  std::vector<int> picked;
};
inline CheapestMarkPlan cheapest_neighbor_marks(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::vector<int> order(a.size());
  std::iota(order.begin(), order.end(), 0);
  std::sort(order.begin(), order.end(),
            [&](int x, int y) { return a[x] != a[y] ? a[x] < a[y] : x < y; });
  std::vector<bool> marked(a.size());
  CheapestMarkPlan res{0, {}};
  for (int i : order) {
    if (!marked[i]) {
      marked[i] = true;
      if (i) {
        marked[i - 1] = true;
      }
      if (i + 1 < static_cast<int>(a.size())) {
        marked[i + 1] = true;
      }
      res.score += a[i];
      res.picked.push_back(i);
    }
  }
  return res;
}
} // namespace eez::daily
