#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicPurchaseRotations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicPurchaseRotations.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CyclicPurchaseResult {
  std::int64_t cost;
  int rotations;
};
// After t rotations, price of type i is price[(i-t) mod n].
inline CyclicPurchaseResult cyclic_purchase_rotations(const std::vector<int> &price, int fee) {
  if (fee < 0 || std::any_of(price.begin(), price.end(), [](int x) { return x < 0; })) {
    throw std::invalid_argument("prices and rotation fee must be nonnegative");
  }
  if (price.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many prices");
  }
  const int n = static_cast<int>(price.size());
  if (!n) {
    return {0, 0};
  }
  std::vector<int> lowest(price);
  CyclicPurchaseResult ans{std::numeric_limits<std::int64_t>::max(), 0};
  for (int t = 0; t < n; ++t) {
    std::int64_t cost = std::int64_t(t) * fee;
    for (int i = 0; i < n; ++i) {
      lowest[i] = std::min(lowest[i], price[(n + i - t) % n]);
      cost += lowest[i];
    }
    if (cost < ans.cost) {
      ans = {cost, t};
    }
  }
  return ans;
}
} // namespace eez::daily
